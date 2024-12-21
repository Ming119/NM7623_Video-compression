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
	
private:
	//
	// bool getBit();
  //   int readBits(int n);
  //   uint8 decodeHuffman(const HuffmanTable& table);
  //   void readBlock(vector<vector<int>>& block, int& prevDC, 
  //                 const HuffmanTable& dcTable, const HuffmanTable& acTable);
	//

	
	vector<uint8> jpegData;
	uint32 seeker = 0;

	unordered_map<uint8, vector<uint8>> quantizationTables;

	Frame* frame;

	uint8 getSegmentMarker();
	uint16 getSegmentLength();
	bool seekToNextMarker();
	
	void decodeDQT();
	void decodeSOF0();
	void decodeDHT();
	void decodeSOS();
	void decodeMCUs();

	// void decodeHuffmanTable(HuffmanTable& table);
};
