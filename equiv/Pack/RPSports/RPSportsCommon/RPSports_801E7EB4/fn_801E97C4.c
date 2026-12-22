// Behaviour-equivalent tier: draws the layout at 0x60 of a player-select
// controller when its state object is active.
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

extern "C" void fn_801E97C4(Unk801E7EB4Obj* p) {
    if (p->mpUnk34->m0 == 0) {
        return;
    }
    if (p->mpUnk34->m0 == 8 && p->mUnk38 != 0) {
        return;
    }
    p->mpUnk60->draw();
}
