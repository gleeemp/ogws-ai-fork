// Behaviour-equivalent tier: resets the range board's line state for the next pitch
// state, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>

// The object at the board's 0x138: an RPUtl object node (vtable, links, key and
// state, 0x14 bytes) whose derived state this function resets.
struct RPBsbLineState {
    char unk0[0x18 - 0x0];   // at 0x0
    s32 mUnk18;             // at 0x18
    s32 mUnk1C;             // at 0x1C
    s32 mUnk20;             // at 0x20
    char unk24[0x28 - 0x24]; // at 0x24
    u8 mUnk28;              // at 0x28
    char unk29[0x2C - 0x29]; // at 0x29
    f32 mUnk2C;             // at 0x2C
    f32 mUnk30;             // at 0x30
};

extern "C" void fn_80278AF4(void* pObj, s32 arg);
extern "C" void fn_801BFD48(void* pNode, u32 key, void* pAfter);

extern "C" f32 lbl_804C3838;
extern "C" f32 lbl_804C383C;
extern "C" f32 lbl_804C3840;
extern "C" s32 lbl_804BE330;

extern "C" void fn_80272428(RPBsbRangeBoard* pObj) {
    pObj->mUnkF8 = lbl_804C3838;
    pObj->mUnkFC = 0;
    fn_80278AF4(pObj->mpUnk108, 3);
    pObj->mpUnk12C[1]->mpUnk14 = pObj->mpUnk128;

    bool isPitchState = pObj->mpUnk100->mUnk10 == 0 && pObj->mpUnk100->mUnk14 == 0;
    bool flagF5 = pObj->mpUnk120->mUnkF5 != 0;
    RPBsbLineState* pLine = (RPBsbLineState*)pObj->mpUnk138;

    fn_801BFD48(pLine, 0x4000, NULL);
    pLine->mUnk18 = 0;
    pLine->mUnk1C = flagF5 ? 2 : 0;
    pLine->mUnk20 = isPitchState ? (flagF5 ? 3 : 1) : -1;
    pLine->mUnk28 = 0;
    pLine->mUnk2C = lbl_804C3838;

    if (isPitchState) {
        pLine->mUnk30 = lbl_804C3840 * (lbl_804C383C * (f32)lbl_804BE330);
    } else {
        pLine->mUnk30 = lbl_804C383C * (f32)lbl_804BE330;
    }
}
