// Behaviour-equivalent tier: draws the sub-object at 0x6C of a player-select
// controller when its state object is active.
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

extern "C" void fn_801E9784(Unk801E7EB4Obj* p) {
    if (p->mpUnk34->m0 == 0) {
        return;
    }
    if (p->mpUnk34->m0 == 8 && p->mUnk38 != 0) {
        return;
    }
    p->mpUnk6C->draw();
}
