#include "Image.h"

Image::Image(const string& filename)
: filename(filename)
{
  if (filename.empty()) {
    fprintf(stderr, "Error: filename is empty\n");
    exit(1);
  }

  if (filename.find(".jpg") == string::npos && filename.find(".jpeg") == string::npos) {
    fprintf(stderr, "Error: file %s is not a jpeg file\n", filename.c_str());
    exit(1);
  }

  imageStream = ifstream(filename);

  if (!imageStream.is_open()) {
    fprintf(stderr, "Error: could not open file %s\n", filename.c_str());
    exit(1);
  }
}

Image::~Image() {
  if (imageStream.is_open()) imageStream.close();
}

void Image::write(const string& filename) {
  ofstream output(filename, ios::binary);

  if (!output.is_open()) {
    fprintf(stderr, "Error: could not open file %s\n", filename.c_str());
    exit(1);
  }

  // output << imageStream.rdbuf();
  output.close();
}
