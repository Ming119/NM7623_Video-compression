#include "Component.h"

Component::Component(uint8 id, uint8 factor, uint8 quantizationTable)
	: id(id), factor(factor), quantizationTable(quantizationTable)
{
}

uint8 Component::getId() const { return id; }
uint8 Component::getFactor() const { return factor; }
uint8 Component::getQuantizationTable() const { return quantizationTable; }
