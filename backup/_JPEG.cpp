// #include "JPEG.h"

// #include <fstream>

// JPEG::JPEG(const string& filename)
// {
//   ifstream image(filename, ios::binary);
//   if (!image) throw runtime_error("Failed to open: " + filename);

//   jpegData.clear();
//   jpegData.assign(istreambuf_iterator<char>(image), istreambuf_iterator<char>());
//   image.close();

//   // return this->isValidJPEG();
// 	this->decode();
// }

// int JPEG::getWidth() const { return width; }
// int JPEG::getHeight() const { return height; }
// const vector<int>& JPEG::getLuminanceQuantizationTable() const { return luminanceQuantizationTable; }
// const vector<int>& JPEG::getChrominanceQuantizationTable() const { return chrominanceQuantizationTable; }
// const vector<int>& JPEG::getHuffmanTable(int index) const { return huffmanTables[index]; }


// bool JPEG::isValidJPEG()
// {
//   if (jpegData.size() < 2) return false;
//   return (jpegData[0] == 0xFF && jpegData[1] == JPEGMarkers::SOI);
// }

// void JPEG::decode() {
//   // currentPos = 2;

//   while (findNextMarker() && currentPos < jpegData.size()) {
//     unsigned char marker = jpegData[currentPos + 1];
		
// 		switch (marker) {
// 			case JPEGMarkers::SOI: 
// 				printf("SOI\n");
// 				break;
// 			case JPEGMarkers::APP0:
// 			{
// 				vector<int> appData;
// 				parseSegment(appData);
// 			}
// 			break;

// 			case JPEGMarkers::DQT:
// 			{
// 				size_t tableId = jpegData[currentPos + 4] & 0x0F;
// 				if (tableId == 0)
// 					parseSegment(luminanceQuantizationTable);
// 				else
// 					parseSegment(chrominanceQuantizationTable);
// 			}
// 			break;

// 			case JPEGMarkers::SOF0:
// 			case JPEGMarkers::SOF1:
// 			case JPEGMarkers::SOF2:
// 			case JPEGMarkers::SOF3:
// 				parseSegment(frameData);
// 				break;

// 			case JPEGMarkers::DHT:
// 			{
// 				uint8_t tableClass = (jpegData[currentPos + 4] >> 4) & 0x0F; // DC(0) or AC(1)
// 				uint8_t tableId = jpegData[currentPos + 4] & 0x0F;           // 0 or 1
// 				size_t index = (tableClass << 1) | tableId;              // 0-3
// 				parseSegment(huffmanTables[index]);
// 			}
// 			break;

// 			case JPEGMarkers::SOS:
// 				parseSegment(scanData);
// 				break;

// 			case JPEGMarkers::EOI:
// 				cout << "Successfully parsed JPEG\n";
// 				return;

// 			default:
// 				uint16_t length = readSegmentLength();
// 				currentPos += 2 + length;
// 				break;
// 		}
// 	}
// }

// bool JPEG::findNextMarker()
// {
// 	while (currentPos < jpegData.size()) {
// 		if (jpegData[currentPos] == 0xFF) return true;
// 		currentPos++;
// 	}
// 	return false;
// }

// uint16 JPEG::readSegmentLength()
// {
// 	return (jpegData[currentPos + 2] << 8) | jpegData[currentPos + 3];
// }

// bool JPEG::isMarker(unsigned char marker)
// {
// 	return jpegData[currentPos + 1] == marker;
// }

// void JPEG::parseSegment(vector<int>& target)
// {
// 	uint16_t length = readSegmentLength();
// 	target.clear();
// 	target.reserve(length - 2);

// 	for (size_t i = 0; i < length - 2; i++)
// 		target.push_back(jpegData[currentPos + 4 + i]);
	
// 	currentPos += length;
// }
