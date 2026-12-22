// Behaviour-equivalent tier: the golf shot's result step, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern u8* spInstance__13RPSndAudioMgr;

struct VtObj {
    virtual void v0(); // at 0x8
    virtual void v1(); // at 0xC
    virtual void v2(void* pArg); // at 0x10
    virtual void v3(); // at 0x14
    virtual void v4(s32 arg); // at 0x18
};

// Extern Functions
extern "C" void fn_802AB30C(void);
extern "C" void fn_802AC2A0(void* pObj);
extern "C" s32 fn_802AB2D4(void* pObj);
extern "C" s32 fn_802AB2B8(void* pObj);
extern "C" s32 fn_802AB198(void* pObj, s32 arg1, s32 arg2);
extern "C" s32 fn_802AB0E4(void* pObj);
extern "C" s32 fn_802AB2F4(void* pObj);
extern "C" void fn_802AC0E4(s32 arg);
extern "C" void fn_80290F98(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802BCCE0(RPGolWindGroup0C* pObj);
extern "C" void fn_8028ED90();
extern "C" void fn_802B51B0();
extern "C" void fn_8029E62C(void* pObj, int flag);
extern "C" void fn_802A2620(void* pObj);
extern "C" void fn_802ABD50();
extern "C" s32 fn_802ABD38();

// Extern Data
extern u8* lbl_804BF920;
extern u8* lbl_804BF8D0;
extern u8* lbl_804BF868;
extern u8* lbl_804BF890;

extern "C" void fn_802BD56C(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* pCtx = *(u8**)(lbl_804BF920 + 0xC);
        s32 won = 0;
        if (*(s32*)(pCtx + 0xE4) == 0 && *(s32*)(pCtx + 0xEC) == 5) {
            won = 1;
        }
        fn_802AC0E4(won);
        fn_80290F98(lbl_804BF868, 0, 0);

        fn_802BCCE0(((RPGolWindManager*)lbl_804BF920)->mpGroup0C);

        *(u8*)(lbl_804BF868 + 0x6C) = 1;
        *(u8*)(lbl_804BF868 + 0x88) = 1;
        fn_8028ED90();
        fn_802B51B0();

        ((RPGolWind8D0*)lbl_804BF8D0)->mp334->m36 = 1;
        ((RPGolWind8D0*)lbl_804BF8D0)->m344 = 1;
        u8* pMgr = lbl_804BF8D0;
        fn_8029E62C(*(u8**)(pMgr + 0x334), 0);
        ((RPGolWind8D0*)pMgr)->m33D = 1;
    }

    if (fn_802AB2F4(pObj) != 0) {
        fn_802A2620(lbl_804BF8D0);
        fn_802ABD50();
    }

    u8* pScene = *(u8**)(lbl_804BF890 + 0x6B4);
    s32 flag = 0;
    if (*(u8*)(pScene + 0x5C) == 0 || fn_802ABD38() != 0) {
        flag = 1;
    }

    if (fn_802AB198(pObj, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AC0E4(0);
        u8* pHandle = *(u8**)(spInstance__13RPSndAudioMgr + 0x924);
        if (pHandle != NULL) {
            ((VtObj*)pHandle)->v4(5);
        }
    }

    u8* pState = *(u8**)(lbl_804BF890 + 0x6B4);
    s32 arg;
    if (*(s32*)(pState + 0x98) != 0 && *(s32*)(pState + 0x9C) / 4 > 0x3C) {
        arg = 0;
    } else {
        arg = *(u8*)(pState + 0x5C);
    }

    if (fn_802AB198(pObj, arg, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[7]);
}
