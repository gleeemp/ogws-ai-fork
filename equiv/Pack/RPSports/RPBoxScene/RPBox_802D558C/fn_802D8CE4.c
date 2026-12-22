// Behaviour-equivalent tier: the scene box's blend-state step (state change bookkeeping, then a
// clamped ramp toward 0 or 1 and a derived curve value). Clean C for one function of
// RPBox_802D558C; not a match, not linked.
#include <Pack/types_pack.h>

extern "C" f32 lbl_804BDC2C;
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E14;
extern "C" f32 lbl_804C4E18;

struct BoxBlend {
    u8 pad00[0x24];        // at 0x00
    s32 state;             // at 0x24  current state (0 = fading out, 1 = fading in)
    s32 request;           // at 0x28  pending state request, -1 when none
    s32 lastState;         // at 0x2C  state as of the previous step
    s32 stateBefore;       // at 0x30  lastState at the moment the state last changed
    f32 time;              // at 0x34  frames since the state last changed
    f32 timePrev;          // at 0x38  time as of the start of this step
    s32 frames;            // at 0x3C
    u8 pad40[0x44 - 0x40]; // at 0x40
    u32 flags;             // at 0x44  low two bits forced to 0b10
    f32 rate;              // at 0x48
    f32 blend;             // at 0x4C  0..1 ramp
    f32 curve;             // at 0x50
};

extern "C" void fn_802D8CE4(BoxBlend* pObj) {
    f32 step = lbl_804BDC2C * lbl_804BDC30;

    pObj->flags = (pObj->flags & ~0x3u) | 0x2;
    pObj->timePrev = pObj->time;

    if (pObj->request != -1) {
        if (pObj->request != pObj->state) {
            pObj->lastState = pObj->state;
            pObj->state = pObj->request;
        }
        pObj->request = -1;
    }

    if (pObj->state != pObj->lastState) {
        pObj->stateBefore = pObj->lastState;
        pObj->timePrev = 0.0f;
        pObj->time = 0.0f;
        pObj->frames = 0;
    } else {
        pObj->time += 1.0f;
    }
    pObj->lastState = pObj->state;

    switch (pObj->state) {
    case 0:
        pObj->blend = pObj->blend - pObj->rate * step;
        if (pObj->blend <= 0.0f) {
            pObj->blend = lbl_804C4E10;
        }
        pObj->curve = -(pObj->blend - lbl_804C4E18) * pObj->blend;
        break;
    case 1:
        pObj->blend = pObj->blend + pObj->rate * step;
        if (pObj->blend >= 1.0f) {
            pObj->blend = lbl_804C4E14;
        }
        pObj->curve = pObj->blend * pObj->blend;
        break;
    default:
        break;
    }
}
