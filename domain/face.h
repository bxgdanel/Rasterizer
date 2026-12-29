#pragma once

class Face {
public:
  int p1, p2, p3;
  float normals[3];
  Face(int _x, int _y, int _z) { p1 = _x, p2 = _y, p3 = _z; }
  Face() { p1 = 0, p2 = 0, p3 = 0; }
};
