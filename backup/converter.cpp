// #include <iostream>
// #include <vector>
// #include <cmath>
// #include "JPEG.h"
// #include "converter.h"
// #include <fstream>
// using namespace std;

// Converter::Converter(const JPEG& jpeg) : jpeg(jpeg) {
//     imageSize = jpeg.getFrameData()[4] * jpeg.getFrameData()[5]; // width * height
// }

// void Converter::huffmanConverter() {
//     // 取得Huffman表
//     vector<int> dcLuma = jpeg.getHuffmanTable(0);
//     vector<int> acLuma = jpeg.getHuffmanTable(1);
//     vector<int> dcChroma = jpeg.getHuffmanTable(2);
//     vector<int> acChroma = jpeg.getHuffmanTable(3);
//     vector<int> compressedData = jpeg.getScanData();
    
//     // 處理所有區塊
//     processBlocks();
    
//     // 轉換顏色空間
//     convertToRGB();
// }

//    // 處理所有區塊
//    void Converter::processBlocks() {
//        vector<int> dcLuma = jpeg.getHuffmanTable(0);
//        vector<int> acLuma = jpeg.getHuffmanTable(1);
//        vector<int> lumQuant = jpeg.getLuminanceQuantizationTable();
//        vector<int> compressedData = jpeg.getScanData();
       
//        blocks.resize(imageSize/64);
//        int bitPointer = 0;
       
//        for(size_t i = 0; i < blocks.size(); i++) {
//            vector<double> block(64, 0);
           
//            // DC
//            block[0] = decodeDC(dcLuma, compressedData, bitPointer);
           
//            // AC
//            decodeACtoBlock(acLuma, compressedData, bitPointer, block);
           

//            dequantize(block, lumQuant);
//            inverseDCT(block);
//            blocks[i] = block;
//        }
//    }

//    // DC 
//    int Converter::decodeDC(const vector<int>& huffTable, const vector<int>& data, int& pos) {
//        int symbol = decodeHuffmanSymbol(huffTable, data, pos);
//        int dcValue = 0;
       
//        if(symbol != 0) {
//            dcValue = readBits(data, pos, symbol);
//            if(dcValue < (1 << (symbol - 1))) {
//                dcValue = dcValue + (-1 << symbol) + 1;
//            }
//        }
       
//        static int prevDC = 0;
//        prevDC += dcValue;
//        return prevDC;
//    }

//    // AC係數解碼
//    void Converter::decodeACtoBlock(const vector<int>& huffTable, const vector<int>& data, int& pos, vector<double>& block) {
//        for(int k = 1; k < 64;) {
//            int symbol = decodeHuffmanSymbol(huffTable, data, pos);
//            if(symbol == 0x00) break;  // EOB
           
//            int zeros = (symbol >> 4) & 0xF;  // 前導零數量
//            int bitLength = symbol & 0xF;      // 非零值的位元長度
           
//            k += zeros;
//            if(k >= 64) break;
           
//            if(bitLength != 0) {
//                int acValue = readBits(data, pos, bitLength);
//                if(acValue < (1 << (bitLength - 1))) {
//                    acValue = acValue + (-1 << bitLength) + 1;
//                }
//                block[k] = acValue;
//            }
//            k++;
//        }
//    }

//    // Huffman符號解碼
//    int Converter::decodeHuffmanSymbol(const vector<int>& huffTable, const vector<int>& data, int& pos) {
//        int code = 0;
//        int codeLength = 0;
//        int currentPos = pos;
       
//        for(size_t i = 0; i < huffTable.size(); i++) {
//            code = (code << 1) | readBit(data, currentPos++);
//            codeLength++;
//            if(code == huffTable[i]) {
//                pos = currentPos;
//                return i;
//            }
//        }
//        pos = currentPos;
//        return -1;
//    }

//    // 讀取單一位元
//    int Converter::readBit(const vector<int>& data, int pos) {
//        return (data[pos/8] >> (7 - pos%8)) & 1;
//    }

//    // 讀取多個位元
//    int Converter::readBits(const vector<int>& data, int& pos, int length) {
//        int value = 0;
//        for(int i = 0; i < length; i++) {
//            value = (value << 1) | readBit(data, pos++);
//        }
//        return value;
//    }

//    // 反量化
//    void Converter::dequantize(vector<double>& coefficients, const vector<int>& quantTable) {
//        for(int i = 0; i < 64; i++) {
//            coefficients[i] *= quantTable[i];
//        }
//    }

//    // 逆DCT變換
//    void Converter::inverseDCT(vector<double>& block) {
//        vector<double> temp(64);
       
//        // 水平方向IDCT
//        for(int y = 0; y < 8; y++) {
//            for(int x = 0; x < 8; x++) {
//                double sum = 0;
//                for(int u = 0; u < 8; u++) {
//                    double cu = (u == 0) ? 1/sqrt(2) : 1.0;
//                    sum += cu * block[y*8 + u] * cos((2*x + 1)*u*PI/16);
//                }
//                temp[y*8 + x] = sum/2;
//            }
//        }
       
//        // 垂直方向IDCT
//        for(int y = 0; y < 8; y++) {
//            for(int x = 0; x < 8; x++) {
//                double sum = 0;
//                for(int v = 0; v < 8; v++) {
//                    double cv = (v == 0) ? 1/sqrt(2) : 1.0;
//                    sum += cv * temp[v*8 + x] * cos((2*y + 1)*v*PI/16);
//                }
//                block[y*8 + x] = sum/2;
//            }
//        }
//    }

//    // YCbCr轉RGB
//    void Converter::convertToRGB() {
//        rgbImage.resize(imageSize * 3);
       
//        for(size_t block = 0; block < blocks.size(); block++) {
//            for(int i = 0; i < 64; i++) {
//                int y = blocks[block][i];
//                int cb = 128; // 假設為灰度圖，Cb和Cr設為128
//                int cr = 128;
               
//                int r = y + 1.402 * (cr - 128);
//                int g = y - 0.344136 * (cb - 128) - 0.714136 * (cr - 128);
//                int b = y + 1.772 * (cb - 128);
               
//                // 限制在0-255範圍
//                r = max(0, min(255, r));
//                g = max(0, min(255, g));
//                b = max(0, min(255, b));
               
//                size_t pixelIndex = (block * 64 + i) * 3;
//                rgbImage[pixelIndex] = r;
//                rgbImage[pixelIndex + 1] = g;
//                rgbImage[pixelIndex + 2] = b;
//            }
//        }
//    }

//    void Converter::saveToFile(const string& filename) {
//     ofstream out(filename, ios::binary);
//     if(!out) throw runtime_error("Cannot open file: " + filename);

//     // BMP檔頭 (54 bytes)
//     const uint32_t fileSize = 54 + imageSize * 3;
//     const uint32_t dataOffset = 54;

//     unsigned char bmpHeader[54] = {
//         'B','M',
//         (unsigned char)(fileSize),
//         (unsigned char)(fileSize >> 8),
//         (unsigned char)(fileSize >> 16),
//         (unsigned char)(fileSize >> 24),
//         0,0,0,0,
//         (unsigned char)(dataOffset),
//         (unsigned char)(dataOffset >> 8),
//         (unsigned char)(dataOffset >> 16),
//         (unsigned char)(dataOffset >> 24),
//         40,0,0,0,
//         (unsigned char)(imageSize/8),
//         (unsigned char)((imageSize/8) >> 8),
//         (unsigned char)((imageSize/8) >> 16),
//         (unsigned char)((imageSize/8) >> 24),
//         (unsigned char)(imageSize/8),
//         (unsigned char)((imageSize/8) >> 8),
//         (unsigned char)((imageSize/8) >> 16),
//         (unsigned char)((imageSize/8) >> 24),
//         1,0,
//         24,0,
//         0,0,0,0,
//         0,0,0,0,
//         0,0,0,0,
//         0,0,0,0,
//         0,0,0,0,
//         0,0,0,0
//     };

//     out.write((char*)bmpHeader, 54);
    
//     for(size_t i = 0; i < rgbImage.size(); i += 3) {
//         out.put(rgbImage[i+2]);
//         out.put(rgbImage[i+1]);
//         out.put(rgbImage[i]);
//     }
    
//     out.close();
// }
