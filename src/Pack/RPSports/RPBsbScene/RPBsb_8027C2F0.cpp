#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026FED0.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPUtility/RPUtlVec3.h>

//! Files no code reads
static const char* const sUnusedFiles[] = {
    "vsBaseball_00.brlmc",
    "vsBaseball_00.brlpa",
};

const char* lbl_804BE540 = "baseball.arc";
const char* lbl_804BE544 = "bblVsGame_00.brlyt";
//! No code reads it
static const char* const sUnusedAnm = "bblVsGame_00.brlan";
const char* lbl_804BE548 = "bblVsGame_00_onRunner_00.brlan";
const char* lbl_804BE54C = "bblVsGame_00_changeScore_00.brlan";
const char* lbl_804BE550 = "bblVsGame_00_offOnLamp_00.brlan";
const char* lbl_804BE554 = "bblVsGame_00_posSBO_00.brlan";
const char* lbl_804BE558 = "bblVsGame_00_onLamp_00.brlan";

//! Names of the panes; no code reads them
static const char* const sPaneNames[] = {
    "N_score_00",
    "N_bso_00",
    "P_ballOn_00",
    "P_ballOn_01",
    "P_ballOn_02",
    "P_ballOn_03",
    "P_ballOn_04",
    "P_ballOn_05",
    "P_ballOn_06",
    "P_strikeOn_00",
    "P_strikeOn_01",
    "P_outOn_00",
    "P_outOn_01",
    "P_runnerOn_01",
    "P_runnerOn_02",
    "P_runnerOn_03",
    "T_playerL_00",
    "T_playerR_00",
    "T_scoreL_00",
    "T_scoreR_00",
    "P_arrow_00",
    "P_arrow_01",
    "N_3DL_00",
    "N_3DR_00",
    "T_L_00",
    "T_R_00",
    "T_game_00",
    "T_sbo_00",
    "T_sbo_01",
    "T_sbo_02",
    "N_b_00",
    "N_S_00",
};

// Static vectors of the unit; no code reads them
static RPUtlVec3 sVec8764(-290.0f, 150.0f, 0.0f);
static RPUtlVec3 sVec877C(130.0f, 147.0f, 0.0f);

//! Debug switches of the ball, strike and out names
u8 lbl_804BF828;
u8 lbl_804BF829;
u8 lbl_804BF82A;
u8 lbl_804BF82B;
u8 lbl_804BF82C;

// Declarations of data defined in other units
extern u8 lbl_804BF615;
extern s32 lbl_804BDC0C;
extern RPSysLayout* lbl_804BF740;
extern "C" void* lbl_804BF818;

// Declarations of functions defined in this unit
extern "C" void fn_8027C53C(Unk8027C2F0Obj* pThis);

// Declarations of functions defined in other units
extern "C" void fn_801AF40C(void);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801C40D4(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C413C(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C41F0(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C42A4(Unk8027B9C0Entry* pEntry, nw4r::lyt::Pane* pPane);
extern "C" void fn_801C42B0(Unk8027B9C0Entry* pEntry, const char* pName);
extern "C" void fn_801C4384(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C43B0(Unk803C19A8* pObj, s32 index, u8 enable);
extern "C" void fn_801C43D0(Unk803C19A8* pObj, s32 index,
                            nw4r::lyt::Pane* pPane);
extern "C" Unk8027B9C0Entry* fn_801C43E4(Unk803C19A8* pObj, s32 index,
                                         const char* pName, s32 count);
extern "C" void fn_801C446C(Unk803C19A8* pObj, s32 numEntries, s32 numPanes);
extern "C" RPSysLytTextBox* fn_801C4528(Unk803C19A8* pObj, s32 index);
extern "C" Unk8027B9C0Entry* fn_801C4538(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C45D4(Unk803C19A8* pObj, const char* pName,
                            const char* pLayoutName);
extern "C" void fn_801F9390(RPSysLayout* pLayout, int value);
extern "C" RPSysMessage* fn_8027402C(void* pObj);

/**
 * @brief Draws the two players' icons in white
 *
 * @param pObj Layout
 */
static inline void DrawIcons(Unk8027C2F0Obj* pObj) {
    GXColor color = {255, 255, 255, 255};

    RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                 fn_801C4528(pObj, 0xA), pObj->mpIcons[0],
                                 color);
    RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                 fn_801C4528(pObj, 0xB), pObj->mpIcons[1],
                                 color);
}

/**
 * @brief Constructor
 */
Unk8027C2F0Obj::Unk8027C2F0Obj()
    : mUnk2C(0.0f), unk34(0), unk38(0), unk3C(0) {
    for (int i = 0; i < 2; i++) {
        unk40[i] = 0;
        unk48[i] = 0;
    }
}

/**
 * @brief Destructor
 */
Unk8027C2F0Obj::~Unk8027C2F0Obj() {}

/**
 * @brief Sets up the scene of this unit
 */
void Unk8027C2F0Obj::create() {
    fn_801C446C(this, 0x10, 0x15);

    fn_8027C53C(this);
}

/**
 * @brief Sets up the panes of this scene
 */
void Unk8027C2F0Obj::init() {
    fn_801C45D4(this, lbl_804BE540, lbl_804BE544);

    fn_801C43E4(this, 0, lbl_804BE548, -1);
    fn_801C43E4(this, 1, lbl_804BE548, -1);
    fn_801C43E4(this, 2, lbl_804BE548, -1);

    for (s32 i = 0; i < 7; i++) {
        fn_801C43E4(this, i + 3, lbl_804BE558, -1);
    }

    fn_801C43E4(this, 0xC, lbl_804BE54C, -1);
    fn_801C43E4(this, 0xD, lbl_804BE54C, -1);

    fn_801C43E4(this, 0xA, lbl_804BE550, -1);
    fn_801C43E4(this, 0xB, lbl_804BE550, -1);

    fn_801C43E4(this, 0xF, lbl_804BE554, -1);

    findPanes();

    for (s32 i = 0; i < 2; i++) {
        mpIcons[i]->LoadResource(NULL);
    }
}

/**
 * @brief Sets up the layout, animation bindings and text boxes of this scene
 */
void Unk8027C2F0Obj::reset() {
    RPSysLytTextBox* pTextBox;
    RPSysMessage* pMsg1;
    RPSysMessage* pMsg2;
    wchar_t buf1[0x20];
    wchar_t buf2[0x20];

    unk34 = 0;
    unk38 = 0;
    unk3C = 0;

    mpLayout->unbindAllAnmObj();

    pTextBox = fn_801C4528(this, 7);
    fn_801C42A4(fn_801C4538(this, 0), pTextBox);
    pTextBox = fn_801C4528(this, 8);
    fn_801C42A4(fn_801C4538(this, 1), pTextBox);
    pTextBox = fn_801C4528(this, 9);
    fn_801C42A4(fn_801C4538(this, 2), pTextBox);

    fn_801C42B0(fn_801C4538(this, 0xF), "N_b_00");
    fn_801C42B0(fn_801C4538(this, 0xF), "N_S_00");

    if (lbl_804BF828 != 0) {
        if (lbl_804BF829 != 0) {
            fn_801C413C(fn_801C4538(this, 0xF));
        } else {
            fn_801C40D4(fn_801C4538(this, 0xF));
        }
    } else {
        if (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion() ==
            RPSysProjectLocal::ERegion_NTSC_J) {
            fn_801C40D4(fn_801C4538(this, 0xF));
        } else {
            fn_801C413C(fn_801C4538(this, 0xF));
        }
    }

    if (lbl_804BF82A != 0) {
        Unk8027B9C0Entry* pEntry = fn_801C4538(this, 0xF);
        pEntry->mpAnmObj->mFrameCtrl.mUpdateRate = 0.0f;
    }

    if (lbl_804BF82B != 0) {
        Unk8027B9C0Entry* pEntry = fn_801C4538(this, 0xF);
        pEntry->mpAnmObj->mFrameCtrl.mIsEnabled = 0;
    }

    if (lbl_804BF82C != 0) {
        Unk8027B9C0Entry* pEntry = fn_801C4538(this, 0xF);
        pEntry->mpAnmObj->mFrameCtrl.mFrame = 20.0f;
    }

    for (s32 i = 0; i < 7; i++) {
        pTextBox = fn_801C4528(this, i);
        fn_801C42A4(fn_801C4538(this, i + 3), pTextBox);
    }

    pTextBox = fn_801C4528(this, 0x10);
    fn_801C42A4(fn_801C4538(this, 0xA), pTextBox);
    pTextBox = fn_801C4528(this, 0x11);
    fn_801C42A4(fn_801C4538(this, 0xB), pTextBox);
    pTextBox = fn_801C4528(this, 0xE);
    fn_801C42A4(fn_801C4538(this, 0xC), pTextBox);
    pTextBox = fn_801C4528(this, 0xF);
    fn_801C42A4(fn_801C4538(this, 0xD), pTextBox);
    pTextBox = fn_801C4528(this, 0xC);
    fn_801C42A4(fn_801C4538(this, 0xC), pTextBox);
    pTextBox = fn_801C4528(this, 0xD);
    fn_801C42A4(fn_801C4538(this, 0xD), pTextBox);

    for (s32 i = 0; i < 7; i++) {
        fn_801C43B0(this, i, 0);
    }

    fn_8027402C(lbl_804BF818);
    RPSysStringUtility::GetStringHalfSizeNumber(0, buf1, 0x20, 0);
    fn_801C4528(this, 0xC)->setText(buf1, 0);

    fn_8027402C(lbl_804BF818);
    RPSysStringUtility::GetStringHalfSizeNumber(0, buf2, 0x20, 0);
    fn_801C4528(this, 0xD)->setText(buf2, 0);

    pMsg1 = fn_8027402C(lbl_804BF818);

    fn_801C4528(this, 0x12)->setMessage(pMsg1, 0x5690, 0, 0);

    pMsg2 = fn_8027402C(lbl_804BF818);

    mpLayout->findTextBox("T_sbo_00")
        ->setMessage(pMsg2, 0x56B0, 0, 0);
    mpLayout->findTextBox("T_sbo_01")
        ->setMessage(pMsg2, 0x56B0, 1, 0);
    mpLayout->findTextBox("T_sbo_02")
        ->setMessage(pMsg2, 0x56B1, 2, 0);

    flags[0] = 0;
    flags[1] = 0;
    flags[2] = 0;

    Unk803C19A8::calc();
}

/**
 * @brief Initializes the scene of this unit
 *
 * @return Always 0
 */
int Unk8027C2F0Obj::calc() {
    Unk803C19A8::calc();

    return 0;
}

/**
 * @brief Draws the icons of this object
 *
 * @return Always 0
 */
int Unk8027C2F0Obj::draw() {
    if (lbl_804A4830.mUnk14 == lbl_804BF615 && lbl_804BDC0C == 5 &&
        mpLayout != NULL) {
        mpLayout->draw();

        RPSysLayout* pLayout = lbl_804BF740;

        fn_801F9390(pLayout, 0);
        fn_801F9390(pLayout, 1);

        DrawIcons(this);

        fn_801AF40C();
    }

    return 0;
}

/**
 * @brief Releases the layout
 */
void Unk8027C2F0Obj::VF_0x24() {
    fn_801BFD20(this);
}

/**
 * @brief Stores a value in one of the layout's arrays
 */
extern "C" void fn_8027CBC4(Unk8027C2F0Obj* pObj, int idx, s32 value) {
    pObj->unk40[idx] = value;
}

/**
 * @brief Stores a value in one of the layout's arrays
 */
extern "C" void fn_8027CBB4(Unk8027C2F0Obj* pObj, int idx, s32 value) {
    pObj->unk48[idx] = value;
}

/**
 * @brief Starts the layout's dynamic animation in
 */
extern "C" void fn_8027CBA8(Unk8027C2F0Obj* pObj) {
    pObj->mpLayout->startDynAnmIn(0);
}

/**
 * @brief Starts the layout's dynamic animation out
 */
extern "C" void fn_8027CB9C(Unk8027C2F0Obj* pObj) {
    pObj->mpLayout->startDynAnmOut(0);
}

/**
 * @brief Enables a layout entry with an offset
 */
extern "C" void fn_8027CB74(Unk8027C2F0Obj* pObj, int idx) {
    fn_801C41F0(fn_801C4538(pObj, idx + 0xC));
}

/**
 * @brief Forwards a layout entry lookup with an offset
 */
extern "C" void fn_8027CB6C(Unk8027C2F0Obj* pObj, int idx) {
    fn_801C4384(pObj, idx + 0xC);
}

/**
 * @brief Sets the message of the layout box (unfinished)
 */
extern "C" void fn_8027CA88(Unk8027C2F0Obj* pObj, int type) {
    RPSysMessage* pMsg = fn_8027402C(lbl_804BF818);
    RPSysLytTextBox* pBox = fn_801C4528(pObj, 18);

    switch (type) {
    case 1:
        pBox->setMessage(pMsg, 0x5690, 0, 0);
        break;
    case 2:
        pBox->setMessage(pMsg, 0x5690, 1, 0);
        break;
    case 3:
        pBox->setMessage(pMsg, 0x5690, 2, 0);
        break;
    default:
        pBox->setMessage(pMsg, 0x5690, 2, 0);
        break;
    }
}

/**
 * @brief Sets the text of the layout box (unfinished)
 */
extern "C" void fn_8027C9F8(Unk8027C2F0Obj* pObj, int type, s32 value) {
    wchar_t buf[0x20];

    fn_8027402C(lbl_804BF818);
    RPSysStringUtility::GetStringHalfSizeNumber(value, buf, 0x20, 0);
    RPSysLytTextBox* pTextBox;
    if (type == 0) {
        pTextBox = fn_801C4528(pObj, 12);
    } else {
        pTextBox = fn_801C4528(pObj, 13);
    }
    pTextBox->setText(buf, 0);
}

/**
 * @brief Swaps the visibility of two layout entries
 */
extern "C" void fn_8027C98C(Unk8027C2F0Obj* pObj, int swap) {
    if (swap == 0) {
        fn_801C40D4(fn_801C4538(pObj, 10));
        fn_801C413C(fn_801C4538(pObj, 11));
    } else {
        fn_801C40D4(fn_801C4538(pObj, 11));
        fn_801C413C(fn_801C4538(pObj, 10));
    }
}

/**
 * @brief Sets the visible entries (two of them, offset entries)
 */
extern "C" void fn_8027C8E8(Unk8027C2F0Obj* pObj, int num) {
    if (num > 0 && num < 3 && pObj->unk34 < num) {
        fn_801C41F0(fn_801C4538(pObj, num + 5));
    }

    for (int i = 0; i < 2; i++) {
        if (i < num) {
            fn_801C43B0(pObj, i + 3, 1);
        } else {
            fn_801C43B0(pObj, i + 3, 0);
        }
    }

    pObj->unk34 = num;
}

/**
 * @brief Sets the visible entries (three of them)
 */
extern "C" void fn_8027C844(Unk8027C2F0Obj* pObj, int num) {
    if (num > 0 && num < 4 && pObj->unk38 < num) {
        fn_801C41F0(fn_801C4538(pObj, num + 2));
    }

    for (int i = 0; i < 3; i++) {
        if (i < num) {
            fn_801C43B0(pObj, i, 1);
        } else {
            fn_801C43B0(pObj, i, 0);
        }
    }

    pObj->unk38 = num;
}

/**
 * @brief Sets the visible entries (two of them)
 */
extern "C" void fn_8027C7A0(Unk8027C2F0Obj* pObj, int num) {
    if (num > 0 && num < 3 && pObj->unk3C < num) {
        fn_801C41F0(fn_801C4538(pObj, num + 7));
    }

    for (int i = 0; i < 2; i++) {
        if (i < num) {
            fn_801C43B0(pObj, i + 5, 1);
        } else {
            fn_801C43B0(pObj, i + 5, 0);
        }
    }

    pObj->unk3C = num;
}

/**
 * @brief Enables the layout entry of the specified index
 */
extern "C" void fn_8027C75C(Unk8027C2F0Obj* pObj, int idx) {
    if (pObj->flags[idx] == 0) {
        fn_801C41F0(fn_801C4538(pObj, idx));
        pObj->flags[idx] = 1;
    }
}

/**
 * @brief Resets the layout entries of the specified index
 */
extern "C" void fn_8027C6C8(Unk8027C2F0Obj* pObj, int idx) {
    Unk8027B9C0Entry* pEntry = fn_801C4538(pObj, idx);

    pEntry->mpAnmObj->mFrameCtrl.restart();

    fn_801C4538(pObj, idx)->mpAnmObj->mFrameCtrl.stop();
    pObj->flags[idx] = 0;
}

/**
 * @brief Does nothing
 */
void Unk8027C2F0Obj::VF_0x2C() {}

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

/**
 * @brief Finds and registers the panes and textboxes of this layout
 */
void Unk8027C2F0Obj::findPanes() {
    fn_801C43D0(this, 7, mpLayout->findPane("P_runnerOn_01"));
    fn_801C43D0(this, 8, mpLayout->findPane("P_runnerOn_02"));
    fn_801C43D0(this, 9, mpLayout->findPane("P_runnerOn_03"));
    fn_801C43D0(this, 0, mpLayout->findPane("P_ballOn_00"));
    fn_801C43D0(this, 1, mpLayout->findPane("P_ballOn_01"));
    fn_801C43D0(this, 2, mpLayout->findPane("P_ballOn_02"));
    fn_801C43D0(this, 3, mpLayout->findPane("P_ballOn_03"));
    fn_801C43D0(this, 4, mpLayout->findPane("P_ballOn_04"));
    fn_801C43D0(this, 5, mpLayout->findPane("P_ballOn_05"));
    fn_801C43D0(this, 6, mpLayout->findPane("P_ballOn_06"));
    fn_801C43D0(this, 0x10, mpLayout->findPane("P_arrow_00"));
    fn_801C43D0(this, 0x11, mpLayout->findPane("P_arrow_01"));
    fn_801C43D0(this, 0xA, mpLayout->findPane("N_3DL_00"));
    fn_801C43D0(this, 0xB, mpLayout->findPane("N_3DR_00"));
    fn_801C43D0(this, 0xC, mpLayout->findTextBox("T_L_00"));
    fn_801C43D0(this, 0xD, mpLayout->findTextBox("T_R_00"));
    fn_801C43D0(this, 0xE, mpLayout->findPane("N_3DL_00"));
    fn_801C43D0(this, 0xF, mpLayout->findPane("N_3DR_00"));
    fn_801C43D0(this, 0x12, mpLayout->findTextBox("T_game_00"));
}
