#pragma once
#include "object.h"
#include <vector>

class Scene {
private:
public:
  std::vector<Object *> objects;
  void add(Object *obj);
};
