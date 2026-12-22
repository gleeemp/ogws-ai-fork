// Behaviour-equivalent tier: resets the ball state from the current object. It clears the counter at 0x2AC and the
// timer at 0x2B0, sets the floats at 0x2E4 and 0x2E8, and copies six floats of the object at 0x26C into 0x2CC..0x2E0.
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

// Extern Data
extern "C" f32 lbl_804C391C;
extern "C" f32 lbl_804BE444;

extern "C" void fn_80277CB8(Unk8026F108* pThis) {
    f32 zero = lbl_804C391C;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
    *(f32*)((u8*)pThis + 0x2E8) = lbl_804BE444;
    *(f32*)((u8*)pThis + 0x2E4) = zero;

    Unk8026E440* pObj = pThis->mpUnk26C;
    *(f32*)((u8*)pThis + 0x2CC) = pObj->mUnk08.x;
    *(f32*)((u8*)pThis + 0x2D0) = pObj->mUnk08.y;
    *(f32*)((u8*)pThis + 0x2D4) = pObj->mUnk08.z;
    *(f32*)((u8*)pThis + 0x2D8) = pObj->mUnk20.x;
    *(f32*)((u8*)pThis + 0x2DC) = pObj->mUnk20.y;
    *(f32*)((u8*)pThis + 0x2E0) = pObj->mUnk20.z;
}
