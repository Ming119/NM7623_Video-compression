#pragma once

typedef unsigned char      uint8;
typedef unsigned short     uint16;
typedef unsigned int       uint32;
typedef unsigned long long uint64;

enum JPEGMarker {
	SOI  = 0xD8,
	EOI  = 0xD9,
	DHT  = 0xC4,
	SOS  = 0xDA,
	DQT  = 0xDB,
	APP0 = 0xE0,
	SOF0 = 0xC0,
	SOF1 = 0xC1,
	SOF2 = 0xC2,
	SOF3 = 0xC3,
};