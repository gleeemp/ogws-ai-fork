#include <egg/math.h>

namespace EGG {

Vector3f Vector3f::operator-(const Vector3f& rRhs) const {
    return Vector3f(x - rRhs.x, y - rRhs.y, z - rRhs.z);
}

} // namespace EGG
