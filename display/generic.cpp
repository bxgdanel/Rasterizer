#include "generic.h"

GenericDisplay::GenericDisplay(int _Width, int _Height) {
  Width = _Width, Height = _Height;
  display_buffer = new float *[Height];
  z_buffer = new float *[Height];
  for (int i = 0; i < Height; i++)
    display_buffer[i] = new float[Width], z_buffer[i] = new float[Width];
  clear();
}
GenericDisplay::~GenericDisplay() {

  for (int i = 0; i < Height; i++)
    delete[] display_buffer[i], delete[] z_buffer[i];
  delete[] display_buffer;
  delete[] z_buffer;
}
void GenericDisplay::clear() {
  for (int i = 0; i < Height; i++)
    for (int j = 0; j < Width; j++)
      display_buffer[i][j] = 0, z_buffer[i][j] = 1e9f;
}
