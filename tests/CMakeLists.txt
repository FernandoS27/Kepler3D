add_executable(kepler3d_tests
    TestArchitecture1.h
    TestArchitecture2.h
    main.cpp
)

include(CreateDirectoryGroups)
create_target_directory_groups(kepler3d_tests)

target_link_libraries(kepler3d_tests PRIVATE kepler3d)
target_include_directories(kepler3d_tests PRIVATE . ../src)
target_compile_options(kepler3d_tests PRIVATE ${KEPLER3D_CXX_FLAGS})

add_test(kepler3d_tests kepler3d_tests)
