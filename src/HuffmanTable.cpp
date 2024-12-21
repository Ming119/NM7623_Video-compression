#include "HuffmanTable.h"

#include <vector>
#include <memory>
#include <stdexcept>

using namespace std;

HuffmanTable::HuffmanTable(uint8 id, vector<uint8> lengths, vector<uint8> values)
: id(id), lengths(lengths), values(values)
{
	this->buildTree(lengths, values);
}

const uint8 HuffmanTable::getId() const { return id; }
const vector<uint8>& HuffmanTable::getLengths() const { return lengths; }
const vector<uint8>& HuffmanTable::getValues() const { return values; }

void HuffmanTable::buildTree(const vector<uint8>& lengths, const vector<uint8>& values) {
	root = new HuffmanNode();
	
	vector<pair<uint16, uint8>> codes; // <code, length>
	uint16 code = 0;

	for (uint8 length = 1; length <= 16; ++length) {
		for (size_t i = 0; i < lengths.size(); ++i) {
			if (lengths[i] == length) {
				codes.emplace_back(code, length);
				code = (code + 1) << (16 - length);
			}
		}
		
		code <<= 1;
	}

	for (size_t i = 0; i < codes.size(); ++i) {
		HuffmanNode* node = root;
		uint16 code = codes[i].first;
		uint8 length = codes[i].second;

		for (int j = 15; j >= 16 - length; --j) {
			bool bit = (code >> j) & 1;
			HuffmanNode*& next = bit ? node->right : node->left;

			if (!next) {
				if (j == 16 - length)	next = new HuffmanNode(values[i]);
				else next = new HuffmanNode();
			}
			node = next;
		}
	}
}

uint8 HuffmanTable::decode(vector<bool>::const_iterator& bitIterator, const vector<bool>::const_iterator& end) const {
	HuffmanNode* node = root;

	while (node && !node->isLeaf) {
		if (bitIterator == end) throw runtime_error("Unexpected end of input");
		node = *bitIterator++ ? node->right : node->left;
		if (!node) throw runtime_error("Invalid Huffman code");
	}

	return node->value;
}
