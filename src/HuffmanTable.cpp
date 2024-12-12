#include "HuffmanTable.h"

#include <vector>

using namespace std;

HuffmanTable::HuffmanTable(uint8 id, vector<uint8> lengths, vector<uint8> values)
	: id(id), lengths(lengths), values(values)
{ }

uint8 HuffmanTable::getId() const { return id; }
const vector<uint8>& HuffmanTable::getLengths() const { return lengths; }
const vector<uint8>& HuffmanTable::getValues() const { return values; }

uint8 HuffmanTable::getCodeLength(uint8 code) const { return lengths[code]; }
uint8 HuffmanTable::getCodeValue(uint8 code) const { return values[code]; }
