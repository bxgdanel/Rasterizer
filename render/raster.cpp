#include "raster.h"
#include "../util/vectormath.h"
#include <iostream>
#include <algorithm>
std::vector<std::pair<float,float>> Raster::project(std::vector<Point> points) {
  std::vector<std::pair<float, float>> proj;
  for (auto point : points)
    proj.push_back({point.x, point.y});
  return proj;
}
float Raster::edgefn(float x, float y, float x1, float y1, float x2, float y2) {
  return (x - x1) * (y2 - y1) - (y - y1) * (x2 - x1);
}
/*
TODO:
compute bounding box + iterate over points in bounding box
*/
void Raster::render() {
  
  std::vector<uint32_t> buffer(display->GetWidth() * display->GetHeight(), 0);
  for (Object *obj : scene->objects) {
    std::vector<std::pair<float, float>> projected_points =
        project(obj->vertex);
    for (auto &face : obj->faces) {
      std::pair<float, float> p1, p2, p3;
      p1 = projected_points[face.p1];
      p2 = projected_points[face.p2];
      p3 = projected_points[face.p3];
      float z1 = obj->vertex[face.p1].z, z2 = obj->vertex[face.p2].z,
            z3 = obj->vertex[face.p3].z;
      //bounding box:
      float b_left = std::min(p1.first,std::min(p2.first,p3.first));
      float b_right = std::max(p1.first,std::max(p2.first,p3.first));

      float b_top= std::min(p1.second,std::min(p2.second,p3.second));
      float b_bot = std::max(p1.second,std::max(p2.second,p3.second));
      for(int j = std::max(b_top,(float)0) ;j<=std::min(b_bot,(float)display->GetHeight()-1);j++)
        for(int i = std::max(b_left,(float)0);i<=std::min(b_right,(float)display->GetWidth()-1);i++){
          float v1 = edgefn(i, j, p1.first, p1.second, p2.first, p2.second);
          float v2 = edgefn(i, j, p1.first, p1.second, p3.first, p3.second);
          float v3 = edgefn(i, j, p3.first, p3.second, p2.first, p2.second);
            if (v1 >= 0 && v2 <= 0 && v3 <= 0) {
            float brightness = scalar_product(face.normals, light_direction);
            brightness = brightness < 0 ? 0 : brightness;
            brightness += ambient;
            brightness = brightness > 1.0f ? 1.0f : brightness;

            uint8_t c = static_cast<uint8_t>(brightness * 255.0f);
            buffer[j * display->GetWidth() + i] = (c<<16) | (c<<8) | c;
            //display->display_buffer[j][i] = brightness;
        }
      }
    }
  }
        display->DrawBuffer(buffer.data(), display->GetWidth(), display->GetHeight());
}
