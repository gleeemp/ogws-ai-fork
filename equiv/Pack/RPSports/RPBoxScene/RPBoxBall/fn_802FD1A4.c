// Behaviour-equivalent tier: the vector and angle reset of the boxing unit RPBoxBall,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <nw4r/math/math_types.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

extern f32 lbl_804C5560;
extern f32 lbl_804C5564;

// Ball state this body reaches: three position-like vectors and their angle pairs
struct EquivBallReset {
    u8 pad00[0x20];               // at 0x0
    nw4r::math::VEC3 mVec20;      // at 0x20
    nw4r::math::VEC3 mVec2C;      // at 0x2C
    nw4r::math::VEC3 mVec38;      // at 0x38
    nw4r::math::VEC3 mVec44;      // at 0x44
    f32 mUnk50;                   // at 0x50
    f32 mUnk54;                   // at 0x54
    f32 mUnk58;                   // at 0x58
    f32 mUnk5C;                   // at 0x5C
};

extern "C" void fn_802FD1A4(void* p) {
    EquivBallReset* pObj = (EquivBallReset*)p;

    pObj->mVec38 = RPUtlDohMath::VEC3_ZERO;
    pObj->mVec20 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk58 = lbl_804C5564;
    pObj->mVec44 = RPUtlDohMath::VEC3_ZERO;
    pObj->mVec2C = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk5C = lbl_804C5564;
    pObj->mUnk54 = lbl_804C5560;
    pObj->mUnk50 = lbl_804C5560;
}
