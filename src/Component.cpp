#include "Component.h"

Component::Component(uint8 id, uint8 factor, uint8 quantizationTableId)
	: id(id), factor(factor), quantizationTableId(quantizationTableId)
{
}

uint8 Component::getId() const { return id; }
uint8 Component::getHorizontalSamplingFactor() const { return factor >> 4; }
uint8 Component::getVerticalSamplingFactor() const { return factor & 0x0F; }
uint8 Component::getQuantizationTableId() const { return quantizationTableId; }
