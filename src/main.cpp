#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>

#include "ArgParser.h"
#include "JPEG.h"
#include "converter.h"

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
            
            // 使用Converter進行解碼
            Converter converter(jpeg);
            converter.huffmanConverter();
            converter.saveToFile(parser.get("--output"));
            
            cout << "Decoding completed. Output saved to: " << parser.get("--output") << "\n";
        } else {
            cout << "Invalid JPEG file!\n";
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
