#pragma once

#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandIntegrator : public PhysicsCommand {

  CommandIntegrator(PhysicsEngine *owner, uint32_t priority, PhysicalObject* objects, u32 start, u32 end, float timePaced) :
    PhysicsCommand(owner, priority, {Dependency::ApplyForces, Dependency::CollissionsSolved}) {
    this->objects = objects;
    this->start = start;
    this->end = end;
    this->timePaced = timePaced;
  }

public:
  inline void integrate(float dt2) {
    PhysicalObject* obj = &objects[index];
    float c = obj->inverseMass * dt2;
    obj->prevPosition = obj->position;
    obj->position += obj->velocity*timePaced + 0.5* obj->forces * c;
    obj->velocity += obj->forces * c;
  }

  void execute() {
    float dt2 = timePaced*timePaced;
    for (index = start; index < end; index++)
      integrate(dt2);
  }

private:
  PhysicalObject* objects;
  uint32_t start, end;
  uint32_t index;
  float timePaced;
}

} // Kepler3D
