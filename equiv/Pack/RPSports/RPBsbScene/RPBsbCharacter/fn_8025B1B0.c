// Behaviour-equivalent tier: clamps a contact angle and a length scale, turns
// them into a swing amount and, while the debug flag and the target's flag are
// set, writes the whole part and a fixed fraction of the amount onto the target
// and onto the object behind its 0x54 pointer.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>

// TODO(fork): placeholder type for the record at 0x54; its 0x8 pointer is the
// object the swing amount is written to.
struct Unk8025C54 {
    u8 unk0[0x8]; // at 0x0
    void* unk8;   // at 0x8
};

// TODO(fork): placeholder type for that pointer's target, named by its offsets.
struct Unk8025B1B0Target {
    u8 unk0[0xB0]; // at 0x0
    f32 unkB0;     // at 0xb0
    f32 unkB4;     // at 0xb4
};

extern f32 lbl_804BF7A0;
extern f32 lbl_804BDF60;
extern f32 lbl_804BE0B4;
extern f32 lbl_804BE0B8;
extern f32 lbl_804BE0BC;
extern u8 lbl_804BDF5C;
extern f32 lbl_804C3430;
extern f32 lbl_804C344C;
extern f32 lbl_804C3450;
extern f32 lbl_804C345C;
extern f32 lbl_804C3460;
extern f32 lbl_804C3464;

extern "C" void fn_8025B1B0(Unk803C591C* pObj, f32 f1, f32 f2) {
    Unk8025C54* pSub = (Unk8025C54*)pObj->mpUnk54;

    // The angle is clamped to [2, 3] first, then scaled by a factor that
    // depends on the length: 5 below 0.9, 2.5 above it.
    f32 maxAngle = lbl_804C345C;
    if (f2 > maxAngle) {
        f2 = maxAngle;
    } else if (f2 < lbl_804C3450) {
        f2 = lbl_804C3450;
    }

    f32 scale;
    if (f1 < lbl_804C3460) {
        scale = lbl_804BDF60;
    } else {
        scale = lbl_804BE0B4;
    }

    f32 value = (f2 - lbl_804C3450) * scale;

    // Below 0.4 the length scales the value and 0 is the floor; above it 1 is.
    if (f1 < lbl_804C3464) {
        value *= f1;
        if (value < lbl_804C3430) {
            value = lbl_804C3430;
        }
    } else if (value < lbl_804C344C) {
        value = lbl_804C344C;
    }

    if (lbl_804BDF5C != 0 && pObj->mUnk283 != 0) {
        f32 whole = (f32)(s32)value;
        f32 rest = whole - lbl_804C344C;
        if (rest < lbl_804C3430) {
            rest = lbl_804C3430;
        }

        Unk8025B1B0Target* pTarget = (Unk8025B1B0Target*)pSub->unk8;
        f32 v274 = lbl_804BE0B8 * lbl_804BF7A0;
        f32 vB4 = lbl_804BE0BC * lbl_804BF7A0;

        pObj->mUnk270 = whole;
        pObj->mUnk274 = v274;
        pTarget->unkB0 = rest;
        pTarget->unkB4 = vB4;
    }
}
