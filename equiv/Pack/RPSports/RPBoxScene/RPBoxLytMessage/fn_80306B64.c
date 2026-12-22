// Behaviour-equivalent tier: the message ramp step of one sub object. The ramp value
// drops by a fixed step and is floored at zero. While it is still positive, the sub
// object's fraction is the ramp over the halfword count; once it runs out, the fraction
// is zero and the sub object's flag is cleared.
#include <Pack/types_pack.h>

extern const f32 lbl_804BDC30;
extern const f32 lbl_804C5868;

//! Sub object, as this body touches it
struct Unk80306B64 {
    u16 m00;     // at 0x0
    f32 m04;     // at 0x4
    u16 m08;     // at 0x8
    f32 m0C;     // at 0xC
};

extern "C" void fn_80306B64(Unk80306B64* pObj) {
    const f32 zero = lbl_804C5868;

    pObj->m04 -= lbl_804BDC30;
    if (pObj->m04 < zero) {
        pObj->m04 = zero;
    }

    if (pObj->m04 > zero) {
        pObj->m0C = pObj->m04 / pObj->m08;
    } else {
        pObj->m0C = zero;
        pObj->m00 = 0;
    }
}
