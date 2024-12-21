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
	Frame(const uint8 precision, const uint16 height, const uint16 width, const uint8 numComponents);
	~Frame() = default;
	
	const uint8 getPrecision() const;
	const uint16 getHeight() const;
	const uint16 getWidth() const;
	const uint8 getNumComponents() const;

	const unordered_map<uint8, Component>& getComponents() const;
	const Component& getComponent(const uint8 id) const;
	void addComponent(const Component& component);

	const unordered_map<uint8, HuffmanTable>& getHuffmanTables() const;
	const HuffmanTable& getHuffmanTable(const uint8 id) const;
	void addHuffmanTable(const HuffmanTable& huffmanTable);

	// const Scan& getScan() const;
	// void setScan(Scan* scan);

	// uint8 getMaxHorizontalSamplingFactor() const;
	// uint8 getMaxVerticalSamplingFactor() const;

private:
	const uint8 precision;
	const uint16 height;
	const uint16 width;
	const uint8 numComponents;

	unordered_map<uint8, Component> components;
	unordered_map<uint8, HuffmanTable> huffmanTables;

	// Scan* scan = nullptr;
};
