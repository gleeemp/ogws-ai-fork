#include <Pack/types_pack.h>
#include <decomp/decomp.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>

// Extern Functions
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, s32 freeFlag);
extern "C" void fn_801FF6F0(void* pObj, EGG::Archive* pArchive, void* arg,
                            EGG::Archive* pEffectArchive);
extern "C" void fn_801D59B8(void* pObj, int arg);
extern "C" void fn_801EA90C(void* pObj, void* pArchive);
extern "C" void fn_801EC3C4(void* pObj) DECOMP_DONT_INLINE;
extern "C" void* fn_801ECB90(void* pObj, s32 freeFlag) DECOMP_DONT_INLINE;
extern "C" u8 fn_801CEA8C();
extern "C" s32 fn_801CEA94();
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void fn_801D57E4(void* pObj);
extern "C" void fn_801D7960(void* pOut, void* pObj);
extern "C" void fn_801EA7CC(void* pObj, void* pPos);
extern "C" void fn_801EA7EC(void* pObj);
extern "C" void calc__11RPSysLayoutFv(void* pLayout);

// Extern Data
extern s32 sTVMode__Q23EGG6Screen;
extern u8* lbl_804BF708;
extern "C" char lbl_803876FC[];

/**
 * @brief Unknown function
 */
extern "C" void fn_801EC3C0() {}

/**
 * @brief Gets the current TV mode
 *
 * @return TV mode
 */
extern "C" s32 fn_801EC6D4() {
    return sTVMode__Q23EGG6Screen;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_801ECB90(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__Q23EGG5SceneFv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Virtual object, as seen by this unit
 */
struct UnkVirtual {
    virtual void VF_08(void* pArg);               // at 0x8
    virtual void VF_0C(void* pArg1, void* pArg2); // at 0xC
    virtual void VF_10();                         // at 0x10
    virtual void VF_14();                         // at 0x14
    virtual void VF_18();                         // at 0x18
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801EC474 {
    u8 pad_000[0x4C];  // at 0x0
    u32 m4C;           // at 0x4C (menu state)
    s32 m50;           // at 0x50
    s32 m54;           // at 0x54 (frame timer)
    u8 pad_058[0x60 - 0x58]; // at 0x58
    void* field_060;   // at 0x60
    void* field_064;   // at 0x64
    void* field_068;   // at 0x68
    Unk801FE230* field_06C; // at 0x6C
    void* field_070;   // at 0x70
    void* field_074;   // at 0x74
};

extern "C" void fn_801EC034(Unk801EC474* pObj);
extern "C" void fn_801ECA7C(s32);

/**
 * @brief Loads the training menu scene's resources
 *
 * @param pObj Object
 */
extern "C" void fn_801EC6DC(Unk801EC474* pObj) {
    void* pHeap;
    EGG::Archive* pCommon = RPSysResourceManager::LoadGameCommonArchive(-1, 0);
    EGG::Archive* pLocal = RPSysResourceManager::LoadGameLocalArchive(-1, 0);
    pHeap = *(void**)((u8*)RPSysResourceManager::instance() + 0x30);

    ((UnkVirtual*)pObj->field_068)->VF_0C(pLocal, pHeap);
    fn_801FF6F0(pObj->field_06C, pLocal, pHeap, pCommon);
    *(u32*)((u8*)pObj->field_06C + 0xC0) = (u32)pObj->field_060;
    *(u32*)((u8*)pObj->field_068 + 0x90) = (u32)pObj->field_060;
    ((UnkVirtual*)pObj->field_060)->VF_08(pLocal);
    fn_801D59B8(pObj->field_064, 0);
    fn_801EA90C(pObj->field_070, pCommon);

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(0);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pLocal, (const char*)(lbl_803876FC + 0x160), 0);
    pAccessor->mountArchive(pFile, 0);
    pObj->field_074 =
        RPSysLayout::create(0, pAccessor, (const char*)(lbl_803876FC + 0x16F));
}

/**
 * @brief Updates the training menu scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801EC474(Unk801EC474* pObj) {
    u8 pos[0x10];

    fn_801D57E4(pObj->field_064);
    fn_801D7960(pos, pObj->field_060);
    fn_801EA7CC(pObj->field_070, pos);
    fn_801EA7EC(pObj->field_070);
    calc__11RPSysLayoutFv(pObj->field_074);
    fn_801EC034(pObj);
    ((UnkVirtual*)pObj->field_068)->VF_14();
    ((UnkVirtual*)pObj->field_06C)->VF_14();
    ((UnkVirtual*)pObj->field_060)->VF_10();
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

extern f32 lbl_804C1F80;
extern "C" u8 lbl_80387648[];

/**
 * @brief Runs the training menu's state machine
 *
 * @param pObj Training menu scene
 */
// TODO(fork): 80.11% registers: case 6 still differs in register allocation and the
// stack frame (0x50 here, 0x70 retail); the jump table is an external symbol, so 100%
// cannot come from C alone.
extern "C" void fn_801EC034(Unk801EC474* pObj) {
    switch (pObj->m4C) {
    case 0:
        if (pObj->m54 < 0) {
            pObj->m4C = 1;
            pObj->m54 = 0x1E;
            fn_801ECA7C(0);
        } else {
            pObj->m54 = pObj->m54 - 1;
        }
        break;
    case 1:
        if (fn_801FF36C(pObj->field_06C) != 0) {
            pObj->m4C = 2;
        }
        break;
    case 2:
        fn_801FEFC0(pObj->field_06C);
        pObj->m4C = 4;
        pObj->m54 = 0x1E;
        break;
    case 3:
        RPSysSceneCreator::instance()->changeSceneAfterFade(
            RPSysSceneCreator::ESceneID_RPSportsMainScene, false);
        break;
    case 4:
        if (pObj->m54 < 0) {
            fn_801FE454(pObj->field_06C);
            if (fn_801FEEA0(pObj->field_06C) != 0) {
                pObj->m4C = 5;
                pObj->m54 = 0x10;
                fn_801FD730(pObj->field_068, pObj->field_06C->mUnk88);
            } else if (fn_801FEEB4(pObj->field_06C) != 0) {
                pObj->m4C = 3;
            }
        } else {
            pObj->m54 = pObj->m54 - 1;
        }
        break;
    case 5: {
        if (pObj->m54 < 0) {
            pObj->m4C = 7;
            fn_801FEF64(pObj->field_06C);
        } else {
            s32 t = pObj->m54 - 1;
            s32 d = pObj->m50 / 16;
            pObj->m54 = t;

            f32 a = (f32)(d * -(16 - t));
            nw4r::math::VEC2 posA(a, lbl_804C1F80);
            fn_801FEE6C(pObj->field_06C, &posA);

            f32 b = (f32)(d * (16 - (16 - t)));
            if (t <= 0) {
                b = lbl_804C1F80;
            }
            nw4r::math::VEC2 posB(b, lbl_804C1F80);
            fn_801FD8E0(pObj->field_068, &posB);
        }
        break;
    }
    case 6: {
        if (pObj->m54 < 0) {
            pObj->m4C = 4;
            fn_801FD6E8(pObj->field_068);
        } else {
            s32 t = pObj->m54 - 1;
            s32 d = pObj->m50 / 16;
            s32 rem = 16 - t;
            pObj->m54 = t;

            f32 a = (f32)(d * rem);
            nw4r::math::VEC2 posA(a, lbl_804C1F80);
            fn_801FD8E0(pObj->field_068, &posA);

            f32 b = (f32)(d * (rem - 16));
            if (t <= 0) {
                b = lbl_804C1F80;
            }
            nw4r::math::VEC2 posB(b, lbl_804C1F80);
            fn_801FEE6C(pObj->field_06C, &posB);
        }
        break;
    }
    case 7:
        fn_801FD3C8(pObj->field_068);
        if (fn_801FD71C(pObj->field_068) != 0) {
            pObj->m4C = 8;
        } else if (fn_801FD708(pObj->field_068) != 0) {
            pObj->m4C = 6;
            pObj->m54 = 0x10;
            fn_801FEEC8(pObj->field_06C);
        }
        break;
    case 8: {
        u32* pEntry =
            (u32*)(lbl_80387648 + pObj->field_06C->mUnk88 * 0xC);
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
extern "C" void fn_801EC3C4(void* pArg) {
    Unk801EC474* pObj = (Unk801EC474*)pArg;

    if (fn_801CEA8C() != 1) {
        return;
    }
    if (fn_801CEA94() != 5) {
        return;
    }

    draw__11RPSysLayoutFv(pObj->field_074);
    ((UnkVirtual*)pObj->field_068)->VF_18();
    ((UnkVirtual*)pObj->field_06C)->VF_18();
    ((UnkVirtual*)pObj->field_060)->VF_14();
    ((UnkVirtual*)((u8*)pObj->field_06C + 0xC8))->VF_14();
    ((UnkVirtual*)((u8*)pObj->field_068 + 0x98))->VF_14();
}

/**
 * @brief Opens the training games in the save data
 */
extern "C" void fn_801ECA7C(s32) {
    u8* pConfig = lbl_804BF708;

    if (*(s32*)(pConfig + 8) != 0) {
        return;
    }

    RPSysSaveDataMgr* pSaveDataMgr = RPSysSaveDataMgr::instance();
    s32 mode = *(s32*)(pConfig + 4);
    s32 index = *(s32*)(pConfig + 0xC);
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
    return fn_801EC3C4((u8*)pObj - 0x24);
}

//! @brief Adjustor thunk
extern "C" void* fn_801ECBF4(void* pObj, s32 freeFlag) {
    return fn_801ECB90((u8*)pObj - 0x24, freeFlag);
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
extern "C" void* fn_801D5BB0(void* pObj, s32 a, s32 b, s32 c);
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

    pObj = ::operator new(0x28);
    if (pObj != NULL) {
        pObj = fn_801D5BB0(pObj, 0, 0, 2);
    }
    pScene->mp64 = pObj;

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
