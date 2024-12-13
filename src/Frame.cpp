#include "Frame.h"
#include "utils.h"
#include "Component.h"

#include <unordered_map>

using namespace std;

Frame::Frame(uint8 precision, uint16 height, uint16 width, uint8 numComponents)
	: precision(precision), height(height), width(width), numComponents(numComponents) {}

uint8 Frame::getPrecision() const { return precision; }
uint16 Frame::getHeight() const { return height; }
uint16 Frame::getWidth() const { return width; }
uint8 Frame::getNumComponents() const { return numComponents; }
const unordered_map<uint8, Component>& Frame::getComponents() const { return components; }
const Component& Frame::getComponent(uint8 id) const { return components.at(id); }



//getScan 
const vector<Scan>& Frame::getScans() const { 
    return scans;
}



uint8 Frame::getMaxHorizontalSamplingFactor() const {
	uint8 max = 0;
	for (const auto& component : components)
		max = MAX(max, component.second.getHorizontalSamplingFactor());
	return max;
}

uint8 Frame::getMaxVerticalSamplingFactor() const {
	uint8 max = 0;
	for (const auto& component : components)
		max = MAX(max, component.second.getVerticalSamplingFactor());
	return max;
}

void Frame::addComponent(const Component&	 component) {
	components.emplace(component.getId(), component);
}

void Frame::addHuffmanTable(const HuffmanTable& huffmanTable) {
	huffmanTables.emplace(huffmanTable.getId(), huffmanTable);
}

void Frame::addScan(const Scan& scan) {
	scans.push_back(scan);
}

