#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathXluSnap.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// Extern Data
//! @brief Resource file names for this scene
extern char lbl_8038FB10[];
//! @brief Default value returned when the object at 0xAC is not ready
extern f32 lbl_804BDC30;
//! @brief Current game mode
extern s32 lbl_804BDC0C;
//! @brief Current state of the box scene
extern u8 lbl_804BF615;

// Extern Functions
//! @brief Tests whether the object at 0xAC is ready
extern "C" int fn_802CE2D0(void* pObj);
extern "C" void fn_802EBEC8(void* pObj);
extern "C" void fn_802EBF18(void* pObj);
extern "C" void fn_802EBECC(void* pObj);
extern "C" void fn_802ED8C8(void* pObj);
extern "C" void fn_802F5818(void* pObj);
extern "C" void fn_802F6E80(void* pObj);
extern "C" void fn_802F6D0C(void* pObj);
extern "C" void fn_8030673C(void* pObj);
extern "C" int fn_802DFA40(void* pObj);
extern "C" void fn_802CA990(RPBoxScene* pScene, int mode);

/**
 * @brief Runs one frame of this scene
 *
 * @param pScene Scene
 */
extern "C" void fn_802CAD14(RPBoxScene* pScene) {
    f32 frameRate;

    pScene->mp9C->vf04();
    pScene->mpAC->vf04();
    fn_802F5818(pScene->mpA8);
    fn_802EBF18(pScene->mpA0);
    fn_802F6E80(pScene->mpB0);

    if (fn_802CE2D0(pScene->mpAC) != 0) {
        frameRate = pScene->mpB0->mShakeStep;
    } else {
        frameRate = lbl_804BDC30;
    }
    pScene->getEffectCreator()->setFrameRate(frameRate);

    pScene->mp9C->vf05();
    pScene->mpAC->vf05();
    pScene->mp9C->vf06();
    fn_802F6D0C(pScene->mpB0);
    pScene->mp9C->vf07();
    fn_8030673C(pScene->mpB4);
    fn_802EBECC(pScene->mpA0);
    fn_802ED8C8(pScene->mpA4);
    pScene->mpAC->vf06();

    if (pScene->mpA0->mState == 3) {
        pScene->mpViews[7]->SetDrawScene(6);
        pScene->mpViews[5]->SetDrawScene(0xFF);
        pScene->mpViews[6]->SetDrawScene(0xFF);
    } else {
        pScene->mpViews[7]->SetDrawScene(0xFF);
        pScene->mpViews[5]->SetDrawScene(6);
        pScene->mpViews[6]->SetDrawScene(7);
    }

    if (pScene->mpAC->m4 == 0) {
        pScene->m100 |= 0x20;
    } else {
        pScene->m100 &= ~0x20;
    }

    bool flag = false;
    if (!(pScene->m100 & 8) && (pScene->m104 & 1) == 1 &&
        fn_802DFA40(pScene->mp9C->unk40C) != 0) {
        flag = true;
    }

    if (flag) {
        pScene->mpViews[1]->SetFlags(RPGrpView::EFlag_SysCalc);
    } else {
        pScene->mpViews[1]->ClearFlags(RPGrpView::EFlag_SysCalc);
    }

    pScene->m104++;
    pScene->m108++;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802CAD10() {}

/**
 * @brief Tests whether the low bit of 0x104 is clear
 *
 * @param pScene Scene
 */
extern "C" u32 fn_802CAD00(RPBoxScene* pScene) {
    return (pScene->m104 & 1) ^ 1;
}

/**
 * @brief Gets the frame value of the sandbag
 *
 * @param pScene Scene
 */
extern "C" f32 fn_802CACB8(RPBoxScene* pScene) {
    f32 value;

    if (fn_802CE2D0(pScene->mpAC) != 0) {
        value = pScene->mpB0->mShakeStep;
    } else {
        value = lbl_804BDC30;
    }

    return value;
}

/**
 * @brief Updates the state and sub-objects of this scene
 *
 * @param pScene Scene
 */
extern "C" void fn_802CABD4(RPBoxScene* pScene) {
    if (lbl_804BDC0C == 1) {
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

        switch (lbl_804BF615) {
        case 0:
        case 1:
            fn_802CA990(pScene, 2);
            break;
        case 2:
        case 3:
        case 4:
            if (pScene->m100 & 8) {
                fn_802CA990(pScene, 1);
            } else if (pScene->m100 & 0x20) {
                fn_802CA990(pScene, 3);
            } else {
                fn_802CA990(pScene, 0);
            }
            break;
        }
    }

    pScene->mp9C->vf11();
    pScene->mpAC->vf08();
    fn_802EBEC8(pScene->mpA0);
}

/**
 * @brief Sets the draw path state of this scene
 *
 * @param pScene Scene
 * @param mode Draw mode
 */
extern "C" void fn_802CA990(RPBoxScene* pScene, int mode) {
    RPGrpDrawPathManager* pMgr =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

    pMgr->GetDrawPathXluSnap()->GetXluSnap()->BYTE_0x7C |= 4;

    switch (mode) {
    case 0:
        pMgr->GetDrawPathShadowTexture()->On();
        if (pScene->mFC == 1) {
            pMgr->GetDrawPathXluSnap()->On();
        } else {
            pMgr->GetDrawPathXluSnap()->Off();
        }
        pMgr->GetDrawPathBloom()->On();
        if (pScene->mpB0->mState == 1) {
            pMgr->GetDrawPathDOF()->On();
        } else {
            pMgr->GetDrawPathDOF()->Off();
        }
        break;

    case 1:
        pMgr->GetDrawPathShadowTexture()->On();
        if (pScene->mFC == 1) {
            pMgr->GetDrawPathXluSnap()->On();
        } else {
            pMgr->GetDrawPathXluSnap()->Off();
        }
        pMgr->GetDrawPathBloom()->On();
        pMgr->GetDrawPathDOF()->Off();
        break;

    case 2:
        pMgr->GetDrawPathShadowTexture()->Off();
        pMgr->GetDrawPathXluSnap()->Off();
        pMgr->GetDrawPathBloom()->Off();
        pMgr->GetDrawPathDOF()->Off();
        break;

    case 3:
        pMgr->GetDrawPathShadowTexture()->On();
        pMgr->GetDrawPathXluSnap()->Off();
        pMgr->GetDrawPathBloom()->On();
        pMgr->GetDrawPathDOF()->Off();
        break;
    }
}

/**
 * @brief Loads a file from this scene's common archive
 *
 * @param pName File name
 */
extern "C" void* fn_802CA950(const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameCommonArchive(-1, NULL), pName, NULL);
}

/**
 * @brief Loads a file from this scene's stage archive
 *
 * @param pName File name
 */
extern "C" void* fn_802CA910(const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameStageArchive(lbl_8038FB10), pName, NULL);
}

/**
 * @brief Loads a file from this scene's stage archive
 *
 * @param pName File name
 */
extern "C" void* fn_802CA8D0(const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameStageArchive(lbl_8038FB10), pName, NULL);
}
