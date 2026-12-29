#include "face.h"
#include "object.h"

class test_tri : public Object {
public:
  test_tri() {
    vertex.resize(3);
    vertex[0] = Point(10, 10, 0);
    vertex[1] = Point(20, 10, 0);
    vertex[2] = Point(10, 20, 0);
    faces.resize(1);
    faces[0] = Face(0, 2, 1);
  }
};
