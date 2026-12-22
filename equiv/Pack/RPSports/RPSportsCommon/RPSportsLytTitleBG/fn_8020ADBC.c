// Behaviour-equivalent tier: creates the title background layout, its animation objects, its
// panes and the one text box it writes the title message into.
#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020AF18.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPackTitleScene/RPSportsPackTitleScene.h>

// Declarations of data defined in this unit or in other units
extern "C" char lbl_8038A624[];
extern "C" const char* lbl_8038A5F0[6];
extern "C" const char* lbl_8038A608[7];
extern "C" const char* lbl_804C2294;
extern "C" RPSportsPackTitleScene* lbl_804BF718;

/**
 * @brief Animation state, read as the runs of slots this unit's creation loops fill
 *
 * fabricated: name and layout; every member is a member of Unk8020A5F0, grouped by kind.
 */
struct Unk8020ADBC_Slots {
    RPSysLayout* mpLayout;         // at 0x0
    RPSysLytAnmObj* mpAnmObj04[7]; // at 0x4
    nw4r::lyt::Pane* mpPane20[6];  // at 0x20
    RPSysLytTextBox* mpTextBox38;  // at 0x38
};

/**
 * @brief Creates the title background layout and writes the title message into its text box
 *
 * @param pObj Animation state of the title background
 * @param pAccessor Layout resource accessor to create the layout from
 */
extern "C" void fn_8020ADBC(Unk8020A5F0* pObj, RPSysLytResAccessor* pAccessor) {
    Unk8020ADBC_Slots* pSlots = (Unk8020ADBC_Slots*)pObj;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038A624 + 0x156);
    RPSysLayout* pLayout = pObj->mpLayout;

    const char* paneNames[6];
    for (s32 i = 5; i >= 0; i--) {
        paneNames[i] = lbl_8038A5F0[i];
    }
    for (s32 i = 5; i >= 0; i--) {
        pSlots->mpPane20[i] = pLayout->findPane(paneNames[i]);
    }

    const char* anmObjNames[7];
    for (s32 i = 6; i >= 0; i--) {
        anmObjNames[i] = lbl_8038A608[i];
    }
    for (s32 i = 6; i >= 0; i--) {
        pSlots->mpAnmObj04[i] =
            pLayout->createAnmObj(NULL, pAccessor, anmObjNames[i]);
    }

    pSlots->mpTextBox38 = pLayout->findTextBox(lbl_804C2294);
    pSlots->mpTextBox38->setMessage(lbl_804BF718->mpMessage88, 0x74EA, 0, 0);
}
