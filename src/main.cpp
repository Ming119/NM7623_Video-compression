#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>

using namespace std;

namespace JPEGMarkers {
    constexpr unsigned char SOI  = 0xD8;
    constexpr unsigned char EOI  = 0xD9;
    constexpr unsigned char DHT  = 0xC4;
    constexpr unsigned char SOS  = 0xDA;
    constexpr unsigned char DQT  = 0xDB;
    constexpr unsigned char APP0 = 0xE0;
    constexpr unsigned char SOF0 = 0xC0;
    constexpr unsigned char SOF1 = 0xC1;
    constexpr unsigned char SOF2 = 0xC2;
    constexpr unsigned char SOF3 = 0xC3;
}

class JPEGParser {
private:
    vector<unsigned char> data;
    size_t currentPos = 0;

    vector<int> luminanceQuantizationTable;
    vector<int> chrominanceQuantizationTable;
    vector<int> frameData;
    vector<int> huffmanTables[4];
    vector<int> scanData;

    bool findNextMarker() {
        while (currentPos + 1 < data.size()) {
            if (data[currentPos] == 0xFF && data[currentPos + 1] != 0x00) {
                return true;
            }
            ++currentPos;
        }
        return false;
    }

    uint16_t readSegmentLength() {
        if (currentPos + 3 >= data.size()) {
            throw runtime_error("Unexpected EOF reading segment length");
        }
        return (data[currentPos + 2] << 8) | data[currentPos + 3];
    }

    bool isMarker(unsigned char marker) {
        return (currentPos + 1 < data.size() && 
                data[currentPos] == 0xFF && 
                data[currentPos + 1] == marker);
    }

    void parseSegment(vector<int>& target) {
        if (currentPos + 4 >= data.size()) {
            throw std::runtime_error("Invalid segment: EOF");
        }

        uint16_t length = readSegmentLength();
        target.clear();

        size_t dataStart = currentPos + 4;
        size_t dataEnd = currentPos + 2 + length;

        if (dataEnd > data.size()) {
            throw runtime_error("Segment length exceeds file size");
        }

        for (size_t i = dataStart; i < dataEnd; ++i) {
            target.push_back(data[i]);
        }
        currentPos = dataEnd;
    }

public:
    JPEGParser() = default;

    bool loadImage(const string& filename) {
        ifstream image(filename, ios::binary);
        if (!image) {
            throw runtime_error("Failed to open: " + filename);
        }

        data.clear();
        data.assign(istreambuf_iterator<char>(image),
                   istreambuf_iterator<char>());
        image.close();
        return validateJPEG();
    }

    bool validateJPEG() {
        if (data.size() < 2) return false;
        return (data[0] == 0xFF && data[1] == JPEGMarkers::SOI);
    }

    void parse() {
        currentPos = 2;  // Skip SOI

        while (findNextMarker() && currentPos < data.size()) {
            unsigned char marker = data[currentPos + 1];
            
            switch (marker) {
                case JPEGMarkers::APP0:
                    {
                        vector<int> appData;
                        parseSegment(appData);
                    }
                    break;

                case JPEGMarkers::DQT:
                    {
                        size_t tableId = data[currentPos + 4] & 0x0F;
                        if (tableId == 0) {
                            parseSegment(luminanceQuantizationTable);
                        } else {
                            parseSegment(chrominanceQuantizationTable);
                        }
                    }
                    break;

                case JPEGMarkers::SOF0:
                case JPEGMarkers::SOF1:
                case JPEGMarkers::SOF2:
                case JPEGMarkers::SOF3:
                    parseSegment(frameData);
                    break;

                case JPEGMarkers::DHT:
                {
                    uint8_t tableClass = (data[currentPos + 4] >> 4) & 0x0F; // DC(0) or AC(1)
                    uint8_t tableId = data[currentPos + 4] & 0x0F;           // 0 or 1
                    size_t index = (tableClass << 1) | tableId;              // 0-3
                    parseSegment(huffmanTables[index]);
                }
break;

                case JPEGMarkers::SOS:
                    parseSegment(scanData);
                    break;

                case JPEGMarkers::EOI:
                    cout << "Successfully parsed JPEG\n";
                    return;

                default:
                    {
                        uint16_t length = readSegmentLength();
                        currentPos += 2 + length;
                    }
                    break;
            }
        }
    }

    const vector<int>& getLuminanceQuantizationTable() const { 
        return luminanceQuantizationTable; 
    }
    const vector<int>& getChrominanceQuantizationTable() const { 
        return chrominanceQuantizationTable; 
    }
    const vector<int>& getFrameData() const { 
        return frameData; 
    }
    const vector<int>& getHuffmanTable(int index) const { 
        return huffmanTables[index]; 
    }
    const vector<int>& getScanData() const { 
        return scanData; 
    }
};

int main() {
    try {
        JPEGParser parser;
        if (parser.loadImage("Lenna.jpg")) {
            cout << "Valid JPEG file detected!\n";
            parser.parse();
            
            // std::cout << "\nParsed Data:\n";
            // std::cout << "Chrominance Table Size: " 
            //          << parser.getChrominanceQuantizationTable().size() << "\n";
            
            for(int i = 0; i < 4; i++) {
                std::cout << "Huffman Table " << i << " size: " 
                         << parser.getHuffmanTable(i).size() << "\n";
            }
        } else {
            cout << "Invalid JPEG file!\n";
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}