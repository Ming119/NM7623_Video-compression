#pragma once

#include "type.h"

class Component
{
public:
	Component(uint8 id, uint8 factor, uint8 quantizationTable);
	~Component() = default;

	uint8 getId() const;
	uint8 getFactor() const;
	uint8 getQuantizationTable() const;

private:
	uint8 id;
	uint8 factor;
	uint8 quantizationTable;
};
