#pragma once

#include "types.h"

class Component
{
public:
	Component(const uint8 id, const uint8 factor, const uint8 quantizationTable);
	~Component() = default;

	const uint8 getId() const;
	const uint8 getHorizontalSamplingFactor() const;
	const uint8 getVerticalSamplingFactor() const;
	const uint8 getQuantizationTableId() const;

private:
	const uint8 id;
	const uint8 quantizationTableId;
	uint8 horizontalSamplingFactor;
	uint8 verticalSamplingFactor;
};
