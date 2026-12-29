#pragma once

class GenericDisplay {
protected:
  int Width, Height;

public:
  void clear();
  float **display_buffer;
  float **z_buffer;
  GenericDisplay(int _Width, int _Height);
  int getWidth() { return Width; }
  int getHeight() { return Height; }
  ~GenericDisplay();
};
