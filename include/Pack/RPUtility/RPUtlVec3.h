#ifndef RP_UTILITY_VEC3_H
#define RP_UTILITY_VEC3_H
#include <Pack/types_pack.h>

#include <egg/math/eggVector.h>
#include <nw4r/math.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Vector with a destructor of its own
 *
 * fabricated: unnamed in the binary. The baseball scene's static vectors are
 * built in place and registered with the destructor at 0x801BEA7C, the first
 * function of RPUtlMath.cpp, where every other static vector registers
 * EGG::Vector3f's.
 */
class RPUtlVec3 : public nw4r::math::VEC3 {
public:
    RPUtlVec3() {}
    RPUtlVec3(const RPUtlVec3& rVec) {
        x = rVec.x;
        y = rVec.y;
        z = rVec.z;
    }
    RPUtlVec3(f32 fx, f32 fy, f32 fz) : VEC3(fx, fy, fz) {}
#ifdef RP_UTL_VEC3_DEFINE_OUT_OF_LINE
    ~RPUtlVec3();
#else
    ~RPUtlVec3() {}
#endif

    //! Adds component by component, as this class's own code does
    RPUtlVec3& operator+=(const RPUtlVec3& rVec) {
        x += rVec.x;
        y += rVec.y;
        z += rVec.z;
        return *this;
    }

    operator Vec*() {
        return reinterpret_cast<Vec*>(this);
    }
    operator const Vec*() const {
        return reinterpret_cast<const Vec*>(this);
    }
    operator const EGG::Vector3f&() const {
        return *reinterpret_cast<const EGG::Vector3f*>(this);
    }
};

//! @}

#endif
