# pragma once

#include "types.h"
#include "Frame.h"
#include "Component.h"
#include "HuffmanTable.h"
#include "Scan.h"
#include "MCU.h"
#include "qdbmp.h"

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
	void writeOutput(const string& filename);
	
private:
	vector<uint8> jpegData;
	uint32 seeker = 0;

	unordered_map<uint8, vector<uint16>> quantizationTables;

	Frame* frame;
	BMP* bmpImage;

	uint8 getSegmentMarker();
	uint16 getSegmentLength();
	bool seekToNextMarker();
	
	void decodeDQT();
	void decodeSOF0();
	void decodeDHT();
	void decodeSOS();
	void decodeScanData();
	MCU readMCU();
	int readDC(uint8);
	acCode readAC(uint8);
	uint8 getCodeLen(uint8);
	bool readBit();
};
