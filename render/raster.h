#pragma once
#include "generic.h"
class Raster : public GenericRender {
private:
  std::vector<std::pair<float, float>> project(std::vector<Point> points);
  float edgefn(float x, float y, float x1, float y1, float x2, float y2);
  float ambient = 0.15f;

public:
  Raster(GenericDisplay *display, Scene *scene, float light_dir[3])
      : GenericRender(display, scene, light_dir) {}
  void render() override;
};
