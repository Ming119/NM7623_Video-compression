#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <chrono>

#include "ArgParser.h"
#include "JPEG.h"

using namespace std;

int main(int argc, char** argv) {
	auto start = chrono::high_resolution_clock::now();

	ArgParser parser = ArgParser("JPEG Decoder");
	parser.add({ "-i", "--input", "Input file", "", true });
	parser.add({ "-o", "--output", "Output file", "output.bmp"});
	parser.add({ "-h", "--help", "Show this help message", "", false, false });
	parser.parse(argc, argv);

	JPEG jpeg(parser.get("--input"));
	jpeg.decode();
	jpeg.writeOutput(parser.get("--output"));

	auto end = chrono::high_resolution_clock::now();

	auto time_taken = chrono::duration_cast<chrono::milliseconds>(end - start).count() / 1000.0;
	printf("Image decoded in %f seconds\n", time_taken);

	return 0;
}
