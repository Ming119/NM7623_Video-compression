#include "JPEG.h"

#include <fstream>

bool JPEG::loadImage(const string& filename)
{
  ifstream image(filename, ios::binary);
  if (!image)
    throw runtime_error("Failed to open: " + filename);

  data.clear();
  data.assign(istreambuf_iterator<char>(image), istreambuf_iterator<char>());
  image.close();
  return validateJPEG();
}

bool JPEG::validateJPEG()
{
  if (data.size() < 2) return false;
  return (data[0] == 0xFF && data[1] == JPEGMarkers::SOI);
}

void JPEG::parse() {
  currentPos = 2;

  while (findNextMarker() && currentPos < data.size()) {
    unsigned char marker = data[currentPos + 1];
			
			switch (marker) {
				case JPEGMarkers::APP0:
					{
						vector<int> appData;
						parseSegment(appData);
					}
					break;

				case JPEGMarkers::DQT:
					{
						size_t tableId = data[currentPos + 4] & 0x0F;
						if (tableId == 0) {
							parseSegment(luminanceQuantizationTable);
						} else {
							parseSegment(chrominanceQuantizationTable);
						}
					}
					break;

				case JPEGMarkers::SOF0:
				case JPEGMarkers::SOF1:
				case JPEGMarkers::SOF2:
				case JPEGMarkers::SOF3:
					parseSegment(frameData);
					break;

				case JPEGMarkers::DHT:
				{
					uint8_t tableClass = (data[currentPos + 4] >> 4) & 0x0F; // DC(0) or AC(1)
					uint8_t tableId = data[currentPos + 4] & 0x0F;           // 0 or 1
					size_t index = (tableClass << 1) | tableId;              // 0-3
					parseSegment(huffmanTables[index]);
				}
break;

				case JPEGMarkers::SOS:
					parseSegment(scanData);
					break;

				case JPEGMarkers::EOI:
					cout << "Successfully parsed JPEG\n";
					return;

				default:
					{
						uint16_t length = readSegmentLength();
						currentPos += 2 + length;
					}
					break;
			}
		}
}

const vector<int>& JPEG::getLuminanceQuantizationTable() const
{
  return luminanceQuantizationTable;
}

const vector<int>& JPEG::getChrominanceQuantizationTable() const
{
  return chrominanceQuantizationTable;
}

const vector<int>& JPEG::getFrameData() const
{
  return frameData;
}

const vector<int>& JPEG::getHuffmanTable(int index) const
{
  return huffmanTables[index];
}

const vector<int>& JPEG::getScanData() const
{
	return scanData;
}

bool JPEG::findNextMarker()
{
	while (currentPos < data.size()) {
		if (data[currentPos] == 0xFF) return true;
		currentPos++;
	}
	return false;
}

uint16_t JPEG::readSegmentLength()
{
	return (data[currentPos + 2] << 8) | data[currentPos + 3];
}

bool JPEG::isMarker(unsigned char marker)
{
	return data[currentPos + 1] == marker;
}

void JPEG::parseSegment(vector<int>& target)
{
	uint16_t length = readSegmentLength();
	target.clear();
	target.reserve(length - 2);

	for (size_t i = 0; i < length - 2; i++)
		target.push_back(data[currentPos + 4 + i]);
	
	currentPos += length;
}
