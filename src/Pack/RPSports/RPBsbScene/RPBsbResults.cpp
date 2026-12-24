#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysSystem.h>
#include <Pack/RPSports/RPBsbScene/RPBsbResults.h>

#include <egg/core.h>

// Extern Functions
extern "C" void fn_801C4034(EGG::Archive* pArchive, const char* pName,
                            RPSysLytResAccessor* pAccessor);

//! Names of the text boxes; no code reads them
static const char* const sTextBoxNames[] = {
    "T_results_00", "T_results_01", "T_bblResu_00", "T_fDe_00",
    "T_fNu_00",     "T_bblResu_01", "T_nR1_00",     "T_uR1_00",
};

/**
 * @brief Constructor
 */
Unk8027B300::Unk8027B300() : mInitialized(0) {}

/**
 * @brief Destructor
 */
Unk8027B300::~Unk8027B300() {}

/**
 * @brief Tests whether every animation has finished
 *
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
 * @param pArchive Archive holding the results resources
 */
void Unk8027B300::create(EGG::Archive* pArchive) {
    fn_801C4034(pArchive, "results.arc", mpAccessor);

    mpLayout =
        RPSysLayout::create(NULL, mpAccessor, "resultsW_00.brlyt");
    mpAnm0 =
        mpLayout->createAnmObj(NULL, mpAccessor,
                                     "resultsW_00.brlmc");
    mpAnm1 = mpLayout->createAnmObj(NULL, mpAccessor,
                                                "resultsW_00.brlpa");
    mpAnm2 = mpLayout->createAnmObj(NULL, mpAccessor,
                                                "resultsW_00.brlvi");

    mpAnm0->mFrameCtrl.mPlayMode = 0;
    mpAnm1->mFrameCtrl.mPlayMode = 0;
    mpAnm2->mFrameCtrl.mPlayMode = 0;

    mpLayout->bindAnmObj(mpAnm0);
    mpLayout->bindAnmObj(mpAnm1);
    mpLayout->bindAnmObj(mpAnm2);

    mpLayout2 =
        RPSysLayout::create(NULL, mpAccessor, "results_00.brlyt");
    mpAnm3 = mpLayout2->createAnmObj(NULL, mpAccessor,
                                                 "results_00.brlmc");

    mpAnm3->mFrameCtrl.mPlayMode = 0;

    mpLayout2->bindAnmObj(mpAnm3);
}

/**
 * @brief Clears the animation state
 *
 */
void Unk8027B300::reset() {
    mInitialized = 0;

    mpAnm0->mFrameCtrl.mIsEnabled = 0;
    mpAnm1->mFrameCtrl.mIsEnabled = 0;
    mpAnm2->mFrameCtrl.mIsEnabled = 0;
    mpAnm3->mFrameCtrl.mIsEnabled = 0;

    mInitialized = 0;

    mpAnm0->mFrameCtrl.mFrame = 0.0f;
    mpAnm1->mFrameCtrl.mFrame = 0.0f;
    mpAnm2->mFrameCtrl.mFrame = 0.0f;
    mpAnm3->mFrameCtrl.mFrame = 0.0f;

    mpLayout->calc();
    mpLayout2->calc();

    mpAnm0->mFrameCtrl.mFrame = 0.0f;
    mpAnm1->mFrameCtrl.mFrame = 0.0f;
    mpAnm2->mFrameCtrl.mFrame = 0.0f;
    mpAnm3->mFrameCtrl.mFrame = 0.0f;

    mpAnm0->mFrameCtrl.mUpdateRate = 1.0f;
    mpAnm1->mFrameCtrl.mUpdateRate = 1.0f;
    mpAnm2->mFrameCtrl.mUpdateRate = 1.0f;
    mpAnm3->mFrameCtrl.mUpdateRate = 1.0f;
}

/**
 * @brief Applies the current number to every animation
 *
 */
void Unk8027B300::calc() {
    s32 num = RPSysSystem::instance()->getFrameRate();

    mpAnm0->mFrameCtrl.mUpdateRate = (f32)num;
    mpAnm1->mFrameCtrl.mUpdateRate = (f32)num;
    mpAnm2->mFrameCtrl.mUpdateRate = (f32)num;
    mpAnm3->mFrameCtrl.mUpdateRate = (f32)num;

    mpLayout->calc();
    mpLayout2->calc();
}

/**
 * @brief Draws the layouts once the object is initialized
 *
 */
void Unk8027B300::draw() {
    if (mInitialized != 0) {
        mpLayout->draw();
        mpLayout2->draw();
    }
}

/**
 * @brief Resets the animations when first called
 *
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

/**
 * @brief Stops the animations
 */
extern "C" void fn_8027B2D4(Unk8027B300* pObj) {
    pObj->mpAnm0->mFrameCtrl.mIsEnabled = 0;
    pObj->mpAnm1->mFrameCtrl.mIsEnabled = 0;
    pObj->mpAnm2->mFrameCtrl.mIsEnabled = 0;
    pObj->mpAnm3->mFrameCtrl.mIsEnabled = 0;
    pObj->mInitialized = 0;
}
