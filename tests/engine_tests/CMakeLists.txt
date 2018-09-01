
# queremos que lo programacion sea extricta y no utilice comportamiento indefinido
set(ENGINE_TESTS_CXX_FLAGS
-O2)

add_subdirectory(glad)
add_subdirectory(glfw-3.2.1)

set(GLM_STATIC_LIBRARY_ENABLE ON)

add_subdirectory(glm)
add_subdirectory(src)

file(COPY "shaders" DESTINATION ".")
