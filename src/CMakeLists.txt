add_library(kepler3d
    Architecture/Command.h
    Architecture/Command.cpp
    Architecture/Engine.h
    Architecture/MasterWorker.h
    Architecture/MasterWorker.cpp
    Architecture/Model.h
    Architecture/Postulationem.h
    Architecture/Postulationem.cpp
    Architecture/Requirement.cpp
    Architecture/Requirement.h
    Architecture/Scheduler.h
    Architecture/Scheduler.cpp
    Architecture/Worker.h
    Architecture/Worker.cpp
    Architecture/Architecture.h
    Common/ThreadUtils.cpp
    Common/ThreadUtils.h
    Types/Types.h
    Types/BaseTypes.h
    Types/Definitions.h
    Types/FixedPoint.h
    Types/Quaternion.cpp
    Types/Quaternion.h
    Types/Real.h
    Types/Vector3.cpp
    Types/Vector3.h
    Types/Vector4.cpp
    Types/Vector4.h
)

#[[
PhysicsEngine/Physics/Force.h
PhysicsEngine/Physics/Gravity.h
PhysicsEngine/Physics/PhysicalObject.h
PhysicsEngine/ForceValidator.h
PhysicsEngine/Integrator.h
PhysicsEngine/Shapes/Box.h
PhysicsEngine/Shapes/Shape.h
PhysicsEngine/Shapes/Sphere.h

Types/Matrix3.cpp


]]

if (ARCHITECTURE_x86_64)

else()

endif()

include(CreateDirectoryGroups)
create_target_directory_groups(kepler3d)

target_include_directories(kepler3d
                           PUBLIC ../include
                           PRIVATE .)
target_compile_options(kepler3d PRIVATE ${KEPLER3D_CXX_FLAGS})
