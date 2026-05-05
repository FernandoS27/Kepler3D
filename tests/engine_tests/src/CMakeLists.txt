
set(SRCS
    main.cpp
    )

set(HEADERS
    shader.h
    camera.h
    BoxGeometry.h
    Box.h
    SphereGeometry.h
    Sphere.h
    GeometryGenerator.h
)

add_executable(kepler3d_engine_tests ${SRCS} ${HEADERS})

include(CreateDirectoryGroups)
create_target_directory_groups(kepler3d_engine_tests)

target_link_libraries(kepler3d_engine_tests PRIVATE kepler3d glad glfw glm::glm)
target_include_directories(kepler3d_engine_tests PRIVATE . ../src ../../../src)
target_compile_options(kepler3d_engine_tests PRIVATE ${ENGINE_TESTS_CXX_FLAGS})

add_custom_command(TARGET kepler3d_engine_tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/../shaders"
            "$<TARGET_FILE_DIR:kepler3d_engine_tests>/shaders"
    VERBATIM)
