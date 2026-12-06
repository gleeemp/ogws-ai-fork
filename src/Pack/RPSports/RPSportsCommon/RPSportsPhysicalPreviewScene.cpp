#include <Pack/RPGraphics.h>
#include <Pack/types_pack.h>

//! Object with a virtual table used to reproduce virtual dispatches
class VtObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
};

// Declarations of data defined in other units
extern "C" u8* lbl_804BF708;

// Declarations of functions defined in other units
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int freeFlag);
extern "C" void __dl__FPv(void* pMem);
extern "C" u8 fn_801CEA8C();
extern "C" s32 fn_801CEA94();
extern "C" void draw__11RPSysLayoutFv(void* pLayout);

//! Destructor of the main object of this unit
extern "C" void* fn_801EE2E8(void* pObj, int freeFlag);

//! Destructor of the second object of this unit
extern "C" void fn_801ED7EC(u8* pObj);

/**
 * @brief Dispatches the object at offset 0x48
 *
 * @param pObj Object
 */
extern "C" void fn_801ED7D8(u8* pObj) {
    ((VtObject*)*(void**)(pObj + 0x48))->v5();
}

/**
 * @brief Draws the preview when the current scene is active
 *
 * @param pObj Object
 */
extern "C" void fn_801ED7EC(u8* pObj) {
    if ((u8)fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        draw__11RPSysLayoutFv(*(void**)(pObj + 0x5C));

        ((VtObject*)*(void**)(pObj + 0x48))->v4();
    }
}

// Declarations of functions defined in other units
extern "C" void* LoadGameLocalArchive__20RPSysResourceManagerFlPQ23EGG4Heap(long id,
                                                                           void* pHeap);
extern "C" void* spInstance__20RPSysResourceManager;
extern "C" void fn_801D59B8(void* pObj, int arg);
extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    void* pArchive, const char* pName, u32* pSize);
extern "C" void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor, void* pFile,
                                                          const char* pName);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" char lbl_803878D8[];

/**
 * @brief Interface of the virtual object at offset 0x48
 */
class Unk801EE0C8Iface {
public:
    virtual void unk08();                  // at 0x8
    virtual void unk0C(void* p1, void* p2); // at 0xC
};

extern "C" void fn_801D57E4(void* pObj);
extern "C" void calc__11RPSysLayoutFv(void* pLayout);
extern "C" void* spInstance__17RPSysSceneCreator;
extern "C" s32 getSceneID__17RPSysSceneCreatorFQ217RPSysSceneCreator8ESportID(
    void* pCreator, s32 sport);
extern "C" void changeSceneAfterFade__17RPSysSceneCreatorFlb(void* pCreator,
                                                            s32 scene, bool flag);
extern "C" bool fn_80205E84(void* pObj);
extern "C" void fn_80205D10(void* pObj);

/**
 * @brief Updates this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED84C(u8* pObj) {
    fn_801D57E4(*(void**)(pObj + 0x58));
    calc__11RPSysLayoutFv(*(void**)(pObj + 0x5C));

    s32 state = *(s32*)(pObj + 0x50);
    if (state == 2) {
        *(s32*)(pObj + 0x50) = 6;
    } else if (state == 3) {
        return;
    } else if (state == 4) {
        return;
    } else if (state == 5) {
        return;
    } else if (state == 6) {
        changeSceneAfterFade__17RPSysSceneCreatorFlb(
            spInstance__17RPSysSceneCreator,
            getSceneID__17RPSysSceneCreatorFQ217RPSysSceneCreator8ESportID(
                spInstance__17RPSysSceneCreator, *(s32*)(lbl_804BF708 + 0x4)),
            false);
    } else {
        if (fn_80205E84(*(void**)(pObj + 0x48))) {
            getSceneID__17RPSysSceneCreatorFQ217RPSysSceneCreator8ESportID(
                spInstance__17RPSysSceneCreator, *(s32*)(lbl_804BF708 + 0x4));
            changeSceneAfterFade__17RPSysSceneCreatorFlb(
                spInstance__17RPSysSceneCreator, 2, false);
        } else {
            ((VtObject*)*(void**)(pObj + 0x48))->v3();
            fn_80205D10(*(void**)(pObj + 0x48));
        }
    }
}

//! Screen object as laid out in memory
struct UnkScreen {
    u8 pad_00[0x4];  // at 0x0
    u32 field_04;    // at 0x4
    u8 pad_08[0x2C]; // at 0x8
    u16 field_34;    // at 0x34
};

extern "C" void* __nw__FUl(u32 size);
extern "C" void* spCurrent__13RPGrpRenderer;
extern "C" void* spCurrent__20RPGrpModelResManager;
extern "C" void* spCurrent__17RPGrpModelManager;
extern "C" u8 lbl_803C34B8[];
extern "C" void fn_801AE1B4(void* pManager, u8 index, void* p1, void* p2, void* p3,
                           void* p4);
extern "C" void fn_801AF58C(void* pRenderer, int idx, void* pScreen);
extern "C" void fn_801AF454(void* pRenderer);
extern "C" void* fn_801D5BB0(void* pObj, int a1, int a2, int a3);

/**
 * @brief Creates this scene's objects
 *
 * @param pObj Scene
 */
extern "C" void fn_801EE18C(u8* pObj) {
    void* pRenderer = spCurrent__13RPGrpRenderer;
    void* pResMgr = spCurrent__20RPGrpModelResManager;

    ((RPGrpModelResManager*)pResMgr)->CreateResourceList(0x100);
    fn_801AE1B4(spCurrent__17RPGrpModelManager, 0, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    *(RPGrpScreen**)(pObj + 0x4C) = pScreen;
    if (((UnkScreen*)pScreen)->field_04 != 0) {
        ((UnkScreen*)pScreen)->field_34 |= 1;
        ((UnkScreen*)pScreen)->field_04 = 0;
    }
    fn_801AF58C(pRenderer, 1, *(void**)(pObj + 0x4C));

    void* pObj48 = __nw__FUl(0x78);
    if (pObj48 != NULL) {
        *(void**)pObj48 = lbl_803C34B8;
    }
    *(void**)(pObj + 0x48) = pObj48;
    ((VtObject*)pObj48)->v0();

    void* pObj58 = __nw__FUl(0x28);
    if (pObj58 != NULL) {
        pObj58 = fn_801D5BB0(pObj58, 0, 0, 1);
    }
    *(void**)(pObj + 0x58) = pObj58;

    fn_801AF454(pRenderer);

    u8* p = lbl_804BF708;
    u32 idx = *(u32*)(p + 0xB0);
    *(u32*)(p + 0x4) = *(u32*)(p + 0xB4 + idx * 4);
    idx = *(u32*)(p + 0xB0);
    *(u32*)(p + 0xC) = *(u32*)(p + 0xC0 + idx * 4);
    idx = *(u32*)(p + 0xB0) + 1;
    *(u32*)(p + 0xB0) = idx;
    *(u32*)(pObj + 0x44) = idx;
}

/**
 * @brief Loads this scene's resources
 *
 * @param pObj Scene
 */
extern "C" void fn_801EE0C8(u8* pObj) {
    void* pLocal = LoadGameLocalArchive__20RPSysResourceManagerFlPQ23EGG4Heap(-1, NULL);

    ((Unk801EE0C8Iface*)*(void**)(pObj + 0x48))
        ->unk0C(pLocal, *(void**)((u8*)spInstance__20RPSysResourceManager + 0x30));

    fn_801D59B8(*(void**)(pObj + 0x58), 0);

    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        pLocal, lbl_803878D8 + 0x80, NULL);
    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);
    *(void**)(pObj + 0x5C) =
        create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(NULL, pAccessor,
                                                                   lbl_803878D8 + 0x8F);
}

/**
 * @brief Gets the preview slot index from the current selection
 * @return Slot index, or 0 when out of range
 */
extern "C" int fn_801ED930() {
    u8* p = lbl_804BF708;
    int row = 0;
    int col = 0;

    s32 value = *(s32*)(p + 0x4);
    if (value == 0) {
        row = 1;
    } else if (value == 1) {
        row = 0;
    } else if (value == 2) {
        row = 3;
    } else if (value == 3) {
        row = 4;
    } else if (value == 4) {
        row = 2;
    }

    value = *(s32*)(p + 0xC);
    if (value == 0) {
        col = 0;
    } else if (value == 1) {
        col = 1;
    } else if (value == 2) {
        col = 2;
    }

    int idx = col + row * 3;
    if (idx >= 0 && idx < 0xF) {
        return idx;
    }
    return 0;
}

/**
 * @brief Destructor at the secondary base offset
 *
 * @param pObj Object
 */
extern "C" void fn_801EE344(u8* pObj) {
    void (*pDtor)(u8*) = fn_801ED7EC;
    pDtor(pObj - 0x24);
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_801EE2E8(void* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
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
 * @brief Destructor at the secondary base offset
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_801EE34C(u8* pObj, int freeFlag) {
    void* (*pDtor)(void*, int) = fn_801EE2E8;
    return pDtor(pObj - 0x24, freeFlag);
}
