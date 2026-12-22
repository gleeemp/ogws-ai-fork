// Behaviour-equivalent tier: golf shot state setup, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" {

extern u8* lbl_804BF920;
extern u8* lbl_804BF8D0;
extern u8* lbl_804BF948;
extern u8* lbl_804BF868;
extern u8* lbl_804BF890;
extern u8* spInstance__13RPSndAudioMgr;
extern f32 lbl_804C4A38;
extern f32 lbl_804C4A40;
extern f32 lbl_804C4A44;

void fn_802AB30C(void* pObj);
s32 fn_802AB2D4(void* pObj);
s32 fn_802AB2B8(void* pObj);
s32 fn_802AB2F4(void* pObj);
s32 fn_802AB198(void* pObj, s32 arg1, s32 arg2);
void fn_802AC0E4(s32 arg);
void fn_802AC2A0(void* pObj);
void fn_80290F98(void* pObj, s32 arg1, s32 arg2);
void fn_802BABE8(void* pObj, s32 arg1, s32 arg2);
f32 fn_802BB8E4(void* pObj, s32 arg1);
void fn_8028ED90();
void fn_802B51C4();
void fn_8029E62C(void* pObj, s32 flag);
void fn_802A2620(void* pObj);
void fn_802ABD50();
s32 fn_802ABD38();
}

// Manager at lbl_804BF920: the shot state pointer sits at 0x10
struct UnkGolShotMgr {
    char unk00[0x10];
    u8* pState; // at 0x10
};

// Object at lbl_804BF890: the wind data pointer sits at 0x6B4
struct UnkGolWindRef {
    char unk00[0x6B4];
    struct UnkGolWindData* pData; // at 0x6B4
};

// Wind data: flag byte at 0x5C, counter pair at 0x98 and 0x9C
struct UnkGolWindData {
    char unk00[0x5C];
    u8 m5C;  // at 0x5C
    char unk5D[0x98 - 0x5D];
    s32 m98; // at 0x98
    s32 m9C; // at 0x9C
};

// Shot state reached through the manager: the 0xCC word
struct UnkGolShot {
    char unk00[0xCC];
    u32 mCC; // at 0xCC
};

// Status object at lbl_804BF868: two flag bytes
struct UnkGolStatus {
    char unk00[0x6C];
    u8 m6C; // at 0x6C
    char unk6D[0x88 - 0x6D];
    u8 m88; // at 0x88
};

// Sound manager object: virtual slot v4 sits at vtable offset 0x18
struct VtObj {
    virtual void v0();       // at 0x8
    virtual void v1();       // at 0xC
    virtual void v2(void* pArg); // at 0x10
    virtual void v3();       // at 0x14
    virtual void v4(s32 arg); // at 0x18
};

/**
 * @brief Initializes the golf shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BC1B4(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AC0E4(((UnkGolShot*)((UnkGolShotMgr*)lbl_804BF920)->pState)->mCC == 0);
        fn_80290F98(lbl_804BF868, 0, 0);

        u8* pState = ((UnkGolShotMgr*)lbl_804BF920)->pState;
        fn_802BABE8(lbl_804BF948, 2, 1);

        RPGolWindSound* pSound = ((RPGolWind948*)lbl_804BF948)->mpSound;
        pSound->m34 = 1;
        pSound->m38 = 0;
        pSound->m50 = fn_802BB8E4(pState, 0);

        f32 state0 = lbl_804C4A40;
        f32 state2 = lbl_804C4A44;
        f32 state4 = lbl_804C4A38;

        s32 offset = 0;
        for (s32 i = 0; i < 5; i++) {
            f32 value = *(f32*)(pState + 0xA4);
            s32 state;

            if (state0 == value) {
                state = 0;
            } else if (state2 == value) {
                state = 2;
            } else if (state4 == value) {
                state = 4;
            } else {
                state = 3;
            }
            pSound->mStates[offset++] = state;

            value = *(f32*)(pState + 0xA8);
            if (state0 == value) {
                state = 0;
            } else if (state2 == value) {
                state = 2;
            } else if (state4 == value) {
                state = 4;
            } else {
                state = 3;
            }
            pSound->mStates[offset++] = state;

            pState += 8;
        }

        ((UnkGolStatus*)lbl_804BF868)->m6C = 1;
        ((UnkGolStatus*)lbl_804BF868)->m88 = 1;
        fn_8028ED90();
        fn_802B51C4();

        ((RPGolWind8D0*)lbl_804BF8D0)->m344 = 1;
        RPGolWind8D0* pMgr = (RPGolWind8D0*)lbl_804BF8D0;
        fn_8029E62C(pMgr->mp334, 0);
        pMgr->m33D = 1;
    }

    if (fn_802AB2F4(pObj) != 0) {
        fn_802A2620(lbl_804BF8D0);
        fn_802ABD50();
    }

    s32 flag = 0;
    if (((UnkGolWindRef*)lbl_804BF890)->pData->m5C == 0 || fn_802ABD38() != 0) {
        flag = 1;
    }

    if (fn_802AB198(pObj, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AC0E4(0);
        VtObj* pSnd = *(VtObj**)(spInstance__13RPSndAudioMgr + 0x924);
        if (pSnd != 0) {
            pSnd->v4(5);
        }
    }

    UnkGolWindData* pData = ((UnkGolWindRef*)lbl_804BF890)->pData;
    s32 index;
    if (pData->m98 != 0 && pData->m9C / 4 > 60) {
        index = 0;
    } else {
        index = pData->m5C;
    }

    if (fn_802AB198(pObj, index, 0) == 0) {
        u8* pState = ((UnkGolShotMgr*)lbl_804BF920)->pState;
        fn_802AC2A0(pState + 0x7C);
    }
}
