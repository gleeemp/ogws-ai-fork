#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <nw4r/g3d/res/g3d_rescommon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsbPIBbl.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_80201A48.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pObj);
extern "C" s32 fn_801F93FC(s32 p1, void* p2);
extern "C" void fn_801FFC74(void* p1);
extern "C" void fn_801FF988(void* p1);
extern "C" void fn_801FF958(void* p1, s32 p2);
extern "C" void fn_801FF9D0(void* p1, void* p2, s32 p3, f32 f1, f32 f2);
extern "C" s32 fn_801FF9B0(void* p1);
extern "C" void fn_801F4D34(void* p1);
extern "C" void fn_801C4188();
extern "C" void fn_801C45A0(void* pObj, f32 f1);
extern "C" void fn_801C4308(void* pObj, const char* pName);
extern "C" void fn_801C446C(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_801C45D4(void* pObj, void* p1, void* p2);
extern "C" void fn_801C43E4(void* pObj, s32 idx, void* p3, s32 arg3);
extern "C" void fn_801C43D0(void* pObj, s32 idx, void* pPane);
extern "C" void fn_801C46AC(void* pObj);

// Declarations of data defined in other units
extern "C" void* lbl_803C75F8[];
extern "C" void* lbl_8038DE10[];
extern "C" void* lbl_8038DF20[];
extern "C" void* lbl_804BE7C0;
extern "C" void* lbl_804BE7C4;
extern "C" void* lbl_804BE7C8;
extern "C" void* lbl_804BE7CC;

// Declarations of functions defined in other units
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, s32 p1, s32 p2);
extern "C" void fn_801C41F0();
extern "C" RPBsbAnmEntry* fn_801C4538(void* pObj, s32 p1);
extern "C" void fn_801C42F0(void* pAnm, void* pTextBox);
extern "C" void fn_801C42FC(void* pAnm, void* pTextBox);
extern "C" void fn_801C40D4(RPBsbAnmEntry* pEntry);
extern "C" void fn_801C413C(RPBsbAnmEntry* pEntry);
extern "C" s32 fn_801F93C4(s32 pMgr, s32 index);
extern "C" void fn_801F4D44(void* p1, s32 p2, s32* p3, s32* p4, s32 p5,
                           f32 f1, f32 f2);
extern "C" s32 fn_802656A4(Unk80265870Score* pScore, s32 row, s32 col);
extern "C" s32 fn_802656BC(Unk80265870Score* pScore, s32 row);
extern "C" s32 fn_80265828(Unk80265870Score* pScore);
extern "C" void fn_8028AFB4(RPBsbPIBblLyt* pObj, Unk80265870Obj* pArg);
extern "C" void fn_801AF40C();
extern "C" void fn_801F9390(s32 p1, s32 p2);
struct Unk8028B610TextBox {
    u8 pad_00[0xB5]; // at 0x0
    u8 fieldB5;      // at 0xB5
};
extern "C" nw4r::lyt::Pane* fn_801C4528(void* pObj, s32 idx);
extern "C" Unk80201A48Mgr* lbl_804BF730;
f32 lbl_804BE7D0 = 30.0f;
f32 lbl_804BE7D4 = 100.0f;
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
 * @brief Object operated on by fn_8028B880
 */
struct Unk20 {
    union {
        u32 v[8];
        u8 bytes[0x20];
    };
};

struct UnkPaneB7 {
    u8 pad_00[0xB7]; // at 0x0
    u8 fieldB7;      // at 0xB7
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
extern "C" void fn_8028BE54(RPBsbPIBblLyt* pObj, Unk8028BE54In* pArg) {
    RPSysMessage* pMsg = lbl_804BF730->mpMessage;

    RPSysStringUtility::GetStringHalfSizeNumber(pArg->field4DC, lbl_804A88F0, 8,
                                                false);

    ((RPSysLytTextBox * (*)(void*, s32))fn_801C4528)(pObj, 9)
        ->setText(lbl_804A88F0, 0);
    ((RPSysLytTextBox * (*)(void*, s32))fn_801C4528)(pObj, 0xA)
        ->setText(lbl_804A88F0, 0);
    RPSysLytTextBox* pBoxB =
        ((RPSysLytTextBox * (*)(void*, s32))fn_801C4528)(pObj, 0xB);
    pBoxB->setText((const wchar_t*)fn_802593C8(pArg), 0);

    pObj->mUnk39 = 1;
    for (s32 i = 0; i < 3; i++) {
        s32 val = fn_8025E298((u8*)pArg, i);
        RPSysLytTextBox* pBox =
            ((RPSysLytTextBox * (*)(void*, s32))fn_801C4528)(pObj, i + 0xC);
        if (val < 0) {
            pBox->setText(lbl_804BE7F8, 0);
        } else {
            pBox->setMessage(pMsg, 0x56C2, val, 0);
            pObj->mUnk39 = 0;
        }
    }

    pObj->mUnk34 = pArg->field104;
    if (pArg->fieldF6 != 0) {
        pObj->mUnk38 = 1;
        pObj->mpLayout->findPicture((const char*)lbl_8038DF20 + 0x155)
            ->applyCpuColor();
    } else {
        pObj->mUnk38 = 0;
        pObj->mpLayout->findPicture((const char*)lbl_8038DF20 + 0x155)
            ->applyPlayerColor(pObj->mUnk34);
    }
}

/**
 * @brief Binds the inning LEDs and score text boxes to their animations
 */
extern "C" void fn_8028BD00(RPBsbPIBblLyt* pObj) {
    UnkPaneB7* pLed;

    if (pObj->mUnk38 != 0) {
        pLed = ((UnkPaneB7 * (*)(void*, s32))fn_801C4528)(pObj, 4);
        pLed->fieldB7 &= ~1;
        return;
    }

    pLed = ((UnkPaneB7 * (*)(void*, s32))fn_801C4528)(pObj, 4);
    pLed->fieldB7 = (pLed->fieldB7 & 0xFE) | 1;

    s32 index = fn_801F93C4(lbl_804BF740, pObj->mUnk34);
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
 * @brief Finds the panes and text boxes of the layout and registers them
 */
extern "C" void fn_8028BB24(RPBsbPIBblLyt* pObj) {
    const char* pNames = (const char*)lbl_8038DF20;

    fn_801C43D0(pObj, 0, pObj->mpLayout->findPane(pNames + 0xAD));
    fn_801C43D0(pObj, 1, pObj->mpLayout->findPane(pNames + 0xB5));
    fn_801C43D0(pObj, 2, pObj->mpLayout->findPane(pNames + 0xBF));
    fn_801C43D0(pObj, 3, pObj->mpLayout->findPane(pNames + 0xCD));
    fn_801C43D0(pObj, 4, pObj->mpLayout->findPane(pNames + 0xD8));
    fn_801C43D0(pObj, 5, pObj->mpLayout->findPane(pNames + 0xE1));
    fn_801C43D0(pObj, 6, pObj->mpLayout->findPane(pNames + 0xEC));
    fn_801C43D0(pObj, 7, pObj->mpLayout->findPane(pNames + 0xF7));
    fn_801C43D0(pObj, 8, pObj->mpLayout->findPane(pNames + 0x102));
    fn_801C43D0(pObj, 9, pObj->mpLayout->findTextBox(pNames + 0x10D));
    fn_801C43D0(pObj, 0xA, pObj->mpLayout->findTextBox(pNames + 0x11B));
    fn_801C43D0(pObj, 0xB, pObj->mpLayout->findTextBox(pNames + 0x129));
    fn_801C43D0(pObj, 0xC, pObj->mpLayout->findTextBox(pNames + 0x134));
    fn_801C43D0(pObj, 0xD, pObj->mpLayout->findTextBox(pNames + 0x13F));
    fn_801C43D0(pObj, 0xE, pObj->mpLayout->findTextBox(pNames + 0x14A));
}

/**
 * @brief Constructs the object
 */
extern "C" RPBsbPIBblLyt* fn_8028BAD8(RPBsbPIBblLyt* pObj) {
    fn_801C46AC(pObj);
    *(void**)pObj = lbl_803C75F8;
    pObj->mUnk2C = 0.0f;
    pObj->mState = 0;
    return pObj;
}

/**
 * @brief Destructor
 */
RPBsbPIBblLyt::~RPBsbPIBblLyt() {}

/**
 * @brief Sets two parameters and tails into another unit
 */
extern "C" void fn_8028BA74(void* pObj) {
    fn_801C446C(pObj, 2, 5);
}

/**
 * @brief Configures the layout panes of the object
 */
extern "C" void fn_8028BA04(RPBsbPIBblLyt* pObj) {
    fn_801C45D4(pObj, lbl_804BE7C0, lbl_804BE7C4);
    fn_801C43E4(pObj, 0, lbl_804BE7C8, -1);
    fn_801C43E4(pObj, 1, lbl_804BE7CC, -1);
    pObj->findPanes();
}

/**
 * @brief Rebuilds the text boxes of the layout
 */
extern "C" void fn_8028B880(RPBsbPIBblLyt* pObj) {
    pObj->mState = 0;
    pObj->mpLayout->unbindAllAnmObj();

    fn_801C4308(fn_801C4538(pObj, 0), (const char*)lbl_8038DE10 + 0xC4);
    fn_801C4308(fn_801C4538(pObj, 1), (const char*)lbl_8038DE10 + 0xED);

    ((UnkPaneB7 * (*)(void*, s32))fn_801C4528)(pObj, 3)->fieldB7 &= ~1;
    ((UnkPaneB7 * (*)(void*, s32))fn_801C4528)(pObj, 4)->fieldB7 &= ~1;

    Unk20 ids;
    u32* pRow = ids.v;
    u32* pId;
    for (int i = 0; i < 2; i++) {
        pId = pRow;
        for (int j = 0; j < 4; j++) {
            wchar_t buf[0x20];
            RPSysStringUtility::GetStringHalfSizeNumber(0, buf, 0x20, false);
            ids = *(Unk20*)lbl_8038DDF0;
            RPSysLytTextBox* pBox = pObj->mpLayout->findTextBox((const char*)*pId);
            ((UnkPaneB7*)pBox)->fieldB7 &= ~1;
            pBox->setText(buf, 0);
            pId++;
        }
        pRow += 4;
    }

    RPSysLytTextBox* pBox = pObj->mpLayout->findTextBox((const char*)lbl_8038DE10 + 0x104);
    pBox->setMessage(lbl_804BF730->mpMessage, 0x56E0, 0, 0);
    ((void (*)(void*))fn_801C45A0)(pObj);
}

/**
 * @brief Runs the incremental layout setup
 */
extern "C" void fn_8028B71C(RPBsbPIBblLyt* pObj) {
    switch (pObj->mState) {
    case 0: {
        s32 value;
        void* pAnmObj;
        pAnmObj = lbl_804BF730->mpAnmObj7C;
        value = fn_801F93FC(lbl_804BF740, lbl_804BF730);
        fn_801FFC74(pAnmObj);
        fn_801FF988(pAnmObj);
        fn_801FF958(pAnmObj, value);
        fn_801FF9D0(pAnmObj, pObj->mpLayout->findPane((const char*)lbl_8038DE10 + 0xF7), 1, 0.0f, 0.0f);
        pObj->mUnk2C = 0.0f;
        pObj->mState++;
        break;
    }
    case 1:
        if (pObj->mUnk2C > lbl_804BE7D0 && fn_801FF9B0(lbl_804BF730->mpAnmObj7C) != 0) {
            fn_801C4538(pObj, 0);
            fn_801C4188();
            fn_801F4D34(lbl_804BF730->mpSoundState);
            pObj->mState++;
        }
        break;
    case 2: {
        RPBsbAnmEntry* pEntry = fn_801C4538(pObj, 0);
        if (pEntry->mpAnmObj->isFinished()) {
            fn_801BFD20(pObj);
            pObj->mState++;
        }
        break;
    }
    case 3:
        break;
    }

    f32 timer = pObj->mUnk2C;
    pObj->mUnk2C = timer + lbl_804C3E28;
    fn_801C45A0(pObj, timer);
}

/**
 * @brief Draws the Mii icons of the object
 */
// TODO(fork): 93.45% registers: color temp and draw-call argument slots are assigned in the other order, and the
// lane constants land in different registers
extern "C" s32 fn_8028B610(Unk8028B610* pObj) {
    if (lbl_804A4830.field14 == lbl_804BF615 && lbl_804BDC0C == 5 &&
        pObj->pLayout != NULL) {
        pObj->pLayout->draw();
        s32 mgr = lbl_804BF740;
        fn_801F9390(mgr, 0);
        fn_801F9390(mgr, 1);
        GXColor color = nw4r::g3d::detail::GetRGBA(
            lbl_804C3E20, lbl_804C3E21, lbl_804C3E22,
            ((Unk8028B610TextBox*)fn_801C4528(pObj, 0))->fieldB5);
        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                    fn_801C4528(pObj, 1),
                                    (RPSysKokeshiIcon*)pObj->pIcon34, color);
        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                    fn_801C4528(pObj, 2),
                                    (RPSysKokeshiIcon*)pObj->pIcon38, color);
        fn_801AF40C();
    }
    return 0;
}

/**
 * @brief Tail call into another unit
 */
extern "C" void fn_8028B60C(void* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Sets up the object when it becomes active
 */
extern "C" void fn_8028B50C(RPBsbPIBblLyt* pObj, Unk80265870Obj* pArg) {
    pObj->reset();
    if (fn_801BFD0C(pObj) == 0) {
        pObj->mState = 0;
        pObj->mUnk2C = 0.0f;
        Unk80265870Score* pScore = pArg->mpScore;
        s32 vals[4];
        vals[0] = fn_802656BC(pScore, 0);
        vals[1] = fn_802656BC(pScore, 1);
        vals[2] = fn_802656BC(pScore, 0);
        vals[3] = fn_802656BC(pScore, 1);
        fn_801F4D44(lbl_804BF730->mpSoundState, 4, &vals[2], &vals[0], -1, 0.0f,
                    lbl_804BE7D4);
        fn_8028AFB4(pObj, pArg);
        fn_801C4538(pObj, 0);
        fn_801C41F0();
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

/**
 * @brief Tests whether the object's field is 3
 */
extern "C" s32 fn_8028B4F8(RPBsbPIBblLyt* pObj) {
    return pObj->mState == 3;
}

/**
 * @brief Fills the score text boxes of the two teams
 */
extern "C" void fn_8028AFB4(RPBsbPIBblLyt* pObj, Unk80265870Obj* pArg) {
    Unk80265870Score* pScore;
    u32 flags;
    s32 count;
    s32 offset;
    s32 index;
    pScore = pArg->mpScore;
    flags = pArg->mFlags;
    count = pScore->mRows[1][9];
    index = fn_80265828(pScore);

    {
        wchar_t buf[0x20];
        RPSysStringUtility::GetStringHalfSizeNumber(
            fn_802656A4(pScore, 0, 1), buf, 0x20, false);
        Unk20 ids;
        ids = *(Unk20*)lbl_8038DDF0;
        RPSysLytTextBox* pBox =
            pObj->mpLayout->findTextBox((const char*)ids.v[0]);
        pBox->SetVisible(true);
        pBox->setText(buf, 0);
    }
    {
        wchar_t buf[0x20];
        RPSysStringUtility::GetStringHalfSizeNumber(
            fn_802656A4(pScore, 1, 1), buf, 0x20, false);
        Unk20 ids;
        ids = *(Unk20*)lbl_8038DDF0;
        RPSysLytTextBox* pBox =
            pObj->mpLayout->findTextBox((const char*)ids.v[4]);
        pBox->SetVisible(true);
        pBox->setText(buf, 0);
    }
    if (count >= 2) {
        {
            wchar_t buf[0x20];
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_802656A4(pScore, 0, 2), buf, 0x20, false);
            Unk20 ids;
            ids = *(Unk20*)lbl_8038DDF0;
            RPSysLytTextBox* pBox =
                pObj->mpLayout->findTextBox((const char*)ids.v[1]);
            pBox->SetVisible(true);
            pBox->setText(buf, 0);
        }
        {
            wchar_t buf[0x20];
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_802656A4(pScore, 1, 2), buf, 0x20, false);
            Unk20 ids;
            ids = *(Unk20*)lbl_8038DDF0;
            RPSysLytTextBox* pBox =
                pObj->mpLayout->findTextBox((const char*)ids.v[5]);
            pBox->SetVisible(true);
            pBox->setText(buf, 0);
        }
    }
    if (count >= 3) {
        {
            wchar_t buf[0x20];
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_802656A4(pScore, 0, 3), buf, 0x20, false);
            Unk20 ids;
            ids = *(Unk20*)lbl_8038DDF0;
            RPSysLytTextBox* pBox =
                pObj->mpLayout->findTextBox((const char*)ids.v[2]);
            pBox->SetVisible(true);
            pBox->setText(buf, 0);
        }
        if (!(flags & 0x100000)) {
            wchar_t buf[0x20];
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_802656A4(pScore, 1, 3), buf, 0x20, false);
            Unk20 ids;
            ids = *(Unk20*)lbl_8038DDF0;
            RPSysLytTextBox* pBox =
                pObj->mpLayout->findTextBox((const char*)ids.v[6]);
            pBox->SetVisible(true);
            pBox->setText(buf, 0);
        }
    }
    {
        wchar_t buf[0x20];
        RPSysStringUtility::GetStringHalfSizeNumber(
            fn_802656BC(pScore, 0), buf, 0x20, false);
        offset = index * 4;
        Unk20 ids;
        ids = *(Unk20*)lbl_8038DDF0;
        RPSysLytTextBox* pBox = pObj->mpLayout->findTextBox(
            (const char*)*(u32*)(ids.bytes + offset));
        pBox->SetVisible(true);
        pBox->setText(buf, 0);
    }
    {
        wchar_t buf[0x20];
        RPSysStringUtility::GetStringHalfSizeNumber(
            fn_802656BC(pScore, 1), buf, 0x20, false);
        Unk20 ids;
        ids = *(Unk20*)lbl_8038DDF0;
        RPSysLytTextBox* pBox = pObj->mpLayout->findTextBox(
            (const char*)*(u32*)(ids.bytes + 0x10 + offset));
        pBox->SetVisible(true);
        pBox->setText(buf, 0);
    }
    if (count >= 3) {
        if (flags & 0x100000) {
            fn_801C4528(pObj, 3)->SetVisible(true);
            return;
        }
        if (flags & 0x80000) {
            fn_801C4528(pObj, 4)->SetVisible(true);
            if (fn_802656A4(pScore, 1, index) > 9) {
                fn_801C40D4(fn_801C4538(pObj, 1));
            } else {
                fn_801C413C(fn_801C4538(pObj, 1));
            }
        }
    }
}

/**
 * @brief Finds the five panes of the layout and registers them
 */
extern "C" void fn_8028AEF0(RPBsbPIBblLyt* pObj) {
    const char* pNames = (const char*)lbl_8038DE10;

    fn_801C43D0(pObj, 0, pObj->mpLayout->findPane(pNames + 0xC4));
    fn_801C43D0(pObj, 1, pObj->mpLayout->findPane(pNames + 0xCF));
    fn_801C43D0(pObj, 2, pObj->mpLayout->findPane(pNames + 0xD9));
    fn_801C43D0(pObj, 3, pObj->mpLayout->findPane(pNames + 0xE3));
    fn_801C43D0(pObj, 4, pObj->mpLayout->findPane(pNames + 0xED));
}
