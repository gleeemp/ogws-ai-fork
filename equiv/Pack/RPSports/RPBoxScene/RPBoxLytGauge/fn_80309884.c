// Behaviour-equivalent tier: the boxing HUD's gauge-mode binding, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>

// Extern Data
extern const f32 lbl_804C5908;

// Object operated on by this function (layout of the unit's own struct)
struct Unk8030A198 {
    char unk00[0x4];             // at 0x00
    RPSysLayout* unk04;          // at 0x04
    RPSysLytAnmObj** unk08;      // at 0x08
    nw4r::lyt::Pane** unk0C;     // at 0x0C
    RPSysLytTextBox** unk10;     // at 0x10
    u8 unk14;                    // at 0x14
    char unk15[0x18 - 0x15];     // at 0x15
    s32 unk18;                   // at 0x18
    RPSysKokeshiIcon* unk1C;     // at 0x1C
    RPSysKokeshiIcon* unk20;     // at 0x20
    s32 unk24;                   // at 0x24
    u8 unk28;                    // at 0x28
    char unk29;                  // at 0x29
    u16 unk2A;                   // at 0x2A
    u16 unk2C;                   // at 0x2C
    u16 unk2E;                   // at 0x2E
    f32 unk30;                   // at 0x30
};

// Argument: the object the animation objects belong to
struct Unk80309884Arg {
    u8 pad00[0x30];              // at 0x00
    RPSysKokeshiIcon* unk30;     // at 0x30
    RPSysKokeshiIcon* unk34;     // at 0x34
    const wchar_t* unk38[2];     // at 0x38
    u8 pad40[0x4];               // at 0x40
    s32 unk44;                   // at 0x44
};

/**
 * @brief Binds one of the two animation objects of the mode to a pane
 *
 * @param pObj Object to update
 * @param pArg Object the animation objects belong to
 */
extern "C" void fn_80309884(Unk8030A198* pObj, Unk80309884Arg* pArg) {
    pObj->unk1C = pArg->unk30;
    pObj->unk20 = pArg->unk34;

    // Mode 2 resets the first animation object, every other mode the second.
    s32 index = (pArg->unk44 == 2) ? 11 : 10;

    pObj->unk18 = 0;
    pObj->unk04->unbindAnmObj(pObj->unk08[index]);

    pObj->unk08[index]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pObj->unk08[index]->setFrame(lbl_804C5908);
    pObj->unk08[index]->stop();

    RPSysLayout::bindAnmObjToPane(pObj->unk08[index], pObj->unk0C[9], true);

    for (u8 i = 0; i < 2; i++) {
        pObj->unk10[i]->setText(pArg->unk38[i], 0);
    }
}
