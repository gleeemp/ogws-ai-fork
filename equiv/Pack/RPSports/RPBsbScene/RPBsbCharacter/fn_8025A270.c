// Behaviour-equivalent tier: resets the motion recorder's write cursors and
// playback callback, then zeroes its 500 recorded vectors and scalar ring.
#include <types.h>

#include <egg/math.h>

struct Unk80259C14;

/**
 * @brief Member function pointer held by Unk80259C14
 */
typedef s32 (Unk80259C14::*Unk80259C14Pmf)(EGG::Vector3f*);

/**
 * @brief Object operated on by fn_80259C14
 */
struct Unk80259C14 {
    u32* mpVtable;             // at 0x0
    EGG::Vector3f* mpVecs;     // at 0x4
    s32 field_0x08;            // at 0x8
    s32 field_0x0C;            // at 0xc
    s32 field_0x10;            // at 0x10
    f32* mpFloats;             // at 0x14
    s32 field_0x18;            // at 0x18
    f32 field_0x1C;            // at 0x1c
    f32 field_0x20;            // at 0x20
    f32 field_0x24;            // at 0x24
    Unk80259C14Pmf field_0x28; // at 0x28
    EGG::Vector3f field_0x34;  // at 0x34
    f32 field_0x40;            // at 0x40
};

extern "C" Unk80259C14Pmf __ptmf_null;
extern s32 lbl_804BDF10;

/**
 * @brief Resets the recorded vectors and values
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8025A270(Unk80259C14* pObj) {
    pObj->field_0x08 = 0;
    pObj->field_0x0C = 0;
    pObj->field_0x10 = 0;
    pObj->field_0x28 = __ptmf_null;

    for (s32 i = 0; i < 0x1F4; i++) {
        EGG::Vector3f& rVec = pObj->mpVecs[i];
        rVec.z = 0.0f;
        rVec.y = 0.0f;
        rVec.x = 0.0f;
    }

    pObj->field_0x18 = 0;
    for (s32 i = 0; i < lbl_804BDF10; i++) {
        pObj->mpFloats[i] = 0.0f;
    }
}
