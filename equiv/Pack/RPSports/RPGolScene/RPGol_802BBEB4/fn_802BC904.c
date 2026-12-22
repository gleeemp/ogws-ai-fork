// Behaviour-equivalent tier: golf shot state reset, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" {

extern u8* lbl_804BF920;
extern u8* lbl_804BF8C4;
extern u8* lbl_804BF890;
extern u8* lbl_804BF868;
extern u8* lbl_804BF8D0;
extern u8* lbl_804BF850;
extern f32 lbl_804C4A40;

void fn_802AB30C(void);
s32 fn_802AB2D4(void* pObj);
s32 fn_802AB2B8(void* pObj);
void fn_802AC2A0(void* pObj);
void fn_8029D2C4(void* a, s32 index, void* b, void* c);
void fn_802977C8(void);
void fn_8029D238(void* a, u32 b, u32 c);
void fn_802937C8(void* pObj);
void fn_802A0674(void* pObj, u32 a, u32 b);
void fn_8028E2EC(void* pObj, u32 a);
}

extern "C" void fn_802BC904(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* p = *(u8**)(lbl_804BF920 + 0x10);

        for (s32 i = 0; i < 10; i++) {
            fn_8029D2C4(lbl_804BF8C4, i + 1, p + 0xD8 + i * 4, p + 0x100 + i * 4);
        }

        f32 zero = lbl_804C4A40;
        for (s32 i = 0; i < 10; i++) {
            *(f32*)(p + 0xA4 + i * 4) = zero;
        }
        *(u32*)(p + 0xCC) = 0;
        *(u32*)(p + 0xD0) = 0;
        *(u32*)(p + 0xD4) = 0;

        u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
        if (*(u8*)(pCtx + 0x5C) != 0) {
            fn_802977C8();
        }

        u8* pBase = *(u8**)(lbl_804BF920 + 0x10);
        u32 index = *(u32*)(pBase + 0xCC);
        fn_8029D238(lbl_804BF8C4, *(u32*)(pBase + 0xD8 + index * 4), *(u32*)(pBase + 0x100 + index * 4));

        fn_802937C8(lbl_804BF868);
        fn_802A0674(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
        fn_8028E2EC(lbl_804BF850, 0);
    }

    s32 state = *(s32*)(lbl_804BF8C4 + 0x94);
    switch (state) {
    case 4:
        fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[1]);
        break;
    case 7:
        fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[2]);
        break;
    }
}
