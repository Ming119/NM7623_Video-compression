# pragma once

#include "types.h"
#include "Frame.h"
#include "Component.h"
#include "HuffmanTable.h"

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
	const unordered_map<uint8, HuffmanTable>& getHuffmanTables() const;
	const HuffmanTable& getHuffmanTable(uint8 destinationId) const;
	const unordered_map<uint8, Component>& getComponents() const;
	const Component& getComponent(uint8 id) const;

private:
	vector<uint8> jpegData;
	uint32 seeker = 0;

	vector<Frame> frames;

	uint8 spectralStart;
	uint8 spectralEnd;
	uint8 successiveApproximation;

	vector<uint8> luminanceQuantizationTable = vector<uint8>(64);
	vector<uint8> chrominanceQuantizationTable = vector<uint8>(64);


	unordered_map<uint8, HuffmanTable> huffmanTables;
	unordered_map<uint8, uint8> componentIdToTableId;

	uint8 getSegmentMarker();
	uint16 getSegmentLength();
	bool seekToNextMarker();

	void handleDQT();
	void handleSOF0();
	void handleDHT();
	void handleSOS();
	void readMCUs();
};
