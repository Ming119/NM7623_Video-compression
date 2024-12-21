#include "Component.h"

Component::Component(const uint8 id, const uint8 factor, const uint8 quantizationTableId)
	: id(id), quantizationTableId(quantizationTableId)
{
	this->horizontalSamplingFactor = factor >> 4;
	this->verticalSamplingFactor = factor & 0x0F;
}

const uint8 Component::getId() const { return id; }
const uint8 Component::getHorizontalSamplingFactor() const { return horizontalSamplingFactor; }
const uint8 Component::getVerticalSamplingFactor() const { return verticalSamplingFactor; }
const uint8 Component::getQuantizationTableId() const { return quantizationTableId; }
