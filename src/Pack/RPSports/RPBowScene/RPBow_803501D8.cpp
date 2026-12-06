#include <Pack/RPKernel/RPSysLayout.h>

extern "C" {
// Extern Functions
RPGrpScreen* fn_801CEFC4();

// Extern Data
extern u8 lbl_804C6948;
extern u8 lbl_804C6949;
extern u8 lbl_804C694A;
}

/**
 * @brief Manager of the lanes of the bowling scene
 */
struct RPBowLaneManager {
    u8 pad_0x00[0x10];              // at 0x0
    RPSysLayout* mpLayout;         // at 0x10
    u8 pad_0x14[0xB80 - 0x14];      // at 0x14
    RPSysKokeshiIcon* mpIcons[4];   // at 0xB80
    nw4r::lyt::Pane* mpPanes[4];    // at 0xB90
    s32 mUnkBA0;                   // at 0xBA0
    s32 mSlotCount;                // at 0xBA4
    s32 mRowCount;                 // at 0xBA8
};

/**
 * @brief Draws the Kokeshi icons of the lane manager
 *
 * @param pMgr Lane manager to draw
 */
extern "C" void fn_803501D8(RPBowLaneManager* pMgr) {
    pMgr->mpLayout->draw();

    for (int i = 0; i < pMgr->mRowCount; i++) {
        GXColor color = {
            lbl_804C6948, lbl_804C6949, lbl_804C694A,
            *reinterpret_cast<u8*>(reinterpret_cast<u8*>(pMgr->mpPanes[i]) + 0xB5)};
        RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), pMgr->mpPanes[i],
                                     pMgr->mpIcons[i], color);
    }
}
