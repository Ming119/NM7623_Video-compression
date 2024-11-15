# pragma once

#include <iostream>
#include <vector>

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

class JPEG 
{
public:
  JPEG() = default;
  ~JPEG() = default;

	bool loadImage(const string& filename);
	bool validateJPEG();
	void parse();
  const vector<int>& getLuminanceQuantizationTable() const;
	const vector<int>& getChrominanceQuantizationTable() const;
	const vector<int>& getFrameData() const;
	const vector<int>& getHuffmanTable(int index) const;
	const vector<int>& getScanData() const;

private:
	vector<unsigned char> data;
	size_t currentPos = 0;

	vector<int> luminanceQuantizationTable;
	vector<int> chrominanceQuantizationTable;
	vector<int> frameData;
	vector<int> huffmanTables[4];
	vector<int> scanData;

	bool findNextMarker();
	uint16_t readSegmentLength();
	bool isMarker(unsigned char marker);
	void parseSegment(vector<int>& target);
};
