#pragma once

#include "types.h"

#include <vector>

using namespace std;

class HuffmanTable
{
public:
	HuffmanTable(uint8 id, vector<uint8> lengths, vector<uint8> values);
	~HuffmanTable() = default;

	uint8 getId() const;
	const vector<uint8>& getLengths() const;
	const vector<uint8>& getValues() const;
	uint8 getCodeLength(uint8 code) const;
	uint8 getCodeValue(uint8 code) const;

private:
	const uint8 id;
	const vector<uint8> lengths;
	const vector<uint8> values;
};
