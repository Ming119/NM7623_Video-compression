# pragma once

#include "type.h"
#include "Component.h"
#include "HuffmanTable.h"

#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

namespace JPEGMarkers {
	constexpr uint8 SOI  = 0xD8;
	constexpr uint8 EOI  = 0xD9;
	constexpr uint8 DHT  = 0xC4;
	constexpr uint8 SOS  = 0xDA;
	constexpr uint8 DQT  = 0xDB;
	constexpr uint8 APP0 = 0xE0;
	constexpr uint8 SOF0 = 0xC0;
	constexpr uint8 SOF1 = 0xC1;
	constexpr uint8 SOF2 = 0xC2;
	constexpr uint8 SOF3 = 0xC3;
}

class JPEG 
{
public:
  JPEG(const string& filename);
  ~JPEG() = default;

	void decode();

	int getWidth() const;
	int getHeight() const;

    const vector<uint8>& getLuminanceQuantizationTable() const;
	const vector<uint8>& getChrominanceQuantizationTable() const;
	const unordered_map<uint8, HuffmanTable>& getHuffmanTables() const;
	const HuffmanTable& getHuffmanTable(uint8 destinationId) const;
	const unordered_map<uint8, Component>& getComponents() const;
	const Component& getComponent(uint8 id) const;

private:
	vector<uint8> jpegData;
	uint32 seeker = 0;

	uint8 precision;
	uint16 height;
	uint16 width;

	vector<uint8> luminanceQuantizationTable = vector<uint8>(64);
	vector<uint8> chrominanceQuantizationTable = vector<uint8>(64);


	unordered_map<uint8, HuffmanTable> huffmanTables;

	unordered_map<uint8,Component> components;
	// vector<int> frameData;
	// vector<int> scanData;

	uint8 getSegmentMarker();
	uint16 getSegmentLength();
	bool seekToNextMarker();

	void handleDQT();
	void handleSOF0();
	void handleDHT();

	// bool isValidJPEG();
	// bool isMarker(uint8 marker);
	// void parseSegment(vector<int>& target);
	// uint16 readSegmentLength();
};
