#include "types.h"

double cos_cache[200];

void init_cos_cache() {
  for (int i = 0; i < 200; i++) 
    cos_cache[i] = cos(i * M_PI / 16.0);
}