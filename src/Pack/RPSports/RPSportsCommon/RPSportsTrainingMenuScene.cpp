#include <Pack/types_pack.h>
#include <decomp/decomp.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsTrainingMenuScene/RPSportsTrainingMenuScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>

// Extern Functions
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, s32 freeFlag);
extern "C" void fn_801FF6F0(void* pObj, EGG::Archive* pArchive, void* arg,
                            EGG::Archive* pEffectArchive);
extern "C" void fn_801D59B8(void* pObj, int arg);
extern "C" void fn_801EA90C(void* pObj, void* pArchive);
extern "C" void fn_801EC3C4(RPSportsTrainingMenuScene* pObj) DECOMP_DONT_INLINE;
extern "C" u8 fn_801CEA8C();
extern "C" s32 fn_801CEA94();
extern "C" void fn_801D57E4(void* pObj);
extern "C" void fn_801D7960(void* pOut, void* pObj);
extern "C" void fn_801EA7CC(void* pObj, void* pPos);
extern "C" void fn_801EA7EC(void* pObj);

// Extern Data
extern s32 sTVMode__Q23EGG6Screen;
extern u8* lbl_804BF708;
extern "C" const char lbl_803876FC[];

/**
 * @brief Unknown function
 */
extern "C" void fn_801EC3C0() {}

/**
 * @brief Destructor
 */
RPSportsTrainingMenuScene::~RPSportsTrainingMenuScene() {}

/**
 * @brief Gets the current TV mode
 *
 * @return TV mode
 */
extern "C" s32 fn_801EC6D4() DECOMP_DONT_INLINE;
extern "C" s32 fn_801EC6D4() {
    return sTVMode__Q23EGG6Screen;
}

/**
 * @brief Interface of the menu frame at 0x60 of RPSportsTrainingMenuScene
 * @details The object is an RPSysLytMenuFrame (0x288 bytes, RPSysLytMenuFrame.h)
 * whose dispatch table sits at 0x0. The slots below are the ones this unit
 * calls, named after what their targets do.
 */
class RPSysLytMenuFrameIface {
public:
    virtual void createLayout(void* pArchive); // at 0x8
    virtual void v0C();                        // at 0xC
    virtual void updateAnm();                  // at 0x10
    virtual void draw();                       // at 0x14
};

/**
 * @brief Interface of the menu object at 0x68 of RPSportsTrainingMenuScene
 * @details 0x2FC bytes, vtable lbl_803C3050. Its methods are the fn_801FD...
 * functions of RPSports_801FD328.cpp.
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk801FD328Iface {
public:
    virtual void init();                                      // at 0x8
    virtual void create(EGG::Archive* pArchive, void* pHeap); // at 0xC
    virtual void bindAnm();                                   // at 0x10
    virtual void update();                                    // at 0x14
    virtual void draw();                                      // at 0x18
    virtual void v1C();                                       // at 0x1C

    char unk04[0x90 - 0x4];     // at 0x4
    u32 mUnk90;                // at 0x90
    char unk94[0x98 - 0x94];    // at 0x94
    Unk801FE230Cursor mCursor; // at 0x98
};

extern "C" void fn_801EC034(RPSportsTrainingMenuScene* pObj);
extern "C" void fn_801ECA7C(s32);

/**
 * @brief Loads the training menu scene's resources
 *
 * @param pObj Object
 */
extern "C" void fn_801EC6DC(RPSportsTrainingMenuScene* pObj) {
    void* pHeap;
    EGG::Archive* pCommon = RPSysResourceManager::LoadGameCommonArchive(-1, 0);
    EGG::Archive* pLocal = RPSysResourceManager::LoadGameLocalArchive(-1, 0);
    pHeap = RPSysResourceManager::instance()->mpStaticLocalArchive;

    pObj->mp68->create(pLocal, pHeap);
    fn_801FF6F0(pObj->mpTrainingMenu, pLocal, pHeap, pCommon);
    pObj->mpTrainingMenu->mpUnkC0 = pObj->mpMenuFrame;
    pObj->mp68->mUnk90 = (u32)pObj->mpMenuFrame;
    ((RPSysLytMenuFrameIface*)pObj->mpMenuFrame)->createLayout(pLocal);
    fn_801D59B8(pObj->mp64, 0);
    fn_801EA90C(pObj->mp70, pCommon);

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(0);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pLocal, (const char*)(lbl_803876FC + 0x160), 0);
    pAccessor->mountArchive(pFile, 0);
    pObj->mpLayout =
        RPSysLayout::create(0, pAccessor, (const char*)(lbl_803876FC + 0x16F));
}

/**
 * @brief Updates the training menu scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801EC474(RPSportsTrainingMenuScene* pObj) {
    u8 pos[0x10];

    fn_801D57E4(pObj->mp64);
    fn_801D7960(pos, pObj->mpMenuFrame);
    fn_801EA7CC(pObj->mp70, pos);
    fn_801EA7EC(pObj->mp70);
    pObj->mpLayout->calc();
    fn_801EC034(pObj);
    pObj->mp68->update();
    pObj->mpTrainingMenu->update();
    ((RPSysLytMenuFrameIface*)pObj->mpMenuFrame)->updateAnm();
}

// Extern Functions (training menu state machine)
extern "C" s32 fn_801FF36C(void* pObj);
extern "C" void fn_801FEFC0(void* pObj);
extern "C" void fn_801FE454(void* pObj);
extern "C" s32 fn_801FEEA0(void* pObj);
extern "C" s32 fn_801FEEB4(void* pObj);
extern "C" void fn_801FEF64(void* pObj);
extern "C" void fn_801FEE6C(void* pObj, void* pPos);
extern "C" void fn_801FD730(void* pObj, s32 value);
extern "C" void fn_801FD8E0(void* pObj, void* pPos);
extern "C" void fn_801FD6E8(void* pObj);
extern "C" void fn_801FD3C8(void* pObj);
extern "C" s32 fn_801FD71C(void* pObj);
extern "C" s32 fn_801FD708(void* pObj);
extern "C" void fn_801FEEC8(void* pObj);

extern const f32 lbl_804C1F80;
extern "C" const u8 lbl_80387648[];

/**
 * @brief Runs the training menu's state machine
 *
 * @param pObj Training menu scene
 */
// TODO(fork): 80.11% registers: case 6 still differs in register allocation and the
// stack frame (0x50 here, 0x70 retail); the jump table is an external symbol, so 100%
// cannot come from C alone.
extern "C" void fn_801EC034(RPSportsTrainingMenuScene* pObj) {
    switch (pObj->mState) {
    case 0:
        if (pObj->mTimer < 0) {
            pObj->mState = 1;
            pObj->mTimer = 0x1E;
            fn_801ECA7C(0);
        } else {
            pObj->mTimer = pObj->mTimer - 1;
        }
        break;
    case 1:
        if (fn_801FF36C(pObj->mpTrainingMenu) != 0) {
            pObj->mState = 2;
        }
        break;
    case 2:
        fn_801FEFC0(pObj->mpTrainingMenu);
        pObj->mState = 4;
        pObj->mTimer = 0x1E;
        break;
    case 3:
        RPSysSceneCreator::instance()->changeSceneAfterFade(
            RPSysSceneCreator::ESceneID_RPSportsMainScene, false);
        break;
    case 4:
        if (pObj->mTimer < 0) {
            fn_801FE454(pObj->mpTrainingMenu);
            if (fn_801FEEA0(pObj->mpTrainingMenu) != 0) {
                pObj->mState = 5;
                pObj->mTimer = 0x10;
                fn_801FD730(pObj->mp68, pObj->mpTrainingMenu->mUnk88);
            } else if (fn_801FEEB4(pObj->mpTrainingMenu) != 0) {
                pObj->mState = 3;
            }
        } else {
            pObj->mTimer = pObj->mTimer - 1;
        }
        break;
    case 5: {
        if (pObj->mTimer < 0) {
            pObj->mState = 7;
            fn_801FEF64(pObj->mpTrainingMenu);
        } else {
            s32 t = pObj->mTimer - 1;
            s32 d = pObj->mUnk50 / 16;
            pObj->mTimer = t;

            f32 a = (f32)(d * -(16 - t));
            nw4r::math::VEC2 posA(a, lbl_804C1F80);
            fn_801FEE6C(pObj->mpTrainingMenu, &posA);

            f32 b = (f32)(d * (16 - (16 - t)));
            if (t <= 0) {
                b = lbl_804C1F80;
            }
            nw4r::math::VEC2 posB(b, lbl_804C1F80);
            fn_801FD8E0(pObj->mp68, &posB);
        }
        break;
    }
    case 6: {
        if (pObj->mTimer < 0) {
            pObj->mState = 4;
            fn_801FD6E8(pObj->mp68);
        } else {
            s32 t = pObj->mTimer - 1;
            s32 d = pObj->mUnk50 / 16;
            s32 rem = 16 - t;
            pObj->mTimer = t;

            f32 a = (f32)(d * rem);
            nw4r::math::VEC2 posA(a, lbl_804C1F80);
            fn_801FD8E0(pObj->mp68, &posA);

            f32 b = (f32)(d * (rem - 16));
            if (t <= 0) {
                b = lbl_804C1F80;
            }
            nw4r::math::VEC2 posB(b, lbl_804C1F80);
            fn_801FEE6C(pObj->mpTrainingMenu, &posB);
        }
        break;
    }
    case 7:
        fn_801FD3C8(pObj->mp68);
        if (fn_801FD71C(pObj->mp68) != 0) {
            pObj->mState = 8;
        } else if (fn_801FD708(pObj->mp68) != 0) {
            pObj->mState = 6;
            pObj->mTimer = 0x10;
            fn_801FEEC8(pObj->mpTrainingMenu);
        }
        break;
    case 8: {
        u32* pEntry =
            (u32*)(lbl_80387648 + pObj->mpTrainingMenu->mUnk88 * 0xC);
        u8* pConfig = lbl_804BF708;
        *(s32*)(pConfig + 4) = pEntry[0];
        *(s32*)(pConfig + 0xC) = pEntry[1];
        RPSysSceneCreator::instance()->changeSceneAfterFade(2, false);
        break;
    }
    }
}

/**
 * @brief Draws the training menu scene
 *
 * @param pArg Unknown object
 */
extern "C" void fn_801EC3C4(RPSportsTrainingMenuScene* pObj) {
    if (fn_801CEA8C() != 1) {
        return;
    }
    if (fn_801CEA94() != 5) {
        return;
    }

    pObj->mpLayout->draw();
    pObj->mp68->draw();
    pObj->mpTrainingMenu->draw();
    ((RPSysLytMenuFrameIface*)pObj->mpMenuFrame)->draw();
    pObj->mpTrainingMenu->mCursor.draw();
    pObj->mp68->mCursor.draw();
}

/**
 * @brief Opens the training games in the save data
 */
extern "C" void fn_801ECA7C(s32) {
    Unk801FE230Sys* pSys = (Unk801FE230Sys*)lbl_804BF708;

    if (pSys->mState != 0) {
        return;
    }

    RPSysSaveDataMgr* pSaveDataMgr = RPSysSaveDataMgr::instance();
    s32 mode = pSys->mMode;
    s32 index = pSys->mOffset;
    RPSportsSystemData systemData = pSaveDataMgr->getSportsSystemData();

    switch (mode) {
    case 0:
        mode = 1;
        break;
    case 1:
        mode = 0;
        break;
    case 2:
        mode = 3;
        break;
    case 3:
        mode = 4;
        break;
    case 4:
        mode = 2;
        break;
    }

    if (index != 2) {
        index++;
    }

    index += mode * 3;

    for (s32 i = 0; i < 15; i++) {
        if (i == index) {
            systemData.setGameOpen(index, 1);
        } else {
            systemData.setGameOpen(i, 0);
        }
    }

    pSaveDataMgr->setSportsSystemData(systemData);
}

//! @brief Adjustor thunk
extern "C" void fn_801ECBEC(void* pObj) {
    return fn_801EC3C4((RPSportsTrainingMenuScene*)((u8*)pObj - 0x24));
}

/**
 * @brief Scene fields touched by fn_801EC804
 */
struct Unk801EC804Scene {
    u8 pad_00[0x58];                // at 0x0
    RPGrpScreen* mpScreen;          // at 0x58
    RPSysLytResAccessor* mpAccessor; // at 0x5C
    void* mp60;                     // at 0x60
    void* mp64;                     // at 0x64
    void* mp68;                     // at 0x68
    void* mp6C;                     // at 0x6C
    void* mp70;                     // at 0x70
};

/**
 * @brief Interface of the two objects created at 0x68 and 0x6C
 */
class Unk801EC804Iface {
public:
    virtual void mUnk08(); // at 0x8
};

extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void* fn_801D8654(void* pObj, s32 arg);
extern "C" void* fn_801EAA34(void* pObj, s32 a, s32 b);
extern "C" void* fn_801C9C8C(void* pObj);
extern "C" u32 lbl_803C3050[];
extern "C" u32 lbl_803C3168[];
extern "C" void* lbl_804BF720;

/**
 * @brief Builds the training menu scene's graphics objects
 */
extern "C" void fn_801EC804(Unk801EC804Scene* pScene) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    lbl_804BF720 = pScene;
    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x100);

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 0, NULL, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 1, NULL, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 2, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    pScene->mpScreen = pScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(pRenderer, 1, pScene->mpScreen);

    pScene->mpAccessor = RPSysLytResAccessor::create(NULL);

    void* pObj = ::operator new(0x288);
    if (pObj != NULL) {
        pObj = fn_801D8654(pObj, 0);
    }
    pScene->mp60 = pObj;

    pScene->mp64 = new RPSportsMenuBgModel(0, 0, 2);

    pObj = ::operator new(0x28);
    if (pObj != NULL) {
        pObj = fn_801EAA34(pObj, 2, 1);
    }
    pScene->mp70 = pObj;

    pObj = ::operator new(0x2FC);
    if (pObj != NULL) {
        *(void**)pObj = lbl_803C3050;
        fn_801C9C8C((u8*)pObj + 0x98);
    }
    pScene->mp68 = pObj;

    pObj = ::operator new(0x348);
    if (pObj != NULL) {
        *(void**)pObj = lbl_803C3168;
        fn_801C9C8C((u8*)pObj + 0xC8);
    }
    pScene->mp6C = pObj;

    ((Unk801EC804Iface*)pScene->mp68)->mUnk08();
    ((Unk801EC804Iface*)pScene->mp6C)->mUnk08();

    new RPGrpCamera();

    pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(RPGrpRenderer::GetCurrent(), 3, pScreen);

    RPGrpRenderer::GetCurrent()->GetView(3)->SetDrawScene(2);
    fn_801AF454(pRenderer);
}

// Extern Functions (fn_801EC510)
extern "C" void fn_801D5888(void* pObj);
extern "C" void fn_801EA890(void* pObj);

// Extern Data (fn_801EC510)
extern "C" u16 sTVModeWidths__Q23EGG6Screen;

/**
 * @brief Re-initializes the training menu scene
 *
 * @param pObj Training menu scene
 */
// TODO(fork): 99.34% registers: the audio manager and the sound name are
// swapped (pAudio in r30, pName in r29; retail r29/r30); the two words at 0x44
// and 0x48 are still raw offsets.
extern "C" void fn_801EC510(RPSportsTrainingMenuScene* pObj) {
    ((RPSysLytMenuFrameIface*)pObj->mpMenuFrame)->v0C();
    pObj->mpTrainingMenu->v10();
    ((Unk801FD328Iface*)pObj->mp68)->bindAnm();

    *(u32*)(lbl_804BF708 + 8) = 0;
    *(u32*)((u8*)pObj + 0x44) = 0;
    *(u32*)((u8*)pObj + 0x48) = 0;
    pObj->mState = 2;
    pObj->mUnk50 = (&sTVModeWidths__Q23EGG6Screen)[fn_801EC6D4()];

    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();
    fn_801D5888(pObj->mp64);
    fn_801EA890(pObj->mp70);

    const char* pName = lbl_803876FC + 0x14B;
    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
    u32 id = pAudio->changeNameToIdRP(pName);
    if (pAudio->getStreamHandle()->detail_GetAttachedSound() != NULL &&
        id == pAudio->getStreamSoundId()) {
        return;
    }
    if (pAudio->isFanfareDisabled()) {
        return;
    }
    nw4r::snd::detail::BasicSound* pSound =
        pAudio->getStreamHandle()->detail_GetAttachedSound();
    if (pSound != NULL) {
        pSound->Stop(0);
    }
    pAudio->resetStreamTick();
    pAudio->startSound(pAudio->getStreamHandle(),
                       pAudio->changeNameToIdRP(pName));
}
