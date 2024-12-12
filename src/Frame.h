#pragma once

#include "types.h"
#include "Component.h"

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
	const Component& getComponent(uint8 id) const;

	uint8 getMaxHorizontalSamplingFactor() const;
	uint8 getMaxVerticalSamplingFactor() const;

	void addComponent(Component component);

private:
	uint8 precision;
	uint16 height;
	uint16 width;
	uint8 numComponents;
	unordered_map<uint8, Component> components;
};
