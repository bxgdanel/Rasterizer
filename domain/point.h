#pragma once

class Point {
public:
  float x, y, z;
  Point(float _x, float _y, float _z) { x = _x, y = _y, z = _z; }
  Point() { x = 0, y = 0, z = 0; }
  Point operator+(const Point &n) { return Point(x + n.x, y + n.y, z + n.z); }
};
