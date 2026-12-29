#include "vectormath.h"
void cross_product(float vec1[3], float vec2[3], float rez[3]) {
  rez[0] = vec1[1] * vec2[2] - vec1[2] * vec2[1];
  rez[1] = -vec1[0] * vec2[2] + vec1[2] * vec2[0];
  rez[2] = vec1[0] * vec2[1] - vec1[1] * vec2[0];
}
float scalar_product(float vec1[3], float vec2[3]) {
  return vec1[0] * vec2[0] + vec1[1] * vec2[1] + vec1[2] * vec2[2];
}
void normalize(float vec[3]) {
  float magnitude = sqrt(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
  vec[0] /= magnitude;
  vec[1] /= magnitude;
  vec[2] /= magnitude;
}
