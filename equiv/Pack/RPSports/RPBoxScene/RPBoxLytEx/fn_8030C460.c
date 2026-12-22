// Behaviour-equivalent tier: sets the sine scale pair of the current index from two
// chained sine lookups of an angle.
#include <Pack/types_pack.h>

#include <nw4r/math.h>

extern f32 lbl_804C59AC;
extern f32 lbl_804C59B0;
extern f32 lbl_804C59B8;
extern f32 lbl_804C5990;
extern f32 lbl_804C5970; // first of a pair of scale factors
extern s8 lbl_804C4E08[];

/**
 * @brief Per-index scale pairs of the box layout
 */
struct Unk8030C4 {
    u8 pad00[0xAC]; // at 0x00
    s32 unkAC;      // at 0xAC
    u8 padB0[0x48]; // at 0xB0
    f32 unkF8[4];   // at 0xF8
    f32 unk108[4];  // at 0x108
};

/**
 * @brief Sets the sine scale of the current index
 *
 * @param pObj Object to update
 * @param angle Angle
 */
extern "C" void fn_8030C460(Unk8030C4* pObj, f32, f32 angle) {
    f32 s = nw4r::math::SinFIdx(lbl_804C59B0 * (lbl_804C59B8 * (lbl_804C59AC * angle)));
    s = nw4r::math::SinFIdx(lbl_804C59B0 * (lbl_804C59AC * s));

    const f32* pConst = &lbl_804C5970;
    s32 index = pObj->unkAC;
    f32 fv = lbl_804C4E08[index];
    f32 a = s * pConst[0];
    f32 b = s * pConst[1];

    pObj->unk108[index * 2] = fv * a;
    pObj->unk108[index * 2 + 1] = b;
    pObj->unkF8[index * 2 + 1] = lbl_804C5990;
}
