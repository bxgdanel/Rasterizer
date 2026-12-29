#pragma once
#include "face.h"
#include "point.h"
#include <vector>
class Object {
public:
  Point center;
  Object();
  std::vector<Point> vertex;
  std::vector<Face> faces;
  void translate(float x, float y, float z);
  void rotate_x(float angle, Point c);
  void rotate_y(float angle, Point c);
};
