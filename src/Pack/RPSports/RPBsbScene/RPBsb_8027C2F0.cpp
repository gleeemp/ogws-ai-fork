#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

// Declarations of data defined in other units
//! Pane and textbox name pool ("P_runnerOn_01" at 0x190, "T_game_00" at 0x222)
extern "C" const char lbl_8038D458[];

// Declarations of functions defined in other units
extern "C" void fn_801C43D0(Unk803C19A8* pObj, s32 index, nw4r::lyt::Pane* pPane);

/**
 * @brief Does nothing
 */
extern "C" void fn_8027C6C4() {}

/**
 * @brief Finds and registers the panes and textboxes of this layout
 */
extern "C" void fn_8027C2F0(Unk8027C2F0Obj* pThis) {
    fn_801C43D0(pThis, 7, pThis->mpLayout->findPane(lbl_8038D458 + 0x190));
    fn_801C43D0(pThis, 8, pThis->mpLayout->findPane(lbl_8038D458 + 0x19E));
    fn_801C43D0(pThis, 9, pThis->mpLayout->findPane(lbl_8038D458 + 0x1AC));
    fn_801C43D0(pThis, 0, pThis->mpLayout->findPane(lbl_8038D458 + 0x10A));
    fn_801C43D0(pThis, 1, pThis->mpLayout->findPane(lbl_8038D458 + 0x116));
    fn_801C43D0(pThis, 2, pThis->mpLayout->findPane(lbl_8038D458 + 0x122));
    fn_801C43D0(pThis, 3, pThis->mpLayout->findPane(lbl_8038D458 + 0x12E));
    fn_801C43D0(pThis, 4, pThis->mpLayout->findPane(lbl_8038D458 + 0x13A));
    fn_801C43D0(pThis, 5, pThis->mpLayout->findPane(lbl_8038D458 + 0x146));
    fn_801C43D0(pThis, 6, pThis->mpLayout->findPane(lbl_8038D458 + 0x152));
    fn_801C43D0(pThis, 0x10, pThis->mpLayout->findPane(lbl_8038D458 + 0x1EC));
    fn_801C43D0(pThis, 0x11, pThis->mpLayout->findPane(lbl_8038D458 + 0x1F7));
    fn_801C43D0(pThis, 0xA, pThis->mpLayout->findPane(lbl_8038D458 + 0x202));
    fn_801C43D0(pThis, 0xB, pThis->mpLayout->findPane(lbl_8038D458 + 0x20B));
    fn_801C43D0(pThis, 0xC, pThis->mpLayout->findTextBox(lbl_8038D458 + 0x214));
    fn_801C43D0(pThis, 0xD, pThis->mpLayout->findTextBox(lbl_8038D458 + 0x21B));
    fn_801C43D0(pThis, 0xE, pThis->mpLayout->findPane(lbl_8038D458 + 0x202));
    fn_801C43D0(pThis, 0xF, pThis->mpLayout->findPane(lbl_8038D458 + 0x20B));
    fn_801C43D0(pThis, 0x12, pThis->mpLayout->findTextBox(lbl_8038D458 + 0x222));
}

/**
 * @brief Creates the runner icons of this layout
 *
 * @param pThis Layout
 */
extern "C" void fn_8027C53C(Unk8027C2F0Obj* pThis) {
    RPSysMiddleDB* pMiddleDB = lbl_804BF730->mpUnk90->mpMiddleDB;
    RPSysKokeshiGenInfo info;

    info.SetIconWidth(0x80);
    info.SetIconHeight(0x80);
    info.SetIconMipMap(true);
    info.SetIconBGType(RFLIconBG_Direct);
    info.SetIconBGColor(EGG::DrawGX::BLACK);
    info.SetIconEdgeWidth(3);
    info.SetIconView(RPSysKokeshiManager::IconView_Front);
    info.SetIconEdge(true);

    for (int i = 0; i < 2; i++) {
        if (pThis->unk48[i] == 0) {
            info.SetPlayerNo(i);
            info.SetGenType(RPSysKokeshiManager::GenType_Player);
            info.SetIconEdgeColor(EGG::DrawGX::BLACK);
        } else {
            pMiddleDB->SetCurrentIndex(pThis->unk40[i]);

            RPSysKokeshiLocation location;

            location.SetDataSource(RFLDataSource_Middle);
            location.SetMiddleDB(pMiddleDB);
            info.SetGenType(RPSysKokeshiManager::GenType_Friend);
            info.SetLocation(location);
            info.SetIconEdgeColor(EGG::DrawGX::BLACK);
        }

        pThis->mpIcons[i] = new RPSysKokeshiIcon(&info);
    }
}
