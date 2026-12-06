#include <types.h>

// Declarations of functions defined in other units
extern "C" void reset__11RPSysLayoutFv(void* pLayout);
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void calc__11RPSysLayoutFv(void* pLayout);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" void bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(void* pLayout, void* pAnm);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
    void* pLayout, void* pAnm, void* pPane, bool keep);
extern "C" void startDynAnmIn__11RPSysLayoutFs(void* pLayout, s16 frame);
extern "C" void startDynAnmOut__11RPSysLayoutFs(void* pLayout, s16 frame);
extern "C" bool isFinishedDynAnmIn__11RPSysLayoutFv(void* pLayout);
extern "C" bool isFinishedDynAnmOut__11RPSysLayoutFv(void* pLayout);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
    void* pTextBox, void* pMessage, u32 id, s32 num, int flag, ...);
extern "C" s32 GetStringHalfSizeNumber__18RPSysStringUtilityFlPwUlb(
    s32 value, wchar_t* pBuffer, u32 size, u8 flag);
extern "C" bool IsSingular__18RPSysStringUtilityFl(s32 value);

// Declarations of data defined in other units
extern "C" {
char lbl_80393578[];
}

// Forward declarations
extern "C" void fn_801CFE90(void* pObj);

/**
 * @brief Common layout animation members
 */
struct LytAnm {
    // total size: 0x18
    u8 pad_0x00[0x5];  // offset 0x0, size 0x5
    u8 field_0x05;     // offset 0x5, size 0x1
    u16 field_0x06;    // offset 0x6, size 0x2
    s16 field_0x08;    // offset 0x8, size 0x2
    u8 pad_0x0A[0xA];   // offset 0xA, size 0xA
    f32 field_0x14;    // offset 0x14, size 0x4
};

/**
 * @brief Layout-owning object with a state
 */
struct LytObj {
    // total size: 0x24
    u8 pad_0x00[0x4];     // offset 0x0, size 0x4
    u8 mIsOpen;          // offset 0x4, size 0x1
    u8 pad_0x05[0x7];     // offset 0x5, size 0x7
    void* mpLayout;      // offset 0xC, size 0x4
    s32 mState;          // offset 0x10, size 0x4
    LytAnm* mpAnm;       // offset 0x14, size 0x4
    void* mpTextBox1;    // offset 0x18, size 0x4
    void* mpTextBox2;    // offset 0x1C, size 0x4
    void* mpMessage;     // offset 0x20, size 0x4
};

/**
 * @brief Layout object with two text boxes and one animation
 */
struct LytObjB {
    // total size: 0x24
    u8 pad_0x00[0x4];     // offset 0x0, size 0x4
    u8 mIsOpen;          // offset 0x4, size 0x1
    u8 pad_0x05[0x7];     // offset 0x5, size 0x7
    void* mpLayout;      // offset 0xC, size 0x4
    s32 mState;          // offset 0x10, size 0x4
    LytAnm* mpAnm;       // offset 0x14, size 0x4
    void* mpTextBox1;    // offset 0x18, size 0x4
    void* mpTextBox2;    // offset 0x1C, size 0x4
    void* mpMessage;     // offset 0x20, size 0x4
};

/**
 * @brief Layout object with four text boxes
 */
struct LytObjC {
    // total size: 0x28
    u8 pad_0x00[0x4];     // offset 0x0, size 0x4
    u8 mIsOpen;          // offset 0x4, size 0x1
    u8 pad_0x05[0x7];     // offset 0x5, size 0x7
    void* mpLayout;      // offset 0xC, size 0x4
    s32 mState;          // offset 0x10, size 0x4
    void* mpTextBox1;    // offset 0x14, size 0x4
    void* mpTextBox2;    // offset 0x18, size 0x4
    void* mpTextBox3;    // offset 0x1C, size 0x4
    void* mpTextBox4;    // offset 0x20, size 0x4
    void* mpMessage;     // offset 0x24, size 0x4
};

/**
 * @brief Layout object with two panes and three animations
 */
struct LytObjD {
    // total size: 0x4C
    u8 pad_0x00[0x4];     // offset 0x0, size 0x4
    u8 mIsOpen;          // offset 0x4, size 0x1
    u8 pad_0x05[0x7];     // offset 0x5, size 0x7
    void* mpLayout;      // offset 0xC, size 0x4
    s32 mState;          // offset 0x10, size 0x4
    void* mpTextBox1;    // offset 0x14, size 0x4
    void* mpTextBox2;    // offset 0x18, size 0x4
    void* mpMessage;     // offset 0x1C, size 0x4
    void* mpTextBox3;    // offset 0x20, size 0x4
    void* mpAnm1;        // offset 0x24, size 0x4
    void* mpAnm2;        // offset 0x28, size 0x4
    s32 mState2;         // offset 0x2C, size 0x4
    void* mpPane1;       // offset 0x30, size 0x4
    void* mpPane2;       // offset 0x34, size 0x4
    void* mpTextBox4;    // offset 0x38, size 0x4
    void* mpTextBox5;    // offset 0x3C, size 0x4
    void* mpAnm3;        // offset 0x40, size 0x4
    void* mpPane3;       // offset 0x44, size 0x4
    s32 mCounter;        // offset 0x48, size 0x4
};

/**
 * @brief Layout object with several panes, text boxes and animations
 */
struct LytObjE {
    // total size: 0x4C
    u8 pad_0x00[0x4];     // offset 0x0, size 0x4
    u8 mIsOpen;          // offset 0x4, size 0x1
    u8 pad_0x05[0x7];     // offset 0x5, size 0x7
    void* mpLayout;      // offset 0xC, size 0x4
    s32 mState;          // offset 0x10, size 0x4
    void* mpAnm1;        // offset 0x14, size 0x4
    void* mpAnm2;        // offset 0x18, size 0x4
    void* mpMessage;     // offset 0x1C, size 0x4
    void* mpTextBox1;    // offset 0x20, size 0x4
    void* mpPane1;       // offset 0x24, size 0x4
    u8 field_0x28;       // offset 0x28, size 0x1
    u8 pad_0x29[0x3];     // offset 0x29, size 0x3
    s32 mState2;         // offset 0x2C, size 0x4
    u8 pad_0x30[0x18];    // offset 0x30, size 0x18
    s32 mCounter;        // offset 0x48, size 0x4
};

extern "C" void fn_8035220C(LytObj* pObj) {
    reset__11RPSysLayoutFv(pObj->mpLayout);
    unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
    pObj->mState = 0;
}

extern "C" void fn_8035224C(LytObj* pObj, void* pAccessor, void* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_80393578 + 0x92);
    pObj->mpAnm = (LytAnm*)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pObj->mpLayout, NULL, pAccessor, lbl_80393578 + 0xA5);
    pObj->mpTextBox1 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0xC1);
    pObj->mpTextBox2 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0xCD);
    pObj->mState = 0;
}

extern "C" s32 fn_803522E0(LytObj* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_803522F0(LytObj* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
}

extern "C" void fn_803522F8(LytObj* pObj) {
    LytAnm* pAnm;

    if (pObj->mState == 0 && pObj->mIsOpen) {
        unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
        bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->mpLayout, pObj->mpAnm);
        pAnm = pObj->mpAnm;
        pAnm->field_0x14 = (f32)pAnm->field_0x08;
        pAnm->field_0x05 = 0;
        pAnm->field_0x06 = 1;
        pObj->mState = 1;
    }
    if (pObj->mState == 1 && (pObj->mpAnm->field_0x05 & 1)) {
        unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
        pObj->mState = 0;
    }
    calc__11RPSysLayoutFv(pObj->mpLayout);
}

extern "C" void fn_803523BC(LytObjB* pObj) {
    reset__11RPSysLayoutFv(pObj->mpLayout);
    unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
    pObj->mState = 0;
}

extern "C" void fn_803523FC(LytObjB* pObj, void* pAccessor, void* pMessage) {
    void* pTextBox1;
    void* pTextBox2;

    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_80393578 + 0xD9);
    pObj->mpAnm = (LytAnm*)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pObj->mpLayout, NULL, pAccessor, lbl_80393578 + 0xEA);
    pTextBox1 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x104);
    pTextBox2 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x10E);
    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(pTextBox1, pMessage, 0x65C2, 0, 0);
    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(pTextBox2, pMessage, 0x65C2, 0, 0);
    pObj->mState = 0;
}

extern "C" s32 fn_803524D0(LytObjB* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_803524E0(LytObjB* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
}

extern "C" void fn_80352780(LytObjC* pObj) {
    reset__11RPSysLayoutFv(pObj->mpLayout);
    unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
    pObj->mState = 0;
}

extern "C" void fn_803527C0(LytObjC* pObj, void* pAccessor, void* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_80393578 + 0x118);
    pObj->mState = 0;
    pObj->mpTextBox1 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x129);
    pObj->mpTextBox2 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x134);
    pObj->mpTextBox3 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x13F);
    pObj->mpTextBox4 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x148);
}

extern "C" s32 fn_80352850(LytObjC* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_80352860(LytObjC* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
}

/**
 * @brief Second argument of the update functions that read field 0xC38
 */
struct UpdateArgB {
    // total size: 0xC3C
    u8 pad_0x00[0xC38];  // offset 0x0, size 0xC38
    s32 field_0xC38;     // offset 0xC38, size 0x4
};

extern "C" void fn_80352868(LytObjC* pObj, UpdateArgB* pArg) {
    wchar_t buf[0x20];

    if ((pObj->mState == 0 || pObj->mState == 3) && pObj->mIsOpen) {
        startDynAnmIn__11RPSysLayoutFs(pObj->mpLayout, 0);
        pObj->mState = 1;
    }
    if ((pObj->mState == 1 || pObj->mState == 2) && !pObj->mIsOpen) {
        startDynAnmOut__11RPSysLayoutFs(pObj->mpLayout, 0);
        pObj->mState = 3;
    }
    if (pObj->mState == 1 && isFinishedDynAnmIn__11RPSysLayoutFv(pObj->mpLayout)) {
        pObj->mState = 2;
    }
    if (pObj->mState == 3 && isFinishedDynAnmOut__11RPSysLayoutFv(pObj->mpLayout)) {
        pObj->mState = 0;
    }

    GetStringHalfSizeNumber__18RPSysStringUtilityFlPwUlb(pArg->field_0xC38 + 1, buf, 0x20, 0);
    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
        pObj->mpTextBox1, pObj->mpTextBox3, 0x65F4, 0, 1, buf);
    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
        pObj->mpTextBox2, pObj->mpTextBox3, 0x65F4, 0, 1, buf);
    calc__11RPSysLayoutFv(pObj->mpLayout);
}

extern "C" void fn_803529A8(LytObjD* pObj) {
    reset__11RPSysLayoutFv(pObj->mpLayout);
    unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
    pObj->mState = 0;
}

extern "C" void fn_803529E8(LytObjD* pObj, void* pAccessor, void* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_80393578 + 0x151);
    pObj->mState = 0;
    pObj->mpTextBox1 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x129);
    pObj->mpTextBox2 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x134);
}

extern "C" s32 fn_80352A58(LytObjD* pObj) {
    return pObj->mState2 == 0;
}

extern "C" void fn_80352A68(LytObjD* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
}

extern "C" void fn_80352D48(LytObjE* pObj) {
    reset__11RPSysLayoutFv(pObj->mpLayout);
    pObj->mState2 = 0;
    unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
    pObj->mCounter = 0;
}

/**
 * @brief Layout object with many panes, text boxes and animations
 */
struct LytObjG {
    // total size: 0x48
    u8 pad_0x00[0x4];    // offset 0x0, size 0x4
    u8 field_0x04;      // offset 0x4, size 0x1
    u8 pad_0x05[0x7];    // offset 0x5, size 0x7
    void* mpLayout;     // offset 0xC, size 0x4
    void* field_0x10;    // offset 0x10, size 0x4
    void* field_0x14;    // offset 0x14, size 0x4
    void* field_0x18;    // offset 0x18, size 0x4
    void* field_0x1C;    // offset 0x1C, size 0x4
    void* field_0x20;    // offset 0x20, size 0x4
    void* field_0x24;    // offset 0x24, size 0x4
    void* field_0x28;    // offset 0x28, size 0x4
    u8 pad_0x2C[0x4];    // offset 0x2C, size 0x4
    void* field_0x30;    // offset 0x30, size 0x4
    void* field_0x34;    // offset 0x34, size 0x4
    void* field_0x38;    // offset 0x38, size 0x4
    void* field_0x3C;    // offset 0x3C, size 0x4
    void* field_0x40;    // offset 0x40, size 0x4
    void* field_0x44;    // offset 0x44, size 0x4
};

extern "C" void fn_80352D94(LytObjG* pObj, void* pAccessor, void* pMessage) {
    pObj->field_0x20 = pMessage;
    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_80393578 + 0x162);
    pObj->field_0x10 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x173);
    pObj->field_0x14 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x17D);
    pObj->field_0x18 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x187);
    pObj->field_0x1C = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x192);
    pObj->field_0x24 = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pObj->mpLayout, NULL, pAccessor, lbl_80393578 + 0x19D);
    pObj->field_0x28 = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pObj->mpLayout, NULL, pAccessor, lbl_80393578 + 0x19D);
    pObj->field_0x30 = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x1B4);
    pObj->field_0x34 = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x1BE);
    pObj->field_0x38 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x1C9);
    pObj->field_0x3C = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x1D5);
    pObj->field_0x40 = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pObj->mpLayout, NULL, pAccessor, lbl_80393578 + 0x19D);
    pObj->field_0x44 = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x1E1);
}

extern "C" s32 fn_80352EC0(LytObjE* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_80352ED0(LytObjE* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
}

extern "C" void fn_80353108(LytObjE* pObj) {
    reset__11RPSysLayoutFv(pObj->mpLayout);
    unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
    pObj->mState = 0;
    pObj->field_0x28 = 1;
}

extern "C" void fn_80353150(LytObjE* pObj, void* pAccessor, void* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_80393578 + 0x1ED);
    pObj->mpAnm1 = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pObj->mpLayout, NULL, pAccessor, lbl_80393578 + 0x1FE);
    pObj->mpAnm2 = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pObj->mpLayout, NULL, pAccessor, lbl_80393578 + 0x215);
    pObj->mpPane1 = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x22D);
    pObj->mpTextBox1 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393578 + 0x23B);
    pObj->mState = 0;
}

extern "C" s32 fn_803531FC(LytObjE* pObj) {
    return pObj->mpAnm1 == NULL;
}

/**
 * @brief Layout-owning object whose layout sits at 0x10
 */
struct LytObjF {
    // total size: 0x14
    u8 pad_0x00[0x10];  // offset 0x0, size 0x10
    void* mpLayout;    // offset 0x10, size 0x4
};

extern "C" void fn_8035320C(LytObjF* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
}
