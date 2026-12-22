// Behaviour-equivalent tier: the scene box's per-mode tick. Clean C for one function of
// RPBox_802D558C; not a match, not linked.
#include <Pack/types_pack.h>

extern "C" void fn_802E43EC(void* pObj);
extern "C" void fn_802E5B24(void* pObj, u8 value);

extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;

struct BoxTick {
    u8 pad00[0x0C]; // at 0x00
    u16 flags;      // at 0x0C
    u8 pad0E[0xB8 - 0x0E]; // at 0x0E
    void* unkB8;    // at 0xB8
    void* unkBC;    // at 0xBC
};

enum { BOX_MODE_NONE = 1, BOX_MODE_IDLE = 9 };

extern "C" void fn_802D9850(BoxTick* pObj) {
    if (!(pObj->flags & 1)) {
        return;
    }
    switch (lbl_804BDC0C) {
    case BOX_MODE_NONE:
        fn_802E43EC(pObj->unkB8);
        fn_802E5B24(pObj->unkBC, lbl_804BF615);
        break;
    case BOX_MODE_IDLE:
        break;
    }
}
