// Behaviour-equivalent tier: the scene box's visibility test (true when either a flag bit of the
// box's own state byte pair is set, or a command of the box's script is set). Clean C for one
// function of RPBox_802D558C; not a match, not linked.
#include <Pack/types_pack.h>

extern "C" s32 fn_802D98BC(void* pObj, s32 arg);

struct BoxVisibility {
    u8 pad00[0x1E];  // at 0x00
    u16 flags;       // at 0x1E
};

extern "C" bool fn_802D97CC(BoxVisibility* pObj) {
    return (pObj->flags & 0x10) != 0 || fn_802D98BC(pObj, 0x1D) != 0;
}
