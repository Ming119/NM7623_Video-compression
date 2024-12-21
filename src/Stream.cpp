#include "Stream.h"

#include <vector>

using namespace std;

Stream::Stream(const vector<uint8>& data) : data(data) {}

uint8 Stream::getBit() {
	uint8 bit = this->data[this->seeker >> 3];
	uint8 offset = 7 - (this->seeker & 0x07);
	this->seeker++;
	return (bit >> offset) & 1;
}

uint8 Stream::getBits(const uint8 n) {
	uint8 val = 0;
	for (uint8 i = 0; i < n; i++) {
		val = (val << 1) | getBit();
	}
	return val;
}