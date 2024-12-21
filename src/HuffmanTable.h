#pragma once

#include "Stream.h"
#include "types.h"

#include <vector>
#include <memory>
#include <stdexcept>

using namespace std;

class HuffmanNode {
public:
	HuffmanNode() : value(0), isLeaf(false), left(nullptr), right(nullptr) {}
	explicit HuffmanNode(uint8 val) : value(val), isLeaf(true), left(nullptr), right(nullptr) {}
	~HuffmanNode() {
		delete left;
		delete right;
	}

	uint8 value;
	bool isLeaf;
	HuffmanNode* left;
	HuffmanNode* right;
};

class HuffmanTable
{
public:
	HuffmanTable(uint8, vector<uint8>, vector<uint8>);
	~HuffmanTable() = default;

	const uint8 getId() const;
	const vector<uint8>& getLengths() const;
	const vector<uint8>& getValues() const;
	uint8 decode(vector<bool>::const_iterator&, const vector<bool>::const_iterator&) const;

private:
	const uint8 id;
	const vector<uint8> lengths;
	const vector<uint8> values;
	
	HuffmanNode* root;

	void buildTree(const vector<uint8>&, const vector<uint8>&);
};
