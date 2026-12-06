#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysLayout.h>

/**
 * @brief Layout holder operated on by this unit
 */
struct Unk8020B120Sub {
    RPSysLayout* pLayout; // offset 0x0, size 0x4
};

/**
 * @brief Animation object layout
 */
struct Unk8020BAnmObj {
    u8 pad_00[0x4]; // offset 0x0, size 0x4
    u8 field_0x4;   // offset 0x4, size 0x1
    u8 field_0x5;   // offset 0x5, size 0x1
    s16 field_0x6;  // offset 0x6, size 0x2
    s16 field_0x8;  // offset 0x8, size 0x2
    s16 field_0xA;  // offset 0xA, size 0x2
    s16 field_0xC;  // offset 0xC, size 0x2
    f32 field_0x10; // offset 0x10, size 0x4
    f32 field_0x14; // offset 0x14, size 0x4
};

/**
 * @brief Holder of the layout and its animation object
 */
struct Unk8020BHolder {
    RPSysLayout* pLayout;      // offset 0x0, size 0x4
    Unk8020BAnmObj* pAnmObj;   // offset 0x4, size 0x4
    nw4r::lyt::Pane* pPane;     // offset 0x8, size 0x4
};

/**
 * @brief Second holder operated on by this unit
 */
struct Unk8020BHolder2 {
    RPSysLayout* pLayout;      // offset 0x0, size 0x4
    Unk8020BAnmObj* pAnmObj;   // offset 0x4, size 0x4
    nw4r::lyt::Pane* pPane;     // offset 0x8, size 0x4
    u8 pad_0C[0x30];           // offset 0xC, size 0x30
    u32 field_0x3C;            // offset 0x3C, size 0x4
    u32 field_0x40;            // offset 0x40, size 0x4
    u32 field_0x44;            // offset 0x44, size 0x4
    u32 field_0x48;            // offset 0x48, size 0x4
    u32 field_0x4C;            // offset 0x4C, size 0x4
    u8 pad_50[0x67];           // offset 0x50, size 0x67
    u8 field_0xB7;             // offset 0xB7, size 0x1
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8020B120 {
    RPSysLayout* pLayout;      // offset 0x0, size 0x4
    Unk8020BHolder* pHolder;    // offset 0x4, size 0x4
    Unk8020BHolder2* pHolder2;  // offset 0x8, size 0x4
    Unk8020BHolder2* pHolder3;  // offset 0xC, size 0x4
    Unk8020BHolder2* pHolder4;  // offset 0x10, size 0x4
};

// Extern Functions
extern "C" void fn_8020A5F0(void* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int flag);
extern "C" void __dl__FPv(void* pObj);
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);
extern "C" void* __nw__FUl(u32 size);
extern "C" void* lbl_803C3518[];
extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void* getFile__20RPUtlGameResourceMgrFPCcUl(void* pMgr, const char* pName,
                                                        u32 arg);
extern "C" void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor, void* pFile,
                                                          const char* pName);
extern "C" void* spInstance__20RPUtlGameResourceMgr;
extern "C" char lbl_8038A624[];
extern "C" void fn_8020AF18(void* pObj, void* pAccessor);
extern "C" void fn_8020ADBC(void* pObj, void* pAccessor);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" const char* lbl_804C2290;
extern "C" const char* lbl_8038A5E0[];
extern "C" void* spInstance__17RPSysProjectLocal;

/**
 * @brief Draws both layouts
 *
 * @param pObj Object
 */
extern "C" void fn_8020B120(Unk8020B120* pObj) {
    pObj->pHolder->pLayout->draw();
    pObj->pHolder2->pLayout->draw();
}

/**
 * @brief Calculates both layouts
 *
 * @param pObj Object
 */
extern "C" void fn_8020B160(Unk8020B120* pObj) {
    pObj->pHolder->pLayout->calc();
    fn_8020A5F0(pObj->pHolder2);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_8020B2E8(void* pObj, int flags) {
    if (pObj) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flags > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
extern "C" void* fn_8020B294(void* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(void**)pObj = lbl_803C3518;
    *(void**)((char*)pObj + 0x4) = __nw__FUl(0x14);
    *(void**)((char*)pObj + 0x8) = __nw__FUl(0x50);
    return pObj;
}

/**
 * @brief Resets the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8020B044(Unk8020B120* pObj) {
    Unk8020BHolder2* pHolder = pObj->pHolder2;
    Unk8020BAnmObj* pAnmObj = pHolder->pAnmObj;
    pAnmObj->field_0x14 = (f32)pAnmObj->field_0x8;
    pAnmObj->field_0x5 = 0;
    pAnmObj->field_0x6 = 1;
    pHolder->pAnmObj->field_0x10 = 1.0f;
    pHolder->field_0x3C = 1;
}

/**
 * @brief Resets and binds the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8020B09C(Unk8020B120* pObj) {
    Unk8020BHolder* pHolder = pObj->pHolder;
    Unk8020BAnmObj* pAnmObj = pHolder->pAnmObj;
    pAnmObj->field_0x14 = (f32)pAnmObj->field_0x8;
    pAnmObj->field_0x5 = 0;
    pAnmObj->field_0x6 = 1;
    pHolder->pAnmObj->field_0x10 = 1.0f;
    pHolder->pLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pHolder->pAnmObj, pHolder->pPane, true);
}

/**
 * @brief Unbinds and resets the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8020B19C(Unk8020B120* pObj) {
    Unk8020BHolder* pHolder = pObj->pHolder;
    pHolder->pLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pHolder->pAnmObj, pHolder->pPane, true);
    pHolder->pAnmObj->field_0x14 = 0.0f;
    pHolder->pAnmObj->field_0x10 = 0.0f;
    Unk8020BHolder2* pHolder2 = pObj->pHolder2;
    pHolder2->field_0x3C = 0;
    pHolder2->field_0x40 = 0;
    pHolder2->field_0x44 = 0;
    pHolder2->field_0x48 = 0;
    pHolder2->field_0x4C = 0;
}

/**
 * @brief Loads the layout resources
 *
 * @param pObj Object
 */
extern "C" void fn_8020B218(Unk8020B120* pObj) {
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile = getFile__20RPUtlGameResourceMgrFPCcUl(
        spInstance__20RPUtlGameResourceMgr, lbl_8038A624 + 0x178, 1);
    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);
    fn_8020AF18(pObj->pHolder, pAccessor);
    fn_8020ADBC(pObj->pHolder2, pAccessor);
}
