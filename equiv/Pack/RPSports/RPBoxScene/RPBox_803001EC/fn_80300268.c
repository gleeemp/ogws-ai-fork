#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802D87F4(void* pObj, s32 id, s32 force, f32 value);
extern "C" void fn_802D8820(void* pObj, s32 value, f32 f);

// Extern Data
extern f32 lbl_804C5698;
extern f32 lbl_804C56A0;

/**
 * @brief Object passed by the callers (Unk803002A4 of the unit source)
 *
 * fabricated: the class has no header here; only the flag word this function
 * reads and writes is named.
 */
struct Unk80300268 {
    u8 pad000[0x394]; // at 0x000
    u32 unk394;       // at 0x394
};

extern "C" void fn_80300268(Unk80300268* pObj, s32 enable) {
    if (enable != 0) {
        pObj->unk394 |= 0x20;
        fn_802D87F4(pObj, 1, 1, lbl_804C56A0);
    } else {
        pObj->unk394 &= ~0x20;
        fn_802D8820(pObj, 1, lbl_804C5698);
    }
}
