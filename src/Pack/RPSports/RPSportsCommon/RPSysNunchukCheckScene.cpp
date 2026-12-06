#include <Pack/types_pack.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pObj, s32 freeFlag);
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, s32 freeFlag);
extern "C" void* __nw__FUl(u32 size);
extern "C" void* __nwa__FUl(u32 size);
extern "C" void fadeActiveCursor__18RPSysCursorDrawMgrFv(void* pMgr);
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void
changeSceneAfterFade__17RPSysSceneCreatorFlb(void* pCreator, s32 sceneId,
                                             bool fade);
extern "C" void* fn_801DF848(void* pMem);
extern "C" void fn_801E05A8(void* pObj, s32 arg1, s32 arg2);

// Extern Data
extern void* spInstance__18RPSysCursorDrawMgr;
extern void* spInstance__17RPSysProjectLocal;
extern void* spInstance__17RPSysSceneCreator;
extern void* spInstance__16RPSysQueuedScene;
extern void* lbl_804BF708;
extern u8 lbl_804BF615;
extern s32 lbl_804BDC0C;

/**
 * @brief Unknown object with a virtual interface
 */
class Unk801E3FE8Virtual {
public:
    virtual void vfn_08();
    virtual void vfn_0C();
    virtual void vfn_10();
    virtual void vfn_14();
};

/**
 * @brief Unknown scene object operated on by this unit
 */
struct Unk801E3FE8 {
    u8 pad_00[0x50];                 // at 0x0
    s32 field_50;                    // at 0x50
    u8 pad_54[0xD];                  // at 0x54
    u8 field_61;                     // at 0x61
    u8 pad_62[0x2];                  // at 0x62
    Unk801E3FE8Virtual* field_64;     // at 0x64
    u8 pad_68[0x4];                  // at 0x68
    void* field_6C;                  // at 0x6C
    void* field_70[4];               // at 0x70
    void* field_80[2];               // at 0x80
    void* field_88[4];               // at 0x88
};

/**
 * @brief Fades the active cursor
 */
extern "C" void fn_801E2DB8() {
    fadeActiveCursor__18RPSysCursorDrawMgrFv(spInstance__18RPSysCursorDrawMgr);
}

/**
 * @brief Unknown constructor
 *
 * @param pObj Object
 * @param arg1 Unknown
 * @param arg2 Unknown
 * @param arg3 Unknown
 * @param arg4 Unknown
 */
extern "C" void* fn_801E2C0C(Unk801E3FE8* pObj, s32 arg1, s32 arg2, s32 arg3,
                            s32 arg4) {
    *(s32*)((u8*)pObj + 0x28) = 0;
    *(s32*)((u8*)pObj + 0xC) = -1;
    *(s32*)((u8*)pObj + 0x24) = arg4;
    *(s32*)((u8*)pObj + 0x2C) = arg1;
    *(s32*)((u8*)pObj + 0x30) = arg2;
    *(s32*)((u8*)pObj + 0x34) = arg3;
    *(void**)((u8*)pObj + 0x20) = __nwa__FUl(0x90);

    void* pMem = __nw__FUl(0x100);

    if (pMem != NULL) {
        pMem = fn_801DF848(pMem);
    }

    *(void**)((u8*)pObj + 0x38) = pMem;
    fn_801E05A8(pObj, 0, 0);
    return pObj;
}

/**
 * @brief Gets the state for the given id
 *
 * @param id State id
 */
extern "C" s32 fn_801E325C(void*, s32 id) {
    switch (id) {
    case 3:
        return 0;
    case 6:
        return 1;
    case 5:
    case 14:
        return 2;
    case 7:
        return 3;
    case 4:
        return 4;
    default:
        return -1;
    }
}

/**
 * @brief Changes the scene depending on the current state
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E3440(Unk801E3FE8* pObj) {
    if (*(s32*)((u8*)spInstance__17RPSysProjectLocal + 0xC) == 0) {
        s32 state = *(s32*)((u8*)lbl_804BF708 + 0x8);

        if (state == 2) {
            changeSceneAfterFade__17RPSysSceneCreatorFlb(
                spInstance__17RPSysSceneCreator, 9, false);
        } else if (state == 1) {
            pObj->field_50 = 6;
        } else if (state == 0) {
            changeSceneAfterFade__17RPSysSceneCreatorFlb(
                spInstance__17RPSysSceneCreator, 10, false);
        }
    } else {
        changeSceneAfterFade__17RPSysSceneCreatorFlb(
            spInstance__17RPSysSceneCreator,
            *(s32*)((u8*)spInstance__16RPSysQueuedScene + 0x8), false);
    }
}

/**
 * @brief Draws this scene's layouts
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E3FE8(Unk801E3FE8* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_801E3FE8(Unk801E3FE8* pObj) {
    if (lbl_804BF615 != 0) {
        return;
    }

    switch (lbl_804BDC0C) {
    case 5:
        if (pObj->field_61 != 0) {
            return;
        }

        draw__11RPSysLayoutFv(pObj->field_6C);
        pObj->field_64->vfn_14();
        break;
    }
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_801E47A0(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((u8*)pObj + 0x44, 0);

        if (pObj != NULL) {
            __dt__Q23EGG5SceneFv(pObj, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Tests whether the current scene state is the nunchuk check
 */
extern "C" s32 fn_801E32B0() {
    if (*(s32*)((u8*)lbl_804BF708 + 0x8) == 2) {
        s32 id = *(s32*)((u8*)spInstance__16RPSysQueuedScene + 0x8);

        switch (id) {
        case 3:
            id = 0;
            break;
        case 6:
            id = 1;
            break;
        case 5:
        case 14:
            id = 2;
            break;
        case 7:
            id = 3;
            break;
        case 4:
            id = 4;
            break;
        default:
            id = -1;
            break;
        }

        return id == 3;
    }

    return *(s32*)((u8*)lbl_804BF708 + 0x4) == 3;
}

/**
 * @brief Adjustor thunk for the scene draw
 */
extern "C" void fn_801E4810(Unk801E3FE8* pObj) {
    fn_801E3FE8((Unk801E3FE8*)((u8*)pObj - 0x24));
}

/**
 * @brief Adjustor thunk for the scene destructor
 */
extern "C" void* fn_801E4818(void* pObj, s32 freeFlag) {
    void* (*pDtor)(void*, s32) = fn_801E47A0;
    return pDtor((u8*)pObj - 0x24, freeFlag);
}

/**
 * @brief Adjustor thunk for the host IO socket destructor
 */
extern "C" void* fn_801E4820(void* pObj, s32 freeFlag) {
    void* (*pDtor)(void*, s32) = fn_801E47A0;
    return pDtor((u8*)pObj - 0x44, freeFlag);
}

extern "C" s32 getSceneID__17RPSysSceneCreatorFQ217RPSysSceneCreator8ESportID(
    void* pCreator, s32 sportID);

/**
 * @brief Changes the scene depending on the current state
 */
extern "C" void fn_801E34B4() {
    if (*(s32*)((u8*)spInstance__17RPSysProjectLocal + 0xC) == 0) {
        s32 state = *(s32*)((u8*)lbl_804BF708 + 0x8);

        if (state == 2) {
            changeSceneAfterFade__17RPSysSceneCreatorFlb(
                spInstance__17RPSysSceneCreator,
                *(s32*)((u8*)spInstance__16RPSysQueuedScene + 0x8), false);
        } else if (state == 1) {
            void* pCreator = spInstance__17RPSysSceneCreator;
            changeSceneAfterFade__17RPSysSceneCreatorFlb(
                pCreator,
                getSceneID__17RPSysSceneCreatorFQ217RPSysSceneCreator8ESportID(
                    pCreator, *(s32*)((u8*)lbl_804BF708 + 0x4)),
                false);
        } else if (state == 0) {
            changeSceneAfterFade__17RPSysSceneCreatorFlb(
                spInstance__17RPSysSceneCreator,
                getSceneID__17RPSysSceneCreatorFQ217RPSysSceneCreator8ESportID(
                    spInstance__17RPSysSceneCreator,
                    *(s32*)((u8*)lbl_804BF708 + 0x4)),
                false);
        }
    } else {
        changeSceneAfterFade__17RPSysSceneCreatorFlb(
            spInstance__17RPSysSceneCreator,
            *(s32*)((u8*)spInstance__16RPSysQueuedScene + 0x8), false);
    }
}

extern "C" void configureNoBgm__13RPSndAudioMgrFv(void* pMgr);
extern void* spInstance__13RPSndAudioMgr;
extern void* spInstance__14RPSysPlayerMgr;

/**
 * @brief Initializes the nunchuk check from the current scene state
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E46B4(Unk801E3FE8* pObj) {
    configureNoBgm__13RPSndAudioMgrFv(spInstance__13RPSndAudioMgr);
    *(s32*)((u8*)pObj + 0x50) = 0;
    *(u8*)((u8*)pObj + 0x54) = 0;
    *(u16*)((u8*)pObj + 0x5A) = *(u32*)((u8*)spInstance__14RPSysPlayerMgr + 8);

    if (*(s32*)((u8*)spInstance__17RPSysProjectLocal + 0xC) == 0) {
        s32 state = *(s32*)((u8*)lbl_804BF708 + 0x8);
        s32 result;

        if (state == 2) {
            s32 id = *(s32*)((u8*)spInstance__16RPSysQueuedScene + 0x8);

            switch (id) {
            case 3:
                id = 0;
                break;
            case 6:
                id = 1;
                break;
            case 5:
            case 14:
                id = 2;
                break;
            case 7:
                id = 3;
                break;
            case 4:
                id = 4;
                break;
            default:
                id = -1;
                break;
            }

            result = id == 3;
        } else {
            result = *(s32*)((u8*)lbl_804BF708 + 0x4) == 3;
        }

        *(u8*)((u8*)pObj + 0x60) = result;
    } else {
        *(u8*)((u8*)pObj + 0x60) = 0;
    }
}

extern "C" f32* getActiveCursorPos__18RPSysCursorDrawMgrCFv(void* pMgr);
extern "C" s32 getActiveCursorPlayer__18RPSysCursorDrawMgrCFv(void* pMgr);
extern "C" s32 fn_801D0DB4(void* pObj, f32* pPos);
extern "C" void fn_801D0D5C(void* pObj, s32 player);
extern "C" void fn_801D0D24(void* pObj);
extern "C" void fn_801D0D44(void* pObj);
extern void* sInstance__Q23EGG17CoreControllerMgr;
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr,
                                                               s32 index);

/**
 * @brief Handles the nunchuk check's cursor input
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E333C(Unk801E3FE8* pObj) {
    f32 pos[2];
    f32* pPos =
        getActiveCursorPos__18RPSysCursorDrawMgrCFv(spInstance__18RPSysCursorDrawMgr);
    pos[0] = pPos[0];
    pos[1] = pPos[1];
    s32 player = getActiveCursorPlayer__18RPSysCursorDrawMgrCFv(
        spInstance__18RPSysCursorDrawMgr);

    if (fn_801D0DB4(pObj->field_64, pos) != 0) {
        if (*(u8*)((u8*)pObj + 0x68) == 0) {
            fn_801D0D5C(pObj->field_64, player);
            *(u8*)((u8*)pObj + 0x68) = 1;
        }

        void* pController = getNthController__Q23EGG17CoreControllerMgrFi(
            sInstance__Q23EGG17CoreControllerMgr, player);
        if (*(u32*)((u8*)pController + 0x18) & 0x800) {
            fn_801D0D24(pObj->field_64);
            pObj->field_50 = 4;
        }
    } else if (*(u8*)((u8*)pObj + 0x68) != 0) {
        fn_801D0D44(pObj->field_64);
        *(u8*)((u8*)pObj + 0x68) = 0;
    }

    void* pController = getNthController__Q23EGG17CoreControllerMgrFi(
        sInstance__Q23EGG17CoreControllerMgr, player);
    if ((*(u32*)((u8*)pController + 0x18) & 0x1400) && pObj->field_50 == 1) {
        fn_801D0D24(pObj->field_64);
        pObj->field_50 = 4;
    }
}

extern "C" void reset__11RPSysLayoutFv(void* pLayout);

/**
 * @brief Initializes the nunchuk check scene
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E4054(Unk801E3FE8* pObj) {
    *(u8*)((u8*)pObj + 0x61) = 0;
    configureNoBgm__13RPSndAudioMgrFv(spInstance__13RPSndAudioMgr);
    *(s32*)((u8*)pObj + 0x50) = 0;
    *(u8*)((u8*)pObj + 0x54) = 0;
    *(u16*)((u8*)pObj + 0x5A) = *(u32*)((u8*)spInstance__14RPSysPlayerMgr + 8);

    if (*(s32*)((u8*)spInstance__17RPSysProjectLocal + 0xC) == 0) {
        s32 state = *(s32*)((u8*)lbl_804BF708 + 0x8);
        s32 result;

        if (state == 2) {
            s32 id = *(s32*)((u8*)spInstance__16RPSysQueuedScene + 0x8);

            switch (id) {
            case 3:
                id = 0;
                break;
            case 6:
                id = 1;
                break;
            case 5:
            case 14:
                id = 2;
                break;
            case 7:
                id = 3;
                break;
            case 4:
                id = 4;
                break;
            default:
                id = -1;
                break;
            }

            result = id == 3;
        } else {
            result = *(s32*)((u8*)lbl_804BF708 + 0x4) == 3;
        }

        *(u8*)((u8*)pObj + 0x60) = result;
    } else {
        *(u8*)((u8*)pObj + 0x60) = 0;
    }

    *(u8*)((u8*)*(void**)((u8*)pObj + 0x84) + 0xB7) &= ~1;
    *(u8*)((u8*)*(void**)((u8*)pObj + 0x80) + 0xB7) &= ~1;
    pObj->field_64->vfn_0C();

    *(u8*)((u8*)pObj + 0x68) = 0;

    void* pCursor = *(void**)((u8*)pObj + 0x70);
    *(u8*)((u8*)pCursor + 0x0) = 0;
    *(u8*)((u8*)pCursor + 0x8) = 0;
    *(u8*)((u8*)pCursor + 0x9) = 0;
    *(u8*)((u8*)pCursor + 0x1) = 0;
    *(s32*)((u8*)pCursor + 0x4) = 0;
    *(u8*)((u8*)*(void**)((u8*)pCursor + 0xC) + 0xB7) &= ~1;
    *(u8*)((u8*)pObj + 0x55) = 0;

    pCursor = *(void**)((u8*)pObj + 0x74);
    *(u8*)((u8*)pCursor + 0x0) = 0;
    *(u8*)((u8*)pCursor + 0x8) = 0;
    *(u8*)((u8*)pCursor + 0x9) = 0;
    *(u8*)((u8*)pCursor + 0x1) = 0;
    *(s32*)((u8*)pCursor + 0x4) = 0;
    *(u8*)((u8*)*(void**)((u8*)pCursor + 0xC) + 0xB7) &= ~1;
    *(u8*)((u8*)pObj + 0x56) = 0;

    pCursor = *(void**)((u8*)pObj + 0x78);
    *(u8*)((u8*)pCursor + 0x0) = 0;
    *(u8*)((u8*)pCursor + 0x8) = 0;
    *(u8*)((u8*)pCursor + 0x9) = 0;
    *(u8*)((u8*)pCursor + 0x1) = 0;
    *(s32*)((u8*)pCursor + 0x4) = 0;
    *(u8*)((u8*)*(void**)((u8*)pCursor + 0xC) + 0xB7) &= ~1;
    *(u8*)((u8*)pObj + 0x57) = 0;

    pCursor = *(void**)((u8*)pObj + 0x7C);
    *(u8*)((u8*)pCursor + 0x0) = 0;
    *(u8*)((u8*)pCursor + 0x8) = 0;
    *(u8*)((u8*)pCursor + 0x9) = 0;
    *(u8*)((u8*)pCursor + 0x1) = 0;
    *(s32*)((u8*)pCursor + 0x4) = 0;
    *(u8*)((u8*)*(void**)((u8*)pCursor + 0xC) + 0xB7) &= ~1;
    *(u8*)((u8*)pObj + 0x58) = 0;

    reset__11RPSysLayoutFv(*(void**)((u8*)pObj + 0x6C));
}

extern "C" void __ct__Q23EGG6ScreenFv(void* pScreen);
extern "C" void __ct__19RPSysKokeshiGenInfoFv(void* pInfo);
extern "C" void __dt__19RPSysKokeshiGenInfoFv(void* pInfo, s32 freeFlag);
extern "C" void* __ct__16RPSysKokeshiIconFPC19RPSysKokeshiGenInfo(void* pIcon,
                                                                void* pInfo);
extern "C" void* fn_801D13BC(void* pObj, s32 arg1);
extern "C" void fn_801AF454(void* pRenderer);
extern "C" void fn_801AF58C(void* pRenderer, s32 arg1, void* pScreen);
extern "C" void CreateResourceList__20RPGrpModelResManagerFUs(void* pMgr,
                                                             u16 count);
extern u8 __vt__11RPGrpScreen[];
extern void* spCurrent__13RPGrpRenderer;
extern void* spCurrent__20RPGrpModelResManager;
extern f32 lbl_804C1EB0;

/**
 * @brief Sets up the nunchuk check scene's objects
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E4430(Unk801E3FE8* pObj) {
    void* pScreen;
    void* pRenderer = spCurrent__13RPGrpRenderer;

    pScreen = __nw__FUl(0x68);

    if (pScreen != NULL) {
        __ct__Q23EGG6ScreenFv(pScreen);
        f32 fovy = lbl_804C1EB0;

        *(void**)((u8*)pScreen + 0x38) = __vt__11RPGrpScreen;
        *(f32*)((u8*)pScreen + 0x1C) = fovy;
    }

    *(void**)((u8*)pObj + 0x48) = pScreen;

    if (*(s32*)((u8*)pScreen + 0x4) != 0) {
        *(u16*)((u8*)pScreen + 0x34) |= 1;
        *(s32*)((u8*)pScreen + 0x4) = 0;
    }

    fn_801AF58C(pRenderer, 0, *(void**)((u8*)pObj + 0x48));
    fn_801AF454(pRenderer);

    if (*(s32*)((u8*)spInstance__17RPSysProjectLocal + 0xC) == 0
            ? *(s32*)((u8*)lbl_804BF708 + 0x8) == 2
            : 0) {
        void* pCursor = __nw__FUl(0x30);

        if (pCursor != NULL) {
            pCursor = fn_801D13BC(pCursor, 1);
        }

        *(void**)((u8*)pObj + 0x64) = pCursor;
    } else {
        void* pCursor = __nw__FUl(0x30);

        if (pCursor != NULL) {
            pCursor = fn_801D13BC(pCursor, 0);
        }

        *(void**)((u8*)pObj + 0x64) = pCursor;
    }

    for (u8 i = 0; i < 4; i++) {
        pObj->field_70[i] = __nw__FUl(0x5C);
    }

    CreateResourceList__20RPGrpModelResManagerFUs(
        spCurrent__20RPGrpModelResManager, 0x100);
    configureNoBgm__13RPSndAudioMgrFv(spInstance__13RPSndAudioMgr);
    *(s32*)((u8*)pObj + 0x50) = 0;
    *(u8*)((u8*)pObj + 0x54) = 0;
    *(u16*)((u8*)pObj + 0x5A) = *(u32*)((u8*)spInstance__14RPSysPlayerMgr + 8);

    if (*(s32*)((u8*)spInstance__17RPSysProjectLocal + 0xC) == 0) {
        s32 state = *(s32*)((u8*)lbl_804BF708 + 0x8);
        s32 result;

        if (state == 2) {
            s32 id = *(s32*)((u8*)spInstance__16RPSysQueuedScene + 0x8);

            switch (id) {
            case 3:
                id = 0;
                break;
            case 6:
                id = 1;
                break;
            case 5:
            case 14:
                id = 2;
                break;
            case 7:
                id = 3;
                break;
            case 4:
                id = 4;
                break;
            default:
                id = -1;
                break;
            }

            result = id == 3;
        } else {
            result = *(s32*)((u8*)lbl_804BF708 + 0x4) == 3;
        }

        *(u8*)((u8*)pObj + 0x60) = result;
    } else {
        *(u8*)((u8*)pObj + 0x60) = 0;
    }

    u8 info[0x60];

    __ct__19RPSysKokeshiGenInfoFv(info);
    *(u16*)(info + 0x2C) = 0x80;
    *(u16*)(info + 0x2E) = 0x80;
    *(s32*)(info + 0x44) = 0;
    *(s32*)(info + 0x0) = 0;
    *(u8*)((u8*)pObj + 0x54) = 0;

    while (*(u8*)((u8*)pObj + 0x54) < *(s16*)((u8*)pObj + 0x5A)) {
        *(u8*)(info + 0x4) = *(u8*)((u8*)pObj + 0x54);

        void* pIcon = __nw__FUl(0xA8);

        if (pIcon != NULL) {
            pIcon = __ct__16RPSysKokeshiIconFPC19RPSysKokeshiGenInfo(pIcon,
                                                                    info);
        }

        pObj->field_88[*(u8*)((u8*)pObj + 0x54)] = pIcon;
        *(u8*)((u8*)pObj + 0x54) = *(u8*)((u8*)pObj + 0x54) + 1;
    }

    __dt__19RPSysKokeshiGenInfoFv(info, -1);
}
