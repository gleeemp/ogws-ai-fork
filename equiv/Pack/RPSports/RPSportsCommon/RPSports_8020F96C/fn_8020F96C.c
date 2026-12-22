// Behaviour-equivalent tier: binds the menu's animation objects and panes to
// the two layouts, then wires the status panes and their visibility.
#include <Pack/RPSports/RPSportsCommon/RPSports_8020F96C.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <nw4r/lyt/lyt_pane.h>
#include <types.h>

// Extern Functions
extern "C" void fn_801CB574(void* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CB56C(void* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CE404(void* pObj, s32 index, void* pAnm);
extern "C" void fn_801CE228(void* pObj, RPSysLayout* pLayout);
extern "C" void fn_8020EF88(void* pObj, nw4r::lyt::Pane* pPane0,
                            nw4r::lyt::Pane* pPane1,
                            nw4r::lyt::Pane* pPane2);
extern "C" const char* lbl_803C35F8[];

/**
 * @brief Animation object flags, as seen by this unit
 */
struct RPSportsAnmFlags {
    u8 pad_00[0xB4]; // at 0x0
    u8 field_B4;     // at 0xB4
    u8 field_B5;     // at 0xB5
};

/**
 * @brief Binds the menu's panes and animation objects
 *
 * The two entries of the first animation group get their flags cleared and
 * their two panes bound; the eight entries of the second group take their
 * pane from the main layout below four and from the second layout above.
 * Each entry is handed to its animation slot. The status panes are then
 * looked up, shown or hidden, and the last group's panes are wired the same
 * way.
 *
 * @param pObj Object
 * @param pLayout Layout the panes belong to
 */
extern "C" void fn_8020F96C(Unk803C36C8* pObj, RPSysLayout* pLayout) {
    const char** pNames = lbl_803C35F8;

    pObj->mUnk0C = 9;

    for (s32 i = 0; i < 2; i++) {
        RPSportsAnmFlags* pAnm = (RPSportsAnmFlags*)pObj->mpUnk14[i];

        pAnm->field_B4 = 0;
        pAnm->field_B5 = 0;

        fn_801CB574(pObj->mpUnk14[i], pLayout->findPane(pNames[i * 3]));
        fn_801CB56C(pObj->mpUnk14[i], pLayout->findPane(pNames[i * 3 + 1]));
        fn_801CE404(pObj->mpUnk10, i, pObj->mpUnk14[i]);
    }

    for (s32 i = 0; i < 8; i++) {
        if (i < 4) {
            fn_801CB574(pObj->mpUnk20[i], pLayout->findPane(pNames[6 + i * 3]));
        } else {
            fn_801CB574(pObj->mpUnk20[i],
                        pObj->mpUnk94->findPane(pNames[6 + i * 3]));
        }

        fn_801CE404(pObj->mpUnk1C, i, pObj->mpUnk20[i]);
    }

    fn_801CE228(pObj->mpUnk1C, pObj->mpLayout);

    pObj->mpUnk44 = pLayout->findPane(pNames[30]);
    pObj->mpUnk44->SetVisible(true);

    pObj->mpUnk48 = pLayout->findPane(pNames[31]);
    pObj->mpUnk48->SetVisible(false);

    pObj->mpUnk4C = pLayout->findPane(pNames[32]);
    pObj->mpUnk4C->SetVisible(false);

    fn_8020EF88(pObj->mpUnk314, pObj->mpUnk44, pObj->mpUnk48,
                pObj->mpUnk4C);

    pObj->mpUnk50 = pLayout->findPane(pNames[33]);
    pObj->mpUnk50->SetVisible(false);

    pObj->mpUnk54 = pLayout->findPane(pNames[34]);
    pObj->mpUnk54->SetVisible(false);

    pObj->mpUnk58 = pLayout->findPane(pNames[35]);
    pObj->mpUnk58->SetVisible(true);
}
