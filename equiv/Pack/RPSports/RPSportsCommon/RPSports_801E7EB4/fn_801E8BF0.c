// Behaviour-equivalent tier: the player-select layout's per-frame update - the
// two state objects, the layout's calc, and each entry's cursor position from
// its pane's global matrix before the entry's own calc.
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

#include <Pack/RPKernel/RPSysLayout.h>

extern "C" void fn_801E943C(RPSportsLogoModelCallback* pThis);
extern "C" Unk801E7EB4Obj* lbl_804BF710;

extern "C" void fn_801E8BF0(Unk801E7EB4Layout* p) {
    fn_801E943C(p->mpUnk08);
    for (s32 i = 0; i < 2; i++) {
        p->mUnk18 = i;
        fn_801E943C(p->mpStates[i]);
    }

    if (p->mpUnk08->m0 == 0 || p->mpUnk08->m0 == 5) {
        return;
    }

    p->mpLayout->calc();
    for (s32 i = 0; i < lbl_804BF710->mUnk08; i++) {
        nw4r::lyt::Pane* pPane = p->mpPanes[2 + i];
        Unk801E7EB4Entry* pEntry = p->mpEntries[i];
        pEntry->mUnk0C = pPane->mGlbMtx._03;
        pEntry->mUnk10 = pPane->mGlbMtx._13;
        pEntry->calc();
    }
}
