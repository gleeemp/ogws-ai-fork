// Behaviour-equivalent tier: the player-select scene reset.
#include <decomp/decomp.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysQueuedScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>
#include <Pack/RPSystem/RPSysSceneMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsObj.h>

extern "C" RPSportsPlayerSelectMenu* lbl_804BF700;
extern "C" void* lbl_804BF6F8;
extern "C" Unk801E7EB4Obj* lbl_804BF710;
extern "C" char lbl_803846D0[];

extern "C" void fn_801D33E8(RPSysPlayerSelectScene* pObj, s32 id);
extern "C" void fn_801D5888(void* pObj);
extern "C" void fn_801D715C(void* pObj);
extern "C" void fn_801E4A88(void* pObj, s32 index);
extern "C" void fn_801E9FF8(void* pObj, void* pArg);
extern "C" void fn_801EA890(void* pObj);

/**
 * @brief Resets the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D4C28(RPSysPlayerSelectScene* pObj) {
    RPSysCoreController::sceneReset();
    RPSysCursorDrawMgr::instance()->startDpdCheck();

    pObj->mUnk4C = 0;
    pObj->mUnk4D = 0;
    pObj->mUnk4E = 1;
    pObj->mUnk4F = 1;
    pObj->mUnk50 = 1;
    pObj->mUnk51 = 1;
    pObj->mUnk52 = 0;
    pObj->mUnk53 = 0;
    pObj->mPlayer = 0;
    bool isSelect;
    if (pObj->mPack == 0 &&
        RPSysQueuedScene::instance()->getNextSceneID() == 0xB) {
        isSelect = true;
    } else {
        isSelect = false;
    }
    if (isSelect) {
        pObj->mState = 2;
    } else {
        pObj->mState = 0;
    }
    pObj->mUnk48 = -1;
    pObj->mFrame = 0;
    pObj->mUnk60 = -1;

    if (pObj->mpUnk68 != NULL) {
        fn_801D5888(pObj->mpUnk68);
        fn_801EA890(pObj->mpUnk6C);
    } else if (lbl_804BF6F8 != NULL) {
        fn_801E4A88(lbl_804BF6F8, 9);
    }

    pObj->mpUnk74->unk0C();
    fn_801D715C(pObj->mpUnk74);
    if (pObj->mState == 0) {
        fn_801D33E8(pObj, 0x191);
    } else {
        fn_801D33E8(pObj, 0x190);
    }
    pObj->mpUnk78->unk0C();
    pObj->mpUnk7C->unk0C();
    lbl_804BF700->VF_0x10(pObj->mpUnk74);
    fn_801E9FF8(lbl_804BF710, pObj->mpUnk74);
    RPSysCoreController::disableConnection();

    if (pObj->mPack == 0) {
        s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();

        if (sceneID == 0xA) {
            RPSndAudioMgr::instance()->startStream(lbl_803846D0 + 0x3A);
        } else if (sceneID == 0xB) {
            RPSndAudioMgr::instance()->startStream(lbl_803846D0 + 0x4F);
        } else {
            RPSndAudioMgr::instance()->startStream(lbl_803846D0 + 0x66);
        }
    } else {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_803846D0 + 0x7C;

        if (!pMgr->isFanfareDisabled()) {
            pMgr->startBgm(pName);
        }
    }

    RPSysHomeMenuMgr::instance()->disable(true);
}
