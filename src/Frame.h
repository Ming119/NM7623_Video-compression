#pragma once

#include "Scan.h"
#include "types.h"
#include "Component.h"
#include "HuffmanTable.h"

#include <unordered_map>

using namespace std;

class Frame
{
public:
	Frame(uint8 precision, uint16 height, uint16 width, uint8 numComponents);
	~Frame() = default;
	
	uint8 getPrecision() const;
	uint16 getHeight() const;
	uint16 getWidth() const;
	uint8 getNumComponents() const;
	const unordered_map<uint8, Component>& getComponents() const;
	const unordered_map<uint8, HuffmanTable>& getHuffmanTables() const;
	const Component& getComponent(uint8 id) const;
	const HuffmanTable& getHuffmanTable(uint8 id) const;
	
	//scan
	const vector<Scan>& getScans() const;

	uint8 getMaxHorizontalSamplingFactor() const;
	uint8 getMaxVerticalSamplingFactor() const;


	void addComponent(const Component& component);
	void addHuffmanTable(const HuffmanTable& huffmanTable);
	void addScan(const Scan& scan);

private:
	uint8 precision;
	uint16 height;
	uint16 width;
	uint8 numComponents;
	unordered_map<uint8, Component> components;
	unordered_map<uint8, HuffmanTable> huffmanTables;
	vector<Scan> scans;
};
