#include "generic.h"

GenericRender::GenericRender(GenericDisplay *disp, Scene *sc, float light[3]) {
  display = disp;
  scene = sc;
  light_direction[0] = light[0];
  light_direction[1] = light[1];
  light_direction[2] = light[2];
}
