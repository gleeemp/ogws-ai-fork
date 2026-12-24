#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8028BFD0.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_80201A48.h>

const char* lbl_804BE7D8 = "baseball.arc";
const char* lbl_804BE7DC = "pIBbl_00.brlyt";
const char* lbl_804BE7E0 = "pIBbl_00_in_00.brlan";
const char* lbl_804BE7E4 = "pIBbl_00_out_00.brlan";
const char* lbl_804BE7E8 = "pIBbl_00_onLED_00.brlan";
const char* lbl_804BE7EC = "pIBbl_00_offLED_00.brlan";
const char* lbl_804BE7F0 = "pIBbl_00_pIFirstBat_00.brlan";
const char* lbl_804BE7F4 = "pIBbl_00_pIBat_00.brlan";

//! Batting order of the batter
wchar_t lbl_804A88F0[8];

/**
 * @brief Argument of fn_8028BE54
 */
struct Unk8028BE54In {
    u8 pad_00[0xF6];       // at 0x0
    u8 fieldF6;            // at 0xF6
    u8 pad_F7[0x104 - 0xF7]; // at 0xF7
    s32 field104;          // at 0x104
    u8 pad_108[0x4DC - 0x108]; // at 0x108
    s32 field4DC;          // at 0x4DC
};

struct UnkPaneB7 {
    u8 pad_00[0xB7]; // at 0x0
    u8 fieldB7;      // at 0xB7
};

// Declarations of data defined in other units
extern "C" Unk80201A48Mgr* lbl_804BF730;
extern "C" s32 lbl_804BF740;

// Declarations of functions defined in this unit
extern "C" void fn_8028BD00(Unk8028C39C* pObj);
extern "C" void fn_8028BE54(Unk8028C39C* pObj, Unk8028BE54In* pArg);

// Declarations of functions defined in other units
extern "C" int fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 mask, int value);
extern "C" void fn_801C41F0(RPBsbAnmEntry* pEntry);
extern "C" void fn_801C42F0(RPBsbAnmEntry* pEntry, void* pPane);
extern "C" void fn_801C42FC(RPBsbAnmEntry* pEntry, void* pPane);
extern "C" void fn_801C43D0(Unk803C19A8* pObj, s32 index, void* pPane);
extern "C" void fn_801C43E4(Unk803C19A8* pObj, s32 index, const char* pName,
                            s32 count);
extern "C" void fn_801C446C(Unk803C19A8* pObj, s32 numEntries, s32 numPanes);
extern "C" void* fn_801C4528(Unk803C19A8* pObj, s32 index);
extern "C" RPBsbAnmEntry* fn_801C4538(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C45D4(Unk803C19A8* pObj, const char* pName,
                            const char* pLayoutName);
extern "C" s32 fn_801F93C4(s32 pMgr, s32 index);
extern "C" void* fn_802593C8(void* pObj);
extern "C" u32 fn_8025E298(u8* pObj, int index);

/**
 * @brief Constructor
 */
Unk8028C39C::Unk8028C39C()
    : mUnk2C(0.0f), mState(0), mPlayer(0), mUnk38(0), mUnk39(1) {}

/**
 * @brief Destructor
 */
Unk8028C39C::~Unk8028C39C() {}

/**
 * @brief Allocates the six entries and fifteen panes
 */
void Unk8028C39C::create() {
    fn_801C446C(this, 6, 0xF);
}

/**
 * @brief Sets up the panes of this scene
 */
void Unk8028C39C::init() {
    fn_801C45D4(this, lbl_804BE7D8, lbl_804BE7DC);

    fn_801C43E4(this, 0, lbl_804BE7E0, -1);
    fn_801C43E4(this, 1, lbl_804BE7E4, -1);
    fn_801C43E4(this, 2, lbl_804BE7E8, -1);
    fn_801C43E4(this, 3, lbl_804BE7EC, -1);
    fn_801C43E4(this, 4, lbl_804BE7F0, -1);
    fn_801C43E4(this, 5, lbl_804BE7F4, -1);

    findPanes();
}

/**
 * @brief Resets the state of this scene
 */
void Unk8028C39C::reset() {
    mState = 0;

    mpLayout->unbindAllAnmObj();

    Unk803C19A8::calc();
}

/**
 * @brief Steps the state machine of this scene
 */
int Unk8028C39C::calc() {
    fn_8028BD00(this);

    switch (mState) {
    case 0: {
        if (fn_801C4538(this, 0)->mpAnmObj->isFinished()) {
            mState++;
        }
        break;
    }
    case 1: {
        if (mUnk2C < 0.0f) {
            fn_801BFD20(this);
            mState++;
        }
        break;
    }
    case 2: {
        if (fn_801C4538(this, 1)->mpAnmObj->isFinished()) {
            fn_801BFD20(this);
            mState++;
        }
        break;
    }
    case 3: {
        break;
    }
    }

    mUnk2C -= 1.0f;

    return Unk803C19A8::calc();
}

/**
 * @brief Passes the call at 0x00 to the panes of this scene
 */
int Unk8028C39C::draw() {
    return Unk803C19A8::draw();
}

/**
 * @brief Steps the fade of this scene
 */
void Unk8028C39C::VF_0x24() {
    fn_801BFD20(this);
}

/**
 * @brief Sets up the panes of this scene
 *
 * @param pObj Scene to set up
 * @param pArg Batter to show
 * @param duration Value stored at 0x2C
 */
extern "C" void fn_8028BFD0(Unk8028C39C* pObj, Unk8028BE54In* pArg,
                            f32 duration) {
    pObj->reset();

    pObj->mUnk2C = duration;
    pObj->mState = 0;

    fn_8028BE54(pObj, pArg);

    pObj->mpLayout->unbindAllAnmObj();

    fn_801C42FC(fn_801C4538(pObj, 0), fn_801C4528(pObj, 0));

    if (pObj->mUnk39 != 0) {
        fn_801C42FC(fn_801C4538(pObj, 4), fn_801C4528(pObj, 1));
        fn_801C42FC(fn_801C4538(pObj, 4), fn_801C4528(pObj, 2));
        fn_801C42FC(fn_801C4538(pObj, 4), fn_801C4528(pObj, 3));

        fn_801C41F0(fn_801C4538(pObj, 4));
    } else {
        fn_801C42FC(fn_801C4538(pObj, 5), fn_801C4528(pObj, 1));
        fn_801C42FC(fn_801C4538(pObj, 5), fn_801C4528(pObj, 2));
        fn_801C42FC(fn_801C4538(pObj, 5), fn_801C4528(pObj, 3));

        fn_801C41F0(fn_801C4538(pObj, 5));
    }

    fn_801C41F0(fn_801C4538(pObj, 0));

    if (fn_801BFD0C(pObj) == 0) {
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

/**
 * @brief Fills the score text boxes and colors the picture
 */
extern "C" void fn_8028BE54(Unk8028C39C* pObj, Unk8028BE54In* pArg) {
    RPSysMessage* pMsg = lbl_804BF730->mpMessage;

    RPSysStringUtility::GetStringHalfSizeNumber(pArg->field4DC, lbl_804A88F0, 8,
                                                false);

    ((RPSysLytTextBox*)fn_801C4528(pObj, 9))
        ->setText(lbl_804A88F0, 0);
    ((RPSysLytTextBox*)fn_801C4528(pObj, 0xA))
        ->setText(lbl_804A88F0, 0);
    RPSysLytTextBox* pBoxB =
        (RPSysLytTextBox*)fn_801C4528(pObj, 0xB);
    pBoxB->setText((const wchar_t*)fn_802593C8(pArg), 0);

    pObj->mUnk39 = 1;
    for (s32 i = 0; i < 3; i++) {
        s32 val = fn_8025E298((u8*)pArg, i);
        RPSysLytTextBox* pBox =
            (RPSysLytTextBox*)fn_801C4528(pObj, i + 0xC);
        if (val < 0) {
            pBox->setText(L"", 0);
        } else {
            pBox->setMessage(pMsg, 0x56C2, val, 0);
            pObj->mUnk39 = 0;
        }
    }

    pObj->mPlayer = pArg->field104;
    if (pArg->fieldF6 != 0) {
        pObj->mUnk38 = 1;
        pObj->mpLayout->findPicture("P_playerColor_00")
            ->applyCpuColor();
    } else {
        pObj->mUnk38 = 0;
        pObj->mpLayout->findPicture("P_playerColor_00")
            ->applyPlayerColor(pObj->mPlayer);
    }
}

/**
 * @brief Binds the inning LEDs and score text boxes to their animations
 */
extern "C" void fn_8028BD00(Unk8028C39C* pObj) {
    UnkPaneB7* pLed;

    if (pObj->mUnk38 != 0) {
        pLed = (UnkPaneB7*)fn_801C4528(pObj, 4);
        pLed->fieldB7 &= ~1;
        return;
    }

    pLed = (UnkPaneB7*)fn_801C4528(pObj, 4);
    pLed->fieldB7 = (pLed->fieldB7 & 0xFE) | 1;

    s32 index = fn_801F93C4(lbl_804BF740, pObj->mPlayer);
    s32 chan =
        EGG_GET_INSTANCE(EGG::CoreControllerMgr)->getNthController(index)->getChannelID();

    for (s32 i = 0; i < 4; i++) {
        fn_801C42F0(fn_801C4538(pObj, 2),
                    fn_801C4528(pObj, i + 5));
        fn_801C42F0(fn_801C4538(pObj, 3),
                    fn_801C4528(pObj, i + 5));
    }

    for (s32 i = 0; i < 4; i++) {
        if (i == chan) {
            fn_801C42FC(fn_801C4538(pObj, 2),
                        fn_801C4528(pObj, i + 5));
        } else {
            fn_801C42FC(fn_801C4538(pObj, 3),
                        fn_801C4528(pObj, i + 5));
        }
    }
}

/**
 * @brief Finds the layout's panes and text boxes
 */
void Unk8028C39C::findPanes() {
    fn_801C43D0(this, 0, mpLayout->findPane("N_pI_00"));
    fn_801C43D0(this, 1, mpLayout->findPane("W_base_00"));
    fn_801C43D0(this, 2, mpLayout->findPane("N_firstBat_00"));
    fn_801C43D0(this, 3, mpLayout->findPane("N_score_00"));
    fn_801C43D0(this, 4, mpLayout->findPane("N_LED_00"));
    fn_801C43D0(this, 5, mpLayout->findPane("P_P1LED_00"));
    fn_801C43D0(this, 6, mpLayout->findPane("P_P2LED_00"));
    fn_801C43D0(this, 7, mpLayout->findPane("P_P3LED_00"));
    fn_801C43D0(this, 8, mpLayout->findPane("P_P4LED_00"));
    fn_801C43D0(this, 9, mpLayout->findTextBox("T_nBatting_00"));
    fn_801C43D0(this, 10, mpLayout->findTextBox("T_nBatting_01"));
    fn_801C43D0(this, 11, mpLayout->findTextBox("T_pName_00"));
    fn_801C43D0(this, 12, mpLayout->findTextBox("T_score_00"));
    fn_801C43D0(this, 13, mpLayout->findTextBox("T_score_01"));
    fn_801C43D0(this, 14, mpLayout->findTextBox("T_score_02"));
}
