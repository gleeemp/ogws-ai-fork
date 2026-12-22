#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPKernel/RPSysSystem.h>
#include <Pack/RPSports/RPBsbScene/RPBsbResults.h>

#include <egg/core.h>

// Extern Functions
extern "C" void fn_801C4034(EGG::Archive* pArchive, const char* pName,
                            RPSysLytResAccessor* pAccessor);
extern "C" void* fn_801C4074(void* pObj);
extern "C" void fn_801C4188(void* pEntry);
extern "C" void fn_801C41F0(void* pEntry);
extern "C" void fn_801C43D0(void* pObj, s32 index, void* pPane);
extern "C" RPSysLytTextBox* fn_801C4528(void* pObj, s32 index);
extern "C" void* fn_801C4538(void* pObj, s32 index);

// Extern Data
extern const char lbl_8038D068[];
extern const char lbl_8038D138[];
extern wchar_t lbl_804A8718[];
extern char lbl_803C6B38[];

/**
 * @brief View of the layout wrapper RPUtlLyt (RPUtlLyt.cpp) used by this unit
 * @details This unit reaches the wrapper through fn_801C43D0, fn_801C4528 and
 * fn_801C4538, whose bodies read the animation entries at 0x1C and the pane
 * array at 0x24; fn_8027B7A0 finds its text boxes through the layout at 0x18.
 *
 * TODO(fork): fabricated name; RPUtlLyt has no shared header yet.
 */
class RPUtlLytView {
public:
    void* mpVTable;          // at 0x0
    char unk04[0x18 - 0x04];  // at 0x4
    RPSysLayout* mpLayout;   // at 0x18
    void* mpAnmEntries;      // at 0x1C
    s32 mNumAnmEntries;      // at 0x20
    void** mppPanes;         // at 0x24
    s32 mNumPanes;           // at 0x28
};

/**
 * @brief Unknown function
 *
 * @param pObj Object to forward
 */
extern "C" void fn_8027B998(RPUtlLytView* pObj) {
    fn_801C41F0(fn_801C4538(pObj, 1));
}

/**
 * @brief Unknown function
 *
 * @param pObj Object to forward
 */
extern "C" void fn_8027B970(RPUtlLytView* pObj) {
    fn_801C4188(fn_801C4538(pObj, 1));
}

/**
 * @brief Formats the specified number into both text boxes
 *
 * @param pObj Object to update
 * @param value Number to format
 */
extern "C" void fn_8027B8F0(RPUtlLytView* pObj, s32 value) {
    RPSysStringUtility::GetStringHalfSizeNumber(value, lbl_804A8718, 0x20);

    fn_801C4528(pObj, 0)->setText(lbl_804A8718, 0);
    fn_801C4528(pObj, 1)->setText(lbl_804A8718, 0);
}

/**
 * @brief Finds and stores the text boxes of the layout
 *
 * @param pObj Layout wrapper to initialize
 */
extern "C" void fn_8027B7A0(RPUtlLytView* pObj) {
    fn_801C43D0(pObj, 0,
                pObj->mpLayout->findTextBox(lbl_8038D138 + 0xAF));
    fn_801C43D0(pObj, 1,
                pObj->mpLayout->findTextBox(lbl_8038D138 + 0xBE));
    fn_801C43D0(pObj, 2,
                pObj->mpLayout->findTextBox(lbl_8038D138 + 0x75));
    fn_801C43D0(pObj, 3,
                pObj->mpLayout->findTextBox(lbl_8038D138 + 0x84));
    fn_801C43D0(pObj, 4,
                pObj->mpLayout->findTextBox(lbl_8038D138 + 0x93));
    fn_801C43D0(pObj, 5,
                pObj->mpLayout->findTextBox(lbl_8038D138 + 0xA1));
    fn_801C43D0(pObj, 6,
                pObj->mpLayout->findTextBox(lbl_8038D138 + 0xCD));
    fn_801C43D0(pObj, 7,
                pObj->mpLayout->findTextBox(lbl_8038D138 + 0xD6));
    fn_801C43D0(pObj, 8,
                pObj->mpLayout->findTextBox(lbl_8038D138 + 0x61));
    fn_801C43D0(pObj, 9,
                pObj->mpLayout->findTextBox(lbl_8038D138 + 0x6B));
}

/**
 * @brief Constructor of the object
 *
 * @param pObj Object to construct
 * @return Constructed object
 */
extern "C" void* fn_8027B75C(Unk8027B300* pObj) {
    fn_801C4074(pObj);

    pObj->mInitialized = 0;
    *(void**)pObj = (void*)lbl_803C6B38;
    return pObj;
}

/**
 * @brief Destructor
 */
Unk8027B300::~Unk8027B300() {}

/**
 * @brief Tests whether every animation has finished
 *
 * @param pObj Object to test
 * @return TRUE if every animation has finished
 */
extern "C" s32 fn_8027B6CC(Unk8027B300* pObj) {
    if ((pObj->mpAnm0->mFrameCtrl.mFlags & 1) &&
        (pObj->mpAnm1->mFrameCtrl.mFlags & 1) &&
        (pObj->mpAnm2->mFrameCtrl.mFlags & 1) &&
        (pObj->mpAnm3->mFrameCtrl.mFlags & 1)) {
        return 1;
    }

    return 0;
}

/**
 * @brief Creates the layouts and animation objects of this unit
 *
 * @param pObj Object to create
 * @param pArchive Archive holding the results resources
 */
extern "C" void fn_8027B5AC(Unk8027B300* pObj, EGG::Archive* pArchive) {
    fn_801C4034(pArchive, lbl_8038D068 + 0x58, pObj->mpAccessor);

    pObj->mpLayout =
        RPSysLayout::create(NULL, pObj->mpAccessor, lbl_8038D068 + 0x64);
    pObj->mpAnm0 =
        pObj->mpLayout->createAnmObj(NULL, pObj->mpAccessor,
                                     lbl_8038D068 + 0x76);
    pObj->mpAnm1 = pObj->mpLayout->createAnmObj(NULL, pObj->mpAccessor,
                                                lbl_8038D068 + 0x88);
    pObj->mpAnm2 = pObj->mpLayout->createAnmObj(NULL, pObj->mpAccessor,
                                                lbl_8038D068 + 0x9A);

    pObj->mpAnm0->mFrameCtrl.mPlayMode = 0;
    pObj->mpAnm1->mFrameCtrl.mPlayMode = 0;
    pObj->mpAnm2->mFrameCtrl.mPlayMode = 0;

    pObj->mpLayout->bindAnmObj(pObj->mpAnm0);
    pObj->mpLayout->bindAnmObj(pObj->mpAnm1);
    pObj->mpLayout->bindAnmObj(pObj->mpAnm2);

    pObj->mpLayout2 =
        RPSysLayout::create(NULL, pObj->mpAccessor, lbl_8038D068 + 0xAC);
    pObj->mpAnm3 = pObj->mpLayout2->createAnmObj(NULL, pObj->mpAccessor,
                                                 lbl_8038D068 + 0xBD);

    pObj->mpAnm3->mFrameCtrl.mPlayMode = 0;

    pObj->mpLayout2->bindAnmObj(pObj->mpAnm3);
}

/**
 * @brief Clears the animation state
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8027B4DC(Unk8027B300* pObj) {
    pObj->mInitialized = 0;

    pObj->mpAnm0->mFrameCtrl.mIsEnabled = 0;
    pObj->mpAnm1->mFrameCtrl.mIsEnabled = 0;
    pObj->mpAnm2->mFrameCtrl.mIsEnabled = 0;
    pObj->mpAnm3->mFrameCtrl.mIsEnabled = 0;

    pObj->mInitialized = 0;

    pObj->mpAnm0->mFrameCtrl.mFrame = 0.0f;
    pObj->mpAnm1->mFrameCtrl.mFrame = 0.0f;
    pObj->mpAnm2->mFrameCtrl.mFrame = 0.0f;
    pObj->mpAnm3->mFrameCtrl.mFrame = 0.0f;

    pObj->mpLayout->calc();
    pObj->mpLayout2->calc();

    pObj->mpAnm0->mFrameCtrl.mFrame = 0.0f;
    pObj->mpAnm1->mFrameCtrl.mFrame = 0.0f;
    pObj->mpAnm2->mFrameCtrl.mFrame = 0.0f;
    pObj->mpAnm3->mFrameCtrl.mFrame = 0.0f;

    pObj->mpAnm0->mFrameCtrl.mUpdateRate = 1.0f;
    pObj->mpAnm1->mFrameCtrl.mUpdateRate = 1.0f;
    pObj->mpAnm2->mFrameCtrl.mUpdateRate = 1.0f;
    pObj->mpAnm3->mFrameCtrl.mUpdateRate = 1.0f;
}

/**
 * @brief Applies the current number to every animation
 *
 * @param pObj Object to update
 */
extern "C" void fn_8027B434(Unk8027B300* pObj) {
    s32 num = RPSysSystem::instance()->getFrameRate();

    pObj->mpAnm0->mFrameCtrl.mUpdateRate = (f32)num;
    pObj->mpAnm1->mFrameCtrl.mUpdateRate = (f32)num;
    pObj->mpAnm2->mFrameCtrl.mUpdateRate = (f32)num;
    pObj->mpAnm3->mFrameCtrl.mUpdateRate = (f32)num;

    pObj->mpLayout->calc();
    pObj->mpLayout2->calc();
}

/**
 * @brief Draws the layouts once the object is initialized
 *
 * @param pObj Object to draw
 */
extern "C" void fn_8027B3F0(Unk8027B300* pObj) {
    if (pObj->mInitialized != 0) {
        pObj->mpLayout->draw();
        pObj->mpLayout2->draw();
    }
}

/**
 * @brief Resets the animations when first called
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8027B300(Unk8027B300* pObj) {
    if (pObj->mInitialized == 0) {
        pObj->reset();

        RPSysLytAnmObj* pAnm = pObj->mpAnm0;
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
        pAnm->mFrameCtrl.mIsEnabled = 1;

        pAnm = pObj->mpAnm1;
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
        pAnm->mFrameCtrl.mIsEnabled = 1;

        pAnm = pObj->mpAnm2;
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
        pAnm->mFrameCtrl.mIsEnabled = 1;

        pAnm = pObj->mpAnm3;
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
        pAnm->mFrameCtrl.mIsEnabled = 1;

        pObj->mInitialized = 1;
    }
}
