
#include "Architecture/Architecture.h"

class CommandForceApplyer : public Command {

public:
  CommandForceApplyer(Engine *owner, uint32_t priority, Force* forces, u32 numForces, PhysicalObject* objects, u32 start, u32 end) :
    Command(owner, priority) {
    this->forces = forces;
    this->numForces = numForces;
    this->objects = objects;
    this->start = start;
    this->end = end;
    Postulationem& p = Postulationem::getInstance();
    p.registerActivity(Dependency::ApplyForces);
  }

  void execute() {
    for (u32 f = 0; f < numForces)
    {
      u32 length = end - start;
      PhysicalObject* arr = objects + start;
      bool tmp[length];
      forces[f].affected(arr, length, tmp);
      for(u32 index = 0; index < length; index++)
        if (tmp[index])
          forces[f].apply(arr[index]);
    }
    Postulationem& p = Postulationem::getInstance();
    p.deregisterActivity(Dependency::ApplyForces);
  }

private:
  Force* forces;
  u32 numForces;
  PhysicalObject* objects;
  u32 start, end;
