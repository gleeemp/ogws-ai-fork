// eggDrawHelper.cpp is the EGG library's own definition site for these vector
// members: retail eggDrawHelper.o holds __ct__, __dt__, cross, __ml__ and __pl__,
// so the header is included with declarations only and the members defined here.
#define EGG_VECTOR_DEFINE_OUT_OF_LINE
#include <egg/math/eggVector.h>
#include <nw4r/ut/ut_Color.h>
#include <revolution/GX.h>

namespace EGG {

// No EGG::Color header exists in this tree; the only EGG::Color is this
// white-default global, declared here until its header is recovered.
class Color : public nw4r::ut::Color {
public:
    Color() {}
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
