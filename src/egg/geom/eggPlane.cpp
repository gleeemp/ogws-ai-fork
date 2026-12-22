#include <egg/geom.h>

namespace EGG {

DECOMP_FORCEACTIVE(eggPlane_cpp, Vector3f::multScalar);

Vector3f Plane3f::project(const Vector3f& rVec) const {
    f32 s = normal.dot(rVec) - depth;
    Vector3f work(rVec);

    // TODO(an earlier attempt) multScalar is not const, but retail calls it from this const method
    Vector3f n = const_cast<Vector3f&>(normal).multScalar(s);
    work -= n;

    return work;
}

} // namespace EGG
