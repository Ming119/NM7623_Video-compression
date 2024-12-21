#include "MCU.h"

#include "Component.h"

#include <vector>
#include <unordered_map>

using namespace std;

MCU::MCU(const unordered_map<uint8, Component> components)
: components(components) {
  maxHSF = 0;
  maxVSF = 0;

  for (const auto& [id, component] : components) {
    maxHSF = MAX(maxHSF, component.getHorizontalSamplingFactor());
    maxVSF = MAX(maxVSF, component.getVerticalSamplingFactor());
  }
}

void MCU::setMCU(uint8 id, uint8 h, uint8 w, uint8 x, uint8 y, int value)
{
  mcu[id][h][w][x][y] = value;
}

void MCU::setDC(uint8 id, uint8 h, uint8 w, int dcValue)
{
  setMCU(id, h, w, 0, 0, dcValue);
}

void MCU::setAC(uint8 id, uint8 h, uint8 w, acCode acValue, uint32* count)
{
  for (uint8 i = 0; i < acValue.zeros; i++) {
    setMCU(id, h, w, *count / 8, *count % 8, 0);
    (*count)++;
  }
  if (acValue.len == 0 && acValue.zeros == 16) return;

  setMCU(id, h, w, *count / 8, *count % 8, acValue.value);
  (*count)++;
}

void MCU::decode(const unordered_map<uint8, vector<uint16>> quantizationTables) {
  this->quantify(components, quantizationTables);
  this->zigzag(components);
  this->idct(components);
}

void MCU::quantify(const unordered_map<uint8, Component> components,
                   const unordered_map<uint8, vector<uint16>> quantizationTables) {
  for (const auto& [id, component] : components) {
    vector<uint16> qt = quantizationTables.at(component.getQuantizationTableId());
    for (uint8 h = 0; h < component.getVerticalSamplingFactor(); h++)
      for (uint8 w = 0; w < component.getHorizontalSamplingFactor(); w++)
        for (uint8 x = 0; x < 8; x++)
          for (uint8 y = 0; y < 8; y++)
            mcu[id][h][w][x][y] *= qt[x * 8 + y];
  }
}

void MCU::zigzag(const unordered_map<uint8, Component> components) {
  for (const auto& [id, component] : components) {
    for (uint8 h = 0; h < component.getVerticalSamplingFactor(); h++)
      for (uint8 w = 0; w < component.getHorizontalSamplingFactor(); w++) {
        int zz[8][8] = {
          { 0,  1,  5,  6, 14, 15, 27, 28},
          { 2,  4,  7, 13, 16, 26, 29, 42},
          { 3,  8, 12, 17, 25, 30, 41, 43},
          { 9, 11, 18, 24, 31, 40, 44, 53},
          {10, 19, 23, 32, 39, 45, 52, 54},
          {20, 22, 33, 38, 46, 51, 55, 60},
          {21, 34, 37, 47, 50, 56, 59, 61},
          {35, 36, 48, 49, 57, 58, 62, 63}
        };

        for (uint8 i = 0; i < 8; i++)
          for (uint8 j = 0; j < 8; j++)
            zz[i][j] = mcu[id][h][w][zz[i][j] / 8][zz[i][j] % 8];

        for (uint8 i = 0; i < 8; i++)
          for (uint8 j = 0; j < 8; j++)
            mcu[id][h][w][i][j] = zz[i][j];
      }
  }
}

void MCU::idct(const unordered_map<uint8, Component> components) {
  for (const auto& [id, component] : components) {
    for (uint8 h = 0; h < component.getVerticalSamplingFactor(); h++) {
      for (uint8 w = 0; w < component.getHorizontalSamplingFactor(); w++) {
        double tmp[8][8] = {0};
        double s[8][8] = {};

        for (int j = 0; j < 8; j++) {
          for (int x = 0; x < 8; x++) {
            for (int y = 0; y < 8; y++)
              s[j][x] += c(y) * mcu[id][h][w][x][y] * cos_cache[(j + j + 1) * y];
            s[j][x] = s[j][x] / 2.0;
          }
        }

        for (int i = 0; i < 8; i++) {
          for (int j = 0; j < 8; j++) {
            for (int x = 0; x < 8; x++)
              tmp[i][j] += c(x) * s[j][x] * cos_cache[(i + i + 1) * x];
            tmp[i][j] = tmp[i][j] / 2.0;
          }
        }

        for (int i = 0; i < 8; i++)
          for (int j = 0; j < 8; j++)
            mcu[id][h][w][i][j] = tmp[i][j];
      }
    }
  }
}

RGB** MCU::toRGB() {
  RGB **ret = (RGB **)malloc(sizeof(RGB **) * maxVSF * 8);

  for (int i = 0; i < maxVSF * 8; i++)
    ret[i] = (RGB *)malloc(sizeof(RGB *) * maxHSF * 8);

  for (uint16 i = 0; i < maxVSF * 8; i++) {
    for (uint16 j = 0; j < maxHSF * 8; j++) {
      double Y = trans(1, i, j);
      double Cb = trans(2, i, j);
      double Br = trans(3, i, j);
      ret[i][j].R = chomp(Y + 1.402 * Br + 128);
      ret[i][j].G = chomp(Y - 0.34414 * Cb - 0.71414 * Br + 128);
      ret[i][j].B = chomp(Y + 1.772 * Cb + 128);
    }
  }

  return ret;
}

double MCU::c(int i) {
  static double x = 1.0 / sqrt(2.0);
  if (i == 0) return x;
  return 1.0;
}

uint8 MCU:: chomp(double x) {
  if (x > 255.0) return 255;
  if (x < 0) return 0;
  return (uint8)x;
}

double MCU::trans(uint8 id, uint16 h, uint16 w) {
  int vh = h * components.at(id).getVerticalSamplingFactor() / maxVSF;
  int vw = w * components.at(id).getHorizontalSamplingFactor() / maxHSF;

  return mcu[id][vh / 8][vw / 8][vh % 8][vw % 8];
}