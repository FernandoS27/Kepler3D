
set(SRCS
    main.cpp
    )

set(HEADERS
    shader.h
    camera.h
    physical_figure.h
    box_figure.h
    sphere_figure.h
    cylinder_figure.h
)

add_executable(kepler3d_collision_tests ${SRCS} ${HEADERS})

include(CreateDirectoryGroups)
create_target_directory_groups(kepler3d_collision_tests)

target_link_libraries(kepler3d_collision_tests PRIVATE kepler3d glad glfw)
target_include_directories(kepler3d_collision_tests PRIVATE . ../. ../src ../../../src)
target_compile_options(kepler3d_collision_tests PRIVATE ${COLLISION_TESTS_CXX_FLAGS})
