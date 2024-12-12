#pragma once

#include "types.h"
#include "Component.h"

#include <vector>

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
	const vector<Component>& getComponents() const;
	const Component& getComponent(uint8 id) const;

	uint8 getMaxHorizontalSamplingFactor() const;
	uint8 getMaxVerticalSamplingFactor() const;

	void addComponent(Component component);

private:
	uint8 precision;
	uint16 height;
	uint16 width;
	uint8 numComponents;
	vector<Component> components;
};