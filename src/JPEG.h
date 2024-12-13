# pragma once

#include "types.h"
#include "Frame.h"
#include "Component.h"
#include "HuffmanTable.h"
#include "Scan.h"

#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

class JPEG 
{
public:
  JPEG(const string& filename);
  ~JPEG() = default;

	void decode();

  const vector<uint8>& getLuminanceQuantizationTable() const;
	const vector<uint8>& getChrominanceQuantizationTable() const;

private:
	//
	bool getBit();
    int readBits(int n);
    uint8 decodeHuffman(const HuffmanTable& table);
    void readBlock(vector<vector<int>>& block, int& prevDC, 
                  const HuffmanTable& dcTable, const HuffmanTable& acTable);
	//

	
	vector<uint8> jpegData;
	uint32 seeker = 0;

	vector<uint8> luminanceQuantizationTable = vector<uint8>(64);
	vector<uint8> chrominanceQuantizationTable = vector<uint8>(64);

	Frame* frame;

	uint8 getSegmentMarker();
	uint16 getSegmentLength();
	bool seekToNextMarker();

	void handleDQT();
	void handleSOF0();
	void handleDHT();
	void handleSOS();
	void readMCUs();
};
