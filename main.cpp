#include "display/terminal.h"
#include "domain/cube.h"
#include "domain/scene.h"
#include "domain/testobj.h"
#include "render/raster.h"
#include <cmath>
#include <iostream>
#define W_size 120
#define H_size 120

int main(int argc, char *argv[]) {
  TerminalDisplay *disp;
  if (argc > 1)
    if (argc == 3) {
      int w = atoi(argv[1]);
      int h = atoi(argv[2]);
      disp = new TerminalDisplay(w, h);
    } else {
      std::cout << "Usage ./run.out\n or ./run.out width height";
    }
  else {
    disp = new TerminalDisplay(W_size, H_size);
  }
  Cube *cub = new Cube(Point(50, 50, 0), 50, 10, 10);
  Scene *scene = new Scene();
  float light[3] = {-1, 1, 1};
  Raster raster = Raster(disp, scene, light);
  scene->add(cub);
  while (1) {
    cub->rotate_y(2, cub->center);
    raster.render();
    disp->display();
  }
}
