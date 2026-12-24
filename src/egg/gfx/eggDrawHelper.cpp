// eggDrawHelper.cpp is the EGG library's own definition site for these vector
// members: retail eggDrawHelper.o holds __ct__, __dt__, cross, __ml__ and __pl__,
// so the header is included with declarations only and the members defined here.
#define EGG_VECTOR_DEFINE_OUT_OF_LINE
#include <egg/math/eggVector.h>
#include <revolution/GX.h>

namespace EGG {

// No EGG::Color header exists in this tree: retail's initialiser writes mColor's
// bytes as a single word, so the class wraps GXColor.
class Color : public GXColor {
public:
    Color(u32 color) {
        *reinterpret_cast<u32*>(this) = color;
    }
    Color(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
    ~Color();
};

class Graphics {
public:
    static Color mColor;
};

Color Graphics::mColor(0xFFFFFFFF);

Vector3f::~Vector3f() {}

Vector2f::~Vector2f() {}

Vector3f Vector3f::cross(const Vector3f& rOther) const {
    f32 fx = y * rOther.z - z * rOther.y;
    f32 fy = z * rOther.x - x * rOther.z;
    f32 fz = x * rOther.y - y * rOther.x;
    return Vector3f(fx, fy, fz);
}

Color::~Color() {}

Vector3f::Vector3f() {}

Vector3f Vector3f::operator*(f32 scale) const {
    return Vector3f(x * scale, y * scale, z * scale);
}

Vector3f Vector3f::operator+(const Vector3f& rRhs) const {
    return Vector3f(x + rRhs.x, y + rRhs.y, z + rRhs.z);
}

} // namespace EGG
