#pragma once

enum ShapeType : uint32_t { Sphere = 0, Box = 1, Capsule = 2, Cylinder = 3 };

class Shape {
private:
  uint32_t id;
  ShapeType mainType;
  Vector4 pivot;
  
}
