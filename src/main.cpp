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

	try {
		JPEG jpeg;
		if (jpeg.loadImage(parser.get("--input"))) {
			cout << "Valid JPEG file detected!\n";
			jpeg.parse();
			
			// std::cout << "\nParsed Data:\n";
			// std::cout << "Chrominance Table Size: " 
			//          << parser.getChrominanceQuantizationTable().size() << "\n";
			
			for(int i = 0; i < 4; i++) {
				std::cout << "Huffman Table " << i << " size: " 
						 << jpeg.getHuffmanTable(i).size() << "\n";
			}
		} else {
			cout << "Invalid JPEG file!\n";
		}
	} catch (const exception& e) {
		cerr << "Error: " << e.what() << "\n";
		return 1;
	}
	return 0;
}
