#pragma once

#include "types.h"
#include "Component.h"

#include <cmath>
#include <vector>
#include <unordered_map>

using namespace std;

class MCU {
public:
  MCU(const unordered_map<uint8, Component>);
  ~MCU() = default;

  void setMCU(uint8, uint8, uint8, uint8, uint8, int);
  void setDC(uint8, uint8, uint8, int);
  void setAC(uint8, uint8, uint8, acCode, uint32*);

  void decode(const unordered_map<uint8, vector<uint16>>);
  void quantify(const unordered_map<uint8, Component>, const unordered_map<uint8, vector<uint16>>);
  void zigzag(const unordered_map<uint8, Component>);
  void idct(const unordered_map<uint8, Component>);
  RGB** toRGB();

private:
  const unordered_map<uint8, Component> components;

  BLOCK mcu[4][2][2];
  uint8 maxHSF;
  uint8 maxVSF;

  double c(int i);
  uint8 chomp(double x);
  double trans(uint8, uint16, uint16);
};