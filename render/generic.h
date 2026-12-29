#pragma once
#include "../display/generic.h"
#include "../domain/object.h"
#include "../domain/scene.h"
#include <vector>
class GenericRender {
protected:
  GenericDisplay *display;
  Scene *scene;
  float light_direction[3];

public:
  GenericRender(GenericDisplay *disp, Scene *scene, float light_dir[3]);
  virtual void render() = 0;
};
