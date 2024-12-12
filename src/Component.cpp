#include "Component.h"

Component::Component(uint8 id, uint8 factor, uint8 quantizationTable)
	: id(id), factor(factor), quantizationTable(quantizationTable)
{
}

uint8 Component::getId() const { return id; }
uint8 Component::getHorizontalSamplingFactor() const { return factor >> 4; }
uint8 Component::getVerticalSamplingFactor() const { return factor & 0x0F; }
uint8 Component::getQuantizationTable() const { return quantizationTable; }
