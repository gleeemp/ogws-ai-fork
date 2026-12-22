// Behaviour-equivalent tier: updates one player's training widget (marker
// visibility and position, score text, bindings, colour and layout), written
// from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysLytWindow.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>

// fabricated: view of the player widget this function fills; the unit header's
// Unk80244D70 leaves the middle pane slots unnamed, while this body reads all
// nine panes from 0x24.
struct Unk802454C8Widget {
    char unk00[0x8 - 0x0];         // at 0x0
    s32 mPadIndex;                 // at 0x8
    RPSysLayout* mpLayout;         // at 0xC
    RPSysLytAnmObj* mpAnm[5];      // at 0x10
    nw4r::lyt::Pane* mpPane[9];    // at 0x24
    RPSysLytTextBox* mpTextBox[2]; // at 0x48
    EGG::Vector2f mPos;            // at 0x50
    RPSysLytWindow* mpWindow;      // at 0x58
    u32 mUnk5C;                    // at 0x5C
    wchar_t mBuf[0x80];            // at 0x60
};

// Data defined in other units
extern "C" Unk80244BF768* lbl_804BF768;
extern "C" const f32 lbl_804C2ED8;

// Extern Functions
extern "C" void fn_8023191C(void* pMgr, const EGG::Vector3f* pSrc,
                           EGG::Vector3f* pDst);
extern "C" u32 fn_80248CE0(Unk8024846C* pObj);
extern "C" s32 fn_80248CE8(f32 value);

extern "C" void fn_802454C8(Unk802454C8Widget* pObj) {
    Unk80244D94Player* pPlayer =
        lbl_804BF768->mppPlayer[pObj->mPadIndex + 1];
    pObj->mpPane[0]->SetVisible(pPlayer->mUnk2C != 0);

    EGG::Vector3f vec;
    vec.x = pObj->mPos.x;
    vec.y = pObj->mPos.y;
    vec.z = lbl_804C2ED8;
    fn_8023191C(lbl_804BF768->mpUnk14, &vec, &vec);
    pObj->mpPane[0]->SetTranslate(vec);

    Unk8024846C* pRecord = static_cast<Unk8024846C*>(pPlayer->mpRecord);
    s32 number = fn_80248CE8(pRecord->field_0x18.f);
    RPSysStringUtility::GetStringHalfSizeNumber(number, pObj->mBuf, 0x80,
                                                false);

    RPSysMessage* pMessage = lbl_804BF768->mpMessage;
    u32 fmt = fn_80248CE0(pRecord);
    pObj->mpTextBox[0]->setMessage(pMessage, 0x52EE, 0, 3, pRecord->field_0x0C,
                                   fmt, pObj->mBuf);
    fmt = fn_80248CE0(pRecord);
    pObj->mpTextBox[1]->setMessage(pMessage, 0x52EE, 0, 3, pRecord->field_0x0C,
                                   fmt, pObj->mBuf);

    s32 player = pRecord->field_0x08;
    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnm[2], pObj->mpPane[5], true);
    if (player < 0) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[3], pObj->mpPane[6], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[3], pObj->mpPane[7], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[3], pObj->mpPane[8], true);
    } else {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[4], pObj->mpPane[6], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[4], pObj->mpPane[7], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[4], pObj->mpPane[8], true);

        for (s32 i = 3; i >= 0; i--) {
            EGG::CoreController* pCtrl =
                EGG::CoreControllerMgr::instance()->getNthController(player);
            if (pCtrl->getChannelID() == i) {
                RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[i + 1],
                                              true);
            } else {
                RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[i + 1],
                                              true);
            }
        }
    }

    if (player >= 0) {
        pObj->mpWindow->applyPlayerColor(player, true);
    } else {
        pObj->mpWindow->applyCpuColor(true);
    }
    pObj->mpLayout->calc();
}
