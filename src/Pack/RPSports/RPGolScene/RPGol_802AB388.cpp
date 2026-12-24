#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysTutorialWinMgr.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolMain.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGol_802AD660.h>

#include <nw4r/math/math_types.h>

// Extern Functions
extern "C" void fn_802AB32C(void* pObj, int arg);
extern "C" void fn_802AC2A0(RPGolWindState* pState) __attribute__((never_inline));
extern "C" void fn_802AC0E4(u8 arg);

// Extern Data
extern "C" RPGolWindManager* lbl_804BF920;

extern "C" u32 fn_802ABD08() {
    return lbl_804BF920->mUnk20;
}

extern "C" void fn_802ABD14() {
    lbl_804BF920->mUnk20 = 0;
}

extern "C" bool fn_802ABD24() {
    return lbl_804BF920->mUnk2C == 0;
}

extern "C" bool fn_802ABD38() {
    return lbl_804BF920->mUnk2C == 5;
}

extern "C" void fn_802AC2AC() {}

extern "C" void* fn_802ABB50(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802AB32C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802ABBA8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802AB32C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802ABC00(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802AB32C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802ABC58(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802AB32C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802ABCB0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802AB32C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

//! Object reached through lbl_804BF920 at offset 0x14
extern "C" int fn_802B9624(RPGolWindField* pThis);
extern "C" void fn_802B9648(RPGolWindField* pThis, void* a, void* b, void* c);

extern "C" void fn_802AC1C4(void* a, void* b, void* c) {
    RPGolWindField* pField = lbl_804BF920->mpField;
    if (fn_802B9624(pField) == 0) {
        fn_802B9648(pField, b, a, c);
    }
}

extern "C" void fn_802AB318(RPGolWindState* pState);

extern "C" void fn_802AC238(RPGolWindManager* pObj) {
    if (pObj->mpUnk1C != NULL) {
        pObj->mpUnk18 = pObj->mpUnk1C;
        pObj->mpUnk1C = NULL;
        fn_802AB318(pObj->mpUnk18);
    }
    pObj->mpUnk18->VF_0x0C();
    pObj->mUnk20++;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_802AC3D0(RPGolWindManager* pObj, int freeFlag) {
    if (pObj != NULL) {
        ((RPGolStubHead*)pObj)->RPGolStubHead::~RPGolStubHead();
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

// Extern Functions used by fn_802AB388
extern "C" void fn_802AB30C(void* pObj);
extern "C" int fn_802AB2D4(void* pObj);
extern "C" int fn_802AB2B8(void* pObj);
extern "C" void fn_802977C8(void* pObj);
extern "C" void fn_8028E2EC(void* pObj, int arg);

// Extern Data used by fn_802AB388
extern "C" RPGolWindCtxHolder* lbl_804BF890;
extern "C" UnkGolMainObj* lbl_804BF850;

extern "C" void fn_802AC2A0(RPGolWindState* pState) __attribute__((never_inline)) {
    lbl_804BF920->mpUnk1C = pState;
}

// Extern Functions used by fn_802ABA78
extern "C" int fn_802AB2F4(void* pObj);
extern "C" int fn_802AB230(void* pObj, int a, int b);
extern "C" void fn_802AAD34(void* pObj, int a, const char* fmt, ...);
extern "C" int fn_8029D978();

// Extern Data used by fn_802ABA78
extern "C" u8* lbl_804BF918;
extern "C" u8 lbl_8038E9C0[];

// Extern Functions used by fn_802AC0E4
extern "C" int fn_8029D3AC();
extern "C" void fn_801F9390(void* pObj, s32 count, u32 arg);
extern "C" u16 fn_801F8010();

// Extern Data used by fn_802AC0E4
extern "C" u8* lbl_804BF740;
extern "C" RPGolPlayerManager* lbl_804BF8D0;
extern "C" RPGolWind948* lbl_804BF948;

extern "C" void fn_802AC0E4(u8 arg) {
    RPGolWindManager* pMgr = lbl_804BF920;
    pMgr->mUnk24 = 0;
    pMgr->mUnk28 = arg;
    int flag = 0;

    if (fn_8029D3AC() != 0) {
        RPGolPlayerManager* pPlayerMgr = lbl_804BF8D0;
        fn_801F9390(lbl_804BF740,
                     (s32)(pPlayerMgr->mpCurrentPlayer - pPlayerMgr->mPlayers),
                     0xA0A0A0A1);
        if ((u16)fn_801F8010() == 0) {
            flag = 1;
        }
    }

    if (arg != 0 &&
        (lbl_804BF8D0->mpCurrentPlayer->mUnk38 || flag != 0)) {
        pMgr->mUnk2C = 3;
    } else {
        pMgr->mUnk2C = 0;
        lbl_804BF948->mpSound->mB4 = 0;
    }
}

//! Object handled by fn_802AC2B0
struct Unk802AC2B0 {
    u8 pad_00[0x4]; // at 0x0
    u32 m04;        // at 0x4
    u32 m08;        // at 0x8
    u32 m0C;        // at 0xC
    u32 m10;        // at 0x10
    u32 m14;        // at 0x14
    u32 m18;        // at 0x18
    u32 m1C;        // at 0x1C
    u32 m20;        // at 0x20
};

extern "C" RPGolConfig* lbl_804BF8C4;

// TODO(fork): 96.11% registers: retail reloads field_94 for the second half of the 4/7 and 5/8 tests; MWCC CSEs it
extern "C" void fn_802AC2B0(Unk802AC2B0* pObj) {
    if ((u32)(lbl_804BF8C4->field_94 - 9) <= 3) {
        pObj->m18 = pObj->m08 + 4;
    } else if (bool flag = lbl_804BF8C4->field_94 == 3 || lbl_804BF8C4->field_94 == 6) {
        pObj->m18 = pObj->m0C + 4;
    } else if (bool flag = lbl_804BF8C4->field_94 == 4 || lbl_804BF8C4->field_94 == 7) {
        pObj->m18 = pObj->m10 + 4;
    } else if (bool flag = lbl_804BF8C4->field_94 == 5 || lbl_804BF8C4->field_94 == 8) {
        pObj->m18 = pObj->m14 + 4;
    } else {
        pObj->m18 = pObj->m04 + 4;
    }

    fn_802AB318((RPGolWindState*)pObj->m18);
    pObj->m1C = 0;
    pObj->m20 = 0;
    fn_802AC0E4(0);
    lbl_804BF948->mpSound->mB4 = 0;
}

extern "C" void fn_802AB388(void* pObj) {
    fn_802AB30C(pObj);
    RPGolWindCtx* pCtx = lbl_804BF890->mpCtx;
    if (fn_802AB2D4(pObj) != 0) {
        if (fn_802AB2B8(pObj) != 0) {
            if (pCtx->m5C != 0) {
                fn_802977C8(pCtx);
            }
            fn_8028E2EC(lbl_804BF850, 0);
        }
    }
    fn_802AC2A0(&lbl_804BF920->mpGroup04->mState1);
}

extern "C" nw4r::math::VEC3* fn_80292294(void* pObj);
extern "C" f32 lbl_804C44C8;
extern "C" RPGolWind868* lbl_804BF868;

// TODO(fork): 99.82% registers: retail holds the 5/8 test's flag in r3 and lbl_804BF8C4 in r4, MWCC the reverse
// on every spelling tried in earlier batches: s32/BOOL/int/u32/u8/bool flag, `!flag` and `0 == flag`, a nested scope, the
// declaration at the top of the body, a switch and an if/else-if for the two cases, an inline returning the flag
// or setting it by reference, and a named, const, `T* const` or reference local for the config pointer. The
// pointer copy always folds into the global's load temporary and keeps its higher number, so it takes r3; flag, a
// named local, is coloured last and lands in r4.
extern "C" void fn_802AB414(void* pObj) {
    fn_802AB30C(pObj);
    if (fn_802AB230(pObj, 0xF, 0) != 0) {
        return;
    }

    RPGolWindCtx* pCtx = lbl_804BF890->mpCtx;
    RPGolPlayer* pPlayer = lbl_804BF8D0->mpCurrentPlayer;

    if (fn_802AB2F4(pObj) != 0) {
        f32 dist = PSVECSquareDistance((const Vec*)&pPlayer->mUnk54,
                                       (const Vec*)pCtx->mpUnk4C);
        f32 len = nw4r::math::FSqrt(dist);
        f32 x = 0.1093613f * len;
        f32 rounded = x >= 0.0f ? x + lbl_804C44C8 : x - lbl_804C44C8;
        s16 v = nw4r::math::F32ToS16(rounded);
        fn_802AAD34(lbl_804BF918, 0, (const char*)lbl_8038E9C0, v);
    }

    if (fn_802AB230(pObj, 0x78, 0) != 0) {
        return;
    }

    s32 flag = 0;
    if (lbl_804BF8C4->field_94 == 5 || lbl_804BF8C4->field_94 == 8) {
        flag = 1;
    }

    if (flag == 0) {
        if (fn_802AB2F4(pObj) != 0) {
            RPGolWindVec3* pVec = pCtx->mpUnk4C;
            f32 dist = PSVECSquareDistance((const Vec*)pVec,
                                           (const Vec*)fn_80292294(lbl_804BF868));
            f32 len = nw4r::math::FSqrt(dist);
            f32 x = 0.1093613f * len;
            f32 rounded = x >= 0.0f ? x + lbl_804C44C8 : x - lbl_804C44C8;
            s16 v = nw4r::math::F32ToS16(rounded);
            fn_802AAD34(lbl_804BF918, 0, (const char*)&lbl_8038E9C0[0xF], v);
        }
        if (fn_802AB230(pObj, 0x78, 0) != 0) {
            return;
        }
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8028E2EC(lbl_804BF850, 0);
    }
    fn_802AC2A0(&lbl_804BF920->mpGroup04->mState1);
}

extern "C" void fn_802ABA78(void* pObj) {
    fn_802AB30C(pObj);
    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8028E2EC(lbl_804BF850, 0);
    }
    if (fn_802AB2F4(pObj) != 0) {
        u8* pMgr = lbl_804BF918;
        fn_802AAD34(pMgr, 0, (const char*)&lbl_8038E9C0[0x32], fn_8029D978());
    }
    if (fn_802AB230(pObj, 0x3C, 0) == 0 && fn_802AB230(pObj, 0x1E, 0) == 0) {
        fn_802AC2A0(&lbl_804BF920->mpGroup04->mState1);
    }
}

extern "C" f32 lbl_804C44C8;

extern "C" void fn_802AB63C(void* pObj) {
    fn_802AB30C(pObj);
    RPGolWindCtx* pCtx = lbl_804BF890->mpCtx;
    RPGolPlayer* pPlayer = lbl_804BF8D0->mpCurrentPlayer;
    if (fn_802AB2F4(pObj) != 0) {
        f32 dist = PSVECSquareDistance((const Vec*)&pPlayer->mUnk54,
                                       (const Vec*)pCtx->mpUnk4C);
        f32 len = nw4r::math::FSqrt(dist);
        f32 x = 0.1093613f * len;
        f32 rounded = x >= 0.0f ? x + lbl_804C44C8 : x - lbl_804C44C8;
        s16 v = nw4r::math::F32ToS16(rounded);
        fn_802AAD34(lbl_804BF918, 0, (const char*)&lbl_8038E9C0[0x1C], v);
    }
    if (fn_802AB230(pObj, 0x78, 0) == 0) {
        if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
            fn_8028E2EC(lbl_804BF850, 0);
        }
        fn_802AC2A0(&lbl_804BF920->mpGroup04->mState1);
    }
}

extern "C" void fn_802AB30C(void* pObj);
extern "C" int fn_802AB2F4(void* pObj);
extern "C" int fn_802AB230(void* pObj, int a, int b);
extern "C" int fn_802AB2D4(void* pObj);
extern "C" int fn_802AB2B8(void* pObj);
extern "C" int fn_802AB198(void* pObj, u32 arg, int b);
extern "C" void fn_802BABE8(void* pObj, int a, int b);
extern "C" void* fn_8028ED90();
extern "C" void fn_802B51C4(void* pCamera);
extern "C" void fn_8029E62C(void* pObj, int arg);
extern "C" f32 fn_8029E760(void* pObj);
extern "C" void fn_802A2620(void* pObj);
extern "C" void fn_8029F0A0(void* pObj, int a, int b);
extern "C" void fn_802AC2A0(RPGolWindState* pState) __attribute__((never_inline));

extern "C" RPGolWind868* lbl_804BF868;
extern "C" RPGolWind900* lbl_804BF900;
extern "C" f32 lbl_804C44C8;

extern "C" void fn_802AB778(void* pObj) {
    fn_802AB30C(pObj);
    if (fn_802AB2D4(pObj) != 0) {
        fn_802AB2B8(pObj);
    }
    RPGolWindCtx* pCtx = lbl_804BF890->mpCtx;
    RPGolPlayer* pPlayer = lbl_804BF8D0->mpCurrentPlayer;
    if (fn_802AB230(pObj, 0x1E, 0) == 0) {
        fn_802AB2F4(pObj);
        if (fn_802AB230(pObj, 0x78, 0) == 0) {
            if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
                fn_802BABE8(lbl_804BF948, 2, 1);
                RPGolWindSound* q = lbl_804BF948->mpSound;
                q->m34 = 3;
                q->m38 = 0;
                q->m40 = 1;
                lbl_804BF868->m6C = 1;
                lbl_804BF868->m88 = 1;
                fn_802B51C4(fn_8028ED90());
                lbl_804BF8D0->mUnk344 = 1;
                RPGolPlayerManager* p = lbl_804BF8D0;
                fn_8029E62C(p->mpCurrentPlayer, 0);
                p->mUnk33D = 1;
                p = lbl_804BF8D0;
                fn_8029E62C(p->mpCurrentPlayer, 0);
                p->mUnk33D = 1;
            }
            if (fn_802AB2F4(pObj) != 0) {
                f32 x = 0.1093613f * fn_8029E760(pPlayer);
                s16 v = nw4r::math::F32ToS16(x >= 0.0f ? x + lbl_804C44C8 : x - lbl_804C44C8);
                (void)v;
                RPGolWind900Obj* pPanel = lbl_804BF900->mC[lbl_804BF900->m1C];
                pPanel->VF_0x28();
                fn_802A2620(lbl_804BF8D0);
            }
            if (fn_802AB198(pObj, pCtx->m5C == 0, 0) == 0) {
                u8 local = pCtx->m5C;
                if (fn_802AB2F4(pObj) != 0) {
                    s32 m = pCtx->m98;
                    if (m == 2 && pCtx->m9C / 4 > 0x78) {
                        local = 0;
                    }
                    if (m == 3 && pCtx->m9C / 4 > 0x78) {
                        local = 0;
                    }
                    if (m == 1 && pCtx->m9C / 4 > 0x5A) {
                        local = 0;
                    }
                }
                if (fn_802AB198(pObj, local, 0) == 0) {
                    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
                        fn_802BABE8(lbl_804BF948, 2, 0);
                        fn_8029F0A0(pPlayer, 0, 0);
                    }
                    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
                        if (pCtx->m98 != 0) {
                            fn_802AC2A0(&lbl_804BF920->mpGroup04->mState4);
                        } else if (pPlayer->mUnk24 == 2) {
                            fn_802AC2A0(&lbl_804BF920->mpGroup04->mState2);
                        } else {
                            fn_802AC2A0(&lbl_804BF920->mpGroup04->mState3);
                        }
                    }
                }
            }
        }
    }
}

extern "C" EGG::CoreController* fn_802A0CA8(RPGolPlayer* pPlayer);
extern "C" void fn_802A2210(RPGolPlayerManager* pObj);
extern "C" int fn_8019A40C(RPSysTutorialWinMgr* pMgr);
extern "C" void fn_8019A644(RPSysTutorialWinMgr* pMgr, u32 window, u32 param);
extern "C" int fn_8019A5CC(RPSysTutorialWinMgr* pMgr, u32 x, u32 y, u32 z);
extern "C" int fn_8019A458(RPSysTutorialWinMgr* pMgr, u8 showButton,
                           u16 autoCloseFrames);
extern "C" void fn_8029B29C(void* pObj);
extern "C" RPSysTutorialWinMgr* lbl_804BF560;

extern "C" void fn_802ABD50() {
    RPGolWindManager* pMgr = lbl_804BF920;
    s32 state = pMgr->mUnk2C;
    if (state == 5) {
        RPSysTutorialWinMgr* pWin = lbl_804BF560;
        u32 flags = pWin->mFlags;
        if (flags & 1) {
            if (flags & 8) {
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0xBF);
            }
            fn_8019A40C(pWin);
            return;
        }
        pMgr->mUnk2C = 0;
        pMgr->mUnk24 = 0;
        return;
    }

    if (lbl_804BF8D0->mUnk33C == 0) {
        if (lbl_804BF560->mFlags & 1) {
            pMgr->mUnk2C = 5;
        }
        return;
    }

    switch (state) {
    case 0: {
        if (!lbl_804BF8D0->mpCurrentPlayer->mUnk38) {
            return;
        }
        s32 count = pMgr->mUnk24 + 1;
        pMgr->mUnk24 = count;
        if (count > 0x384) {
            lbl_804BF948->mpSound->mB4 = 1;
            pMgr->mUnk2C = 1;
        }
        if (fn_802A0CA8(lbl_804BF8D0->mpCurrentPlayer)->getCoreStatus()->getHold() &
            0x70F) {
            pMgr->mUnk24 = 0;
        }
        return;
    }
    case 1: {
        if (fn_802A0CA8(lbl_804BF8D0->mpCurrentPlayer)->getCoreStatus()->getRelease() &
            0x800) {
            pMgr->mUnk2C = 2;
        }
        return;
    }
    case 2: {
        if (fn_802A0CA8(lbl_804BF8D0->mpCurrentPlayer)->getCoreStatus()->getRelease() &
            0x800) {
            lbl_804BF8D0->mUnk33D = 0;
            pMgr->mUnk2C = 3;
        }
        return;
    }
    case 3: {
        u16 mode = lbl_804BF8D0->mpCurrentPlayer->mUnk6C;
        bool inRange = mode == 6 || mode == 10 || mode == 11;
        u32 y = inRange ? 0x5A5F : 0x5A5E;
        lbl_804BF948->mpSound->mB4 = 1;
        fn_8019A644(lbl_804BF560, 0, 0);
        fn_8019A5CC(lbl_804BF560, lbl_804BF850->mUnk0C, y, 0);
        fn_8019A458(lbl_804BF560, 0, 0);
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0xBE);
        pMgr->mUnk2C = 4;
        return;
    }
    case 4: {
        fn_802A2210(lbl_804BF8D0);
        if (fn_802A0CA8(lbl_804BF8D0->mpCurrentPlayer)->getCoreStatus()->getTrigger() &
            0xF0F) {
            fn_8019A40C(lbl_804BF560);
            RPSndAudioMgr::instance()->startSystemSe((unsigned int)0xBF);
            lbl_804BF948->mpSound->mB4 = 0;
            RPGolPlayerManager* p = lbl_804BF8D0;
            fn_8029E62C(p->mpCurrentPlayer, 0);
            p->mUnk33D = 1;
            pMgr->mUnk2C = 5;
            pMgr->mUnk28 = 0;
            return;
        }
        if (pMgr->mUnk28 != 0) {
            fn_8029B29C(lbl_804BF890);
        }
        break;
    }
    }
}
