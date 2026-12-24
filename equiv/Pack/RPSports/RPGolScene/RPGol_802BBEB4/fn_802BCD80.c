// Behaviour-equivalent tier: the golf scene's score state update. It gates on
// the state machine's step results, turns the shot counts and the hole range
// into a 0..1000 total, and hands that total with the current player's medal
// flag to the state update; written from the disassembly, certified by
// equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>

// Extern Functions
extern "C" void fn_802AB30C(void* pObj);
extern "C" s32 fn_802AB230(void* pObj, s32 arg1, s32 arg2);
extern "C" s32 fn_802AB2D4(void* pObj);
extern "C" s32 fn_802AB2B8(void* pObj);
extern "C" void fn_802AB0D8(void* pObj);
extern "C" s32 fn_802AB0A8(void* pObj);
extern "C" s32 fn_802AB198(void* pObj, s32 arg1, s32 arg2);
extern "C" void* fn_801F9390(void* pMgr, s32 index, u32 arg);
extern "C" u8 fn_801F7FE4(void* pEntry);
extern "C" void fn_802AAF88(void* pObj, s32 arg1, s32 arg2, s32 arg3);

// Extern Data
extern u8* lbl_804BF920;
extern u8* lbl_804BF8D0;
extern u8* lbl_804BF740;

extern "C" void fn_802BCD80(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB230(pObj, 0x3C, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB0D8(pObj);
    }

    if (fn_802AB198(pObj, fn_802AB0A8(pObj) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        RPGolWindGroup0C* pState = ((RPGolWindManager*)lbl_804BF920)->mpGroup0C;

        s32 score = pState->mE4 * 0x5A + pState->mEC * 0xA;
        s32 range = 0x32 - (((RPGolWind8D0*)lbl_804BF8D0)->m348 << 2);
        s32 total = score + (range < 0 ? 0 : range);

        if (total < 0) {
            total = 0;
        } else if (total > 0x3E8) {
            total = 0x3E8;
        }

        s32 arg = pState->GetE4();
        s32 playerIndex = ((RPGolPlayerManager*)lbl_804BF8D0)->mpCurrentPlayer -
                          ((RPGolPlayerManager*)lbl_804BF8D0)->mPlayers;
        bool isMedal = fn_801F7FE4(fn_801F9390(lbl_804BF740, playerIndex, 0xA0A0A0A1)) == 4;
        s32 flag = pState->mE4 == 10;
        if (flag != 0) {
            flag = pState->mEC == 5;
        }
        if (flag != 0) {
            flag = !isMedal;
        }

        fn_802AAF88(pObj, total, arg, flag);
    }
}
