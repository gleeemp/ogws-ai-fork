#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSysLytMenuFrame.h>

#include <egg/gfxe/eggScreen.h>

#include <MSL/new>


// Forward declarations
extern "C" void fn_801D8BA4(RPSysLytMenuFrameCallback* pCb, u32 value) DECOMP_DONT_INLINE;
extern "C" void fn_801D8BC8(RPSysLytMenuFrameCallback* pCb, u32 value) DECOMP_DONT_INLINE;
extern "C" void fn_801D8BDC(RPSysLytMenuFrameCallback* pCb) DECOMP_DONT_INLINE;
extern "C" int fn_801D8C68(RPSysLytMenuFrameCallback* pCb, int value) DECOMP_DONT_INLINE;
extern "C" int fn_801D8C9C(RPSysLytMenuFrameCallback* pCb, int value) DECOMP_DONT_INLINE;
extern "C" void fn_801D8CD0(RPSysLytMenuFrameCallback* pCb) DECOMP_DONT_INLINE;
extern "C" void fn_801D8D30(RPSysLytMenuFrameCallback* pCb) DECOMP_DONT_INLINE;
extern "C" void fn_801D8D90(RPSysLytMenuFrameCallback* pCb) DECOMP_DONT_INLINE;

extern "C" f32 fn_801C32BC(int type, f32 value);
extern "C" void fn_801D0D10(f32* pDst, u8* pSrc);
extern "C" void fn_801C4034(void* pArg, const char* pName, void* pAccessor);

// Extern Data
const char* lbl_804BDC68[2] = {
    "N_frameUp_00",
    "N_frameDown_00",
};
f32 lbl_804BDC70 = 80.0f;
const char* lbl_804BDC74 = "N_backButton_00";
const char* lbl_804BDC78 = "T_caption_01";
const char* lbl_804BDC7C = "N_caption_00";
const char* lbl_804BDC80 = "N_name_00";
const char* lbl_804BDC84 = "N_training_00";
const char* lbl_804BDC88 = "N_ptGame_00";
// Unused: only its strings are left in the pool
const char* const sBackButtonBoundNames[2] = {
    "B_backButton_00",
    "B_backButton_01",
};

// Extern Data


// Extern Data
extern "C" wchar_t lbl_804BDC8C;

// Extern Data
extern "C" const char* lbl_804C1DB8;
extern "C" const char* lbl_804C1DBC;

struct MenuFrameAnmNames {
    const char* p[18];
};

extern "C" void fn_801D8D90(RPSysLytMenuFrameCallback* pCb) {
    if (pCb->mpUnk20[pCb->mUnk00] != NULL) {
        (pCb->mpTarget->*pCb->mpUnk20[pCb->mUnk00])();
    }
}

extern "C" void fn_801D8D30(RPSysLytMenuFrameCallback* pCb) {
    if (pCb->mpUnk1C[pCb->mUnk00] != NULL) {
        (pCb->mpTarget->*pCb->mpUnk1C[pCb->mUnk00])();
    }
}

extern "C" void fn_801D8CD0(RPSysLytMenuFrameCallback* pCb) {
    if (pCb->mpUnk18[pCb->mUnk00] != NULL) {
        (pCb->mpTarget->*pCb->mpUnk18[pCb->mUnk00])();
    }
}

extern "C" int fn_801D8C9C(RPSysLytMenuFrameCallback* pCb, int value) {
    int result = 0;
    if (value == pCb->mUnk00) {
        if (value == pCb->mUnk08 || pCb->mUnk10 == 0) {
            result = 1;
        }
    }
    return result;
}

extern "C" int fn_801D8C68(RPSysLytMenuFrameCallback* pCb, int value) {
    int result = 0;
    if (value == pCb->mUnk00 || (value == pCb->mUnk08 && pCb->mUnk10 != 0)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_801D8BDC(RPSysLytMenuFrameCallback* pCb) {
    if (pCb->mUnk10 != 0) {
        if (pCb->mUnk11 != 0) {
            fn_801D8D90(pCb);
        }
        pCb->mUnk04 = pCb->mUnk00;
        pCb->mUnk00 = pCb->mUnk08;
        pCb->mUnk10 = 0;
        pCb->mUnk0C = 0;
        fn_801D8CD0(pCb);
    }
    fn_801D8D30(pCb);
    if (pCb->mUnk0C < 0x7FFFFFFF) {
        pCb->mUnk0C = pCb->mUnk0C + 1;
    }
}

extern "C" void fn_801D8BC8(RPSysLytMenuFrameCallback* pCb, u32 value) {
    pCb->mUnk08 = value;
    pCb->mUnk10 = 1;
    pCb->mUnk11 = 1;
}

extern "C" void fn_801D8BA4(RPSysLytMenuFrameCallback* pCb, u32 value) {
    pCb->mUnk04 = value;
    pCb->mUnk00 = value;
    pCb->mUnk08 = value;
    pCb->mUnk10 = 1;
    pCb->mUnk11 = 0;
    pCb->mUnk0C = 0;
}

void RPSysLytMenuFrameCallback::SetStateFuncs(const RPSysLytMenuFrameFn& rEnter,
                                              const RPSysLytMenuFrameFn& rCalc,
                                              s32 state) {
    mpUnk18[state] = rEnter;
    mpUnk1C[state] = rCalc;
}

RPSysLytMenuFrameCallback::RPSysLytMenuFrameCallback(RPSysLytMenuFrame* pTarget,
                                                     s32 stateNum) {
    mUnk24 = stateNum;
    mpTarget = pTarget;
    mpUnk18 = new RPSysLytMenuFrameFn[mUnk24];
    mpUnk1C = new RPSysLytMenuFrameFn[mUnk24];
    mpUnk20 = new RPSysLytMenuFrameFn[mUnk24];

    for (s32 i = 0; i < mUnk24; i++) {
        mpUnk18[i] = NULL;
        mpUnk1C[i] = NULL;
        mpUnk20[i] = NULL;
    }
}

namespace {

/**
 * @brief Enter/calc handler pair of one callback state
 */
struct MenuFrameStateFuncs {
    RPSysLytMenuFrameFn mEnter; // at 0x0
    RPSysLytMenuFrameFn mCalc;  // at 0xC
};

} // namespace

extern RPSysLytMenuFrameFn __ptmf_null;

// fabricated: prefix view that emits the member-array construction of mVecs
struct MenuFrameVecsInit {
    void* mpVTable;                              // at 0x0
    RPSysLytResAccessor* mpResAccessor;          // at 0x4
    s32 mUnk08;                                  // at 0x8
    RPSysLytMenuFrameCallback* mpCb0C;           // at 0xC
    EGG::Vector3f mVecs[2];                      // at 0x10
};

extern "C" u8 lbl_803C2080[];
extern "C" void fn_801C4074(void* pObj);

// TODO(fork): 97.27% unpairable name: the class-constructor spelling needs the
// fn_801D8654 symbols.txt rename, but the Matching RPSportsMainScene calls
// fn_801D8654 and is outside this ticket's Files; the free-function spelling
// keeps the placement-new null check on the mVecs construction
extern "C" RPSysLytMenuFrame* fn_801D8654(RPSysLytMenuFrame* pObj, s32 mode) {
    fn_801C4074(pObj);
    pObj->mpVTable = lbl_803C2080;
    new (pObj) MenuFrameVecsInit;
    pObj->mUnk08 = mode;

    pObj->mpCb0C = new RPSysLytMenuFrameCallback(pObj, 4);
    pObj->mpCb2C = new RPSysLytMenuFrameCallback(pObj, 7);
    pObj->mpCb40 = new RPSysLytMenuFrameCallback(pObj, 2);
    pObj->mpCbA4 = new RPSysLytMenuFrameCallback(pObj, 2);
    pObj->mpCb104 = new RPSysLytMenuFrameCallback(pObj, 4);
    pObj->mpCb174 = new RPSysLytMenuFrameCallback(pObj, 5);
    pObj->mpCb1D4 = new RPSysLytMenuFrameCallback(pObj, 5);
    {
        MenuFrameStateFuncs funcs[4] = {
            {&RPSysLytMenuFrame::EnterFrameHidden, NULL},
            {&RPSysLytMenuFrame::EnterFrameIn, &RPSysLytMenuFrame::CalcFrameIn},
            {&RPSysLytMenuFrame::EnterFrameShown, &RPSysLytMenuFrame::CalcFrameShown},
            {&RPSysLytMenuFrame::EnterFrameOut, &RPSysLytMenuFrame::CalcFrameOut},
        };
        for (s32 i = 0; i < 4; i++) {
            pObj->mpCb0C->SetStateFuncs(funcs[i].mEnter, funcs[i].mCalc, i);
        }
    }

    {
        MenuFrameStateFuncs funcs[7] = {
            {NULL, NULL},
            {&RPSysLytMenuFrame::EnterBackIn, &RPSysLytMenuFrame::CalcBackIn},
            {&RPSysLytMenuFrame::EnterBackIdle, &RPSysLytMenuFrame::CalcBackIdle},
            {&RPSysLytMenuFrame::EnterBackActivate, &RPSysLytMenuFrame::CalcBackActivate},
            {&RPSysLytMenuFrame::EnterBackDeactivate, &RPSysLytMenuFrame::CalcBackDeactivate},
            {&RPSysLytMenuFrame::EnterBackPush, &RPSysLytMenuFrame::CalcBackPush},
            {&RPSysLytMenuFrame::EnterBackOut, &RPSysLytMenuFrame::CalcBackOut},
        };
        for (s32 i = 0; i < 7; i++) {
            pObj->mpCb2C->SetStateFuncs(funcs[i].mEnter, funcs[i].mCalc, i);
        }
    }

    {
        MenuFrameStateFuncs funcs[7] = {
            {&RPSysLytMenuFrame::EnterBackTextIdle, &RPSysLytMenuFrame::CalcBackTextIdle},
            {&RPSysLytMenuFrame::EnterBackTextChange, &RPSysLytMenuFrame::CalcBackTextChange},
        };
        for (s32 i = 0; i < 2; i++) {
            pObj->mpCb40->SetStateFuncs(funcs[i].mEnter, funcs[i].mCalc, i);
        }
    }

    {
        MenuFrameStateFuncs funcs[2] = {
            {&RPSysLytMenuFrame::EnterCaptionIdle, &RPSysLytMenuFrame::CalcCaptionIdle},
            {&RPSysLytMenuFrame::EnterCaptionChange, &RPSysLytMenuFrame::CalcCaptionChange},
        };
        for (s32 i = 0; i < 2; i++) {
            pObj->mpCbA4->SetStateFuncs(funcs[i].mEnter, funcs[i].mCalc, i);
        }
    }

    {
        MenuFrameStateFuncs funcs[4] = {
            {&RPSysLytMenuFrame::EnterNameHidden, &RPSysLytMenuFrame::CalcNameHidden},
            {&RPSysLytMenuFrame::EnterNameIn, &RPSysLytMenuFrame::CalcNameIn},
            {&RPSysLytMenuFrame::EnterNameShown, &RPSysLytMenuFrame::CalcNameShown},
            {&RPSysLytMenuFrame::EnterNameOut, &RPSysLytMenuFrame::CalcNameOut},
        };
        for (s32 i = 0; i < 4; i++) {
            pObj->mpCb104->SetStateFuncs(funcs[i].mEnter, funcs[i].mCalc, i);
        }
    }

    {
        MenuFrameStateFuncs funcs[5] = {
            {&RPSysLytMenuFrame::EnterTrainingHidden, &RPSysLytMenuFrame::CalcTrainingHidden},
            {&RPSysLytMenuFrame::EnterTrainingIn, &RPSysLytMenuFrame::CalcTrainingIn},
            {&RPSysLytMenuFrame::EnterTrainingShown, &RPSysLytMenuFrame::CalcTrainingShown},
            {&RPSysLytMenuFrame::EnterTrainingChange, &RPSysLytMenuFrame::CalcTrainingChange},
            {&RPSysLytMenuFrame::EnterTrainingOut, &RPSysLytMenuFrame::CalcTrainingOut},
        };
        for (s32 i = 0; i < 5; i++) {
            pObj->mpCb174->SetStateFuncs(funcs[i].mEnter, funcs[i].mCalc, i);
        }
    }

    {
        MenuFrameStateFuncs funcs[5] = {
            {&RPSysLytMenuFrame::EnterPtGameHidden, &RPSysLytMenuFrame::CalcPtGameHidden},
            {&RPSysLytMenuFrame::EnterPtGameIn, &RPSysLytMenuFrame::CalcPtGameIn},
            {&RPSysLytMenuFrame::EnterPtGameShown, &RPSysLytMenuFrame::CalcPtGameShown},
            {&RPSysLytMenuFrame::EnterPtGameChange, &RPSysLytMenuFrame::CalcPtGameChange},
            {&RPSysLytMenuFrame::EnterPtGameOut, &RPSysLytMenuFrame::CalcPtGameOut},
        };
        for (s32 i = 0; i < 5; i++) {
            pObj->mpCb1D4->SetStateFuncs(funcs[i].mEnter, funcs[i].mCalc, i);
        }
    }

    pObj->mpTagProcessor = RPSysTagProcessor::instance();
    return pObj;
}

const char* const lbl_80384AF8[18] = {
    "menuFrame_00_inFrame_00.brlan",
    "menuFrame_00_outFrame_00.brlan",
    "menuFrame_00_inBackButton_00.brlan",
    "menuFrame_00_outBackButton_00.brlan",
    "menuFrame_00_activeBack_00.brlan",
    "menuFrame_00_pushBack_00.brlan",
    "menuFrame_00_changeBack_00.brlan",
    "menuFrame_00_changeText_00.brlan",
    "menuFrame_00_inName_00.brlan",
    "menuFrame_00_outName_00.brlan",
    "menuFrame_00_inTraining_00.brlan",
    "menuFrame_00_outTraining_00.brlan",
    "menuFrame_00_changeTraining_00.brlan",
    "menuFrame_00_inPtGame_00.brlan",
    "menuFrame_00_outPtGame_00.brlan",
    "menuFrame_00_changePtGame_00.brlan",
    "menuFrame_00_tpaSports_00.brlan",
    "menuFrame_00_tpaHajimete_00.brlan",
};

extern "C" void fn_801D84CC(RPSysLytMenuFrame* pObj, void* pArg) {
    fn_801C4034(pArg, "menuCommon.arc", pObj->mpResAccessor);
    pObj->mpLayout = RPSysLayout::create(NULL, pObj->mpResAccessor, "menuFrame_00.brlyt");

    MenuFrameAnmNames names = *(const MenuFrameAnmNames*)lbl_80384AF8;
    for (int i = 0; i < 18; i++) {
        pObj->mAnmObjs[i] = pObj->mpLayout->createAnmObj(NULL, pObj->mpResAccessor, names.p[i]);
    }

    for (int i = 0; i < 2; i++) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC68[i]);
        pObj->mVecs[i].x = pPane->GetTranslate().x;
        pObj->mVecs[i].y = pPane->GetTranslate().y;
        pObj->mVecs[i].z = pPane->GetTranslate().z;
    }

    for (int i = 0; i < 2; i++) {
        const char* paneNames[2];
        paneNames[0] = lbl_804C1DB8;
        paneNames[1] = lbl_804C1DBC;
        pObj->mpBoundPanes[i] = pObj->mpLayout->findPane(paneNames[i]);
    }

    void* pRes = RPSysResourceManager::GetMessageResource("common_message.bmg");
    pObj->mpMsg234 = new RPSysMessage(pRes, NULL);
}

extern "C" void fn_801D8008(RPSysLytMenuFrame* pObj) {
    fn_801D8BA4(pObj->mpCb0C, 0);
    fn_801D8BA4(pObj->mpCb2C, 0);
    fn_801D8BA4(pObj->mpCb40, 0);
    fn_801D8BA4(pObj->mpCbA4, 0);
    fn_801D8BA4(pObj->mpCb104, 0);
    fn_801D8BA4(pObj->mpCb174, 0);
    fn_801D8BA4(pObj->mpCb1D4, 0);

#define RESET_ANM(idx)                                                     \
    pObj->mAnmGroups[i].mAnms[idx]->resetFrame();                          \
    pObj->mAnmGroups[i].mAnms[idx]->stop();                                \
    pObj->mAnmGroups[i].mAnms[idx]->setFrame(0.0f)
    for (int i = 0; i < 3; i++) {
        RESET_ANM(0);
        RESET_ANM(1);
        RESET_ANM(2);
        RESET_ANM(3);
        RESET_ANM(4);
        RESET_ANM(5);
    }
#undef RESET_ANM

    for (int i = 0; i < 2; i++) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC68[i]);
        pPane->UnbindAllAnimation(true);
    }
    (pObj->mpLayout->findPane(lbl_804BDC74))
        ->UnbindAllAnimation(true);
    (pObj->mpLayout->findPane(lbl_804BDC78))
        ->UnbindAllAnimation(true);
    (pObj->mpLayout->findPane(lbl_804BDC7C))
        ->UnbindAllAnimation(true);
    (pObj->mpLayout->findPane(lbl_804BDC80))
        ->UnbindAllAnimation(true);
    (pObj->mpLayout->findPane(lbl_804BDC84))
        ->UnbindAllAnimation(true);
    (pObj->mpLayout->findPane(lbl_804BDC88))
        ->UnbindAllAnimation(true);
    pObj->mpLayout->unbindAllAnmObj();

    if (pObj->mUnk08 == 0) {
        RPSysLytAnmObj* pAnm = pObj->mAnmObjs[16];
        pAnm->restart();
    } else {
        RPSysLytAnmObj* pAnm = pObj->mAnmObjs[17];
        pAnm->restart();
    }

    for (int i = 0; i < 2; i++) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC68[i]);
        pPane->SetVisible(true);
    }

    pObj->mpPane28 = pObj->mpLayout->findPane("N_3Drogo_00");
    pObj->mUnk34 = 0;
    pObj->mUnk44 = 0;
    pObj->mUnk48 = -1;

    pObj->mpTextBox9C = pObj->mpLayout->findTextBox(lbl_804BDC78);
    pObj->mpTextBox9C->setMessage(pObj->mpMsg234, 0x1C2, 0, 0);

    pObj->mUnkA8 = 0;
    pObj->mUnkAC = -1;

    pObj->mpTextBox100 = pObj->mpLayout->findTextBox("T_caption_00");
    pObj->mpTextBox100->setText(&lbl_804BDC8C, 0);

    pObj->mUnk108 = 0;
    pObj->mUnk109 = 0;
    pObj->mUnk10A = 0;
    pObj->mUnk10C = -1;
    pObj->mUnk124 = 0;

    pObj->mpTextBox168 = pObj->mpLayout->findTextBox("T_player_00");
    pObj->mpTextBox168->setText(&lbl_804BDC8C, 0);

    pObj->mpTextBox16C = pObj->mpLayout->findTextBox("T_playerName_00");
    pObj->mpTextBox16C->setText(&lbl_804BDC8C, 0);

    pObj->mpPane170 = pObj->mpLayout->findPane("N_3dmodel_00");

    pObj->mUnk178 = 0;
    pObj->mUnk179 = 0;
    pObj->mUnk17A = 0;
    pObj->mUnk17C = -1;

    pObj->mpTextBox1D0 = pObj->mpLayout->findTextBox("T_training_00");
    pObj->mpTextBox1D0->setText(&lbl_804BDC8C, 0);

    pObj->mUnk1D8 = 0;
    pObj->mUnk1D9 = 0;
    pObj->mUnk1DA = 0;
    pObj->mUnk1DC = -1;

    pObj->mpTextBox230 = pObj->mpLayout->findTextBox("T_ptGame_00");
    pObj->mpTextBox230->setText(&lbl_804BDC8C, 0);
}

extern "C" void fn_801D7DE8(RPSysLytMenuFrame* pObj) {
    fn_801D8BDC(pObj->mpCb0C);
    fn_801D8BDC(pObj->mpCb2C);
    fn_801D8BDC(pObj->mpCb40);
    fn_801D8BDC(pObj->mpCbA4);
    fn_801D8BDC(pObj->mpCb104);
    fn_801D8BDC(pObj->mpCb174);
    fn_801D8BDC(pObj->mpCb1D4);

    pObj->mpLayout->unbindAnmObj(pObj->mAnmObjs[16]);
    pObj->mpLayout->unbindAnmObj(pObj->mAnmObjs[17]);
    if (pObj->mUnk08 == 0) {
        pObj->mpLayout->bindAnmObj(pObj->mAnmObjs[16]);
    } else {
        pObj->mpLayout->bindAnmObj(pObj->mAnmObjs[17]);
    }

    if (pObj->mpCb0C->mUnk00 == 0) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane("RootPane");
        pPane->SetVisible(false);
    } else {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane("RootPane");
        pPane->SetVisible(true);
    }

    if (pObj->mpCb2C->mUnk00 == 0) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC74);
        pPane->SetVisible(false);
    } else {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC74);
        pPane->SetVisible(true);
    }

    if (pObj->mpCb104->mUnk00 == 0) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC80);
        pPane->SetVisible(false);
    } else {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC80);
        pPane->SetVisible(true);
    }

    if (pObj->mpCb174->mUnk00 == 0) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC84);
        pPane->SetVisible(false);
    } else {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC84);
        pPane->SetVisible(true);
    }

    if (pObj->mpCb1D4->mUnk00 == 0) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC88);
        pPane->SetVisible(false);
    } else {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC88);
        pPane->SetVisible(true);
    }

    pObj->mpLayout->calc();
}

extern "C" void fn_801D7DCC(RPSysLytMenuFrame* pObj) {
    if (pObj->mpCb0C->mUnk00 != 0) {
        pObj->mpLayout->draw();
    }
}

extern "C" void fn_801D7D24(RPSysLytMenuFrame* pObj) {
    for (int i = 0; i < 2; i++) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC68[i]);
        f32 base = lbl_804BDC70;
        f32 off = (i == 0) ? base : -base;
        nw4r::math::VEC3 pos;
        pos.z = pObj->mVecs[i].z;
        pos.x = pObj->mVecs[i].x;
        pos.y = pObj->mVecs[i].y + off;
        pPane->SetTranslate(pos);
    }
}

extern "C" void fn_801D7CE0(RPSysLytMenuFrame* pObj) {
    RPSysLytAnmObj* p = pObj->mAnmObjs[0];
    p->restart();
}

extern "C" void fn_801D7BC4(RPSysLytMenuFrame* pObj) {
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[0];
    f32 one;
    f32 num = pAnm->getFrame();
    f32 denom = (f32)pAnm->getEndFrame();
    f32 ratio = num / denom;
    if (pAnm->isFinished()) {
        fn_801D8BC8(pObj->mpCb0C, 2);
        ratio = 1.0f;
    }
    one = 1.0f;
    for (int i = 0; i < 2; i++) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC68[i]);
        f32 f = fn_801C32BC(1, ratio);
        f32 base = lbl_804BDC70 * (one - f);
        f32 off = (i == 0) ? base : -base;
        nw4r::math::VEC3 pos;
        pos.z = pObj->mVecs[i].z;
        pos.x = pObj->mVecs[i].x;
        pos.y = pObj->mVecs[i].y + off;
        pPane->SetTranslate(pos);
    }
}

extern "C" void fn_801D7BC0(void) {}

extern "C" void fn_801D7BBC(void) {}

extern "C" void fn_801D7B78(RPSysLytMenuFrame* pObj) {
    RPSysLytAnmObj* p = pObj->mAnmObjs[1];
    p->restart();
}

extern "C" void fn_801D7A74(RPSysLytMenuFrame* pObj) {
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[1];
    f32 num = pAnm->getFrame();
    f32 denom = (f32)pAnm->getEndFrame();
    f32 ratio = num / denom;
    if (pAnm->isFinished()) {
        fn_801D8BC8(pObj->mpCb0C, 0);
        ratio = 1.0f;
    }
    for (int i = 0; i < 2; i++) {
        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC68[i]);
        f32 f = fn_801C32BC(1, ratio);
        f32 base = lbl_804BDC70 * f;
        f32 off = (i == 0) ? base : -base;
        nw4r::math::VEC3 pos;
        pos.z = pObj->mVecs[i].z;
        pos.x = pObj->mVecs[i].x;
        pos.y = pObj->mVecs[i].y + off;
        pPane->SetTranslate(pos);
    }
}

extern "C" int fn_801D79F0(RPSysLytMenuFrame* pObj) {
    if (fn_801D8C9C(pObj->mpCb0C, 2) != 0 || fn_801D8C68(pObj->mpCb0C, 1) != 0) {
        return 1;
    }
    if (fn_801D8C9C(pObj->mpCb0C, 0) != 0) {
        fn_801D8BC8(pObj->mpCb0C, 1);
        return 1;
    }
    return 0;
}

extern "C" void fn_801D7960(EGG::Vector2f* pOut, RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane("RootPane");
    if (pPane->IsVisible()) {
        pPane = pObj->mpLayout->findPane(lbl_804BDC68[0]);
        if (pPane->IsVisible()) {
            f32 x;
            f32 y;
            y = pObj->mpPane28->GetGlobalMtx()._13;
            x = pObj->mpPane28->GetGlobalMtx()._03;
            pOut->x = x;
            pOut->y = y;
            return;
        }
    }
    f32 zero = 4649.0f;
    pOut->x = zero;
    pOut->y = zero;
}

extern "C" void fn_801D78C0(RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[2], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[2];
    pAnm->restart();
    pObj->mUnk34 = 0;
}

extern "C" void fn_801D78A0(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[2]->isFinished()) {
        fn_801D8BC8(pObj->mpCb2C, 2);
    }
}

extern "C" void fn_801D789C(void) {}

extern "C" void fn_801D7898(void) {}

extern "C" void fn_801D7744(RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[4], pPane, true);
    pObj->mAnmObjs[4]->play((s16)pObj->mAnmObjs[4]->getFrame());
    pObj->mAnmObjs[4]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->mAnmObjs[4]->setRate(1.0f);
    pObj->mUnk34 = 1;
    if ((s32)pObj->mUnk30 >= 0 && (s32)pObj->mUnk30 < 4) {
        f32 pos[2];
        fn_801D0D10(pos, (u8*)pObj->mpBoundPanes[0]);
        pos[0] = pos[0] / (f32)(u32)((EGG::Screen::GetSizeXMax() >> 1) & 0xFFFF);
        pos[1] = pos[1] / (f32)(u32)((EGG::Screen::GetSizeYMax() >> 1) & 0xFFFF);
        RPSndAudioMgr::instance()->startPointCursorSe(
            "RP_COMMON_SE_KEY_CURSOR_01",
            *(const nw4r::math::VEC2*)pos, 0.5f, 0);
        RP_GET_CORE_CTRL(pObj->mUnk30)
            ->rumble(RPSysCoreController::ERumblePattern_Cursor);
    }
}

extern "C" void fn_801D7724(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[4]->isFinished()) {
        fn_801D8BC8(pObj->mpCb2C, 2);
    }
}

extern "C" void fn_801D7684(RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[4], pPane, true);
    pObj->mAnmObjs[4]->play((s16)pObj->mAnmObjs[4]->getFrame());
    pObj->mAnmObjs[4]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pObj->mAnmObjs[4]->setRate(-1.0f);
    pObj->mUnk34 = 0;
}

extern "C" void fn_801D7664(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[4]->isFinished()) {
        fn_801D8BC8(pObj->mpCb2C, 2);
    }
}

extern "C" void fn_801D74C8(RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[5], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[5];
    pAnm->restart();

    RPSndAudioMgr::instance()->startSystemSeWithRemote(
        "RP_COMMON_SE_KEY_BACK_01_CTSP", pObj->mUnkA0);
    RPSndAudioMgr::instance()->startSystemSeWithRemote(
        "RP_COMMON_SE_KEY_BACK_01_TVSP", pObj->mUnkA0);
}

extern "C" void fn_801D7458(RPSysLytMenuFrame* pObj) {
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[5];
    if (pAnm->isFinished()) {
        fn_801D8BC8(pObj->mpCb2C, 2);
        pObj->mAnmObjs[4]->play(0);
        pObj->mAnmObjs[4]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
        pObj->mAnmObjs[4]->setRate(-1.0f);
        pObj->mUnk34 = 0;
    }
}

extern "C" void fn_801D73BC(RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[3], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[3];
    pAnm->restart();
}

extern "C" void fn_801D739C(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[3]->isFinished()) {
        fn_801D8BC8(pObj->mpCb2C, 0);
    }
}

extern "C" int fn_801D7374(RPSysLytMenuFrame* pObj) {
    RPSysLytMenuFrameCallback* pCb = pObj->mpCb2C;
    int result = 0;
    if (pCb->mUnk00 == 2 && pCb->mUnk10 == 0) {
        result = 1;
    }
    return result;
}

extern "C" int fn_801D72EC(RPSysLytMenuFrame* pObj,
                            const EGG::Vector2f* pPoint) {
    for (int i = 0; i < 2; i++) {
        if (pObj->mpLayout->isInsideBounding(RPSysLayout::castToBounding(pObj->mpBoundPanes[i]), *pPoint)) {
            return 1;
        }
    }
    return 0;
}

extern "C" int fn_801D7220(RPSysLytMenuFrame* pObj, u32 a, u32 b) {
    if (fn_801D8C9C(pObj->mpCb2C, 2) != 0 ||
        (a != 0 && fn_801D8C9C(pObj->mpCb2C, 4) != 0) ||
        (a == 0 && fn_801D8C9C(pObj->mpCb2C, 3) != 0)) {
        if (a != pObj->mUnk34) {
            if (a != 0) {
                pObj->mUnk30 = b;
                fn_801D8BC8(pObj->mpCb2C, 3);
            } else {
                fn_801D8BC8(pObj->mpCb2C, 4);
            }
        }
        return 1;
    }
    return 0;
}

extern "C" void fn_801D7210(RPSysLytMenuFrame* pObj, u32 value) {
    pObj->mUnkA0 = value;
    fn_801D8BC8(pObj->mpCb2C, 5);
}

extern "C" bool fn_801D71E0(const RPSysLytMenuFrame* pObj) {
    return fn_801D8C68(pObj->mpCb2C, 5) == 0;
}

extern "C" int fn_801D715C(RPSysLytMenuFrame* pObj) {
    if (fn_801D8C68(pObj->mpCb2C, 6) == 0 && fn_801D8C68(pObj->mpCb2C, 0) == 0) {
        return 1;
    }
    if (fn_801D8C9C(pObj->mpCb2C, 0) != 0) {
        fn_801D8BC8(pObj->mpCb2C, 1);
        return 1;
    }
    return 0;
}

extern "C" int fn_801D70D8(RPSysLytMenuFrame* pObj) {
    if (fn_801D8C9C(pObj->mpCb2C, 0) != 0 || fn_801D8C68(pObj->mpCb2C, 6) != 0) {
        return 1;
    }
    if (fn_801D8C9C(pObj->mpCb2C, 2) != 0) {
        fn_801D8BC8(pObj->mpCb2C, 6);
        return 1;
    }
    return 0;
}

extern "C" void fn_801D70D4(void) {}

extern "C" void fn_801D70B8(RPSysLytMenuFrame* pObj) {
    if (pObj->mUnk44 != 0) {
        fn_801D8BC8(pObj->mpCb40, 1);
    }
}

extern "C" void fn_801D701C(RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC78);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[6], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[6];
    pAnm->restart();
}

extern "C" void fn_801D6F74(RPSysLytMenuFrame* pObj) {
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[6];
    if (pAnm->getFrame() == (f32)(pAnm->getEndFrame() / 2)) {
        pObj->mpTextBox9C->setMessage(pObj->mpMsg50, pObj->mUnk54, pObj->mUnk58, pObj->mText5C);
        pObj->mUnk48 = pObj->mUnk4C;
        pObj->mUnk44 = 0;
    }
    if (pObj->mAnmObjs[6]->isFinished()) {
        fn_801D8BC8(pObj->mpCb40, 0);
    }
}

extern "C" void fn_801D6E40(RPSysLytMenuFrame* pObj, u32 a, u32 b, RPSysMessage* pMsg,
                           u32 d, u32 e, u32 f, ...) {
    bool changed = false;
    if (pObj->mUnk44 != 0) {
        if (b != 0 || a != pObj->mUnk4C) {
            changed = true;
        }
    }
    if (pObj->mUnk44 == 0) {
        if (b != 0 || a != pObj->mUnk48) {
            changed = true;
        }
    }
    if (!changed) {
        return;
    }

    va_list args;
    va_start(args, f);

    pObj->mpTagProcessor->PreProcessEx(pMsg->GetMsg(d, e), pObj->mText5C, 0x20, 0, f, args);
    pObj->mUnk4C = a;
    pObj->mUnk44 = 1;
    pObj->mpMsg50 = pMsg;
    pObj->mUnk54 = d;
    pObj->mUnk58 = e;

    va_end(args);
}

extern "C" void fn_801D6E3C(void) {}

extern "C" void fn_801D6E20(RPSysLytMenuFrame* pObj) {
    if (pObj->mUnkA8 != 0) {
        fn_801D8BC8(pObj->mpCbA4, 1);
    }
}

extern "C" void fn_801D6D84(RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC7C);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[7], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[7];
    pAnm->restart();
}

extern "C" void fn_801D6CDC(RPSysLytMenuFrame* pObj) {
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[7];
    if (pAnm->getFrame() == (f32)(pAnm->getEndFrame() / 2)) {
        pObj->mpTextBox100->setMessage(pObj->mpMsgB4, pObj->mUnkB8, pObj->mUnkBC, pObj->mTextC0);
        pObj->mUnkAC = pObj->mUnkB0;
        pObj->mUnkA8 = 0;
    }
    if (pObj->mAnmObjs[7]->isFinished()) {
        fn_801D8BC8(pObj->mpCbA4, 0);
    }
}

extern "C" void fn_801D6BA8(RPSysLytMenuFrame* pObj, u32 a, u32 b, RPSysMessage* pMsg,
                           u32 d, u32 e, u32 f, ...) {
    bool changed = false;
    if (pObj->mUnkA8 != 0) {
        if (b != 0 || a != pObj->mUnkB0) {
            changed = true;
        }
    }
    if (pObj->mUnkA8 == 0) {
        if (b != 0 || a != pObj->mUnkAC) {
            changed = true;
        }
    }
    if (!changed) {
        return;
    }

    va_list args;
    va_start(args, f);

    pObj->mpTagProcessor->PreProcessEx(pMsg->GetMsg(d, e), pObj->mTextC0, 0x20, 0, f, args);
    pObj->mUnkB0 = a;
    pObj->mUnkA8 = 1;
    pObj->mpMsgB4 = pMsg;
    pObj->mUnkB8 = d;
    pObj->mUnkBC = e;

    va_end(args);
}

extern "C" void fn_801D6AE4(RPSysLytMenuFrame* pObj, u32 a, u32 b, u32 c,
                           u32 d, u32 e, ...) {
    pObj->mUnkAC = a;
    pObj->mUnkB0 = a;
    pObj->mUnkA8 = 0;

    va_list args;
    va_start(args, e);

    pObj->mpTextBox100->setMessage((RPSysMessage*)b, c, d, (int)e, args);

    va_end(args);
}

extern "C" void fn_801D6AE0(void) {}

extern "C" void fn_801D6A34(RPSysLytMenuFrame* pObj) {
    if (pObj->mUnk108 != 0) {
        fn_801D8BC8(pObj->mpCb104, 1);
    }
    if (pObj->mUnk10A != 0) {
        pObj->mUnk10C = pObj->mUnk110;
        if (pObj->mpCb104->mUnk00 == 0) {
            pObj->mUnk10C = pObj->mUnk110;
            pObj->mUnk108 = 1;
            pObj->mUnk109 = 0;
        }
        pObj->mUnk10A = 0;
    }
    if (pObj->mUnk124 != 0) {
        pObj->mpTextBox16C->setMessage((RPSysMessage*)pObj->mUnk118, pObj->mUnk11C, pObj->mUnk120, pObj->mText126);
        pObj->mUnk124 = 0;
    }
}

extern "C" void fn_801D6914(RPSysLytMenuFrame* pObj) {
    pObj->mUnk108 = 0;
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC80);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[8], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[8];
    pAnm->restart();
    pObj->mpLayout->findPicture("P_nameBg_01")->applyPlayerColor(pObj->mUnk10C);
    pObj->mpLayout->findPicture("P_nameBg_02")->applyPlayerColor(pObj->mUnk10C);
    if ((s32)pObj->mUnk08 == 1) {
        if ((s32)pObj->mUnk10C < 2) {
            pObj->mpTextBox168->setMessage(pObj->mpMsg234, pObj->mUnk10C + 0x1C3, 0, 0);
        }
    } else {
        pObj->mpTextBox168->SetVisible(false);
    }
}

extern "C" void fn_801D68F4(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[8]->isFinished()) {
        fn_801D8BC8(pObj->mpCb104, 2);
    }
}

extern "C" void fn_801D68F0(void) {}

extern "C" void fn_801D68D4(RPSysLytMenuFrame* pObj) {
    if (pObj->mUnk109 != 0) {
        fn_801D8BC8(pObj->mpCb104, 3);
    }
}

extern "C" void fn_801D682C(RPSysLytMenuFrame* pObj) {
    pObj->mUnk109 = 0;
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC80);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[9], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[9];
    pAnm->restart();
}

extern "C" void fn_801D680C(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[9]->isFinished()) {
        fn_801D8BC8(pObj->mpCb104, 0);
    }
}

extern "C" void fn_801D67BC(RPSysLytMenuFrame* pObj, s32 value) {
    if (pObj->mpCb104->mUnk00 == 0) {
        pObj->mUnk10C = value;
        pObj->mUnk108 = 1;
        pObj->mUnk109 = 0;
    } else if ((s32)pObj->mUnk10C != value) {
        pObj->mUnk10A = 1;
        pObj->mUnk110 = value;
        pObj->mUnk109 = 1;
        pObj->mUnk108 = 0;
    }
}

extern "C" void fn_801D67A8(RPSysLytMenuFrame* pObj) {
    pObj->mUnk109 = 1;
    pObj->mUnk108 = 0;
}

extern "C" void fn_801D6718(RPSysLytMenuFrame* pObj, u32 a, u32 b, u32 c, u16* pStr) {
    if (fn_801D8C68(pObj->mpCb104, 3) != 0) {
        swprintf((wchar_t*)pObj->mText126, 0x20, (const wchar_t*)pStr);
        pObj->mUnk118 = a;
        pObj->mUnk124 = 1;
        pObj->mUnk11C = b;
        pObj->mUnk120 = c;
    } else {
        pObj->mpTextBox16C->setMessage((RPSysMessage*)a, b, c, (const wchar_t*)pStr);
    }
}

extern "C" u32 fn_801D6710(RPSysLytMenuFrame* pObj) {
    return (u32)pObj->mpPane170;
}

extern "C" void fn_801D670C(void) {}

extern "C" void fn_801D668C(RPSysLytMenuFrame* pObj) {
    if (pObj->mUnk178 != 0) {
        fn_801D8BC8(pObj->mpCb174, 1);
    }
    if (pObj->mUnk17A != 0) {
        pObj->mpTextBox1D0->setMessage(pObj->mpMsg184, pObj->mUnk188, pObj->mUnk18C, pObj->mText190);
        pObj->mUnk178 = 1;
        pObj->mUnk179 = 0;
        pObj->mUnk17C = pObj->mUnk180;
        pObj->mUnk17A = 0;
    }
}

extern "C" void fn_801D65E4(RPSysLytMenuFrame* pObj) {
    pObj->mUnk178 = 0;
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC84);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[10], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[10];
    pAnm->restart();
}

extern "C" void fn_801D65C4(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[10]->isFinished()) {
        fn_801D8BC8(pObj->mpCb174, 2);
    }
}

extern "C" void fn_801D65C0(void) {}

extern "C" void fn_801D658C(RPSysLytMenuFrame* pObj) {
    if (pObj->mUnk179 != 0) {
        fn_801D8BC8(pObj->mpCb174, 4);
    } else if (pObj->mUnk17A != 0) {
        fn_801D8BC8(pObj->mpCb174, 3);
    }
}

extern "C" void fn_801D64F0(RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC84);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[12], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[12];
    pAnm->restart();
}

extern "C" void fn_801D6448(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[12]->getFrame() ==
        (f32)(pObj->mAnmObjs[12]->getEndFrame() / 2)) {
        pObj->mpTextBox1D0->setMessage(pObj->mpMsg184, pObj->mUnk188, pObj->mUnk18C, pObj->mText190);
        pObj->mUnk17C = pObj->mUnk180;
        pObj->mUnk17A = 0;
    }
    if (pObj->mAnmObjs[12]->isFinished()) {
        fn_801D8BC8(pObj->mpCb174, 2);
    }
}

extern "C" void fn_801D63A0(RPSysLytMenuFrame* pObj) {
    pObj->mUnk179 = 0;
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC84);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[11], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[11];
    pAnm->restart();
}

extern "C" void fn_801D6380(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[11]->isFinished()) {
        fn_801D8BC8(pObj->mpCb174, 0);
    }
}

extern "C" void fn_801D636C(RPSysLytMenuFrame* pObj) {
    pObj->mUnk178 = 1;
    pObj->mUnk179 = 0;
}

extern "C" void fn_801D6358(RPSysLytMenuFrame* pObj) {
    pObj->mUnk179 = 1;
    pObj->mUnk178 = 0;
}

extern "C" void fn_801D6224(RPSysLytMenuFrame* pObj, u32 a, u32 b, RPSysMessage* pMsg,
                           u32 d, u32 e, u32 f, ...) {
    bool changed = false;
    if (pObj->mUnk17A != 0) {
        if (b != 0 || a != pObj->mUnk180) {
            changed = true;
        }
    }
    if (pObj->mUnk17A == 0) {
        if (b != 0 || a != pObj->mUnk17C) {
            changed = true;
        }
    }
    if (!changed) {
        return;
    }

    va_list args;
    va_start(args, f);

    pObj->mpTagProcessor->PreProcessEx(pMsg->GetMsg(d, e), pObj->mText190, 0x20, 0, f, args);
    pObj->mUnk180 = a;
    pObj->mUnk17A = 1;
    pObj->mpMsg184 = pMsg;
    pObj->mUnk188 = d;
    pObj->mUnk18C = e;

    va_end(args);
}

extern "C" void fn_801D6160(RPSysLytMenuFrame* pObj, u32 a, RPSysMessage* pMsg, u32 c,
                           u32 d, u32 e, ...) {
    pObj->mUnk17C = a;
    pObj->mUnk180 = a;
    pObj->mUnk17A = 0;

    va_list args;
    va_start(args, e);

    pObj->mpTextBox1D0->setMessage(pMsg, c, d, (int)e, args);

    va_end(args);
}

extern "C" void fn_801D615C(void) {}

extern "C" void fn_801D60E0(RPSysLytMenuFrame* pObj) {
    if (pObj->mUnk1D8 != 0) {
        fn_801D8BC8(pObj->mpCb1D4, 1);
    }
    if (pObj->mUnk1DA != 0) {
        pObj->mpTextBox230->setMessage(pObj->mpMsg1E4, pObj->mUnk1E8, pObj->mUnk1EC, pObj->mText1F0);
        pObj->mUnk1D8 = 1;
        pObj->mUnk1DC = pObj->mUnk1E0;
        pObj->mUnk1DA = 0;
    }
}

extern "C" void fn_801D6038(RPSysLytMenuFrame* pObj) {
    pObj->mUnk1D8 = 0;
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC88);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[13], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[13];
    pAnm->restart();
}

extern "C" void fn_801D6018(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[13]->isFinished()) {
        fn_801D8BC8(pObj->mpCb1D4, 2);
    }
}

extern "C" void fn_801D6014(void) {}

extern "C" void fn_801D5FE0(RPSysLytMenuFrame* pObj) {
    if (pObj->mUnk1D9 != 0) {
        fn_801D8BC8(pObj->mpCb1D4, 4);
    } else if (pObj->mUnk1DA != 0) {
        fn_801D8BC8(pObj->mpCb1D4, 3);
    }
}

extern "C" void fn_801D5F44(RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC88);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[15], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[15];
    pAnm->restart();
}

extern "C" void fn_801D5E9C(RPSysLytMenuFrame* pObj) {
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[15];
    if (pAnm->getFrame() == (f32)(pAnm->getEndFrame() / 2)) {
        pObj->mpTextBox230->setMessage(pObj->mpMsg1E4, pObj->mUnk1E8, pObj->mUnk1EC, pObj->mText1F0);
        pObj->mUnk1DC = pObj->mUnk1E0;
        pObj->mUnk1DA = 0;
    }
    if (pObj->mAnmObjs[15]->isFinished()) {
        fn_801D8BC8(pObj->mpCb1D4, 2);
    }
}

extern "C" void fn_801D5DF4(RPSysLytMenuFrame* pObj) {
    pObj->mUnk1D9 = 0;
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC88);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[14], pPane, true);
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[14];
    pAnm->restart();
}

extern "C" void fn_801D5DD4(RPSysLytMenuFrame* pObj) {
    if (pObj->mAnmObjs[14]->isFinished()) {
        fn_801D8BC8(pObj->mpCb1D4, 0);
    }
}
