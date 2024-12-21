#pragma once

// #include <cstdint>
// #include <algorithm>

// #define MAX(a, b) ((a) > (b) ? (a) : (b))
// #define MIN(a, b) ((a) < (b) ? (a) : (b))
// #define CLAMP(value, low, high) ((value) < (low) ? (low) : ((value) > (high) ? (high) : (value)))


// const int16_t Ytab[256] = {/* 填入查找表數值 */};
// const int16_t CrTAB[512] = {/* 填入查找表數值 */};
// const int16_t CbTAB[512] = {/* 填入查找表數值 */};
// const int RGBLo = 0;
// const int RGBHi = 255;

// // YCbCr to RGB 
// void YCbCr_to_RGB(uint8_t Y, uint8_t Cb, uint8_t Cr, uint8_t *R, uint8_t *G, uint8_t *B) {
    
//     int16_t fY = Ytab[Y];
//     int16_t fR = fY + CrTAB[2 * Cr];
//     int16_t fG = fY + (CbTAB[2 * Cb + 1] + CrTAB[2 * Cr + 1]) / 2; // 綠色分量可能需要調整
//     int16_t fB = fY + CbTAB[2 * Cb];

//     int32_t iR = fR * 255 / 1024; 
//     int32_t iG = fG * 255 / 1024;
//     int32_t iB = fB * 255 / 1024;

//     // range limit
//     *R = static_cast<uint8_t>(CLAMP(iR, RGBLo, RGBHi));
//     *G = static_cast<uint8_t>(CLAMP(iG, RGBLo, RGBHi));
//     *B = static_cast<uint8_t>(CLAMP(iB, RGBLo, RGBHi));
// }