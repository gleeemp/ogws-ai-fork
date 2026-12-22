// Equivalent tier: EGG::Plane3f::project (egg/geom/eggPlane), body only: the harness compiles this file with the
// unit's own command line.
//
// The body, as retail's words and the unit's own source read it: copy rVec to an EGG::Vector3f temporary, scale
// the plane's normal by s = dot(rVec, normal) - depth with the out-of-line EGG::Vector3f::multScalar (eggVector),
// and subtract that from the copy, which is returned.
//
// NOT CERTIFIED by equiv_test, no row: retail calls multScalar with the address of the 0xC-byte temporary, and the
// harness has no prototype for the mangled member name `multScalar__Q23EGG8Vector3fFf` under include/ (eggVector.cpp
// declares it only to keep it out of line), so it compares the temporary's first word alone and then reports the
// second word - which retail left as the frame's fill, never stored - as a difference. Naming the member from
// include/ would let it compare the three words the call actually reads.

typedef float f32;

class Vector3f;

// EGG::Vector3f (eggVector.h, over nw4r::math::VEC3): x, y, z.
class Vector3f {
public:
    f32 x;
    f32 y;
    f32 z;
};

// EGG::Vector3f::multScalar (eggVector), the const_cast call the unit's own source makes.
extern "C" void multScalar__Q23EGG8Vector3fFf(Vector3f* pThis, f32 f);

// EGG::Plane3f (eggPlane.h): normal at 0x0, depth at 0xC.
class Plane3f {
public:
    Vector3f normal; // at 0x0
    f32 depth;       // at 0xC
};

extern "C" Vector3f project__Q23EGG7Plane3fCFRCQ23EGG8Vector3f(const Plane3f* pPlane, const Vector3f& rVec);

Vector3f project__Q23EGG7Plane3fCFRCQ23EGG8Vector3f(const Plane3f* pPlane, const Vector3f& rVec) {
    Vector3f work = rVec;
    f32 s = rVec.x * pPlane->normal.x + rVec.y * pPlane->normal.y + rVec.z * pPlane->normal.z - pPlane->depth;

    Vector3f n = pPlane->normal;
    multScalar__Q23EGG8Vector3fFf(&n, s);
    work.x -= n.x;
    work.y -= n.y;
    work.z -= n.z;

    return work;
}
