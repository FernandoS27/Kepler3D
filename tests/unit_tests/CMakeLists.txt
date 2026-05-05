add_executable(kepler3d_unit_tests
    architecture_tests/architecture_test1.h
    architecture_tests/architecture_test2.h
    architecture_tests/architecture_test3.h
    main.cpp
)

include(CreateDirectoryGroups)
create_target_directory_groups(kepler3d_unit_tests)

target_link_libraries(kepler3d_unit_tests PRIVATE kepler3d)
target_include_directories(kepler3d_unit_tests PRIVATE . ../../src)
target_compile_options(kepler3d_unit_tests PRIVATE ${KEPLER3D_CXX_FLAGS})
target_compile_definitions(kepler3d_unit_tests PRIVATE
    _SILENCE_CXX17_UNCAUGHT_EXCEPTION_DEPRECATION_WARNING)

add_test(kepler3d_unit_tests kepler3d_unit_tests)
