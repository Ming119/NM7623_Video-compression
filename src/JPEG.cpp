#include "JPEG.h"

#include <fstream>
#include <cstring>

JPEG::JPEG(const string& filename)
{
  ifstream image(filename, ios::binary);
  if (!image) throw runtime_error("Failed to open: " + filename);

  jpegData.clear();
  jpegData.assign(istreambuf_iterator<char>(image), istreambuf_iterator<char>());
  image.close();

  // return this->isValidJPEG();
	this->decode();
}

int JPEG::getWidth() const { return width; }
int JPEG::getHeight() const { return height; }
const vector<uint8>& JPEG::getLuminanceQuantizationTable() const { return luminanceQuantizationTable; }
const vector<uint8>& JPEG::getChrominanceQuantizationTable() const { return chrominanceQuantizationTable; }

const unordered_map<uint8, HuffmanTable>& JPEG::getHuffmanTables() const { return huffmanTables; }
const HuffmanTable& JPEG::getHuffmanTable(uint8 id) const { return huffmanTables.find(id)->second; }
const unordered_map<uint8, Component>& JPEG::getComponents() const {
	return components;
}
const Component& JPEG::getComponent(uint8 id) const {
	return components.find(id)->second;
}



void JPEG::decode()
{
	while (uint8 marker = getSegmentMarker()) {
		// printf("Seeker: %02x\n", seeker);

		switch (marker) {
			// 0xFFD8 Start of image, Do nothing
			case JPEGMarkers::SOI: break;
			// 0xFFD9 End of image, return
			case JPEGMarkers::EOI: return;

			// 0xFFE0 Application
			// TODO: Handle APP0
			case JPEGMarkers::APP0:
				seeker += getSegmentLength();
				break;

			// 0xFFDB Define Quantization Table
			case JPEGMarkers::DQT:
				handleDQT();
				break;

			// 0xFFC0 Define Huffman Table
			case JPEGMarkers::SOF0:
				handleSOF0();
				break;

			// 0xFFC1 SOF1 Extended sequential DCT, Huffman coding
			// TODO: Handle SOF1
			case JPEGMarkers::SOF1: break;

			// 0xFFC2 SOF2 Progressive DCT, Huffman coding
			// TODO: Handle SOF2
			case JPEGMarkers::SOF2: break;

			// 0xFFC3 SOF3 Lossless sequential, Huffman coding
			// TODO: Handle SOF3
			case JPEGMarkers::SOF3: break;

			// 0xFFC4 Define Huffman Table
			case JPEGMarkers::DHT:
				handleDHT();
				break;

			case JPEGMarkers::SOS:
				printf("SOS\n");
				break;

			default:
				// uint16_t length = readSegmentLength();
				// seeker += 2 + length;
				break;
		}
	}
}

uint8 JPEG::getSegmentMarker()
{
	if (!seekToNextMarker()) throw runtime_error("No marker found");
	return jpegData[seeker];
}

uint16 JPEG::getSegmentLength()
{
	return (jpegData[seeker + 1] << 8) | jpegData[seeker + 2];
}

bool JPEG::seekToNextMarker()
{
	while (seeker < jpegData.size()) {
		if (jpegData[seeker] == 0xFF) {
			seeker += strspn(reinterpret_cast<const char*>(&jpegData[seeker]), "\xFF");
			return true;
		}
		seeker++;
	}
	return false;
}

void JPEG::handleDQT()
{
	uint16 length = getSegmentLength();
	uint8 destination = jpegData[seeker + 3];

	if (destination == 0)
		luminanceQuantizationTable = vector<uint8>(jpegData.begin() + seeker + 4, jpegData.begin() + seeker + length + 1);
	else if (destination == 1)
		chrominanceQuantizationTable = vector<uint8>(jpegData.begin() + seeker + 4, jpegData.begin() + seeker + length + 1);

	seeker += length;
}

void JPEG::handleSOF0()
{
	uint16 length = getSegmentLength();
	uint8 precision = jpegData[seeker + 3];
	uint16 height = (jpegData[seeker + 4] << 8) | jpegData[seeker + 5];
	uint16 width = (jpegData[seeker + 6] << 8) | jpegData[seeker + 7];
	uint8 numComponents = jpegData[seeker + 8];
	for (uint8 i = 0; i < numComponents; i++) {
		uint8 id = jpegData[seeker + 9 + i * 3];
		uint8 factor = jpegData[seeker + 9 + i * 3 + 1];
		uint8 quantizationTable = jpegData[seeker + 9 + i * 3 + 2];
		//components.push_back(Component(id, factor, quantizationTable));

		components.emplace(id, Component(id, factor, quantizationTable));
	}

	seeker += length;
}

void JPEG::handleDHT()
{

	uint16 length = getSegmentLength();
	uint8 destination = jpegData[seeker + 3];
	vector<uint8> lengths(jpegData.begin() + seeker + 4, jpegData.begin() + seeker + 20);	
	// vector<uint8> values(jpegData.begin() + seeker + 20, jpegData.begin() + seeker + lengths.size());

	// huffmanTables.emplace(destination, HuffmanTable(destination, lengths, values));

	printf("Seeker: %02x\n", seeker);
	printf("DHT length: %04x, destination: %02x\n", length, destination);
	printf("Lengths: ");
	for (uint8 i = 0; i < lengths.size(); i++) {
		printf("%02x ", lengths[i]);
	}
	printf("\n");
	// printf("Values: ");
	// for (uint8 i = 0; i < values.size(); i++) {
	// 	printf("%02x ", values[i]);
	// }
	// printf("\n");

	seeker += length;
}
