#include <Pack/RPSports/RPSportsCommon.h>

// Extern Functions
extern "C" void fn_801ED274(void* pObj);
extern "C" void* fn_801ED76C(void* pObj, int flags);
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int flag);
extern "C" void __dl__FPv(void* pObj);

/**
 * @brief Virtual object at offset 0x44
 */
class Unk801ED260Iface {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801ED260 {
    u8 pad_00[0x44];            // offset 0x0, size 0x44
    Unk801ED260Iface* pIface;   // offset 0x44, size 0x4
};

/**
 * @brief Calls the virtual function at offset 0x1C of the object at 0x44
 *
 * @param pObj Object
 */
extern "C" void fn_801ED260(Unk801ED260* pObj) {
    pObj->pIface->unk1C();
}

/**
 * @brief Adjusts the object pointer and forwards it
 *
 * @param pObj Object
 */
extern "C" void fn_801ED7C8(void* pObj) {
    ((void (*)(void*))fn_801ED274)((char*)pObj - 0x24);
}

/**
 * @brief Adjusts the object pointer and forwards it
 *
 * @param pObj Object
 */
extern "C" void fn_801ED7D0(void* pObj) {
    ((void (*)(void*))fn_801ED76C)((char*)pObj - 0x24);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_801ED76C(void* pObj, int flags) {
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

#include <Pack/RPKernel/RPSysLayout.h>

// Extern Functions
extern "C" void fn_8021013C(void* pObj);
extern "C" int fn_8021146C(void* pObj);
extern "C" void fn_80211480(void* pObj);
extern "C" void fn_801D57E4(void* pObj);
extern "C" void fn_801D5888(void* pObj);
extern "C" void* spInstance__17RPSysSceneCreator;
extern "C" void* spInstance__18RPSysCursorDrawMgr;
extern "C" void changeSceneAfterFade__17RPSysSceneCreatorFlb(void* pCreator,
                                                            long scene,
                                                            bool flag);
extern "C" void startDpdCheck__18RPSysCursorDrawMgrFv(void* pMgr);
extern "C" void createActiveCursor__18RPSysCursorDrawMgrFv(void* pMgr);
extern "C" void setFadeFrame__10RPSysSceneFUs(void* pScene, u16 frame);

/**
 * @brief Interface of the virtual object at offset 0x44
 */
class Unk801ED340Iface {
public:
    virtual void unk08();            // at 0x8
    virtual void unk0C(void* p1, void* p2, void* p3); // at 0xC
    virtual void unk10(void* pArg);  // at 0x10
    virtual void unk14();            // at 0x14
    virtual void unk18();            // at 0x18
};

/**
 * @brief Object operated on by the update functions
 */
struct Unk801ED340 {
    u8 pad_00[0x44];            // offset 0x0, size 0x44
    Unk801ED340Iface* pIface;   // offset 0x44, size 0x4
    void* field_0x48;           // offset 0x48, size 0x4
    u8 pad_4C[0x4];             // offset 0x4C, size 0x4
    void* field_0x50;           // offset 0x50, size 0x4
    RPSysLayout* pLayout;       // offset 0x54, size 0x4
};

/**
 * @brief Updates this scene
 *
 * @param pObj Object
 */
extern "C" void fn_801ED340(Unk801ED340* pObj) {
    pObj->pLayout->calc();
    fn_8021013C(pObj->pIface);
    pObj->pIface->unk14();
    if (fn_8021146C(pObj->pIface)) {
        changeSceneAfterFade__17RPSysSceneCreatorFlb(spInstance__17RPSysSceneCreator, 9,
                                                     false);
    }
    fn_801D57E4(pObj->field_0x50);
}

/**
 * @brief Starts this scene
 *
 * @param pObj Object
 */
extern "C" void fn_801ED3B4(Unk801ED340* pObj) {
    pObj->pIface->unk10(pObj->field_0x48);
    fn_80211480(pObj->pIface);
    startDpdCheck__18RPSysCursorDrawMgrFv(spInstance__18RPSysCursorDrawMgr);
    createActiveCursor__18RPSysCursorDrawMgrFv(spInstance__18RPSysCursorDrawMgr);
    fn_801D5888(pObj->field_0x50);
    setFadeFrame__10RPSysSceneFUs(pObj, 0x3C);
}

// Extern Functions
extern "C" u8 fn_801CEA8C();
extern "C" int fn_801CEA94();
extern "C" void fn_8020F808(void* pObj);
extern "C" void fn_8020F7C0(void* pObj);
extern "C" void fn_8020F81C(void* pObj);

/**
 * @brief Draws and handles input for this scene
 *
 * @param pObj Object
 */
extern "C" void fn_801ED274(void* pObjRaw) {
    Unk801ED340* pObj = (Unk801ED340*)pObjRaw;
    if (fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        pObj->pLayout->draw();
        pObj->pIface->unk18();
    }
    if (fn_801CEA8C() == 2 && fn_801CEA94() == 6) {
        fn_8020F808(pObj->pIface);
    }
    if (fn_801CEA8C() == 3 && fn_801CEA94() == 5) {
        fn_8020F7C0(pObj->pIface);
    }
    if (fn_801CEA8C() == 4 && fn_801CEA94() == 5) {
        fn_8020F81C(pObj->pIface);
    }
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
extern "C" char lbl_803878B8[];

/**
 * @brief Loads this scene's resources
 *
 * @param pObj Object
 */
extern "C" void fn_801ED420(Unk801ED340* pObj) {
    void* pCommon = LoadGameCommonArchive__20RPSysResourceManagerFlPQ23EGG4Heap(-1, NULL);
    void* pLocal = LoadGameLocalArchive__20RPSysResourceManagerFlPQ23EGG4Heap(-1, NULL);
    pObj->pIface->unk0C(
        pCommon, pLocal,
        *(void**)((char*)spInstance__20RPSysResourceManager + 0x30));
    fn_801D59B8(pObj->field_0x50, 0);
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile =
        GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(pLocal,
                                                                         lbl_803878B8,
                                                                         NULL);
    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);
    pObj->pLayout = (RPSysLayout*)create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_803878B8 + 0xF);
}
