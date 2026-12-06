#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Declarations of functions defined in other units
extern "C" void fn_801BFD20();
extern "C" void fn_801C446C(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_801C45D4(void* pObj, void* p1, void* p2);
extern "C" void fn_801C43E4(void* pObj, s32 idx, void* p3, s32 arg3);
extern "C" void fn_801C43D0(void* pObj, s32 idx, void* pPane);
extern "C" void fn_801C46AC(void* pObj);
extern "C" void fn_801C4654(void* pObj, s32 flag);
extern "C" void __dl__FPv(void* pBlock);

// Declarations of data defined in other units
extern "C" void* lbl_803C75F8[];
extern "C" void* lbl_8038DE10[];
extern "C" f32 lbl_804C3E24;
extern "C" void* lbl_804BE7C0;
extern "C" void* lbl_804BE7C4;
extern "C" void* lbl_804BE7C8;
extern "C" void* lbl_804BE7CC;

/**
 * @brief Object operated on by fn_8028AEF0
 */
struct Unk8028AEF0 {
    u8 pad_00[0x18];    // at 0x0
    RPSysLayout* pLayout; // at 0x18
};

/**
 * @brief Object operated on by this unit
 */
class Unk8028BA04 : public RP_DEBUG_STUB_2 {
public:
    virtual void v0(); // at 0x0C
    virtual void v1(); // at 0x10
    virtual void v2(); // at 0x14
    virtual void v3(); // at 0x18
    virtual void v4(); // at 0x1C
    virtual void v5(); // at 0x20
    virtual void v6(); // at 0x24
    virtual void v7(); // at 0x28

public:
    u8 pad_04[0x2C - 0x4]; // at 0x4
    f32 field2C;          // at 0x2C
    s32 field30;          // at 0x30
};

/**
 * @brief Object passed as the second argument of fn_8028B50C
 */
struct Unk8028B50CArg {
    u8 pad_00[0x180]; // at 0x0
    s32 field180;     // at 0x180
};

// Declarations of functions defined in other units
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, s32 p1, s32 p2);
extern "C" void fn_801C41F0();
extern "C" void fn_801C4538(void* pObj, s32 p1);
extern "C" void fn_801F4D44(s32 p1, s32 p2, s32* p3, s32* p4, s32 p5,
                           f32 f1, f32 f2);
extern "C" s32 fn_802656BC(s32 handle, s32 idx);
extern "C" void fn_8028AFB4(void* pObj, void* pArg);
extern "C" void fn_801AF40C();
extern "C" void fn_801F9390(s32 p1, s32 p2);
struct Unk8028B610TextBox {
    u8 pad_00[0xB5]; // at 0x0
    u8 fieldB5;      // at 0xB5
};
extern "C" nw4r::lyt::Pane* fn_801C4528(void* pObj, s32 idx, u8 b, u8 g,
                                        u8 r);
extern "C" void* lbl_804BF730;
extern "C" f32 lbl_804BE7D4;
extern "C" RPGrpScreen* spCurrentScreen__13RPGrpRenderer;
extern "C" s32 lbl_804BF740;
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;
extern "C" u8 lbl_804C3E20;
extern "C" u8 lbl_804C3E21;
extern "C" u8 lbl_804C3E22;
struct Unk804A4830 {
    u8 pad_00[0x14]; // at 0x0
    u8 field14;      // at 0x14
};
extern "C" Unk804A4830 lbl_804A4830;

/**
 * @brief Object operated on by fn_8028B610
 */
struct Unk8028B610 {
    u8 pad_00[0x18];         // at 0x0
    RPSysLayout* pLayout;   // at 0x18
    u8 pad_1C[0x34 - 0x1C];  // at 0x1C
    void* pIcon34;          // at 0x34
    void* pIcon38;          // at 0x38
};

/**
 * @brief Draws the Mii icons of the object
 */
extern "C" s32 fn_8028B610(Unk8028B610* pObj) {
    if (lbl_804A4830.field14 == lbl_804BF615 && lbl_804BDC0C == 5 &&
        pObj->pLayout != NULL) {
        pObj->pLayout->draw();
        s32 mgr = lbl_804BF740;
        fn_801F9390(mgr, 0);
        fn_801F9390(mgr, 1);
        GXColor color = {
            lbl_804C3E20, lbl_804C3E21, lbl_804C3E22,
            ((Unk8028B610TextBox*)((nw4r::lyt::Pane * (*)(void*, s32)) &
                                   fn_801C4528)(pObj, 0))
                ->fieldB5};
        RPSysLayout::drawKokeshiIcon(
            spCurrentScreen__13RPGrpRenderer,
            fn_801C4528(pObj, 1, color.b, color.g, color.r),
            (RPSysKokeshiIcon*)pObj->pIcon34, color);
        RPSysLayout::drawKokeshiIcon(
            spCurrentScreen__13RPGrpRenderer,
            ((nw4r::lyt::Pane * (*)(void*, s32)) & fn_801C4528)(pObj, 2),
            (RPSysKokeshiIcon*)pObj->pIcon38, color);
        fn_801AF40C();
    }
    return 0;
}

/**
 * @brief Sets up the object when it becomes active
 */
extern "C" void fn_8028B50C(Unk8028BA04* pObj, Unk8028B50CArg* pArg) {
    pObj->v2();
    if (fn_801BFD0C(pObj) == 0) {
        pObj->field30 = 0;
        pObj->field2C = 0.0f;
        s32 handle = pArg->field180;
        s32 vals[4];
        vals[0] = fn_802656BC(handle, 0);
        vals[1] = fn_802656BC(handle, 1);
        vals[2] = fn_802656BC(handle, 0);
        vals[3] = fn_802656BC(handle, 1);
        fn_801F4D44(*(s32*)((u8*)lbl_804BF730 + 0x6C), 4, &vals[2], &vals[0],
                    -1, 0.0f, lbl_804BE7D4);
        fn_8028AFB4(pObj, pArg);
        fn_801C4538(pObj, 0);
        fn_801C41F0();
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

/**
 * @brief Finds the five panes of the layout and registers them
 */
extern "C" void fn_8028AEF0(Unk8028AEF0* pObj) {
    const char* pNames = (const char*)lbl_8038DE10;

    fn_801C43D0(pObj, 0, pObj->pLayout->findPane(pNames + 0xC4));
    fn_801C43D0(pObj, 1, pObj->pLayout->findPane(pNames + 0xCF));
    fn_801C43D0(pObj, 2, pObj->pLayout->findPane(pNames + 0xD9));
    fn_801C43D0(pObj, 3, pObj->pLayout->findPane(pNames + 0xE3));
    fn_801C43D0(pObj, 4, pObj->pLayout->findPane(pNames + 0xED));
}

/**
 * @brief Tail call into another unit
 */
extern "C" void fn_8028B60C(void*) {
    fn_801BFD20();
}

/**
 * @brief Sets two parameters and tails into another unit
 */
extern "C" void fn_8028BA74(void* pObj) {
    fn_801C446C(pObj, 2, 5);
}

/**
 * @brief Tests whether the object's field is 3
 */
extern "C" s32 fn_8028B4F8(Unk8028BA04* pObj) {
    return pObj->field30 == 3;
}

/**
 * @brief Constructs the object
 */
extern "C" Unk8028BA04* fn_8028BAD8(Unk8028BA04* pObj) {
    fn_801C46AC(pObj);
    *(void**)pObj = lbl_803C75F8;
    pObj->field2C = lbl_804C3E24;
    pObj->field30 = 0;
    return pObj;
}

/**
 * @brief Deleting destructor of the object
 */
extern "C" Unk8028BA04* fn_8028BA80(Unk8028BA04* pObj, s32 flag) {
    if (pObj != NULL) {
        fn_801C4654(pObj, 0);
        if (flag > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Configures the layout panes of the object
 */
extern "C" void fn_8028BA04(Unk8028BA04* pObj) {
    fn_801C45D4(pObj, lbl_804BE7C0, lbl_804BE7C4);
    fn_801C43E4(pObj, 0, lbl_804BE7C8, -1);
    fn_801C43E4(pObj, 1, lbl_804BE7CC, -1);
    pObj->v7();
}
