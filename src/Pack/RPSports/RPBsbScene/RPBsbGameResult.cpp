#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGameResult.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>

const char* lbl_804BE7A0 = "baseball.arc";
const char* lbl_804BE7A4 = "bblBatting_00.brlyt";
const char* lbl_804BE7A8 = "bblBatting_00_countDown_00.brlan";
const char* lbl_804BE7AC = "bblBatting_00_hit_00.brlan";
const char* lbl_804BE7B0 = "bblBatting_00_inoutHit_00.brlan";
const char* lbl_804BE7B4 = "bblBatting_00_inoutCombo_00.brlan";
const char* lbl_804BE7B8 = "bblBatting_00_Combo_00.brlan";

//! Names of the panes; no code reads them
static const char* const sPaneNames[] = {
    "P_3ballOn_00",
    "P_3ballOn_01",
    "P_3ballOn_02",
    "P_3ballHit_00",
    "P_3ballHit_01",
    "P_3ballHit_02",
    "P_10ballOn_00",
    "P_10ballOn_01",
    "P_10ballOn_02",
    "P_10ballOn_03",
    "P_10ballOn_04",
    "P_10ballOn_05",
    "P_10ballOn_06",
    "P_10ballOn_07",
    "P_10ballOn_08",
    "P_10ballOn_09",
    "P_10ballHit_00",
    "P_10ballHit_01",
    "P_10ballHit_02",
    "P_10ballHit_03",
    "P_10ballHit_04",
    "P_10ballHit_05",
    "P_10ballHit_06",
    "P_10ballHit_07",
    "P_10ballHit_08",
    "P_10ballHit_09",
    "N_3ballWindow_00",
    "N_10ballWindow_00",
};

// Declarations of data defined in other units
extern "C" void* lbl_804BF818;

// Declarations of functions defined in other units
extern "C" int fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 mask, int value);
extern "C" void fn_801C4188(RPBsbAnmEntry* pEntry);
extern "C" void fn_801C41F0(RPBsbAnmEntry* pEntry);
extern "C" void fn_801C4248(RPBsbAnmEntry* pEntry);
extern "C" void fn_801C42F0(RPBsbAnmEntry* pEntry, nw4r::lyt::Pane* pPane);
extern "C" void fn_801C42FC(RPBsbAnmEntry* pEntry, nw4r::lyt::Pane* pPane);
extern "C" void fn_801C4308(RPBsbAnmEntry* pEntry, const char* pPaneName);
extern "C" void fn_801C43D0(Unk803C19A8* pObj, s32 index, void* pPane);
extern "C" RPBsbAnmEntry* fn_801C43E4(Unk803C19A8* pObj, s32 index,
                                      const char* pName, s32 count);
extern "C" void fn_801C446C(Unk803C19A8* pObj, s32 numEntries, s32 numPanes);
extern "C" nw4r::lyt::Pane* fn_801C4528(Unk803C19A8* pObj, s32 index);
extern "C" RPBsbAnmEntry* fn_801C4538(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C45D4(Unk803C19A8* pObj, const char* pName,
                            const char* pLayoutName);
extern "C" RPSysMessage* fn_8027402C(void* pObj);

/**
 * @brief Constructor
 */
RPBsbGameResultLyt::RPBsbGameResultLyt()
    : mpUnk2C(NULL), mpUnk30(NULL), mpUnk34(NULL), mUnk38(0.0f) {}

/**
 * @brief Destructor
 */
RPBsbGameResultLyt::~RPBsbGameResultLyt() {}

/**
 * @brief Allocates the layout's five entries and nine panes and its rows
 */
void RPBsbGameResultLyt::create() {
    fn_801C446C(this, 5, 9);

    mpUnk2C = new Unk803C75D0();
    mpUnk30 = new Unk803C75D0();
    mpUnk34 = new Unk803C75A8();
}

/**
 * @brief Sets up the animation entries of the layout
 */
void RPBsbGameResultLyt::init() {
    fn_801C45D4(this, lbl_804BE7A0, lbl_804BE7A4);

    fn_801C4308(fn_801C43E4(this, 0, lbl_804BE7A8, -1), "T_rest_01");
    fn_801C4308(fn_801C43E4(this, 1, lbl_804BE7AC, -1), "T_hit_01");
    fn_801C4308(fn_801C43E4(this, 2, lbl_804BE7B0, -1), "N_hit_00");
    fn_801C43E4(this, 3, lbl_804BE7B4, -1);
    fn_801C43E4(this, 4, lbl_804BE7B8, -1);

    findPanes();

    mpUnk34->mpEntry0 = fn_801C4538(this, 3);
    mpUnk34->mpEntry1 = fn_801C4538(this, 4);
    mpUnk34->mpPane0 = fn_801C4528(this, 5);
    mpUnk34->mpPane1 = fn_801C4528(this, 6);
    mpUnk2C->mpEntry = fn_801C4538(this, 0);
    mpUnk2C->mpTextBox = (RPSysLytTextBox*)fn_801C4528(this, 0);
    mpUnk2C->mpOwner = this;
    mpUnk2C->mUnk20 = 0;
    mpUnk30->mpEntry = fn_801C4538(this, 1);
    mpUnk30->mpTextBox = (RPSysLytTextBox*)fn_801C4528(this, 2);
    mpUnk30->mpOwner = this;
    mpUnk30->mUnk20 = 1;
}

/**
 * @brief Rewinds the animation frames and sets up the hit text boxes
 */
void RPBsbGameResultLyt::reset() {
    fn_801C4538(this, 0)->mpAnmObj->mFrameCtrl.reset();
    fn_801C4538(this, 1)->mpAnmObj->mFrameCtrl.reset();
    fn_801C4538(this, 2)->mpAnmObj->mFrameCtrl.reset();

    RPSysMessage* pMsg = fn_8027402C(lbl_804BF818);

    mpLayout->findTextBox("T_rest_00")->setMessage(pMsg, 0x5848,
                                                                  0, 0);
    mpLayout->findTextBox("T_hit_00")->setMessage(pMsg, 0x5852,
                                                                  0, 0);
    mpLayout->findTextBox("T_hitM_01")->setMessage(pMsg, 0x5854,
                                                                  0, 0);
    mpLayout->findTextBox("T_hitM_00")->setMessage(pMsg, 0x5854,
                                                                  0, 0);

    Unk803C19A8::calc();
}

/**
 * @brief Forwards to the base layout wrapper's implementation
 */
int RPBsbGameResultLyt::calc() {
    return Unk803C19A8::calc();
}

/**
 * @brief Forwards to the object node's implementation
 */
void RPBsbGameResultLyt::VF_0x24() {
    fn_801BFD20(this);
}

/**
 * @brief Starts the dynamic animation of the layout in
 *
 * @param pObj Layout wrapper to animate
 */
extern "C" void fn_8028A9FC(RPBsbGameResultLyt* pObj) {
    pObj->mpLayout->startDynAnmIn(0);
}

/**
 * @brief Starts the dynamic animation of the layout out
 *
 * @param pObj Layout wrapper to animate
 */
extern "C" void fn_8028A9F0(RPBsbGameResultLyt* pObj) {
    pObj->mpLayout->startDynAnmOut(0);
}

/**
 * @brief Starts the count text animation of the second row
 *
 * @param pObj Layout to update
 * @param arg Animation argument
 */
extern "C" void fn_8028A988(RPBsbGameResultLyt* pObj, u32 arg) {
    Unk803C75D0* pRow = pObj->mpUnk2C;

    if (fn_801BFD0C(pRow) == 0) {
        pRow->mUnk14 = 0;
        pRow->mUnk18 = 0.0f;
        pRow->mUnk1C = arg;
        fn_801BFD48(pRow, 0x4000, 0);
    }
}

/**
 * @brief Starts the count text animation of the first row
 *
 * @param pObj Layout to update
 * @param arg Animation argument
 */
extern "C" void fn_8028A920(RPBsbGameResultLyt* pObj, u32 arg) {
    Unk803C75D0* pRow = pObj->mpUnk30;

    if (fn_801BFD0C(pRow) == 0) {
        f32 value = 0.0f;

        pRow->mUnk14 = 0;
        pRow->mUnk18 = value;
        pRow->mUnk1C = arg;
        fn_801BFD48(pRow, 0x4000, 0);
    }
}

/**
 * @brief Binds the unit's score text boxes to its animation slots
 *
 * @param pObj Object
 */
extern "C" void fn_8028A878(RPBsbGameResultLyt* pObj) {
    fn_801C41F0(fn_801C4538(pObj, 2));

    fn_801C42F0(fn_801C4538(pObj, 4), fn_801C4528(pObj, 5));
    fn_801C42F0(fn_801C4538(pObj, 3), fn_801C4528(pObj, 5));
    fn_801C42F0(fn_801C4538(pObj, 3), fn_801C4528(pObj, 6));
}

/**
 * @brief Plays the unit's third animation
 *
 * @param pObj Object
 */
extern "C" void fn_8028A850(RPBsbGameResultLyt* pObj) {
    fn_801C4188(fn_801C4538(pObj, 2));
}

/**
 * @brief Sets the unit's half-width number text boxes
 *
 * @param pObj Object
 * @param value Number to display
 */
extern "C" void fn_8028A79C(RPBsbGameResultLyt* pObj, s32 value) {
    wchar_t buffer[0x20];
    Unk803C75A8* pUnk34 = pObj->mpUnk34;

    if (!fn_801BFD0C(pUnk34)) {
        pUnk34->mUnk14 = 0;
        fn_801BFD48(pUnk34, 0x4000, 0);
    }

    RPSysStringUtility::GetStringHalfSizeNumber(value, buffer,
                                                ARRAY_SIZE(buffer));

    ((RPSysLytTextBox*)fn_801C4528(pObj, 7))->setText(buffer, 0);
    ((RPSysLytTextBox*)fn_801C4528(pObj, 8))->setText(buffer, 0);
}

/**
 * @brief Sets the unit's first full-width number text box
 *
 * @param pObj Object
 * @param value Number to display
 */
extern "C" void fn_8028A730(RPBsbGameResultLyt* pObj, s32 value) {
    wchar_t buffer[0x20];

    fn_8027402C(lbl_804BF818);
    RPSysStringUtility::GetStringFullSizeNumber(value, buffer,
                                                ARRAY_SIZE(buffer));

    ((RPSysLytTextBox*)fn_801C4528(pObj, 0))->setText(buffer, 0);
}

/**
 * @brief Sets the unit's second full-width number text box
 *
 * @param pObj Object
 * @param value Number to display
 */
extern "C" void fn_8028A6C4(RPBsbGameResultLyt* pObj, s32 value) {
    wchar_t buffer[0x20];

    fn_8027402C(lbl_804BF818);
    RPSysStringUtility::GetStringFullSizeNumber(value, buffer,
                                                ARRAY_SIZE(buffer));

    ((RPSysLytTextBox*)fn_801C4528(pObj, 2))->setText(buffer, 0);
}

/**
 * @brief Finds and registers the batting layout panes
 */
void RPBsbGameResultLyt::findPanes() {
    fn_801C43D0(this, 0, mpLayout->findTextBox("T_rest_01"));
    fn_801C43D0(this, 2, mpLayout->findTextBox("T_hit_01"));
    fn_801C43D0(this, 4, mpLayout->findPane("N_hit_00"));
    fn_801C43D0(this, 5, mpLayout->findPane("N_comboMark_00"));
    fn_801C43D0(this, 6, mpLayout->findPane("N_hitCount_00"));
    fn_801C43D0(this, 7, mpLayout->findTextBox("T_hitCount_00"));
    fn_801C43D0(this, 8, mpLayout->findTextBox("T_hitCount_01"));
}

/**
 * @brief Destructor
 */
Unk803C75D0::~Unk803C75D0() {}

/**
 * @brief Updates the batting count text
 */
int Unk803C75D0::calc() {
    RPBsbGameResultLyt* pB;
    switch (mUnk14) {
    case 0:
        fn_801C41F0(mpEntry);
        mUnk18 = 0.0f;
        mUnk14++;
        break;
    case 1:
        if (mUnk18 >= 10.0f) {
            s32 pA = mUnk1C;
            s32 idx = mUnk20;
            pB = mpOwner;
            switch (idx) {
            case 0: {
                wchar_t buf[0x20];
                fn_8027402C(lbl_804BF818);
                RPSysStringUtility::GetStringFullSizeNumber(pA, buf, 0x20, false);
                ((RPSysLytTextBox*)fn_801C4528(pB, 0))->setText(buf, 0);
                break;
            }
            case 1: {
                wchar_t buf[0x20];
                fn_8027402C(lbl_804BF818);
                RPSysStringUtility::GetStringFullSizeNumber(pA, buf, 0x20, false);
                ((RPSysLytTextBox*)fn_801C4528(pB, 2))->setText(buf, 0);
                break;
            }
            }
            fn_801BFD20(this);
            mUnk14++;
        }
        break;
    case 2:
        break;
    }
    mUnk18 += 1.0f;
    return 0;
}

/**
 * @brief Destructor
 */
Unk803C75A8::~Unk803C75A8() {}

/**
 * @brief Advances the batting state machine
 */
int Unk803C75A8::calc() {
    switch (mUnk14) {
    case 0:
        fn_801C42F0(mpEntry1, mpPane0);
        fn_801C42F0(mpEntry0, mpPane0);
        fn_801C42F0(mpEntry0, mpPane1);
        fn_801C42FC(mpEntry0, mpPane0);
        fn_801C42FC(mpEntry0, mpPane1);
        fn_801C41F0(mpEntry0);
        mUnk14++;
        break;
    case 1: {
        RPBsbAnmEntry* p = mpEntry0;
        if (p->mpAnmObj->isFinished()) {
            fn_801C42F0(p, mpPane0);
            fn_801C42FC(mpEntry1, mpPane0);
            fn_801C4248(mpEntry1);
            fn_801BFD20(this);
            mUnk14++;
        }
        break;
    }
    case 2:
        break;
    }
    return 0;
}
