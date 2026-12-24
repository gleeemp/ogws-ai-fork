#include <Pack/RPGraphics.h>

#include <egg/core.h>

/**
 * @brief Deserializes this object from a binary file
 *
 * @param rBinary Binary file contents
 */
void RPGrpModelMisc::SetBinaryInner(const Bin& /* rBinary */) {
    // Stubbed out in revision 1
}

/**
 * @brief Serializes this object to a binary file
 *
 * @param[out] pBinary Binary file contents
 */
void RPGrpModelMisc::GetBinaryInner(Bin* /* pBinary */) const {
    // Stubbed out in revision 1
}

//! @addtogroup rp_graphics
//! @{

/**
 * @brief Gets the draw path manager of the specified model scene
 *
 * @param drawScene Model scene index
 */
RPGrpDrawPathManager*
RPGrpModelManager::GetDrawPathManager(u8 drawScene) const {
    return mpModelScenes[drawScene]->mpDrawPathManager;
}

//! @}

extern "C" RPGrpFogManager* fn_801ADE80(RPGrpModelManager* pManager,
                                        u8 index) {
    return pManager->mpModelScenes[index]->mpFogManager;
}

extern "C" RPGrpLightManager* fn_801ADE90(RPGrpModelManager* pManager,
                                          u8 index) {
    return pManager->mpModelScenes[index]->mpLightManager;
}

extern "C" void* fn_801AE354(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_801ADF18(RPGrpModelScene** pScenes) {
    for (int i = 0; i < RPGrpModelManager::MAX_SCENE; i++) {
        RPGrpModelScene* pScene = pScenes[i];
        if (pScene != NULL) {
            pScene->DrawFinish();
        }
    }
}

// TODO(fork): defined under its mangled name: symbols.txt names it without the `Fv`, so a C++
// destructor of RPGrpModelMisc would not pair with the retail symbol.
extern "C" void* __dt__14RPGrpModelMisc(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern void* lbl_804BF630;
extern void* spCurrent__20RPGrpModelResManager;
extern void* spCurrent__17RPGrpModelManager;

extern "C" void fn_801ADEB0() {
    RPGrpModel::SetAllocator(NULL);
    lbl_804BF630 = NULL;
    spCurrent__20RPGrpModelResManager = NULL;
    spCurrent__17RPGrpModelManager = NULL;
}

extern "C" void fn_801ADEC8(RPGrpModelManager* pManager) {
    pManager->mpModelResManager->TerminateAll();

    if (RPGrpModelManager::GetCurrent() == pManager) {
        RPGrpModel::SetAllocator(NULL);
        lbl_804BF630 = NULL;
        spCurrent__20RPGrpModelResManager = NULL;
        spCurrent__17RPGrpModelManager = NULL;
    }
}

extern "C" void fn_801B23E0();
extern "C" void fn_801B1C44(RPGrpModelScene* pScene);
extern "C" void fn_801B1DBC(RPGrpModelScene* pScene);

extern "C" void fn_801ADF78(RPGrpModelScene** pScenes) {
    fn_801B23E0();

    for (int i = 0; i < 8; i++) {
        if (pScenes[i] != NULL) {
            fn_801B1C44(pScenes[i]);
        }
    }
}

extern "C" void fn_801AE160(RPGrpModelScene** pScenes) {
    for (int i = 0; i < 8; i++) {
        if (pScenes[i] != NULL) {
            fn_801B1DBC(pScenes[i]);
        }
    }
}

extern void* spEntryTail__10RPGrpModel;
extern void* spEntryHead__10RPGrpModel;

extern "C" void fn_801B19F0(RPGrpModelScene* pScene, void* pEntry);


extern void* spGenList__10RPGrpModel;
extern u8 lbl_803BA3E8[];

extern "C" void fn_801AE21C(RPGrpModelManager* pManager) {
    spCurrent__17RPGrpModelManager = pManager;
    spCurrent__20RPGrpModelResManager = pManager->mpModelResManager;
    RPGrpModel::SetAllocator(pManager->mpModelAllocator);
    spEntryTail__10RPGrpModel = NULL;
    spEntryHead__10RPGrpModel = NULL;
    lbl_804BF630 = pManager->mpSceneAllocator;
    EGG::G3DUtility::setAllocator(pManager->mpModelAllocator);
}

extern "C" void* fn_801AE250(RPGrpModelManager* pManager,
                            EGG::Allocator* pAllocator,
                            EGG::Allocator* pSceneAllocator) {
    pManager->mpModelAllocator = pAllocator;
    pManager->unk30 = lbl_803BA3E8;
    pManager->mpSceneAllocator = pSceneAllocator;
    pManager->mIsPause = false;
    spGenList__10RPGrpModel = NULL;

    pManager->mpModelResManager = new RPGrpModelResManager();
    pManager->mpModelResManager->Configure();

    for (int i = 0; i < RPGrpModelManager::MAX_SCENE; i++) {
        pManager->mpModelScenes[i] = NULL;
    }

    pManager->mpModelMisc = new RPGrpModelMisc();
    return pManager;
}

extern "C" RPGrpModelScene* fn_801B1F00(RPGrpModelScene* pScene, void* p1,
                                        void* p2, void* p3, void* p4);

extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4) {
    RPGrpModelScene* pScene = (RPGrpModelScene*)::operator new(0xA8);

    if (pScene != NULL) {
        pScene = fn_801B1F00(pScene, p1, p2, p3, p4);
    }

    pManager->mpModelScenes[index] = pScene;
}

/**
 * @brief Calculates the view of every scene
 *
 * @param pManager Model manager
 */
// fabricated
static inline void CalcView(RPGrpModelManager* pManager) {
    for (int i = 0; i < RPGrpModelManager::MAX_SCENE; i++) {
        RPGrpModelScene* pScene = pManager->mpModelScenes[i];
        if (pScene != NULL) {
            pScene->CalcView();
        }
    }
}

extern "C" void fn_801AE070(RPGrpModelManager* pManager) {
    if (pManager->mIsPause) {
        return;
    }

    CalcView(pManager);

    if (spEntryTail__10RPGrpModel != NULL) {
        *(void**)((u8*)spEntryTail__10RPGrpModel + 0x14) = NULL;

        void* pEntry = spEntryHead__10RPGrpModel;
        while (pEntry != NULL) {
            fn_801B19F0(pManager->mpModelScenes[((u8*)pEntry)[1]], pEntry);
            pEntry = *(void**)((u8*)pEntry + 0x14);
        }

        spEntryTail__10RPGrpModel = NULL;
        spEntryHead__10RPGrpModel = NULL;
    }

    for (int i = 0; i < RPGrpModelManager::MAX_SCENE; i++) {
        RPGrpModelScene* pScene = pManager->mpModelScenes[i];
        if (pScene != NULL) {
            pScene->CalcDrawList();
        }
    }
}

extern "C" void fn_801ADFD0(RPGrpModelScene** pScenes) {
    for (int i = 0; i < RPGrpModelManager::MAX_SCENE; i++) {
        if (pScenes[i] != NULL) {
            pScenes[i]->mpScnRenderer->getScnRoot()->SetScnObjOption(
                nw4r::g3d::ScnObj::OPTID_DISABLE_CALC_WORLD, true);
            pScenes[i]->mpScnRenderer->CalcWorld();
            pScenes[i]->mpScnRenderer->getScnRoot()->SetScnObjOption(
                nw4r::g3d::ScnObj::OPTID_DISABLE_CALC_WORLD, false);
        }
    }
}

