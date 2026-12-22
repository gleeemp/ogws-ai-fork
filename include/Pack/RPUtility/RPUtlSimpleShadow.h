#ifndef RP_UTILITY_SIMPLE_SHADOW_H
#define RP_UTILITY_SIMPLE_SHADOW_H
#include <egg/gfx.h>

#include <nw4r/math.h>

class RPUtlSimpleShadow {

public:
    RPUtlSimpleShadow();
    void init(EGG::ResTIMG* pTexture);
    void draw(const nw4r::math::VEC3& rPos, const nw4r::math::MTX33& rBasis,
              f32 alpha, f32 scale);

private:
    EGG::ResTIMG* mpTexture; // at 0x0
    f32 mWidth;              // at 0x4
    f32 mHeight;             // at 0x8
};

//! @brief Gets the view matrix used to draw simple shadows
extern "C" nw4r::math::MTX34& fn_801BD5DC() DECOMP_DONT_INLINE;

#endif
