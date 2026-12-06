// This unit is never linked into the DOL (it is NonMatching), so the classes
// below are declared here in the retail layout (out-of-line members) instead of
// include/egg/math/eggVector.h, whose inline bodies other units rely on.
#include <nw4r/math.h>
#include <revolution/GX.h>

namespace EGG {

class Vector2f : public nw4r::math::VEC2 {
public:
    ~Vector2f();
};

class Vector3f : public nw4r::math::VEC3 {
public:
    Vector3f();
    Vector3f(const nw4r::math::VEC3& rVec) : VEC3(rVec) {}
    Vector3f(f32 fx, f32 fy, f32 fz) : VEC3(fx, fy, fz) {}
    ~Vector3f();

    Vector3f operator+(const Vector3f& rRhs) const;
    Vector3f operator*(f32 scale) const;
    Vector3f cross(const Vector3f& rOther) const;
};

class Color : public GXColor {
public:
    Color() {
        *(u32*)this = 0xFFFFFFFF;
    }
    ~Color();
};

namespace Graphics {
Color mColor;
} // namespace Graphics

Vector3f::Vector3f() {}

Vector3f::~Vector3f() {}

Vector2f::~Vector2f() {}

Color::~Color() {}

Vector3f Vector3f::cross(const Vector3f& rOther) const {
    f32 fx = y * rOther.z - z * rOther.y;
    f32 fy = z * rOther.x - x * rOther.z;
    f32 fz = x * rOther.y - y * rOther.x;
    return Vector3f(fx, fy, fz);
}

Vector3f Vector3f::operator*(f32 scale) const {
    return Vector3f(x * scale, y * scale, z * scale);
}

Vector3f Vector3f::operator+(const Vector3f& rRhs) const {
    return Vector3f(x + rRhs.x, y + rRhs.y, z + rRhs.z);
}

} // namespace EGG
