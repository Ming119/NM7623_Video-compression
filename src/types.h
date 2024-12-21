#pragma once

#include <cmath>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef unsigned char      uint8;
typedef unsigned short     uint16;
typedef unsigned int       uint32;
typedef unsigned long long uint64;

typedef double BLOCK[8][8];

enum JPEGMarker {
	SOF0 = 0xC0,
	SOF1 = 0xC1,
	SOF2 = 0xC2,
	SOF3 = 0xC3,
	DHT  = 0xC4,
	SOI  = 0xD8,
	EOI  = 0xD9,
	SOS  = 0xDA,
	DQT  = 0xDB,
	APP0 = 0xE0,
	COM  = 0xFE
};

struct RGB {
	uint8 R;
	uint8 G;
	uint8 B;
};

struct acCode {
	uint8 len;
	uint8 zeros;
	int value;
};

extern double cos_cache[200];

void init_cos_cache();