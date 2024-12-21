#include "Frame.h"
#include "utils.h"
#include "Component.h"

#include <unordered_map>
#include <stdexcept>

using namespace std;

Frame::Frame(const uint8 precision, const uint16 height, const uint16 width, const uint8 numComponents)
	: precision(precision), height(height), width(width), numComponents(numComponents) {}

// Frame::~Frame() { delete scan; }

const uint8 Frame::getPrecision() const { return precision; }
const uint16 Frame::getHeight() const { return height; }
const uint16 Frame::getWidth() const { return width; }
const uint8 Frame::getNumComponents() const { return numComponents; }

const unordered_map<uint8, Component>& Frame::getComponents() const { return components; }
const Component& Frame::getComponent(const uint8 id) const { return components.at(id); }
void Frame::addComponent(const Component&	component) { components.emplace(component.getId(), component); }

const unordered_map<uint8, HuffmanTable>& Frame::getHuffmanTables() const { return huffmanTables; }
const HuffmanTable& Frame::getHuffmanTable(const uint8 id) const { return huffmanTables.at(id); }
void Frame::addHuffmanTable(const HuffmanTable& huffmanTable) { huffmanTables.emplace(huffmanTable.getId(), huffmanTable); }

// const Scan& Frame::getScan() const
// {
// 	if (!scan) throw runtime_error("Scan not initialized");
// 	return *scan;
// }

// void Frame::setScan(Scan* newScan)
// {
// 	delete scan;
// 	scan = newScan;
// }

// uint8 Frame::getMaxHorizontalSamplingFactor() const {
// 	uint8 max = 0;
// 	for (const auto& component : components)
// 		max = MAX(max, component.second.getHorizontalSamplingFactor());
// 	return max;
// }

// uint8 Frame::getMaxVerticalSamplingFactor() const {
// 	uint8 max = 0;
// 	for (const auto& component : components)
// 		max = MAX(max, component.second.getVerticalSamplingFactor());
// 	return max;
// }

