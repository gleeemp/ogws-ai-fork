#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPSportsCommon.h>

// Extern Functions
extern "C" void fn_801F6A74(void* pObj);
extern "C" void* fn_801F6E50(void* pObj, int flags);
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int flag);
extern "C" void __dl__FPv(void* pObj);
extern "C" void fn_801FAB6C();
extern "C" void* lbl_804BF748;
extern "C" u8 fn_801CEA8C();
extern "C" int fn_801CEA94();
extern "C" void fn_801D57E4(void* pObj);
extern "C" void fn_801D7960(void* pDst, void* pSrc);
extern "C" void fn_801EA7CC(void* pObj, void* pVec);
extern "C" void fn_801EA7EC(void* pObj);
extern "C" int fn_801F96FC(void* pObj);
extern "C" long fn_801F96BC(void* pObj);
extern "C" void* spInstance__17RPSysSceneCreator;
extern "C" void changeSceneAfterFade__17RPSysSceneCreatorFlb(void* pCreator,
                                                            long scene,
                                                            bool flag);
extern "C" void fn_801D5888(void* pObj);
extern "C" void fn_801EA890(void* pObj);
extern "C" void fn_801F96B4(void* pObj1, void* pObj2);
extern "C" void fn_801E72D0(void* pObj);
extern "C" void* lbl_804BF708;
extern "C" void* spInstance__18RPSysCursorDrawMgr;
extern "C" void startDpdCheck__18RPSysCursorDrawMgrFv(void* pMgr);
extern "C" void createActiveCursor__18RPSysCursorDrawMgrFv(void* pMgr);

// Extern Functions
extern "C" void* __nw__FUl(u32 size);
extern "C" void* spCurrent__13RPGrpRenderer;
extern "C" void* spCurrent__20RPGrpModelResManager;
extern "C" void* spCurrent__17RPGrpModelManager;
extern "C" void fn_801AE1B4(void* pManager, u8 index, void* p1, void* p2, void* p3,
                           void* p4);
extern "C" void fn_801AF58C(void* pRenderer, int idx, void* pScreen);
extern "C" void fn_801AF454(void* pRenderer);
extern "C" void* fn_801D5BB0(void* pObj, int a1, int a2, int a3);
extern "C" void* fn_801EAA34(void* pObj, int a1, int a2);
extern "C" void* fn_801D8654(void* pObj, int a1);
extern "C" void fn_801FABB0();

//! Screen object as laid out in memory
struct UnkScreen {
    u8 pad_00[0x4];  // at 0x0
    u32 field_04;    // at 0x4
    u8 pad_08[0x2C]; // at 0x8
    u16 field_34;    // at 0x34
};

//! Interface of the intro medal singleton
class Unk801F6CE4Iface {
public:
    virtual void v0(); // at 0x8
    virtual void v1(); // at 0xC
};

/**
 * @brief Creates this scene's objects
 *
 * @param pObj Scene
 */
extern "C" void fn_801F6CE4(u8* pObj) {
    void* pRenderer = spCurrent__13RPGrpRenderer;
    *(u32*)(pObj + 0x4C) = 0;

    ((RPGrpModelResManager*)spCurrent__20RPGrpModelResManager)->CreateResourceList(0x100);

    void* pModelMgr = spCurrent__17RPGrpModelManager;
    fn_801AE1B4(pModelMgr, 0, NULL, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 1, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    *(RPGrpScreen**)(pObj + 0x44) = pScreen;
    if (((UnkScreen*)pScreen)->field_04 != 0) {
        ((UnkScreen*)pScreen)->field_34 |= 1;
        ((UnkScreen*)pScreen)->field_04 = 0;
    }
    fn_801AF58C(pRenderer, 1, *(void**)(pObj + 0x44));

    void* p = __nw__FUl(0x28);
    if (p != NULL) {
        p = fn_801D5BB0(p, 0, 0, 0);
    }
    *(void**)(pObj + 0x48) = p;

    p = __nw__FUl(0x28);
    if (p != NULL) {
        p = fn_801EAA34(p, 2, 1);
    }
    *(void**)(pObj + 0x4C) = p;

    fn_801FABB0();
    ((Unk801F6CE4Iface*)lbl_804BF748)->v1();

    p = __nw__FUl(0x288);
    if (p != NULL) {
        p = fn_801D8654(p, 0);
    }
    *(void**)(pObj + 0x54) = p;

    fn_801AF454(pRenderer);
}

/**
 * @brief Virtual object used by this unit
 */
class Unk801F6A40Iface {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(void* p1, void* p2); // at 0x10
    virtual void unk14(void* pArg); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
};

/**
 * @brief Calls a virtual function and a helper
 */
extern "C" void fn_801F6A40() {
    ((Unk801F6A40Iface*)lbl_804BF748)->unk20();
    fn_801FAB6C();
}

/**
 * @brief Object operated on by this unit
 */
struct Unk801F6AD4 {
    u8 pad_00[0x44];               // offset 0x0, size 0x44
    void* field_0x44;              // offset 0x44, size 0x4
    void* field_0x48;              // offset 0x48, size 0x4
    void* field_0x4C;              // offset 0x4C, size 0x4
    RPSysLayout* pLayout;          // offset 0x50, size 0x4
    void* field_0x54;              // offset 0x54, size 0x4
};

/**
 * @brief Draws the layout when this scene is active
 *
 * @param pObj Object
 */
extern "C" void fn_801F6A74(void* pObjRaw) {
    Unk801F6AD4* pObj = (Unk801F6AD4*)pObjRaw;
    if (fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        pObj->pLayout->draw();
        ((Unk801F6A40Iface*)lbl_804BF748)->unk1C();
    }
}

/**
 * @brief Updates this scene
 *
 * @param pObj Object
 */
extern "C" void fn_801F6AD4(Unk801F6AD4* pObj) {
    u8 vec[8];
    fn_801D57E4(pObj->field_0x48);
    fn_801D7960(vec, pObj->field_0x54);
    fn_801EA7CC(pObj->field_0x4C, vec);
    fn_801EA7EC(pObj->field_0x4C);
    pObj->pLayout->calc();
    if (fn_801F96FC(lbl_804BF748)) {
        changeSceneAfterFade__17RPSysSceneCreatorFlb(
            spInstance__17RPSysSceneCreator, fn_801F96BC(lbl_804BF748), false);
    } else {
        ((Unk801F6A40Iface*)lbl_804BF748)->unk18();
    }
}

/**
 * @brief Adjusts the object pointer and forwards it
 *
 * @param pObj Object
 */
extern "C" void fn_801F6EAC(void* pObj) {
    ((void (*)(void*))fn_801F6A74)((char*)pObj - 0x24);
}

/**
 * @brief Adjusts the object pointer and forwards it
 *
 * @param pObj Object
 */
extern "C" void fn_801F6EB4(void* pObj) {
    ((void (*)(void*))fn_801F6E50)((char*)pObj - 0x24);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_801F6E50(void* pObj, int flags) {
    if (pObj) {
        if (pObj) {
            __dt__Q23EGG5SceneFv(pObj, 0);
        }
        if (flags > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Starts this scene
 *
 * @param pObj Object
 */
extern "C" void fn_801F6B6C(Unk801F6AD4* pObj) {
    fn_801D5888(pObj->field_0x48);
    fn_801EA890(pObj->field_0x4C);
    fn_801F96B4(lbl_804BF748, pObj->field_0x44);
    ((Unk801F6A40Iface*)lbl_804BF748)->unk14(pObj->field_0x54);
    startDpdCheck__18RPSysCursorDrawMgrFv(spInstance__18RPSysCursorDrawMgr);
    createActiveCursor__18RPSysCursorDrawMgrFv(spInstance__18RPSysCursorDrawMgr);
    fn_801E72D0(lbl_804BF708);
    *(u32*)((char*)lbl_804BF708 + 0x8) = 2;
}

// Extern Functions
extern "C" void* LoadGameCommonArchive__20RPSysResourceManagerFlPQ23EGG4Heap(long id,
                                                                             void* pHeap);
extern "C" void* LoadGameLocalArchive__20RPSysResourceManagerFlPQ23EGG4Heap(long id,
                                                                           void* pHeap);
extern "C" void* spInstance__20RPSysResourceManager;
extern "C" void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    void* pArchive, const char* pName, u32* pSize);
extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor, void* pFile,
                                                          const char* pName);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void fn_801D59B8(void* pObj, int arg);
extern "C" void fn_801EA90C(void* pObj, void* pArchive);
extern "C" char lbl_803884D0[];

/**
 * @brief Interface of the virtual object at offset 0x54
 */
class Unk801F6BECIface {
public:
    virtual void unk08(void* pArg); // at 0x8
};

/**
 * @brief Loads this scene's resources
 *
 * @param pObj Object
 */
extern "C" void fn_801F6BEC(Unk801F6AD4* pObj) {
    fn_801D59B8(pObj->field_0x48, 0);
    void* pCommon = LoadGameCommonArchive__20RPSysResourceManagerFlPQ23EGG4Heap(-1, NULL);
    void* pLocal = LoadGameLocalArchive__20RPSysResourceManagerFlPQ23EGG4Heap(-1, NULL);
    ((Unk801F6A40Iface*)lbl_804BF748)->unk10(
        pLocal, *(void**)((char*)spInstance__20RPSysResourceManager + 0x30));
    fn_801EA90C(pObj->field_0x4C, pCommon);
    ((Unk801F6BECIface*)pObj->field_0x54)->unk08(pLocal);
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile =
        GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(pLocal,
                                                                         lbl_803884D0,
                                                                         NULL);
    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);
    pObj->pLayout = (RPSysLayout*)create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_803884D0 + 0xF);
}
