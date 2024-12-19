#pragma once

#include "types.h"

class Component
{
public:
	Component(uint8 id, uint8 factor, uint8 quantizationTable);
	~Component() = default;

	uint8 getId() const;
	uint8 getHorizontalSamplingFactor() const;
	uint8 getVerticalSamplingFactor() const;
	uint8 getQuantizationTableId() const;

private:
	uint8 id;
	uint8 factor;
	uint8 quantizationTableId;
};
