// Behaviour-equivalent tier: sets up the training game's text boxes, request pane and
// cursor. The unit's three init helpers run first, then the text boxes take their
// messages, the request pane is hidden, and the two layout trees and the cursor are reset.
#include <Pack/types_pack.h>
#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>
#include <Pack/RPAudio.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>

#include <nw4r/lyt.h>

// Extern Functions
extern "C" void fn_801FF500(Unk801FE230* pThis);
extern "C" void fn_801FF36C(Unk801FE230* pThis);
extern "C" void fn_801FDEA4(Unk801FE230* pThis, RPSysLayout* pLayout);
extern "C" void fn_801CE228(Unk801CDD90* pTable, RPSysLayout* pLayout);
extern "C" void fn_801C9778(Unk801FE230Cursor* pCursor, u32 mode);

// Extern Data
extern "C" char* lbl_803C3138[];
extern "C" u32 lbl_80388F68[];
extern "C" char lbl_80389028[];

/**
 * @brief Sets up the training game: text boxes, the request pane and the cursor
 *
 * @param pThis Training menu object
 */
extern "C" void fn_801FF5D0(Unk801FE230* pThis) {
    fn_801FF500(pThis);
    fn_801FF36C(pThis);
    fn_801FDEA4(pThis, pThis->mpLayout);

    pThis->mUnk98 = 1;
    pThis->mUnk99 = 0;
    pThis->mCursor.reset();
    pThis->mUnkA0 = NULL;

    for (s32 i = 0; i < 5; i++) {
        RPSysLytTextBox* pTextBox = pThis->mpLayout->findTextBox(lbl_803C3138[i]);
        const u32* pIds = &lbl_80388F68[i * 2];

        pThis->mpTextBoxes[i] = pTextBox;
        pTextBox->setMessage(pThis->mpTitleMsg, pIds[0], pIds[1], 0);
    }

    pThis->mUnk04 = 2;

    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(lbl_80389028 + 0x4BA);

    pThis->mpPane = pPane;
    pPane->SetVisible(false);
    pThis->mUnk9A = 0;
    pThis->mUnk9C = 0x14;
    fn_801CE228(pThis->mpUnk24, pThis->mpLayout);
    fn_801CE228(pThis->mpUnk64, pThis->mpLayout);
    fn_801C9778(&pThis->mCursor, 0);
}
