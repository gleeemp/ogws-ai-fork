#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <types.h>

/**
 * @brief Object drawn by this unit
 */
struct Unk8027CBD8 {
    u8 pad_00[0x18];              // at 0x0
    RPSysLayout* mpLayout;        // at 0x18
    u8 pad_1C[0x34];              // at 0x1C
    RPSysKokeshiIcon* mpIcon0;    // at 0x50
    RPSysKokeshiIcon* mpIcon1;    // at 0x54
};

// Declarations of data defined in other units
extern u8 lbl_804A4830[];
extern const u8 lbl_804BF615;
extern const u8 lbl_804C3C90;
extern const u8 lbl_804C3C91;
extern const u8 lbl_804C3C92;
extern const u8 lbl_804C3C93;
extern s32 lbl_804BDC0C;
extern RPSysLayout* lbl_804BF740;

/**
 * @brief Object walked by the second loop of the function below
 */
class Unk8027D12CObj {
public:
    virtual void mUnk00();          // at 0x0
    virtual void mUnk0C(int value); // at 0xC (8 bytes of RTTI space precede)
};

/**
 * @brief Scene set up by the function below
 */
class Unk8027D12C {
public:
    //! The 8 bytes before the first entry hold the type information
    virtual void mUnk00();  // at 0x8
    virtual void mUnk04();  // at 0xC
    virtual void mUnk08();  // at 0x10
    virtual void mUnk0C();  // at 0x14
    virtual void mUnk10();  // at 0x18
    virtual void mUnk14();  // at 0x1C
    virtual void mUnk18();  // at 0x20
    virtual void mUnk1C();  // at 0x24
    virtual void mUnk28();  // at 0x28
    u8 pad_04[0x4C];              // at 0x4
    Unk8027D12CObj* mpObjs[2];    // at 0x50
};

// Declarations of data defined in other units
extern u32 lbl_804BE540;
extern u32 lbl_804BE544;
extern u32 lbl_804BE548;
extern u32 lbl_804BE54C;
extern u32 lbl_804BE550;
extern u32 lbl_804BE554;
extern u32 lbl_804BE558;

// Extern Functions
extern "C" void __dl__FPv(void* pMem);
extern "C" void fn_801C43E4(Unk8027D12C* pObj, s32 index, u32 name, s32 frame);
extern "C" void fn_801C45D4(Unk8027D12C* pObj, u32 name, u32 unk);
extern "C" void fn_801AF40C(void);
extern "C" nw4r::lyt::Pane* fn_801C4528(Unk8027CBD8* pObj, int pane);
extern "C" void fn_801F9390(RPSysLayout* pLayout, int value);
extern "C" void fn_801C446C(void* pObj, int value, int count);
extern "C" void fn_801C45A0(void);
extern "C" void fn_801C4654(void* pObj, int freeFlag);
extern "C" void fn_8027C53C(void* pObj);

/**
 * @brief Initializes the scene of this unit
 *
 * @return Always 0
 */
extern "C" s32 fn_8027CCD8(void) {
    fn_801C45A0();

    return 0;
}

/**
 * @brief Sets up the scene of this unit
 */
extern "C" void fn_8027D26C(void* pObj) {
    fn_801C446C(pObj, 0x10, 0x15);

    fn_8027C53C(pObj);
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_8027D2A8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C4654(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Draws the icons of this object
 *
 * @return Always 0
 */
extern "C" s32 fn_8027CBD8(Unk8027CBD8* pObj) {
    if (lbl_804A4830[0x14] == lbl_804BF615 && lbl_804BDC0C == 5 &&
        pObj->mpLayout != NULL) {
        pObj->mpLayout->draw();

        RPSysLayout* pLayout = lbl_804BF740;

        fn_801F9390(pLayout, 0);
        fn_801F9390(pLayout, 1);

        GXColor color;

        color.r = lbl_804C3C90;
        color.g = lbl_804C3C91;
        color.b = lbl_804C3C92;
        color.a = lbl_804C3C93;

        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     fn_801C4528(pObj, 0xA), pObj->mpIcon0,
                                     color);

        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     fn_801C4528(pObj, 0xB), pObj->mpIcon1,
                                     color);

        fn_801AF40C();
    }

    return 0;
}

/**
 * @brief Sets up the panes of this scene
 */
extern "C" void fn_8027D12C(Unk8027D12C* pObj) {
    fn_801C45D4(pObj, lbl_804BE540, lbl_804BE544);

    fn_801C43E4(pObj, 0, lbl_804BE548, -1);
    fn_801C43E4(pObj, 1, lbl_804BE548, -1);
    fn_801C43E4(pObj, 2, lbl_804BE548, -1);

    for (s32 i = 0; i < 7; i++) {
        fn_801C43E4(pObj, i + 3, lbl_804BE558, -1);
    }

    fn_801C43E4(pObj, 0xC, lbl_804BE54C, -1);
    fn_801C43E4(pObj, 0xD, lbl_804BE54C, -1);

    fn_801C43E4(pObj, 0xA, lbl_804BE550, -1);
    fn_801C43E4(pObj, 0xB, lbl_804BE550, -1);

    fn_801C43E4(pObj, 0xF, lbl_804BE554, -1);

    pObj->mUnk28();

    for (s32 i = 0; i < 2; i++) {
        pObj->mpObjs[i]->mUnk0C(0);
    }
}
