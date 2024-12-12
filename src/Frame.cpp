#include "Frame.h"
#include "utils.h"
#include "Component.h"

Frame::Frame(uint8 precision, uint16 height, uint16 width, uint8 numComponents)
	: precision(precision), height(height), width(width), numComponents(numComponents) {}

uint8 Frame::getPrecision() const { return precision; }
uint16 Frame::getHeight() const { return height; }
uint16 Frame::getWidth() const { return width; }
uint8 Frame::getNumComponents() const { return numComponents; }
const vector<Component>& Frame::getComponents() const { return components; }
const Component& Frame::getComponent(uint8 id) const { return components[id]; }

uint8 Frame::getMaxHorizontalSamplingFactor() const {
	uint8 max = 0;
	for (const auto& component : components)
		max = MAX(max, component.getHorizontalSamplingFactor());
	return max;
}

uint8 Frame::getMaxVerticalSamplingFactor() const {
	uint8 max = 0;
	for (const auto& component : components)
		max = MAX(max, component.getVerticalSamplingFactor());
	return max;
}

void Frame::addComponent(Component component) {
	components.push_back(component);
}
