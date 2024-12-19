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

	this->decode();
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
		printf("- Length: 0x%04x\n", length);
		printf("- Destination: 0x%02x\n", destination);
	#endif

	quantizationTables[destination] = vector<uint8>(jpegData.begin() + seeker + 4, jpegData.begin() + seeker + length + 1);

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
		printf("- Length: 0x%04x\n", length);
		printf("- Precision: 0x%02x\n", precision);
		printf("- Height: 0x%04x\n", height);
		printf("- Width: 0x%04x\n", width);
		printf("- Num Components: 0x%02x\n", numComponents);
	#endif

	frame = new Frame(precision, height, width, numComponents);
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

		frame->addComponent(Component(id, factor, quantizationTable));
	}

	seeker += length;
}

void JPEG::handleDHT()
{

	uint16 length = getSegmentLength();
	uint8 id = jpegData[seeker + 3];
	vector<uint8> lengths(jpegData.begin() + seeker + 4, jpegData.begin() + seeker + 20);
	vector<uint8> values(jpegData.begin() + seeker + 20, jpegData.begin() + seeker + length + 1);

	#ifdef DEBUG
		printf("- Length: 0x%04x\n", length);
		printf("- Id: 0x%02x\n", id);
		printf("- Lengths size: %ld\n", lengths.size());
		printf("- Values size: %ld\n", values.size());
	#endif

	frame->addHuffmanTable(HuffmanTable(id, lengths, values));

	seeker += length;
}

void JPEG::handleSOS()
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
	frame->setScan(new Scan(numComponents, componentIdToTableId, spectralStart, spectralEnd, successiveApproximation));

	#ifdef DEBUG
		printf("- Spectral Start: 0x%02x\n", spectralStart);
		printf("- Spectral End: 0x%02x\n", spectralEnd);
		printf("- Successive Approximation: 0x%02x\n", successiveApproximation);
	#endif

	seeker += length;
	this->readMCUs();
}


//above is claude
bool JPEG::getBit() {
	static uint8 buf = 0;
	static uint8 count = 0;

	if (count == 0) {
		// Check if we've reached the end of jpegData
		if (seeker >= jpegData.size()) {
			throw runtime_error("Unexpected end of JPEG data");
		}

		buf = jpegData[seeker++];
		if (buf == 0xFF) {
			if (seeker >= jpegData.size()) {
				throw runtime_error("Unexpected end of JPEG data during byte stuffing");
			}
			uint8 next = jpegData[seeker++];
			if (next != 0x00) {
				throw runtime_error("Invalid byte stuffing");
			}
		}
		count = 8;
	}
	return (buf >> --count) & 1;
}

int JPEG::readBits(int n) {
	if (n <= 0 || n > 32) {
		throw runtime_error("Invalid number of bits requested");
	}

	int val = 0;
	for (int i = 0; i < n; i++) {
		val = (val << 1) | getBit();
	}
	return val;
}

uint8 JPEG::decodeHuffman(const HuffmanTable& table) {
	uint16 code = 0;
	uint8 codeLength = 0;
	
	while (codeLength < 16) {  // Maximum Huffman code length in JPEG is 16 bits
		code = (code << 1) | getBit();
		codeLength++;
		
		// Try to find a valid code at current length
		for (uint16 candidateCode = code; candidateCode < (1 << codeLength); candidateCode++) {
			uint8 len = table.getCodeLength(candidateCode);
			if (len == codeLength) {
				return table.getCodeValue(candidateCode);
			}
		}
	}
	throw runtime_error("Invalid Huffman code: no valid code found within 16 bits");
}

void JPEG::readBlock(vector<vector<int>>& block, int& prevDC,
					const HuffmanTable& dcTable, const HuffmanTable& acTable) {
	// Clear the block first
	for (auto& row : block) {
		fill(row.begin(), row.end(), 0);
	}

	// DC coefficient
	uint8 dcSize = decodeHuffman(dcTable);
	int dc = 0;
	if (dcSize > 0) {
		dc = readBits(dcSize);
		if (!(dc & (1 << (dcSize - 1)))) {
			dc = dc - (1 << dcSize) + 1;
		}
	}
	prevDC += dc;
	block[0][0] = prevDC;

	// AC coefficients
	int k = 1;
	while (k < 64) {
		uint8 rs = decodeHuffman(acTable);

		if (rs == 0x00) break;  // EOB
		if (rs == 0xF0) {       // ZRL
			k += 16;
			continue;
		}

		uint8 rrrr = rs >> 4;   // Run length of zeros
		uint8 ssss = rs & 0x0F; // Size of the coefficient

		k += rrrr;
		if (k >= 64) {
			throw runtime_error("Invalid AC coefficient index: " + to_string(k));
		}

		if (ssss == 0) {
			throw runtime_error("Invalid AC coefficient size");
		}

		int ac = readBits(ssss);
		if (!(ac & (1 << (ssss - 1)))) {
			ac = ac - (1 << ssss) + 1;
		}

		block[k/8][k%8] = ac;
		k++;
	}
}

void JPEG::readMCUs() {
	int mcuRows = (frame->getHeight() + 7) / 8;
	int mcuCols = (frame->getWidth() + 7) / 8;

	const Scan& scan = frame->getScan();

	// unordered_map<uint8, int> prevDC;
	// Initialize prevDC for all components to 0
	// for (const auto& [componentId, tableId] : scan.getComponentIdToTableId()) {
	// 	prevDC[componentId] = 0;
	// }
	
	this->removeStuffBytes();
	uint32 _seeker = seeker;
	for (int row = 0; row < mcuRows; row++) {
		for (int col = 0; col < mcuCols; col++) {

			// vector<MCU> mcus;

			for (const auto& [componentId, tableId] : scan.getComponentIdToTableId()) {
				const Component& component = frame->getComponent(componentId);

				const vector<uint8>& quantizationTable = quantizationTables[component.getQuantizationTableId()];
				const HuffmanTable& dcTable = frame->getHuffmanTable(tableId >> 4);
				const HuffmanTable& acTable = frame->getHuffmanTable((tableId & 0x0F) | 0x10);

				for (int v = 0; v < component.getVerticalSamplingFactor(); v++) {
					for (int h = 0; h < component.getHorizontalSamplingFactor(); h++) {
						

					}
				}
			}
		}
	}
}

void JPEG::removeStuffBytes() {
	uint32 _seeker = seeker;
	while (_seeker < jpegData.size()) {
		if (jpegData[_seeker] != 0xFF) {
			if (jpegData[_seeker + 1] == 0x00) jpegData.erase(jpegData.begin() + _seeker);
			
			else if (jpegData[_seeker + 1] == 0xFF) jpegData.erase(jpegData.begin() + _seeker + 1);
		}

		_seeker++;
	}

}