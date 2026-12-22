// Behaviour-equivalent tier: golf wind state hand-off, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

//! Mode holder reached through lbl_804BF8C4
struct UnkGolMode {
    u8 unk00[0x94]; // at 0x0
    s32 mMode;      // at 0x94
};

//! Wind state the function hands over (the object RPGolWindManager owns)
struct Unk802AC2B0 {
    u8 unk00[0x4]; // at 0x0
    s32 m04;       // at 0x4
    s32 m08;       // at 0x8
    s32 m0C;       // at 0xC
    s32 m10;       // at 0x10
    s32 m14;       // at 0x14
    void* mp18;    // at 0x18
    s32 m1C;       // at 0x1C
    s32 m20;       // at 0x20
};

// Extern Functions
extern "C" void fn_802AB318(void* pObj);
extern "C" void fn_802AC0E4(u8 arg);

// Extern Data
extern UnkGolMode* lbl_804BF8C4;
extern RPGolWind948* lbl_804BF948;

extern "C" void fn_802AC2B0(Unk802AC2B0* pObj) {
    s32 mode = lbl_804BF8C4->mMode;

    if (mode >= 9 && mode <= 12) {
        pObj->mp18 = (void*)((u8*)pObj->m08 + 4);
    } else if (mode == 3 || mode == 6) {
        pObj->mp18 = (void*)((u8*)pObj->m0C + 4);
    } else if (mode == 4 || mode == 7) {
        pObj->mp18 = (void*)((u8*)pObj->m10 + 4);
    } else if (mode == 5 || mode == 8) {
        pObj->mp18 = (void*)((u8*)pObj->m14 + 4);
    } else {
        pObj->mp18 = (void*)((u8*)pObj->m04 + 4);
    }

    fn_802AB318(pObj->mp18);
    pObj->m1C = 0;
    pObj->m20 = 0;
    fn_802AC0E4(0);

    lbl_804BF948->mpSound->mB4 = 0;
}
