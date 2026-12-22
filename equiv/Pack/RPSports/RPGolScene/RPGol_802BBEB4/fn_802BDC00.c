// Behaviour-equivalent tier: the golf shot's reset step, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

// Extern Functions
extern "C" void fn_802AB30C(void);
extern "C" void fn_802AC2A0(void* pObj);
extern "C" s32 fn_802AB2D4(void* pObj);
extern "C" s32 fn_802AB2B8(void* pObj);
extern "C" s32 fn_802AB198(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8029D2C4(void* a, s32 index, void* b, void* c);
extern "C" void fn_802977C8();
extern "C" void fn_8029D238(void* a, u32 b, u32 c);
extern "C" void fn_802937C8(void* pObj);
extern "C" void fn_802A0674(void* pObj, u32 a, u32 b);
extern "C" void fn_8028E2EC(void* pObj, u32 a);

// Extern Data
extern u8* lbl_804BF920;
extern u8* lbl_804BF8D0;
extern u8* lbl_804BF8C4;
extern u8* lbl_804BF890;
extern u8* lbl_804BF868;
extern u8* lbl_804BF850;
extern f32 lbl_804C4A80;

extern "C" void fn_802BDC00(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* p = *(u8**)(lbl_804BF920 + 0xC);

        s32 i = 0;
        u8* pTable = lbl_804BF8C4;
        u8* pValue = p + 0x118;
        u8* pEntry = p + 0xF0;
        for (; i < 10; i++) {
            fn_8029D2C4(pTable, i + 1, pEntry, pValue);
            pValue += 4;
            pEntry += 4;
        }

        u8* pState = *(u8**)(lbl_804BF920 + 0xC);
        *(f32*)(pState + 0xE0) = lbl_804C4A80;
        *(u32*)(pState + 0xE4) = 0;
        *(u32*)(pState + 0xE8) = 0;
        *(u32*)(pState + 0xEC) = 5;

        u8* pBase = *(u8**)(lbl_804BF920 + 0xC);
        u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
        if (*(u8*)(pCtx + 0x5C) != 0) {
            fn_802977C8();
        }

        u32 index = *(u32*)(pBase + 0xE4);
        fn_8029D238(lbl_804BF8C4, *(u32*)(pBase + 0xF0 + index * 4),
                    *(u32*)(pBase + 0x118 + index * 4));

        fn_802937C8(lbl_804BF868);
        fn_802A0674(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 1);
        fn_8028E2EC(lbl_804BF850, 0);
    }

    switch (*(s32*)(lbl_804BF8C4 + 0x94)) {
    case 3:
        fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[1]);
        break;
    case 6:
        fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[2]);
        break;
    }
}
