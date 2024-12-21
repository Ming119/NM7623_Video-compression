#pragma once

#include "types.h"

#include <vector>
#include <utility>
#include <unordered_map>

using namespace std;

struct PairHash {
	template <class T1, class T2>
	std::size_t operator() (const std::pair<T1, T2>& pair) const {
			return std::hash<T1>()(pair.first) ^ (std::hash<T2>()(pair.second) << 1);
	}
};

class HuffmanTable
{
public:
	HuffmanTable(uint8, uint16, vector<uint8>, vector<uint8>);
	~HuffmanTable() = default;

	const uint8 getId() const;
	const vector<uint8>& getLengths() const;
	const vector<uint8>& getValues() const;
	const unordered_map<pair<uint8, uint32>, uint8, PairHash>& getCodes() const;
	
private:
	const uint8 id;
	const uint16 values_length;
	const vector<uint8> lengths;
	const vector<uint8> values;

	unordered_map<pair<uint8, uint32>, uint8, PairHash> codes;

	void build(const uint16, const vector<uint8>&, const vector<uint8>&);
};
