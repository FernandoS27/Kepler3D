
#include <glm/glm.hpp>
#include <Types/Vector3.h>
#include <Types/Vector4.h>
#include <Types/Quaternion.h>
#include <Types/Matrix44.h>

glm::mat4 fromMatrix44(const Matrix44& m) {
    const float* p;
    m.access(&p);
    return glm::make_mat4(p);
}
