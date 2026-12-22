// Behaviour-equivalent tier: draws the advice screen of a player-select
// object when its state is active, then runs the press object's hook.
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

extern "C" void fn_801D1AA8(void* p);

extern "C" void fn_801E9710(Unk801E7EB4Obj* p) {
    s32 state = p->mpUnk34->m0;
    if (state == 0) {
        return;
    }
    if (state == 8 && p->mUnk38 != 0) {
        return;
    }

    p->mpUnk64->draw();
    if (p->mpUnk70 != NULL) {
        fn_801D1AA8(p->mpUnk70);
    }
}
