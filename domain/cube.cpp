#include "cube.h"
#include "../util/vectormath.h"
Cube::Cube(Point origin, int width, int length, int height) {
  this->center = origin + Point(width / 2, length / 2, height / 2);
  vertex.resize(8);
  vertex[0] = origin;
  vertex[1] = Point(origin.x + width, origin.y, origin.z);
  vertex[2] = Point(origin.x, origin.y + height, origin.z);
  vertex[3] = Point(origin.x + width, origin.y + height, origin.z);
  vertex[4] = Point(origin.x, origin.y, origin.z + length);
  vertex[5] = Point(origin.x + width, origin.y, origin.z + length);
  vertex[6] = Point(origin.x, origin.y + height, origin.z + length);
  vertex[7] = Point(origin.x + width, origin.y + height, origin.z + length);

  faces.resize(12);
  faces[0] = Face(0, 2, 3);
  faces[1] = Face(0, 3, 1);

  faces[2] = Face(4, 5, 7);
  faces[3] = Face(4, 7, 6);

  faces[4] = Face(0, 4, 6);
  faces[5] = Face(0, 6, 2);

  faces[6] = Face(1, 3, 7);
  faces[7] = Face(1, 7, 5);

  faces[8] = Face(0, 1, 5);
  faces[9] = Face(0, 5, 4);

  faces[10] = Face(2, 6, 7);
  faces[11] = Face(2, 7, 3);
  for (Face &face : faces) {
    float v1[3] = {vertex[face.p2].x - vertex[face.p1].x,
                   vertex[face.p2].y - vertex[face.p1].y,
                   vertex[face.p2].z - vertex[face.p1].z};
    float v2[3] = {vertex[face.p3].x - vertex[face.p1].x,
                   vertex[face.p3].y - vertex[face.p1].y,
                   vertex[face.p3].z - vertex[face.p1].z};
    cross_product(v1, v2, face.normals);
    normalize(face.normals);
  }
}
