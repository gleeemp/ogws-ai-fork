#include <Pack/types_pack.h>

// Forward declarations
struct Unk8027B300Anm;

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" u8 fn_801835D4(s32 instance);
extern "C" void fn_801C4034(void* pAccessor, const char* pName, void* pLayout);
extern "C" void fn_801C4074();
extern "C" void fn_801C4188();
extern "C" void fn_801C41F0();
extern "C" void fn_801C43D0(void* pObj, s32 index, void* pTextBox);
extern "C" void* fn_801C4528(void* pObj, s32 index);
extern "C" void fn_801C4538(void* pObj, s32 arg);
extern "C" void GetStringHalfSizeNumber__18RPSysStringUtilityFlPwUlb(
    s32 value, wchar_t* pBuffer, u32 length, u8 pad);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout,
                                                const char* pName);
extern "C" void setText__15RPSysLytTextBoxFPCwie(void* pTextBox,
                                                 const wchar_t* pText,
                                                 s32 arg, ...);
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void calc__11RPSysLayoutFv(void* pLayout);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" Unk8027B300Anm*
createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern "C" void bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(void* pLayout,
                                                           void* pAnmObj);
extern "C" s32 spInstance__11RPSysSystem;

// Extern Data
extern const char lbl_8038D068[];
extern const char lbl_8038D138[];
extern wchar_t lbl_804A8718[];
extern char lbl_803C6B38[];

/**
 * @brief Unknown animation object
 */
struct Unk8027B300Anm {
    u8 pad_00[0x4];  // at 0x0
    u8 field_04;     // at 0x4
    u8 field_05;     // at 0x5
    s16 field_06;    // at 0x6
    s16 field_08;    // at 0x8
    u8 pad_0A[0x6];  // at 0xA
    f32 field_10;    // at 0x10
    f32 field_14;    // at 0x14
};

/**
 * @brief Unknown object operated on by this unit
 */
class Unk8027B300 {
public:
    virtual void vfn_0x08();
    virtual void vfn_0x0C();

public:
    void* pAccessor;            // at 0x4
    s32 initialized;            // at 0x8
    void* pLayout;              // at 0xC
    Unk8027B300Anm* pAnm0;      // at 0x10
    Unk8027B300Anm* pAnm1;      // at 0x14
    Unk8027B300Anm* pAnm2;      // at 0x18
    void* pLayout2;             // at 0x1C
    Unk8027B300Anm* pAnm3;      // at 0x20
};

/**
 * @brief Resets the animations when first called
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8027B300(Unk8027B300* pObj) {
    if (pObj->initialized == 0) {
        pObj->vfn_0x0C();

        Unk8027B300Anm* pAnm = pObj->pAnm0;
        pAnm->field_14 = (f32)pAnm->field_08;
        pAnm->field_05 = 0;
        pAnm->field_06 = 1;

        pAnm = pObj->pAnm1;
        pAnm->field_14 = (f32)pAnm->field_08;
        pAnm->field_05 = 0;
        pAnm->field_06 = 1;

        pAnm = pObj->pAnm2;
        pAnm->field_14 = (f32)pAnm->field_08;
        pAnm->field_05 = 0;
        pAnm->field_06 = 1;

        pAnm = pObj->pAnm3;
        pAnm->field_14 = (f32)pAnm->field_08;
        pAnm->field_05 = 0;
        pAnm->field_06 = 1;

        pObj->initialized = 1;
    }
}

/**
 * @brief Draws the layouts once the object is initialized
 *
 * @param pObj Object to draw
 */
extern "C" void fn_8027B3F0(Unk8027B300* pObj) {
    if (pObj->initialized != 0) {
        draw__11RPSysLayoutFv(pObj->pLayout);
        draw__11RPSysLayoutFv(pObj->pLayout2);
    }
}

/**
 * @brief Applies the current number to every animation
 *
 * @param pObj Object to update
 */
extern "C" void fn_8027B434(Unk8027B300* pObj) {
    s32 num = (u8)fn_801835D4(spInstance__11RPSysSystem);

    pObj->pAnm0->field_10 = (f32)num;
    pObj->pAnm1->field_10 = (f32)num;
    pObj->pAnm2->field_10 = (f32)num;
    pObj->pAnm3->field_10 = (f32)num;

    calc__11RPSysLayoutFv(pObj->pLayout);
    calc__11RPSysLayoutFv(pObj->pLayout2);
}

/**
 * @brief Clears the animation state
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8027B4DC(Unk8027B300* pObj) {
    pObj->initialized = 0;

    pObj->pAnm0->field_06 = 0;
    pObj->pAnm1->field_06 = 0;
    pObj->pAnm2->field_06 = 0;
    pObj->pAnm3->field_06 = 0;

    pObj->initialized = 0;

    pObj->pAnm0->field_14 = 0.0f;
    pObj->pAnm1->field_14 = 0.0f;
    pObj->pAnm2->field_14 = 0.0f;
    pObj->pAnm3->field_14 = 0.0f;

    calc__11RPSysLayoutFv(pObj->pLayout);
    calc__11RPSysLayoutFv(pObj->pLayout2);

    pObj->pAnm0->field_14 = 0.0f;
    pObj->pAnm1->field_14 = 0.0f;
    pObj->pAnm2->field_14 = 0.0f;
    pObj->pAnm3->field_14 = 0.0f;

    pObj->pAnm0->field_10 = 1.0f;
    pObj->pAnm1->field_10 = 1.0f;
    pObj->pAnm2->field_10 = 1.0f;
    pObj->pAnm3->field_10 = 1.0f;
}

/**
 * @brief Creates the layouts and animation objects of this unit
 *
 * @param pObj Object to create
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_8027B5AC(Unk8027B300* pObj, void* pAccessor) {
    fn_801C4034(pAccessor, lbl_8038D068 + 0x58, pObj->pAccessor);

    pObj->pLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pObj->pAccessor, lbl_8038D068 + 0x64);
    pObj->pAnm0 =
        createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            pObj->pLayout, NULL, pObj->pAccessor, lbl_8038D068 + 0x76);
    pObj->pAnm1 =
        createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            pObj->pLayout, NULL, pObj->pAccessor, lbl_8038D068 + 0x88);
    pObj->pAnm2 =
        createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            pObj->pLayout, NULL, pObj->pAccessor, lbl_8038D068 + 0x9A);

    pObj->pAnm0->field_04 = 0;
    pObj->pAnm1->field_04 = 0;
    pObj->pAnm2->field_04 = 0;

    bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->pLayout, pObj->pAnm0);
    bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->pLayout, pObj->pAnm1);
    bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->pLayout, pObj->pAnm2);

    pObj->pLayout2 = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pObj->pAccessor, lbl_8038D068 + 0xAC);
    pObj->pAnm3 =
        createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            pObj->pLayout2, NULL, pObj->pAccessor, lbl_8038D068 + 0xBD);

    pObj->pAnm3->field_04 = 0;

    bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->pLayout2, pObj->pAnm3);
}

/**
 * @brief Tests whether every animation has finished
 *
 * @param pObj Object to test
 * @return TRUE if every animation has finished
 */
extern "C" s32 fn_8027B6CC(Unk8027B300* pObj) {
    if ((pObj->pAnm0->field_05 & 1) && (pObj->pAnm1->field_05 & 1) &&
        (pObj->pAnm2->field_05 & 1) && (pObj->pAnm3->field_05 & 1)) {
        return 1;
    }

    return 0;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_8027B71C(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }

    return pObj;
}

/**
 * @brief Constructor of the object
 *
 * @param pObj Object to construct
 * @return Constructed object
 */
extern "C" void* fn_8027B75C(Unk8027B300* pObj) {
    fn_801C4074();

    pObj->initialized = 0;
    *(void**)pObj = (void*)lbl_803C6B38;
    return pObj;
}

/**
 * @brief Finds and stores the text boxes of the layout
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8027B7A0(Unk8027B300* pObj) {
    fn_801C43D0(pObj, 0,
                findTextBox__11RPSysLayoutFPCc(pObj->pAnm2, lbl_8038D138 + 0xAF));
    fn_801C43D0(pObj, 1,
                findTextBox__11RPSysLayoutFPCc(pObj->pAnm2, lbl_8038D138 + 0xBE));
    fn_801C43D0(pObj, 2,
                findTextBox__11RPSysLayoutFPCc(pObj->pAnm2, lbl_8038D138 + 0x75));
    fn_801C43D0(pObj, 3,
                findTextBox__11RPSysLayoutFPCc(pObj->pAnm2, lbl_8038D138 + 0x84));
    fn_801C43D0(pObj, 4,
                findTextBox__11RPSysLayoutFPCc(pObj->pAnm2, lbl_8038D138 + 0x93));
    fn_801C43D0(pObj, 5,
                findTextBox__11RPSysLayoutFPCc(pObj->pAnm2, lbl_8038D138 + 0xA1));
    fn_801C43D0(pObj, 6,
                findTextBox__11RPSysLayoutFPCc(pObj->pAnm2, lbl_8038D138 + 0xCD));
    fn_801C43D0(pObj, 7,
                findTextBox__11RPSysLayoutFPCc(pObj->pAnm2, lbl_8038D138 + 0xD6));
    fn_801C43D0(pObj, 8,
                findTextBox__11RPSysLayoutFPCc(pObj->pAnm2, lbl_8038D138 + 0x61));
    fn_801C43D0(pObj, 9,
                findTextBox__11RPSysLayoutFPCc(pObj->pAnm2, lbl_8038D138 + 0x6B));
}

/**
 * @brief Formats the specified number into both text boxes
 *
 * @param pObj Object to update
 * @param value Number to format
 */
extern "C" void fn_8027B8F0(Unk8027B300* pObj, s32 value) {
    GetStringHalfSizeNumber__18RPSysStringUtilityFlPwUlb(value, lbl_804A8718,
                                                        0x20, 0);

    setText__15RPSysLytTextBoxFPCwie(fn_801C4528(pObj, 0), lbl_804A8718, 0);
    setText__15RPSysLytTextBoxFPCwie(fn_801C4528(pObj, 1), lbl_804A8718, 0);
}

/**
 * @brief Unknown function
 *
 * @param pObj Object to forward
 */
extern "C" void fn_8027B970(void* pObj) {
    fn_801C4538(pObj, 1);
    fn_801C4188();
}

/**
 * @brief Unknown function
 *
 * @param pObj Object to forward
 */
extern "C" void fn_8027B998(void* pObj) {
    fn_801C4538(pObj, 1);
    fn_801C41F0();
}
