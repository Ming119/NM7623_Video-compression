#include "HuffmanTable.h"

#include <vector>
#include <utility>
#include <unordered_map>
#include <cstdio>

using namespace std;

HuffmanTable::HuffmanTable(uint8 id, uint16 values_length, vector<uint8> lengths, vector<uint8> values)
: id(id), values_length(values_length), lengths(lengths), values(values)
{
	this->build(values_length, lengths, values);
}

const uint8 HuffmanTable::getId() const { return id; }
const vector<uint8>& HuffmanTable::getLengths() const { return lengths; }
const vector<uint8>& HuffmanTable::getValues() const { return values; }
const unordered_map<pair<uint8, uint32>, uint8, PairHash>& HuffmanTable::getCodes() const { return codes; }

void HuffmanTable::build(const uint16 values_length, const vector<uint8>& lengths, const vector<uint8>& values) {
	vector<pair<uint8, uint32>> pairs(values_length);
	
	uint32 code = 0;
	uint16 count = 0;
	for (uint8 i = 0; i < lengths.size(); ++i) {
		for (uint8 j = 0; j < lengths[i]; ++j)
			pairs[count++] = make_pair(i + 1, code++);
		code <<= 1;
	}

	for (uint16 i = 0; i < values_length; ++i)
		codes[pairs[i]] = values[i];
}
