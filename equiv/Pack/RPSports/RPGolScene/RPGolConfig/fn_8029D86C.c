// Behaviour-equivalent tier: one slot of the golf config's per-channel log.
// A root call (mode 0, group 0) stores the value and fans it out to every
// active channel; any other call appends the slot to its channel's list.
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>

extern "C" void fn_8029D86C(RPGolConfig* pObj, s32 idx, s32 value, s32 group, s32 mode) {
    s32 n;
    s32 m;

    if (mode == 0 && group == 0) {
        pObj->field_1144 = value;
        for (s32 i = 0; i < 16; i++) {
            if (pObj->field_C4[i] != -1) {
                fn_8029D86C(pObj, i, value, 0, 1);
            }
        }
        return;
    }

    n = pObj->field_104[idx];
    pObj->field_104[idx] = n + 1;
    pObj->field_144[idx][n] = value;
    pObj->field_944[idx][n] = group;

    m = pObj->field_1148[group];
    pObj->field_1148[group] = m + 1;
    pObj->field_1174[group][m] = pObj->field_C4[idx];
    pObj->field_16F4[group][m] = value;
}
