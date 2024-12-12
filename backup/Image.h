#pragma once

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Image {
public:
  Image(const string& filename);
  ~Image();
  void write(const string& filename);

private:
  string filename;
  ifstream imageStream;
};
