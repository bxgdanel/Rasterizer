#include "object.h"
#include <cmath>
Object::Object() { this->center = Point(0, 0, 0); }
void Object::translate(float x, float y, float z) {
  this->center.x += x;
  this->center.y += y;
  this->center.z += z;
}
void Object::rotate_x(float angle, Point c) {
  angle = angle * M_PI / 180;
  float cs = cos(angle), sn = sin(angle);
  for (Point &p : vertex) {
    float oldY = p.y - c.y;
    float oldZ = p.z - c.z;

    p.y = oldY * cs - oldZ * sn + c.y;
    p.z = oldY * sn + oldZ * cs + c.z;
  }
  for (Face &f : faces) {
    float oldY = f.normals[0];
    float oldZ = f.normals[2];

    f.normals[1] = oldY * cs - oldZ * sn;
    f.normals[2] = oldY * sn + oldZ * cs;
  }
}
void Object::rotate_y(float angle, Point c) {
  angle = angle * M_PI / 180;
  float cs = cos(angle), sn = sin(angle);
  for (Point &p : vertex) {
    float oldX = p.x - c.x;
    float oldZ = p.z - c.z;

    p.x = oldX * cs + oldZ * sn + c.x;
    p.z = -oldX * sn + oldZ * cs + c.z;
  }
  for (Face &f : faces) {
    float oldX = f.normals[0];
    float oldZ = f.normals[2];

    f.normals[0] = oldX * cs + oldZ * sn;
    f.normals[2] = -oldX * sn + oldZ * cs;
  }
}
