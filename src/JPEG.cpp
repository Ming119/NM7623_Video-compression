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

const vector<uint8>& JPEG::getLuminanceQuantizationTable() const { return luminanceQuantizationTable; }
const vector<uint8>& JPEG::getChrominanceQuantizationTable() const { return chrominanceQuantizationTable; }

const unordered_map<uint8, HuffmanTable>& JPEG::getHuffmanTables() const { return huffmanTables; }
const HuffmanTable& JPEG::getHuffmanTable(uint8 id) const { return huffmanTables.find(id)->second; }

void JPEG::decode()
{
	while (uint8 marker = getSegmentMarker()) {
		// printf("Seeker: %02x\n", seeker);

		switch (marker) {
			// [0xFFD8 SOI] Start of image: Do nothing
			case JPEGMarker::SOI:
				#ifdef DEBUG
					printf("SOI\n");
				#endif
				break;

			// [0xFFD9 EOI] End of image: return
			case JPEGMarker::EOI:
				#ifdef DEBUG
					printf("EOI\n");
				#endif
				return;

			// [0xFFE0 APP0] Application 0: TODO: Handle APP0
			case JPEGMarker::APP0:
				#ifdef DEBUG
					printf("APP0\n");
				#endif
				seeker += getSegmentLength();
				break;

			// [0xFFDB DQT] Define Quantization Table
			case JPEGMarker::DQT:
				#ifdef DEBUG
					printf("DQT\n");
				#endif
				handleDQT();
				break;

			// [0xFFC0 SOF0] Baseline DCT
			case JPEGMarker::SOF0:
				#ifdef DEBUG
					printf("SOF0\n");
				#endif
				handleSOF0();
				break;

			// [0xFFC1 SOF1] Extended sequential DCT: TODO: Handle SOF1
			case JPEGMarker::SOF1:
				#ifdef DEBUG
					printf("SOF1\n");
				#endif
				break;

			// [0xFFC2 SOF2] Progressive DCT: TODO: Handle SOF2
			case JPEGMarker::SOF2:
				#ifdef DEBUG
					printf("SOF2\n");
				#endif
				break;

			// [0xFFC3 SOF3] Lossless sequential: TODO: Handle SOF3
			case JPEGMarker::SOF3:
				#ifdef DEBUG
					printf("SOF3\n");
				#endif
				break;

			// [0xFFC4 DHT] Define Huffman Table
			case JPEGMarker::DHT:
				#ifdef DEBUG
					printf("DHT\n");
				#endif
				handleDHT();
				break;

			// [0xFFDA SOS] Start of Scan
			case JPEGMarker::SOS:
				#ifdef DEBUG
					printf("SOS\n");
				#endif
				handleSOS();
				break;

			default:
				#ifdef DEBUG
					printf("Unknown marker: %02x\n", marker);
				#endif
				seeker += getSegmentLength();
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

	#ifdef DEBUG
		printf("Length: 0x%04x\n", length);
		printf("Destination: 0x%02x\n", destination);
	#endif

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

	#ifdef DEBUG
		printf("Length: 0x%04x\n", length);
		printf("Precision: 0x%02x\n", precision);
		printf("Height: 0x%04x\n", height);
		printf("Width: 0x%04x\n", width);
		printf("Num Components: 0x%02x\n", numComponents);
	#endif

	Frame frame(precision, height, width, numComponents);
	for (uint8 i = 0, _seeker = seeker + 9;
			 i < numComponents;
			 i++, _seeker += 3)
	{
		uint8 id = jpegData[_seeker];
		uint8 factor = jpegData[_seeker + 1];
		uint8 quantizationTable = jpegData[_seeker + 2];

		#ifdef DEBUG
			printf("Id: 0x%02x\n", id);
			printf("Factor: 0x%02x\n", factor);
			printf("Quantization Table: 0x%02x\n", quantizationTable);
		#endif

		frame.addComponent(Component(id, factor, quantizationTable));
	}

	frames.push_back(frame);
	seeker += length;
}

void JPEG::handleDHT()
{

	uint16 length = getSegmentLength();
	uint8 id = jpegData[seeker + 3];
	vector<uint8> lengths(jpegData.begin() + seeker + 4, jpegData.begin() + seeker + 20);	
	vector<uint8> values(jpegData.begin() + seeker + 20, jpegData.begin() + seeker + length + 1);

	#ifdef DEBUG
		printf("Length: 0x%04x\n", length);
		printf("Id: 0x%02x\n", id);
		printf("Lengths size: %ld\n", lengths.size());
		printf("Values size: %ld\n", values.size());
	#endif

	huffmanTables.emplace(id, HuffmanTable(id, lengths, values));

	seeker += length;
}

void JPEG::handleSOS()
{
	uint16 length = getSegmentLength();
	uint8 numComponents = jpegData[seeker + 3];

	#ifdef DEBUG
		printf("Length: 0x%04x\n", length);
		printf("Num Components: 0x%02x\n", numComponents);
	#endif

	for (uint8 i = 0, _seeker = seeker + 4;
			 i < numComponents;
			 i++, _seeker += 2)
	{
		uint8 id = jpegData[_seeker];
		uint8 tableId = jpegData[_seeker + 1];

		#ifdef DEBUG
			printf("Id: 0x%02x\n", id);
			printf("Table Id: 0x%02x\n", tableId);
		#endif

		componentIdToTableId[id] = tableId;
	}

	spectralStart = jpegData[seeker + 4 + numComponents * 2];
	spectralEnd = jpegData[seeker + 5 + numComponents * 2];
	successiveApproximation = jpegData[seeker + 6 + numComponents * 2];

	#ifdef DEBUG
		printf("Spectral Start: 0x%02x\n", spectralStart);
		printf("Spectral End: 0x%02x\n", spectralEnd);
		printf("Successive Approximation: 0x%02x\n", successiveApproximation);
	#endif

	seeker += length;
	this->readMCUs();
}

void JPEG::readMCUs()
{
	
}