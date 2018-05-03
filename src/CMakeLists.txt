add_library(kepler3d
    Architecture/Command.h
    Architecture/Engine.h
    Architecture/Model.h
    Architecture/Postulationem.h
    Architecture/Postulationem.cpp
    Architecture/Requirements.h
    Architecture/Scheduler.h
    Architecture/Scheduler.cpp
    Architecture/Worker.h
    Architecture/Worker.cpp
    Common/ThreadUtils.h
    Physics/Force.h
    Physics/Gravity.h
    Physics/PhysicalObject.h
    Commands/ForceValidator.h
    Commands/Integrator.h
    Shapes/Box.h
    Shapes/Shape.h
    Shapes/Sphere.h
    Types/Definitions.h
    Types/FixedPoint.h
    Types/Matrix3.cpp
    Types/Quaternion.cpp
    Types/Quaternion.h
    Types/Real.cpp
    Types/Real.h
    Types/Vector3.cpp
    Types/Vector3.h
    Types/Vector4.cpp
    Types/Vector4.h
)

if (ARCHITECTURE_x86_64)

else()

endif()

include(CreateDirectoryGroups)
create_target_directory_groups(kepler3d)

target_include_directories(kepler3d
                           PUBLIC ../include
                           PRIVATE .)
target_compile_options(kepler3d PRIVATE ${DYNARMIC_CXX_FLAGS})
