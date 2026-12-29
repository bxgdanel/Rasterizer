#pragma once
#include "../display/window.h"
#include "../domain/object.h"
#include "../domain/scene.h"
#include <vector>
class GenericRender {
protected:
  Window *display;
  Scene *scene;
  float light_direction[3];

public:
  GenericRender(Window *disp, Scene *scene, float light_dir[3]);
  virtual void render() = 0;
};
