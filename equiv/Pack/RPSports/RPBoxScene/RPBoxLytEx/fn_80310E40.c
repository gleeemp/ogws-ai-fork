// Behaviour-equivalent tier: resets the animation state of one hand's layout object, clearing its
// vectors to zero and setting the two flags from the owner's controller flags; written from the
// disassembly, certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLytEx.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

// Functions used by fn_80310E40
extern "C" void fn_8030FECC(void* pObj);

// Object reset by fn_80310E40
struct Unk80310E40Obj {
    void* unk00;                  // at 0x00 (layout extension's owner)
    u8 pad04[0x78];               // at 0x04
    f32 unk7C;                    // at 0x7C
    f32 unk80;                    // at 0x80
    u8 pad84[0xC];                // at 0x84
    f32 unk90;                    // at 0x90
    f32 unk94;                    // at 0x94
    u8 unk98;                     // at 0x98
    u8 unk99;                     // at 0x99
    u8 pad9A[0x2];                // at 0x9A
    f32 unk9C;                    // at 0x9C
    f32 unkA0;                    // at 0xA0
    f32 unkA4;                    // at 0xA4
    u32 unkA8;                    // at 0xA8
    u32 unkAC;                    // at 0xAC
    nw4r::math::VEC2 unkB0;       // at 0xB0
    nw4r::math::VEC2 unkB8;       // at 0xB8
    nw4r::math::VEC2 unkC0;       // at 0xC0
    nw4r::math::VEC2 unkC8;       // at 0xC8
    nw4r::math::VEC2 unkD0;       // at 0xD0
    nw4r::math::VEC2 unkD8;       // at 0xD8
    nw4r::math::VEC2 unkE0;       // at 0xE0
    nw4r::math::VEC2 unkE8;       // at 0xE8
    nw4r::math::VEC2 unkF0;       // at 0xF0
    nw4r::math::VEC2 unkF8;       // at 0xF8
    nw4r::math::VEC2 unk100;      // at 0x100
    nw4r::math::VEC2 unk108;      // at 0x108
    nw4r::math::VEC2 unk110;      // at 0x110
    nw4r::math::VEC2 unk118;      // at 0x118
    nw4r::math::VEC2 unk120;      // at 0x120
    nw4r::math::VEC2 unk128;      // at 0x128
    nw4r::math::VEC2 unk130;      // at 0x130
    nw4r::math::VEC2 unk138;      // at 0x138
    nw4r::math::VEC2 unk140;      // at 0x140
};

/**
 * @brief Resets the animation state of the layout object
 *
 * Clears the vectors and scalars the animation keeps, sets the two flags from
 * bit 6 of the controller flags the owner's state holds (inverted), then
 * refreshes the animation table through fn_8030FECC.
 *
 * @param pObjV Object to reset
 */
extern "C" void fn_80310E40(void* pObjV) {
    Unk80310E40Obj* pObj = (Unk80310E40Obj*)pObjV;
    pObj->unk98 = 0;
    pObj->unkA4 = 0.0f;
    pObj->unk9C = 0.0f;
    pObj->unkA0 = 0.0f;
    pObj->unk99 = 0;
    pObj->unkC0 = RPUtlDohMath::VEC2_ZERO;
    pObj->unkB8 = pObj->unkC0;
    pObj->unkB0 = pObj->unkC0;
    pObj->unkD8 = pObj->unkC0;
    pObj->unkD0 = pObj->unkC0;
    pObj->unkC8 = pObj->unkC0;
    pObj->unkF0 = pObj->unkC0;
    pObj->unkE0 = RPUtlDohMath::VEC2_ZERO;
    pObj->unkE8 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk128 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk118 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk108 = RPUtlDohMath::VEC2_ZERO;
    pObj->unkF8 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk138 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk130 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk120 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk110 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk100 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk140 = RPUtlDohMath::VEC2_ZERO;

    Unk80311040Owner* owner = (Unk80311040Owner*)pObj->unk00;
    u16 bits = owner->mpState->unk1E;
    u32 flag = ((bits >> 6) & 1) ^ 1;

    pObj->unk80 = 0.005f;
    pObj->unk7C = 0.0f;
    pObj->unk90 = 0.0f;
    pObj->unkAC = flag != 0;
    pObj->unkA8 = flag != 0;
    pObj->unk94 = 0.0f;
    fn_8030FECC(pObj);
}
