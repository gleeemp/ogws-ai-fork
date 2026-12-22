// Behaviour-equivalent tier: creates the title layout, its animation object and the three panes it holds.
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020AF18.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>

// Declarations of data defined in other units
extern "C" char lbl_8038A624[];
extern "C" const char* lbl_8038A5E0[];
extern "C" const char* lbl_804C2290;

/**
 * @brief Creates the layout, its animation object and the three panes it holds
 *
 * @param pObj Layout group
 * @param pAccessor Layout resource accessor to create them from
 */
extern "C" void fn_8020AF18(Unk8020B120* pObj, RPSysLytResAccessor* pAccessor) {
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038A624 + 0x167);

    for (s32 i = 2; i >= 0; i--) {
        pObj->mpPanes[i] = pObj->mpLayout->findPane(lbl_8038A5E0[i]);
    }

    pObj->mpAnmObj[0] = pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_804C2290);

    pObj->mpPanes[0]->SetVisible(true);
    if (RPSysProjectLocal::instance()->getRegion() == RPSysProjectLocal::ERegion_NTSC_J) {
        pObj->mpPanes[2]->SetVisible(true);
        pObj->mpPanes[1]->SetVisible(false);
    } else {
        pObj->mpPanes[2]->SetVisible(false);
        pObj->mpPanes[1]->SetVisible(true);
    }
}
