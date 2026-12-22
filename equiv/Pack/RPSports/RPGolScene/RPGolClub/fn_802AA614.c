// Behaviour-equivalent tier: a golf-shot setup step. Mode 3 starts the sequence and
// polls the club's status until it leaves the zero/one/two states; any other mode is
// returned unchanged.
#include <Pack/types_pack.h>

extern "C" {
void fn_802A58F4(void* pObj, void* pArg, f32 value, int a, int b);
void fn_802A58CC(void* pObj, void* pArg, f32 value);
u16 fn_802A6528(void* pObj);
}

extern f32 lbl_804C44A0;
extern f32 lbl_804C44A4;

extern "C" u32 fn_802AA614(u8* pObj, u8* pArg, u32 mode) {
    if (mode != 3) {
        return mode;
    }

    fn_802A58F4(pObj, pArg, lbl_804C44A0, 0x6, 0x0);
    fn_802A58CC(pObj, pArg, lbl_804C44A4);

    for (;;) {
        u32 value = fn_802A6528(pObj);
        if ((u16)value == 0) {
            return mode;
        }
        if ((u16)(value + 0xFFFF) <= 1) {
            return value;
        }
    }
}
