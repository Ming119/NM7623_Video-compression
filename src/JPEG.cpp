#include "JPEG.h"

#include <fstream>
#include <cstring>
#include <numeric>

JPEG::JPEG(const string& filename)
{
  ifstream img(filename, ios::binary);
  if (!img) throw runtime_error("Failed to open: " + filename);

  jpegData.clear();
  jpegData.assign(istreambuf_iterator<char>(img), istreambuf_iterator<char>());
  img.close();

	init_cos_cache();
}

void JPEG::writeOutput(const string& filename)
{
	BMP_WriteFile(this->bmpImage, filename.c_str());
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
				decodeScanData();
				break;

			case JPEGMarker::COM:
				#ifdef DEBUG
					printf("COM\n");
				#endif
				seeker += getSegmentLength();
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
		uint8 c = jpegData[_seeker++];
		uint8 precision = c >> 4;
		uint8 destination = c & 0x0F;

		for (uint8 i = 0; i < 64; i++) {
			uint16 value = 0;
			for(uint8 p = 0; p <= precision; p++, _seeker++) {
				uint8 _value = jpegData[_seeker];
				value = (value << 8) | _value;
			}
			quantizationTables[destination].push_back(value);
		}
		
		#ifdef DEBUG
			printf("- Precision: 0x%02x\n", precision);
			printf("- Destination: 0x%02x\n", destination);
			for (uint8 i = 0; i < 64; i++) {
				printf("0x%04x ", quantizationTables[destination][i]);
				if (i % 8 == 7) printf("\n");
			}
		#endif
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
		uint16 values_length = accumulate(lengths.begin(), lengths.end(), 0);
		vector<uint8> values(jpegData.begin() + _seeker + 17, jpegData.begin() + _seeker + 17 + values_length);
		
		#ifdef DEBUG
			printf("- Id: 0x%02x\n", id);
			printf("- Lengths size: %ld, total: %u\n", lengths.size(), values_length);
			printf("- Values size: %ld\n", values.size());
		#endif

		frame->addHuffmanTable(HuffmanTable(id, values_length, lengths, values));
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
	
	frame->setScan(new Scan(numComponents, componentIdToTableId, spectralStart, spectralEnd, successiveApproximation));
	seeker += length + 1;
}

void JPEG::decodeScanData()
{
	uint8 maxHSF = frame->getMaxHorizontalSamplingFactor();
	uint8 maxVSF = frame->getMaxVerticalSamplingFactor();
	uint16 w = (frame->getWidth() - 1) / (8 * maxHSF) + 1;
	uint16 h = (frame->getHeight() - 1) / (8 * maxVSF) + 1;

	this->bmpImage = BMP_Create(frame->getWidth(), frame->getHeight(), 24);

	for (int i = 0; i < h; i++) {
		for (int j = 0; j < w; j++) {
			MCU mcu = readMCU();
			mcu.decode(quantizationTables);

			RGB **rgb = mcu.toRGB();
			for (int y = i * 8 * maxVSF; y < (i + 1) * 8 * maxVSF; y++) {
				for (int x = j * 8 * maxHSF; x < (j + 1) * 8 * maxHSF; x++) {
					uint32 rgby = y - i * 8 * maxVSF;
					uint32 rgbx = x - j * 8 * maxHSF;
					BMP_SetPixelRGB(bmpImage, x, y, rgb[rgby][rgbx].R, rgb[rgby][rgbx].G, rgb[rgby][rgbx].B);
				}
			}
			delete[] rgb;
		}
	}

	BMP_WriteFile(bmpImage, "output.bmp");
}

MCU JPEG::readMCU()
{
	static int prevDC[4] = {0, 0, 0, 0};
	MCU mcu = MCU(frame->getComponents());

	for (auto& [id, component] : frame->getComponents()) {
		for (uint8 h = 0; h < component.getVerticalSamplingFactor(); h++) {
			for (uint8 w = 0; w < component.getHorizontalSamplingFactor(); w++) {
				prevDC[id] = readDC(id) + prevDC[id];
				mcu.setDC(id, h, w, prevDC[id]);
				uint8 count = 1;
				while (count < 64) {
					acCode ac = readAC(id);
					if (ac.len == 0 && ac.zeros == 16) {
						for (uint8 i = 0; i < ac.zeros; i++) {
							mcu.setMCU(id, h, w, count / 8, count % 8, 0);
							count++;
						}
					} else if (ac.len == 0) break;
					else {
						for (uint8 i = 0; i < ac.zeros; i++) {
							mcu.setMCU(id, h, w, count / 8, count % 8, 0);
							count++;
						}
						mcu.setMCU(id, h, w, count / 8, count % 8, ac.value);
						count++;
					}
				}
				while (count < 64) {
					mcu.setMCU(id, h, w, count / 8, count % 8, 0);
					count++;
				}
			}
		}
	}

	return mcu;
}

int JPEG::readDC(uint8 id)
{
	uint8 tableId = 0x00 | frame->getScan().getTableId(id) >> 4;
	uint8 codeLen = this->getCodeLen(tableId);

	if (codeLen == 0) return 0;
	uint8 first = readBit();
	int result = 1;
	for (uint8 i = 1; i < codeLen; i++) {
		uint8 bit = readBit();
		result = (result << 1);
		result |= first ? bit : !bit;
	}

	return first ? result : -result;	
}

acCode JPEG::readAC(uint8 id) {
	uint8 tableId = 0x10 | frame->getScan().getTableId(id) & 0x0F;
	uint8 x = this->getCodeLen(tableId);
	uint8 zeroCount = x >> 4;
	uint8 codeLen = x & 0x0F;

	if (x == 0) return acCode{0, 0, 0};
	if (x == 0xF0) return acCode{0, 16, 0};

	uint8 first = readBit();
	int code = 1;
	for (uint8 i = 1; i < codeLen; i++) {
		uint8 bit = readBit();
		code = (code << 1);
		code |= first ? bit : !bit;
	}
	code = first ? code : -code;

	return acCode{codeLen, zeroCount, code};
}

uint8 JPEG::getCodeLen(uint8 tableId)
{
	HuffmanTable huffmanTable = frame->getHuffmanTable(tableId);
	unordered_map<pair<uint8, uint32>, uint8, PairHash> codes = huffmanTable.getCodes();

	uint32 code = 0;
	for (uint8 count = 1; count <= 16; count++) {
		code = (code << 1) | readBit();

		auto it = codes.find(make_pair(count, code));
		if (it != codes.end()) return it->second;
	};

	#ifdef DEBUG
		printf("Seeker: 0x%08x\n", seeker);
		printf("Huffman Table ID: %d\n", tableId);
		printf("Number of codes: %zu\n", codes.size());
		for (const auto& [key, value] : codes)
			printf("(%d, %u): %d\n", key.first, key.second, value);
	#endif

	throw runtime_error("Huffman decoding not found! TableId: " + to_string(tableId) + 
                       ", Final code: " + to_string(code));
}

bool JPEG::readBit()
{
	static uint8 buffer;
	static uint8 count = 0;
	
	if (count == 0) {
		buffer = jpegData[seeker++];

		if (buffer == 0xFF) {
			if (jpegData[seeker] == 0x00) seeker++;
			else throw runtime_error("Invalid JPEG data");
		}
	}

	bool bit = buffer & (1 << (7 - count));
	count = (count == 7) ? 0 : count + 1;

	return bit;
}
