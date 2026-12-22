// Behaviour-equivalent tier: the scene's layout rebind, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>

#include <nw4r/lyt.h>

// Object operated on by this unit (only the fields this body reaches)
struct Unk80247534 {
    char unk00[0x8 - 0x0];         // at 0x0
    RPSysLayout* mpLayout;         // at 0x8
    RPSysLytAnmObj* mpAnmObj[3];   // at 0xC
    nw4r::lyt::Pane* mpPane[2];    // at 0x18
    RPSysLytTextBox* mpTextBox[4]; // at 0x20
    u32 mState;                    // at 0x30
    s32 mNumber;                   // at 0x34
    wchar_t mText[0x80];           // at 0x38
};

extern "C" void fn_80247670(Unk80247534* pObj) {
    pObj->mState = 4;
    pObj->mpLayout->startDynAnmOut(0);
    pObj->mNumber = -1;
    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[1], pObj->mpPane[0], true);

    pObj->mpAnmObj[1]->restart();

    pObj->mNumber = 0;
    pObj->mpAnmObj[0]->restart();
}
