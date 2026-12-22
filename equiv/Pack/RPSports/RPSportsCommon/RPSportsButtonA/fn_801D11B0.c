// Behaviour-equivalent tier: resets one layout button to its idle state. The layout's animation
// bindings are cleared, the button's second animation object is bound to its pane and set up,
// and the state, step and controller fields are zeroed.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>

// Extern Functions
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(void* pAnmObj, void* pPane,
                                                                              bool recursive);

// Extern Data
extern u8 lbl_80383ED0[];
extern f32 lbl_804C1D10;
extern f32 lbl_804C1D14;

/**
 * @brief Animation object, as seen by this unit
 */
struct UnkAnmObj {
    u8 pad_00[0x4];  // at 0x0
    u8 unk04;        // at 0x4
    u8 unk05;        // at 0x5
    u16 unk06;       // at 0x6
    s16 unk08;       // at 0x8
    u8 pad_0A[0x6];  // at 0xA
    f32 unk10;       // at 0x10
    f32 unk14;       // at 0x14
};

/**
 * @brief Resets the button's animation state
 */
extern "C" void fn_801D11B0(UnkButton* pButton) {
    pButton->mState = 0;
    unbindAllAnmObj__11RPSysLayoutFv(pButton->mpLayout);

    void* pPane = findPane__11RPSysLayoutFPCc(pButton->mpLayout, (const char*)(lbl_80383ED0 + 0xD1));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(pButton->mAnm[1], pPane, true);

    UnkAnmObj* pAnm = reinterpret_cast<UnkAnmObj*>(pButton->mAnm[1]);
    pAnm->unk14 = lbl_804C1D10;
    pAnm->unk14 = (f32)pAnm->unk08;
    pAnm->unk05 = 0;
    pAnm->unk06 = 1;
    pAnm->unk10 = lbl_804C1D14;
    pAnm->unk04 = 0;
    pAnm->unk06 = 0;

    pButton->mStep = 0;
    pButton->mController = 0;
}
