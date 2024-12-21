#pragma once

#include "types.h"
#include <vector>

using namespace std;

class Stream {
public:
	Stream(const vector<uint8>& data);
	~Stream() = default;

	uint8 getBit();
	uint8 getBits(const uint8 n);

private:
	const vector<uint8> data;
	uint8 seeker = 0;
};
