// #pragma once
// #include <iostream>
// #include <vector>
// #include <cmath>
// #include "JPEG.h"

// class Converter {
// public:
//    Converter(const JPEG& jpeg);
//    ~Converter() = default;
//    void huffmanConverter();
//    void saveToFile(const std::string& filename);

// private:
//    const JPEG& jpeg;
//    std::vector<std::vector<double>> blocks;
//    std::vector<unsigned char> rgbImage;
//    size_t imageSize;
//    const double PI = 3.14159265358979323846;

//    void processBlocks();
//    int decodeDC(const std::vector<int>& huffTable, const std::vector<int>& data, int& pos);
//    void decodeACtoBlock(const std::vector<int>& huffTable, const std::vector<int>& data, int& pos, std::vector<double>& block);
//    int decodeHuffmanSymbol(const std::vector<int>& huffTable, const std::vector<int>& data, int& pos);
//    int readBit(const std::vector<int>& data, int pos);
//    int readBits(const std::vector<int>& data, int& pos, int length);
//    void dequantize(std::vector<double>& coefficients, const std::vector<int>& quantTable);
//    void inverseDCT(std::vector<double>& block);
//    void convertToRGB();
// };