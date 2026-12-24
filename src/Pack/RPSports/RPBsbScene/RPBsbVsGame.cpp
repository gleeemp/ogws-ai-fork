#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <Pack/RPUtility/RPUtlObject.h>

const char* lbl_804BE528 = "baseball.arc";
const char* lbl_804BE52C = "bblHomerun_00.brlyt";
const char* lbl_804BE530 = "bblHomerun_00_hit_00.brlan";
const char* lbl_804BE534 = "bblHomerun_00_bigHit_00.brlan";
const char* lbl_804BE538 = "bblHomerun_00_offBall_00.brlan";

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

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801C41F0(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C42A4(Unk8027B9C0Entry* pEntry, nw4r::lyt::Pane* pPane);
extern "C" void fn_801C43D0(Unk803C19A8* pObj, s32 index,
                            nw4r::lyt::Pane* pPane);
extern "C" Unk8027B9C0Entry* fn_801C43E4(Unk803C19A8* pObj, s32 index,
                                         const char* pName, s32 count);
extern "C" void fn_801C446C(Unk803C19A8* pObj, s32 numEntries, s32 numPanes);
extern "C" RPSysLytTextBox* fn_801C4528(Unk803C19A8* pObj, s32 index);
extern "C" Unk8027B9C0Entry* fn_801C4538(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C45D4(Unk803C19A8* pObj, const char* pName,
                            const char* pLayoutName);
extern "C" int sprintf(char* pBuffer, const char* pFormat, ...);

/**
 * @brief Constructor
 */
Unk8027BE84Obj::Unk8027BE84Obj() : mUnk2C(0.0f) {}

/**
 * @brief Destructor
 */
Unk8027BE84Obj::~Unk8027BE84Obj() {}

/**
 * @brief Allocates the layout's thirty entries and twenty panes
 */
void Unk8027BE84Obj::create() {
    fn_801C446C(this, 0x1E, 0x14);
}

/**
 * @brief Sets up ten layout entry groups
 */
void Unk8027BE84Obj::init() {
    fn_801C45D4(this, lbl_804BE528, lbl_804BE52C);

    for (int i = 0; i < 10; i++) {
        fn_801C43E4(this, i, lbl_804BE530, -1);
        fn_801C43E4(this, i + 10, lbl_804BE534, -1);
        fn_801C43E4(this, i + 20, lbl_804BE538, -1);
    }

    findPanes();
}

/**
 * @brief Resets all layout entries
 */
void Unk8027BE84Obj::reset() {
    mpLayout->unbindAllAnmObj();

    for (int i = 0; i < 10; i++) {
        fn_801C4538(this, i)->mpAnmObj->mFrameCtrl.reset();
        fn_801C4538(this, i + 0xA)->mpAnmObj->mFrameCtrl.reset();
        fn_801C4538(this, i + 0x14)->mpAnmObj->mFrameCtrl.reset();

        Unk8027B9C0Entry* pEntry = fn_801C4538(this, i + 0x14);
        fn_801C42A4(pEntry, fn_801C4528(this, i + 0xA));

        pEntry->mpAnmObj->mFrameCtrl.mUpdateRate = 0.0f;
        pEntry->mpAnmObj->mFrameCtrl.restart();
    }

    Unk803C19A8::calc();
}

/**
 * @brief Locks the layout
 */
int Unk8027BE84Obj::calc() {
    return Unk803C19A8::calc();
}

/**
 * @brief Releases the layout
 */
void Unk8027BE84Obj::VF_0x24() {
    fn_801BFD20(this);
}

/**
 * @brief Starts the layout's dynamic animation in
 */
extern "C" void fn_8027C034(Unk8027BE84Obj* pObj) {
    pObj->mpLayout->startDynAnmIn(0);
}

/**
 * @brief Starts the layout's dynamic animation out
 */
extern "C" void fn_8027C028(Unk8027BE84Obj* pObj) {
    pObj->mpLayout->startDynAnmOut(0);
}

/**
 * @brief Enables a layout entry with an offset
 */
extern "C" void fn_8027C000(Unk8027BE84Obj* pObj, int idx) {
    fn_801C41F0(fn_801C4538(pObj, idx + 0x14));
}

/**
 * @brief Copies a layout entry's text
 */
extern "C" void fn_8027BF9C(Unk8027BE84Obj* pObj, int idx) {
    Unk8027B9C0Entry* pEntry = fn_801C4538(pObj, idx);
    RPSysLytTextBox* pText = fn_801C4528(pObj, idx);

    fn_801C42A4(pEntry, pText);
    fn_801C41F0(pEntry);
}

/**
 * @brief Copies a layout entry's text with an offset
 */
extern "C" void fn_8027BF34(Unk8027BE84Obj* pObj, int idx) {
    Unk8027B9C0Entry* pEntry = fn_801C4538(pObj, idx + 0xA);
    RPSysLytTextBox* pText = fn_801C4528(pObj, idx);

    fn_801C42A4(pEntry, pText);
    fn_801C41F0(pEntry);
}

/**
 * @brief Finds and registers ten pairs of panes
 */
void Unk8027BE84Obj::findPanes() {
    char buf[0x48];

    for (int i = 0; i < 10; i++) {
        sprintf(buf, "P_hit_%02d", i);
        fn_801C43D0(this, i, mpLayout->findPane(buf));

        sprintf(buf, "P_on_%02d", i);
        fn_801C43D0(this, i + 10, mpLayout->findPane(buf));
    }
}
