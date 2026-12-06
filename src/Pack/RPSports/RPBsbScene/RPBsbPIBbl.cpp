#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pObj);
extern "C" s32 fn_801F93FC(s32 p1, void* p2);
extern "C" void fn_801FFC74(s32 p1);
extern "C" void fn_801FF988(s32 p1);
extern "C" void fn_801FF958(s32 p1, s32 p2);
extern "C" void fn_801FF9D0(s32 p1, void* p2, s32 p3, f32 f1, f32 f2);
extern "C" s32 fn_801FF9B0(s32 p1);
extern "C" void fn_801F4D34(s32 p1);
extern "C" void fn_801C4188();
extern "C" void fn_801C45A0(void* pObj, f32 f1);
extern "C" void fn_801C4308(void* pObj, const char* pName);
extern "C" void fn_801C446C(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_801C45D4(void* pObj, void* p1, void* p2);
extern "C" void fn_801C43E4(void* pObj, s32 idx, void* p3, s32 arg3);
extern "C" void fn_801C43D0(void* pObj, s32 idx, void* pPane);
extern "C" void fn_801C46AC(void* pObj);
extern "C" void fn_801C4654(void* pObj, s32 flag);

// Declarations of data defined in other units
extern "C" void* lbl_803C75F8[];
extern "C" void* lbl_8038DE10[];
extern "C" void* lbl_8038DF20[];
extern "C" const f32 lbl_804C3E24;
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
extern "C" void* fn_801C4538(void* pObj, s32 p1);
extern "C" void fn_801C42F0(void* pAnm, void* pTextBox);
extern "C" void fn_801C42FC(void* pAnm, void* pTextBox);
extern "C" s32 fn_801F93C4(s32 pMgr, s32 index);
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
extern "C" f32 lbl_804BE7D0;
extern "C" u32 lbl_8038DDF0[8];
extern "C" f32 lbl_804C3E28;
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
extern "C" void fn_8028B60C(void* pObj) {
    fn_801BFD20(pObj);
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
            ::operator delete(pObj);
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

/**
 * @brief State machine updating the layout panes
 */
struct Unk8028B71C {
    u8 pad_00[0x18];      // at 0x0
    RPSysLayout* pLayout; // at 0x18
    u8 pad_1C[0x2C - 0x1C]; // at 0x1C
    f32 field2C;          // at 0x2C
    s32 field30;          // at 0x30
};

/**
 * @brief Runs the incremental layout setup
 */
extern "C" void fn_8028B71C(Unk8028B71C* pObj) {
    switch (pObj->field30) {
    case 0: {
        s32 value;
        s32 layoutMgr;
        layoutMgr = *(s32*)((u8*)lbl_804BF730 + 0x7C);
        value = fn_801F93FC(lbl_804BF740, lbl_804BF730);
        fn_801FFC74(layoutMgr);
        fn_801FF988(layoutMgr);
        fn_801FF958(layoutMgr, value);
        fn_801FF9D0(layoutMgr, pObj->pLayout->findPane((const char*)lbl_8038DE10 + 0xF7), 1, lbl_804C3E24, lbl_804C3E24);
        pObj->field2C = lbl_804C3E24;
        pObj->field30++;
        break;
    }
    case 1:
        if (pObj->field2C > lbl_804BE7D0 && fn_801FF9B0(*(s32*)((u8*)lbl_804BF730 + 0x7C)) != 0) {
            fn_801C4538(pObj, 0);
            fn_801C4188();
            fn_801F4D34(*(s32*)((u8*)lbl_804BF730 + 0x6C));
            pObj->field30++;
        }
        break;
    case 2: {
        void* p = fn_801C4538(pObj, 0);
        if (*(u8*)(*(u32*)((u8*)p + 4) + 5) & 1) {
            fn_801BFD20(pObj);
            pObj->field30++;
        }
        break;
    }
    case 3:
        break;
    }

    f32 timer = pObj->field2C;
    pObj->field2C = timer + lbl_804C3E28;
    fn_801C45A0(pObj, timer);
}

/**
 * @brief Object operated on by fn_8028B880
 */
struct Unk20 {
    u32 v[8];
};

struct UnkPaneB7 {
    u8 pad_00[0xB7]; // at 0x0
    u8 fieldB7;      // at 0xB7
};

struct Unk8028B880 {
    u8 pad_00[0x18];      // at 0x0
    RPSysLayout* pLayout; // at 0x18
    u8 pad_1C[0x30 - 0x1C]; // at 0x1C
    s32 field30;          // at 0x30
};

/**
 * @brief Rebuilds the text boxes of the layout
 */
extern "C" void fn_8028B880(Unk8028B880* pObj) {
    pObj->field30 = 0;
    pObj->pLayout->unbindAllAnmObj();

    fn_801C4308(fn_801C4538(pObj, 0), (const char*)lbl_8038DE10 + 0xC4);
    fn_801C4308(fn_801C4538(pObj, 1), (const char*)lbl_8038DE10 + 0xED);

    ((UnkPaneB7 * (*)(void*, s32))fn_801C4528)(pObj, 3)->fieldB7 &= ~1;
    ((UnkPaneB7 * (*)(void*, s32))fn_801C4528)(pObj, 4)->fieldB7 &= ~1;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 4; j++) {
            wchar_t buf[0x20];
            Unk20 ids;
            RPSysStringUtility::GetStringHalfSizeNumber(0, buf, 0x20, false);
            ids = *(Unk20*)lbl_8038DDF0;
            RPSysLytTextBox* pBox = pObj->pLayout->findTextBox((const char*)ids.v[i * 4 + j]);
            ((UnkPaneB7*)pBox)->fieldB7 &= ~1;
            pBox->setText(buf, 0);
        }
    }

    RPSysLytTextBox* pBox = pObj->pLayout->findTextBox((const char*)lbl_8038DE10 + 0x104);
    pBox->setMessage(*(RPSysMessage**)((u8*)lbl_804BF730 + 0x60), 0x56E0, 0, 0);
    ((void (*)(void*))fn_801C45A0)(pObj);
}

/**
 * @brief Finds the panes and text boxes of the layout and registers them
 */
extern "C" void fn_8028BB24(Unk8028AEF0* pObj) {
    const char* pNames = (const char*)lbl_8038DF20;

    fn_801C43D0(pObj, 0, pObj->pLayout->findPane(pNames + 0xAD));
    fn_801C43D0(pObj, 1, pObj->pLayout->findPane(pNames + 0xB5));
    fn_801C43D0(pObj, 2, pObj->pLayout->findPane(pNames + 0xBF));
    fn_801C43D0(pObj, 3, pObj->pLayout->findPane(pNames + 0xCD));
    fn_801C43D0(pObj, 4, pObj->pLayout->findPane(pNames + 0xD8));
    fn_801C43D0(pObj, 5, pObj->pLayout->findPane(pNames + 0xE1));
    fn_801C43D0(pObj, 6, pObj->pLayout->findPane(pNames + 0xEC));
    fn_801C43D0(pObj, 7, pObj->pLayout->findPane(pNames + 0xF7));
    fn_801C43D0(pObj, 8, pObj->pLayout->findPane(pNames + 0x102));
    fn_801C43D0(pObj, 9, pObj->pLayout->findTextBox(pNames + 0x10D));
    fn_801C43D0(pObj, 0xA, pObj->pLayout->findTextBox(pNames + 0x11B));
    fn_801C43D0(pObj, 0xB, pObj->pLayout->findTextBox(pNames + 0x129));
    fn_801C43D0(pObj, 0xC, pObj->pLayout->findTextBox(pNames + 0x134));
    fn_801C43D0(pObj, 0xD, pObj->pLayout->findTextBox(pNames + 0x13F));
    fn_801C43D0(pObj, 0xE, pObj->pLayout->findTextBox(pNames + 0x14A));
}

/**
 * @brief Object operated on by fn_8028BD00
 */
struct Unk8028BD00Arg {
    u8 pad_00[0x34]; // at 0x0
    s32 field34;     // at 0x34
    u8 field38;      // at 0x38
};

/**
 * @brief Binds the inning LEDs and score text boxes to their animations
 */
extern "C" void fn_8028BD00(Unk8028BD00Arg* pObj) {
    UnkPaneB7* pLed;

    if (pObj->field38 != 0) {
        pLed = ((UnkPaneB7 * (*)(void*, s32))fn_801C4528)(pObj, 4);
        pLed->fieldB7 &= ~1;
        return;
    }

    pLed = ((UnkPaneB7 * (*)(void*, s32))fn_801C4528)(pObj, 4);
    pLed->fieldB7 = (pLed->fieldB7 & 0xFE) | 1;

    s32 index = fn_801F93C4(lbl_804BF740, pObj->field34);
    s32 chan =
        EGG_GET_INSTANCE(EGG::CoreControllerMgr)->getNthController(index)->getChannelID();

    for (s32 i = 0; i < 4; i++) {
        fn_801C42F0(fn_801C4538(pObj, 2),
                    ((void* (*)(void*, s32))fn_801C4528)(pObj, i + 5));
        fn_801C42F0(fn_801C4538(pObj, 3),
                    ((void* (*)(void*, s32))fn_801C4528)(pObj, i + 5));
    }

    for (s32 i = 0; i < 4; i++) {
        if (i == chan) {
            fn_801C42FC(fn_801C4538(pObj, 2),
                        ((void* (*)(void*, s32))fn_801C4528)(pObj, i + 5));
        } else {
            fn_801C42FC(fn_801C4538(pObj, 3),
                        ((void* (*)(void*, s32))fn_801C4528)(pObj, i + 5));
        }
    }
}

/**
 * @brief Object operated on by fn_8028BE54
 */
struct Unk8028BE54Arg {
    u8 pad_00[0x18];       // at 0x0
    RPSysLayout* pLayout;  // at 0x18
    u8 pad_1C[0x34 - 0x1C]; // at 0x1C
    s32 field34;           // at 0x34
    u8 field38;            // at 0x38
    u8 field39;            // at 0x39
};

/**
 * @brief Argument of fn_8028BE54
 */
struct Unk8028BE54In {
    u8 pad_00[0xF6];       // at 0x0
    u8 fieldF6;            // at 0xF6
    u8 pad_F7[0x104 - 0xF7]; // at 0xF7
    s32 field104;          // at 0x104
    u8 pad_108[0x4DC - 0x108]; // at 0x108
    s32 field4DC;          // at 0x4DC
};

extern "C" wchar_t lbl_804A88F0[8];
extern "C" wchar_t lbl_804BE7F8[4];
extern "C" void* fn_802593C8(void* pObj);
extern "C" u32 fn_8025E298(u8* pObj, int index);

/**
 * @brief Fills the score text boxes and colors the picture
 */
extern "C" void fn_8028BE54(Unk8028BE54Arg* pObj, Unk8028BE54In* pArg) {
    RPSysMessage* pMsg = *(RPSysMessage**)((u8*)lbl_804BF730 + 0x60);

    RPSysStringUtility::GetStringHalfSizeNumber(pArg->field4DC, lbl_804A88F0, 8,
                                                false);

    ((RPSysLytTextBox * (*)(void*, s32))fn_801C4528)(pObj, 9)
        ->setText(lbl_804A88F0, 0);
    ((RPSysLytTextBox * (*)(void*, s32))fn_801C4528)(pObj, 0xA)
        ->setText(lbl_804A88F0, 0);
    RPSysLytTextBox* pBoxB =
        ((RPSysLytTextBox * (*)(void*, s32))fn_801C4528)(pObj, 0xB);
    pBoxB->setText((const wchar_t*)fn_802593C8(pArg), 0);

    pObj->field39 = 1;
    for (s32 i = 0; i < 3; i++) {
        s32 val = fn_8025E298((u8*)pArg, i);
        RPSysLytTextBox* pBox =
            ((RPSysLytTextBox * (*)(void*, s32))fn_801C4528)(pObj, i + 0xC);
        if (val < 0) {
            pBox->setText(lbl_804BE7F8, 0);
        } else {
            pBox->setMessage(pMsg, 0x56C2, val, 0);
            pObj->field39 = 0;
        }
    }

    pObj->field34 = pArg->field104;
    if (pArg->fieldF6 != 0) {
        pObj->field38 = 1;
        pObj->pLayout->findPicture((const char*)lbl_8038DF20 + 0x155)
            ->applyCpuColor();
    } else {
        pObj->field38 = 0;
        pObj->pLayout->findPicture((const char*)lbl_8038DF20 + 0x155)
            ->applyPlayerColor(pObj->field34);
    }
}
