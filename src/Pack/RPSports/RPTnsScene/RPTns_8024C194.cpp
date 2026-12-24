#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>

#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024B734.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>

#include <Pack/RPKernel/RPSysLayout.h>

#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>

#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>

#include <Pack/RPKernel/RPSysKokeshiIcon.h>

#include <Pack/RPKernel/RPSysKokeshiLocation.h>

#include <Pack/RPKernel/RPSysKokeshiManager.h>

#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>

#include <Pack/RPKernel/RPSysMiddleDB.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80225530.h>

#include <Pack/RPSystem/RPSysResourceManager.h>

#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <egg/core.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <nw4r/lyt/lyt_pane.h>


Unk803C4F20::Unk803C4F20() : mFlags(0) {}

/**
 * @brief Builds the layout and the panes of the object from the game archive
 */
void Unk803C4F20::v0() {
    s32 j;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create();
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPUtlGameResourceMgr::instance()->getArchive(1), "tennis.arc");

    pAccessor->mountArchive(pFile);

    mpLayout = RPSysLayout::create(NULL, pAccessor, "tnsCamera_00.brlyt");

    const char* anmNames[1] = {"tnsCamera_00_upDown_00.brlan"};
    s32 i = 0;
    do {
        mpAnmObj[i] = mpLayout->createAnmObj(NULL, pAccessor, anmNames[i]);
    } while (--i >= 0);

    const char* paneNames[2] = {"N_cameraRoot_00", "N_camera_00"};

    for (j = 1; j >= 0; j--) {
        mpPanes[j] = mpLayout->findPane(paneNames[j]);
    }
}

/**
 * @brief Resets the layout animation of the object
 */
void Unk803C4F20::v1() {
    RPSysLytAnmObj* pAnmObj;

    mFlags = 0;
    mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(mpAnmObj[0], mpPanes[1], true);

    pAnmObj = mpAnmObj[0];

    pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
    pAnmObj->mFrameCtrl.mFlags = 0;
    pAnmObj->mFrameCtrl.mIsEnabled = 1;
    mpAnmObj[0]->mFrameCtrl.mUpdateRate = 1.0f;
    mpPanes[0]->SetVisible(false);
}

/**
 * @brief Updates the flags of the object and recalculates its layout
 */
void Unk803C4F20::v3() {
    if ((mFlags & 1) != 0) {
        if ((mFlags & 2) == 0) {
            mFlags |= 2;
            mpPanes[0]->SetVisible(true);
        }
    } else {
        if ((mFlags & 2) == 0) {
            return;
        }

        if ((mFlags & 2) != 0) {
            mFlags &= ~2;
            mpPanes[0]->SetVisible(false);
        }
    }

    mpLayout->calc();
}

/**
 * @brief Draws the layout of the object when the second flag is set
 */
void Unk803C4F20::v4() {
    if ((mFlags & 2) != 0) {
        mpLayout->draw();
    }
}

/**
 * @brief Sets the first flag bit of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C1A4(Unk803C4F20* pObj) {
    pObj->mFlags |= 1;
}

/**
 * @brief Clears the first flag bit of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C194(Unk803C4F20* pObj) {
    pObj->mFlags &= ~1;
}
