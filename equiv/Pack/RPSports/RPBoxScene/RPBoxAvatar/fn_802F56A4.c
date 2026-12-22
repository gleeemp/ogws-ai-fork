// Behaviour-equivalent C for fn_802F56A4 (unit Pack/RPSports/RPBoxScene/RPBoxAvatar).
//
// Advances the small polymorphic object of this unit by @p fps frames: the value
// at 0x4 grows by fps * lbl_804BDC30 (one frame) and is then corrected by the
// object's state word at 0x0:
//   0: clamped to [lbl_804C536C, lbl_804C5368] (0 .. 1);
//   1: wrapped back down into that range by whole steps of the upper bound,
//      then up by whole steps of it.

typedef unsigned short u16;
typedef unsigned long u32;
typedef float f32;

struct Obj {
    s32 mState;   // at 0x0
    f32 mValue;   // at 0x4
    void* mpVtbl; // at 0x8
};

extern f32 lbl_804BDC30;
extern f32 lbl_804C5368;
extern f32 lbl_804C536C;

extern "C" void fn_802F56A4(struct Obj* pObj, f32 fps) {
    f32 value = fps * lbl_804BDC30 + pObj->mValue;

    pObj->mValue = value;

    switch (pObj->mState) {
    case 0:
        if (value > lbl_804C5368) {
            pObj->mValue = lbl_804C5368;
        } else if (value < lbl_804C536C) {
            pObj->mValue = lbl_804C536C;
        }
        break;
    case 1:
        while (pObj->mValue > lbl_804C5368) {
            pObj->mValue -= lbl_804C5368;
        }
        while (pObj->mValue < lbl_804C536C) {
            pObj->mValue += lbl_804C5368;
        }
        break;
    }
}
