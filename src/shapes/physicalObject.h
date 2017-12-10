
#ifndef PHYSICAL_OBJECT_DEF
#define PHYSICAL_OBJECT_DEF

class PhysicalObject {
public:
  PhysicalObject(float mass, float friction) {
    this->mass = mass;
    this->friction = friction;
  }

  ~PhysicalObject() =  default;
  
}


#endif /* end of include guard: PHYSICAL_OBJECT_DEF */
