#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>

#include "ArgParser.h"
#include "JPEG.h"

using namespace std;

int main(int argc, char** argv) {
	ArgParser parser = ArgParser("JPEG Decoder");
	parser.add({ "-i", "--input", "Input file", "", true });
	parser.add({ "-o", "--output", "Output file", "output.bmp"});
	parser.add({ "-h", "--help", "Show this help message", "", false, false });
	parser.parse(argc, argv);

	JPEG jpeg(parser.get("--input"));
	jpeg.decode();
	jpeg.writeOutput(parser.get("--output"));

	// 使用Converter進行解碼
	// Converter converter(jpeg);
	// converter.huffmanConverter();
	// converter.saveToFile(parser.get("--output"));

	// cout << "Decoding completed. Output saved to: " << parser.get("--output") << "\n";
	return 0;
}
