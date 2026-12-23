#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <types.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>

// Declarations of data defined in other units
extern u8 lbl_804A4830[];
extern const u8 lbl_804BF615;
extern const u8 lbl_804C3C90;
extern const u8 lbl_804C3C91;
extern const u8 lbl_804C3C92;
extern const u8 lbl_804C3C93;
extern s32 lbl_804BDC0C;
extern RPSysLayout* lbl_804BF740;

extern "C" void* lbl_804BF818;
extern "C" u8 lbl_804BF828;
extern "C" u8 lbl_804BF829;
extern "C" u8 lbl_804BF82A;
extern "C" u8 lbl_804BF82B;
extern "C" u8 lbl_804BF82C;

//! Pane and textbox name pool ("T_L_00" at 0x22C)
extern "C" const char lbl_8038D458[];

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
extern "C" void fn_801C43E4(Unk8027D12C* pObj, s32 index, u32 name, s32 frame);
extern "C" void fn_801C45D4(Unk8027D12C* pObj, u32 name, u32 unk);
extern "C" void fn_801AF40C(void);
extern "C" RPSysLytTextBox* fn_801C4528(Unk8027C2F0Obj* pObj, s32 index);
extern "C" Unk8027B9C0Entry* fn_801C4538(Unk8027C2F0Obj* pObj, s32 index);
extern "C" void fn_801C42A4(Unk8027B9C0Entry* pEntry, nw4r::lyt::Pane* pPane);
extern "C" void fn_801C42B0(Unk8027B9C0Entry* pEntry, const char* pName);
extern "C" void fn_801C43B0(Unk8027C2F0Obj* pObj, s32 index, u8 flags);
extern "C" void fn_801C40D4(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C413C(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801F9390(RPSysLayout* pLayout, int value);
extern "C" void fn_801C446C(void* pObj, int value, int count);
extern "C" void fn_801C45A0(Unk8027C2F0Obj* pObj);
extern "C" RPSysMessage* fn_8027402C(void* pObj);
extern "C" void fn_8027C53C(void* pObj);

/**
 * @brief Object of this unit that extends the layout wrapper
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk8027D2A8 : public Unk803C19A8 {
public:
    virtual ~Unk8027D2A8(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk8027D2A8::~Unk8027D2A8() {}

/**
 * @brief Sets up the scene of this unit
 */
extern "C" void fn_8027D26C(void* pObj) {
    fn_801C446C(pObj, 0x10, 0x15);

    fn_8027C53C(pObj);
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

/**
 * @brief Initializes the scene of this unit
 *
 * @return Always 0
 */
extern "C" s32 fn_8027CCD8(Unk8027C2F0Obj* pObj) {
    fn_801C45A0(pObj);

    return 0;
}

/**
 * @brief Sets up the layout, animation bindings and text boxes of this scene
 */
extern "C" void fn_8027CCFC(Unk8027C2F0Obj* pThis) {
    RPSysLytTextBox* pTextBox;
    RPSysMessage* pMsg1;
    RPSysMessage* pMsg2;
    wchar_t buf1[0x20];
    wchar_t buf2[0x20];

    pThis->unk34 = 0;
    pThis->unk38 = 0;
    pThis->unk3C = 0;

    pThis->mpLayout->unbindAllAnmObj();

    pTextBox = fn_801C4528(pThis, 7);
    fn_801C42A4(fn_801C4538(pThis, 0), pTextBox);
    pTextBox = fn_801C4528(pThis, 8);
    fn_801C42A4(fn_801C4538(pThis, 1), pTextBox);
    pTextBox = fn_801C4528(pThis, 9);
    fn_801C42A4(fn_801C4538(pThis, 2), pTextBox);

    fn_801C42B0(fn_801C4538(pThis, 0xF), lbl_8038D458 + 0x247);
    fn_801C42B0(fn_801C4538(pThis, 0xF), lbl_8038D458 + 0x24E);

    if (lbl_804BF828 != 0) {
        if (lbl_804BF829 != 0) {
            fn_801C413C(fn_801C4538(pThis, 0xF));
        } else {
            fn_801C40D4(fn_801C4538(pThis, 0xF));
        }
    } else {
        if (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion() ==
            RPSysProjectLocal::ERegion_NTSC_J) {
            fn_801C40D4(fn_801C4538(pThis, 0xF));
        } else {
            fn_801C413C(fn_801C4538(pThis, 0xF));
        }
    }

    if (lbl_804BF82A != 0) {
        Unk8027B9C0Entry* pEntry = fn_801C4538(pThis, 0xF);
        pEntry->mpAnmObj->mFrameCtrl.mUpdateRate = 0.0f;
    }

    if (lbl_804BF82B != 0) {
        Unk8027B9C0Entry* pEntry = fn_801C4538(pThis, 0xF);
        pEntry->mpAnmObj->mFrameCtrl.mIsEnabled = 0;
    }

    if (lbl_804BF82C != 0) {
        Unk8027B9C0Entry* pEntry = fn_801C4538(pThis, 0xF);
        pEntry->mpAnmObj->mFrameCtrl.mFrame = 20.0f;
    }

    for (s32 i = 0; i < 7; i++) {
        pTextBox = fn_801C4528(pThis, i);
        fn_801C42A4(fn_801C4538(pThis, i + 3), pTextBox);
    }

    pTextBox = fn_801C4528(pThis, 0x10);
    fn_801C42A4(fn_801C4538(pThis, 0xA), pTextBox);
    pTextBox = fn_801C4528(pThis, 0x11);
    fn_801C42A4(fn_801C4538(pThis, 0xB), pTextBox);
    pTextBox = fn_801C4528(pThis, 0xE);
    fn_801C42A4(fn_801C4538(pThis, 0xC), pTextBox);
    pTextBox = fn_801C4528(pThis, 0xF);
    fn_801C42A4(fn_801C4538(pThis, 0xD), pTextBox);
    pTextBox = fn_801C4528(pThis, 0xC);
    fn_801C42A4(fn_801C4538(pThis, 0xC), pTextBox);
    pTextBox = fn_801C4528(pThis, 0xD);
    fn_801C42A4(fn_801C4538(pThis, 0xD), pTextBox);

    for (s32 i = 0; i < 7; i++) {
        fn_801C43B0(pThis, i, 0);
    }

    fn_8027402C(lbl_804BF818);
    RPSysStringUtility::GetStringHalfSizeNumber(0, buf1, 0x20, 0);
    fn_801C4528(pThis, 0xC)->setText(buf1, 0);

    fn_8027402C(lbl_804BF818);
    RPSysStringUtility::GetStringHalfSizeNumber(0, buf2, 0x20, 0);
    fn_801C4528(pThis, 0xD)->setText(buf2, 0);

    pMsg1 = fn_8027402C(lbl_804BF818);

    fn_801C4528(pThis, 0x12)->setMessage(pMsg1, 0x5690, 0, 0);

    pMsg2 = fn_8027402C(lbl_804BF818);

    pThis->mpLayout->findTextBox(lbl_8038D458 + 0x22C)
        ->setMessage(pMsg2, 0x56B0, 0, 0);
    pThis->mpLayout->findTextBox(lbl_8038D458 + 0x235)
        ->setMessage(pMsg2, 0x56B0, 1, 0);
    pThis->mpLayout->findTextBox(lbl_8038D458 + 0x23E)
        ->setMessage(pMsg2, 0x56B1, 2, 0);

    pThis->flags[0] = 0;
    pThis->flags[1] = 0;
    pThis->flags[2] = 0;

    fn_801C45A0(pThis);
}

/**
 * @brief Draws the icons of this object
 *
 * @return Always 0
 */
extern "C" s32 fn_8027CBD8(Unk8027C2F0Obj* pObj) {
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
                                     fn_801C4528(pObj, 0xA), pObj->mpIcons[0],
                                     color);

        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     fn_801C4528(pObj, 0xB), pObj->mpIcons[1],
                                     color);

        fn_801AF40C();
    }

    return 0;
}
