#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel/RPSysLayout.h>

#define nullptr 0

/**
 * @brief Unnamed bowling layout object
 */
struct UnkBowLytObj {
    u8 pad_0x0[0x4];         // at 0x0
    u8 field_0x4;            // at 0x4
    u8 pad_0x5[0x7];         // at 0x5
    RPSysLayout* mpLayout;   // at 0xC
    s32 field_0x10;          // at 0x10
    void* mpAnmObj_0x14;     // at 0x14
    void* mpAnmObj_0x18;     // at 0x18
    void* mpAnmObj_0x1C;     // at 0x1C
    void* field_0x20;        // at 0x20
    void* mpPane;            // at 0x24
    void* field_0x28;        // at 0x28
    void* field_0x2C;        // at 0x2C
};

/**
 * @brief Layout animation object
 */
struct BowAnmObj {
    // total size: 0x18
    u8 pad_0x00[0x5];  // at 0x0
    u8 field_0x05;     // at 0x5
    u16 field_0x06;    // at 0x6
    s16 field_0x08;    // at 0x8
    u8 pad_0x0A[0x6];  // at 0xA
    f32 field_0x10;    // at 0x10
    f32 field_0x14;    // at 0x14
};

extern "C" void fn_801CFFE8(void* pObj);
extern "C" void fn_801CFD64(void* pObj, void* pPane, f32 f1, f32 f2);
extern "C" bool fn_801CFCD4(void* pObj);
extern "C" void fn_801CFCE8(void* pObj);
extern "C" bool fn_801CFCC4(void* pObj);
extern "C" void fn_801CFEA8(void* pObj);
extern "C" void bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(void* pLayout, void* pAnm);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
    void* pAnm, void* pPane, bool keep);
extern "C" void calc__11RPSysLayoutFv(void* pLayout);
extern "C" void reset__11RPSysLayoutFv(void* pLayout);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" {
char lbl_804C6968_sda2[];
}
extern f32 lbl_804C6968;
extern f32 lbl_804C696C;

/**
 * @brief Updates the layout state machine
 */
extern "C" void fn_80351D58(UnkBowLytObj* pObj) {
    BowAnmObj* pAnm;

    if ((pObj->field_0x10 == 0 || pObj->field_0x10 == 3) && pObj->field_0x4) {
        reset__11RPSysLayoutFv(pObj->mpLayout);
        unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
        bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->mpLayout, pObj->mpAnmObj_0x14);
        pAnm = (BowAnmObj*)pObj->mpAnmObj_0x14;
        pAnm->field_0x14 = (f32)pAnm->field_0x08;
        pAnm->field_0x05 = 0;
        pAnm->field_0x06 = 1;
        pObj->field_0x10 = 1;
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            pObj->mpAnmObj_0x1C, pObj->field_0x2C, true);
        pAnm = (BowAnmObj*)pObj->mpAnmObj_0x1C;
        pAnm->field_0x14 = (f32)pAnm->field_0x08;
        pAnm->field_0x05 = 0;
        pAnm->field_0x06 = 1;
        fn_801CFFE8(pObj->field_0x28);
        fn_801CFD64(pObj->field_0x28, pObj->mpPane, lbl_804C6968, lbl_804C6968);
    }
    if ((u32)(pObj->field_0x10 - 1) <= 1 && !pObj->field_0x4) {
        if (fn_801CFCD4(pObj->field_0x28)) {
            unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
            bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->mpLayout, pObj->mpAnmObj_0x18);
            pAnm = (BowAnmObj*)pObj->mpAnmObj_0x18;
            pAnm->field_0x14 = (f32)pAnm->field_0x08;
            pAnm->field_0x05 = 0;
            pAnm->field_0x06 = 1;
            pObj->field_0x10 = 3;
            fn_801CFCE8(pObj->field_0x28);
        }
    }
    if (pObj->field_0x10 == 1 && (((BowAnmObj*)pObj->mpAnmObj_0x14)->field_0x05 & 1)) {
        pObj->field_0x10 = 2;
    }
    if (pObj->field_0x10 == 3 && (((BowAnmObj*)pObj->mpAnmObj_0x18)->field_0x05 & 1)) {
        if (fn_801CFCC4(pObj->field_0x28)) {
            pObj->field_0x10 = 0;
        }
    }
    if (pObj->field_0x10 == 2) {
        ((BowAnmObj*)pObj->mpAnmObj_0x1C)->field_0x10 = lbl_804C696C;
    } else {
        ((BowAnmObj*)pObj->mpAnmObj_0x1C)->field_0x10 = lbl_804C6968;
    }
    calc__11RPSysLayoutFv(pObj->mpLayout);
    fn_801CFEA8(pObj->field_0x28);
}

extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
    void* pTextBox, void* pMessage, u32 id, s32 num, int flag, ...);
extern "C" void* __nw(u32 size);
extern "C" void fn_801D0044(void* pObj, void* pArg, u32 arg);
extern u8* spInstance__20RPSysResourceManager;
extern "C" {
char lbl_80393578[];
}

/**
 * @brief Creates the layout, animations, panes and message for the object
 */
extern "C" void fn_80351FC8(UnkBowLytObj* pObj, void* pAccessor, void* pMessage) {
    void* pTextBox;

    pObj->field_0x20 = pMessage;
    pObj->mpLayout = (RPSysLayout*)create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        nullptr, pAccessor, lbl_80393578);
    pObj->mpAnmObj_0x14 = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pObj->mpLayout, nullptr, pAccessor, lbl_80393578 + 0x15);
    pObj->mpAnmObj_0x18 = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pObj->mpLayout, nullptr, pAccessor, lbl_80393578 + 0x30);
    pObj->mpAnmObj_0x1C = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pObj->mpLayout, nullptr, pAccessor, lbl_80393578 + 0x4C);
    pObj->mpPane = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x69);
    pObj->field_0x2C = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x76);
    pTextBox = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x84);
    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(pTextBox, pMessage, 0x6592, 0, 0);
    pObj->field_0x10 = 0;
    pObj->field_0x28 = __nw(0x24);
    fn_801D0044(pObj->field_0x28, *(void**)(spInstance__20RPSysResourceManager + 0x30), 0);
}

/**
 * @brief Unbinds the layout animations and resets the object
 */
extern "C" void fn_80351F80(UnkBowLytObj* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->field_0x10 = 0;
    fn_801CFFE8(pObj->field_0x28);
}

/**
 * @brief Tests whether the object is idle
 */
extern "C" bool fn_803520D8(UnkBowLytObj* pObj) {
    return pObj->field_0x10 == 0;
}

/**
 * @brief Draws the object's layout
 */
extern "C" void fn_803520E8(UnkBowLytObj* pObj) {
    pObj->mpLayout->draw();
}
