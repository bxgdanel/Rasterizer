#include "display/window.h"
#include "domain/cube.h"
#include "domain/scene.h"
#include "domain/testobj.h"
#include "render/raster.h"
#include <cmath>
#include <iostream>
#define W_size 800
#define H_size 600

int main(int argc, char *argv[]) {

  Window window(L"Software Renderer" ,W_size,H_size);
  int height = H_size;
  int width = W_size;
  int offset = 0;
  std::vector<uint32_t> buffer(width * height, 0);
  Cube *cub = new Cube(Point(500, 500, 0), 100, 50, 40);
  Scene *scene = new Scene();
  float light[3] = {-1, 1, 1};
  Raster raster = Raster(&window, scene, light);
  scene->add(cub);
  while (window.ProcessMessages()) {
    cub->rotate_y(2, cub->center);
    raster.render();
  }
    
}
