#include "JPEG.h"

#include <fstream>
#include <cstring>
#include <numeric>

JPEG::JPEG(const string& filename)
{
  ifstream image(filename, ios::binary);
  if (!image) throw runtime_error("Failed to open: " + filename);

  jpegData.clear();
  jpegData.assign(istreambuf_iterator<char>(image), istreambuf_iterator<char>());
  image.close();
}

void JPEG::decode()
{
	while (uint8 marker = getSegmentMarker()) {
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
				decodeDQT();
				break;

			// [0xFFC0 SOF0] Baseline DCT
			case JPEGMarker::SOF0:
				#ifdef DEBUG
					printf("SOF0\n");
				#endif
				decodeSOF0();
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
				decodeDHT();
				break;

			// [0xFFDA SOS] Start of Scan
			case JPEGMarker::SOS:
				#ifdef DEBUG
					printf("SOS\n");
				#endif
				decodeSOS();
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

void JPEG::decodeDQT()
{
	uint16 length = getSegmentLength();

	#ifdef DEBUG
		printf("- Length: 0x%04x\n", length);
	#endif
	
	uint32 _seeker = seeker + 3;
	while (_seeker < seeker + length) {
		uint8 destination = jpegData[_seeker];
		quantizationTables[destination] = vector<uint8>(jpegData.begin() + _seeker + 1, jpegData.begin() + _seeker + 65);
		
		#ifdef DEBUG
			printf("- Destination: 0x%02x\n", destination);
			for (uint8 i = 0; i < 64; i++) {
				printf("-- %02x ", quantizationTables[destination][i]);
				if (i % 8 == 7) printf("\n");
			}
		#endif

		_seeker += 65;
	}

	this->seeker += length;
}

void JPEG::decodeSOF0()
{
	uint16 length = getSegmentLength();
	uint8 precision = jpegData[seeker + 3];
	uint16 height = (jpegData[seeker + 4] << 8) | jpegData[seeker + 5];
	uint16 width = (jpegData[seeker + 6] << 8) | jpegData[seeker + 7];
	uint8 numComponents = jpegData[seeker + 8];

	#ifdef DEBUG
		printf("- Length: 0x%04x\n", length);
		printf("- Precision: 0x%02x\n", precision);
		printf("- Height: 0x%04x\n", height);
		printf("- Width: 0x%04x\n", width);
		printf("- Num Components: 0x%02x\n", numComponents);
	#endif

	this->frame = new Frame(precision, height, width, numComponents);
	uint32 _seeker = seeker + 9;
	for (uint8 i = 0; i < numComponents; i++, _seeker += 3)
	{
		uint8 id = jpegData[_seeker];
		uint8 factor = jpegData[_seeker + 1];
		uint8 quantizationTable = jpegData[_seeker + 2];

		#ifdef DEBUG
			printf("-- Id: 0x%02x\n", id);
			printf("-- Factor: 0x%02x\n", factor);
			printf("-- Quantization Table: 0x%02x\n", quantizationTable);
		#endif

		this->frame->addComponent(Component(id, factor, quantizationTable));
	}

	seeker += length;
}

void JPEG::decodeDHT()
{
	uint16 length = getSegmentLength();

	#ifdef DEBUG
		printf("- Length: 0x%04x\n", length);
	#endif

	uint32 _seeker = seeker + 3;
	while (_seeker < seeker + length) {
		uint8 id = jpegData[_seeker];
		vector<uint8> lengths(jpegData.begin() + _seeker + 1, jpegData.begin() + _seeker + 17);
		vector<uint8> values(jpegData.begin() + _seeker + 17, jpegData.begin() + _seeker + 17 + accumulate(lengths.begin(), lengths.end(), 0));
		
		#ifdef DEBUG
			printf("- Id: 0x%02x\n", id);
			printf("- Lengths size: %ld\n", lengths.size());
			printf("- Values size: %ld\n", values.size());
		#endif

		frame->addHuffmanTable(HuffmanTable(id, lengths, values));
		_seeker += 17 + values.size();
	}

	seeker += length;
}

void JPEG::decodeSOS()
{
	uint16 length = getSegmentLength();
	uint8 numComponents = jpegData[seeker + 3];

	#ifdef DEBUG
		printf("- Length: 0x%04x\n", length);
		printf("- Num Components: 0x%02x\n", numComponents);
	#endif

	unordered_map<uint8, uint8> componentIdToTableId;
	uint32 _seeker = seeker + 4;
	for (uint8 i = 0; i < numComponents; i++, _seeker += 2)
	{
		uint8 id = jpegData[_seeker];
		uint8 tableId = jpegData[_seeker + 1];

		#ifdef DEBUG
			printf("-- Id: 0x%02x\n", id);
			printf("-- Table Id: 0x%02x\n", tableId);
		#endif

		componentIdToTableId[id] = tableId;
	}

	uint8 spectralStart = jpegData[_seeker];
	uint8 spectralEnd = jpegData[_seeker + 1];
	uint8 successiveApproximation = jpegData[_seeker + 2];

	#ifdef DEBUG
		printf("- Spectral Start: 0x%02x\n", spectralStart);
		printf("- Spectral End: 0x%02x\n", spectralEnd);
		printf("- Successive Approximation: 0x%02x\n", successiveApproximation);
	#endif

	seeker += length;
	vector<uint8> scanData;
	while (seeker < jpegData.size()) {
		if (jpegData[seeker] == 0xFF) {
			if (jpegData[seeker + 1] != 0x00 && (jpegData[seeker + 1] < 0xD0 || jpegData[seeker + 1] > 0xD7)) break;
		}
		scanData.push_back(jpegData[seeker]);
		seeker++;
	}

	// frame->setScan(new Scan(numComponents, componentIdToTableId, spectralStart, spectralEnd, successiveApproximation, scanData));
}
