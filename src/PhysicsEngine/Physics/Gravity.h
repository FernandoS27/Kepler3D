#pragma once

#include "Types/Types.h"

namespace Kepler3D {

class Gravity : public Force {

public:
  Gravity(real amount) : force(0.0f, amount, 0.0f) {}

  void affected(PhysicalObject& obj, bool& result)
  {
    result = true;
  }

  void affected(PhysicalObject* objects, u32 numObjects, bool* result)
  {
    for(u32 i = 0; i < numObjects; i++)
      result[i] = true;
  }

  void apply(PhysicalObject& obj)
  {
    obj.setForces(obj.getForces() + obj.getMass()*this->force);
  }
  void apply(PhysicalObject* objects, u32 numObjects)
  {
    for(u32 i = 0; i < numObjects; i++)
      objects[i].setForces(objects[i].getForces() + objects[i].getMass()*this->force);
  }

private:
  Vector3 force;

};

} // Kepler3D
