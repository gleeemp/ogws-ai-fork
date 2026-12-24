#include <Pack/types_pack.h>

#include <egg/math/eggVector.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolMain.h>
#include <Pack/RPSports/RPGolScene/RPGolPowerBar.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C16A4.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysTutorialWinMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Extern Data
f32 lbl_804BF950;
f32 lbl_804BF954;

// 0.9f, the lower bound of the power the wind unit tests; the constant is
// pooled in RPGolPowerBar's unit, so it stays a symbol here
extern "C" const f32 lbl_804C4648;

extern "C" RPGolWind8D0* lbl_804BF8D0;
extern "C" RPGolEntryHolder* lbl_804BF740;
extern "C" RPGolWindManager* lbl_804BF920;
extern "C" RPGolWind948* lbl_804BF948;
extern "C" RPGolSimulateManager* lbl_804BF890;
extern "C" RPGolWindMode* lbl_804BF8C4;
extern "C" RPGolWind868* lbl_804BF868;
extern "C" RPSysTutorialWinMgr* lbl_804BF560;
extern "C" u8* lbl_804BF730;
extern "C" UnkGolMainObj* lbl_804BF850;

// Extern Functions
extern "C" s32 fn_8029CE58(void);
extern "C" s32 fn_8029CC54(s32, s32);
extern "C" s32 fn_8029CBD4(s32, s32);
extern "C" s32 fn_8029CE04(s32);
extern "C" f32 fn_801EFA00(void*, s32);
extern "C" void fn_801EF944(void*, s32, f32);
extern "C" u8* fn_801F9390(u8*, s32);
extern "C" u8 fn_801F7DA8(u8*);
extern "C" void fn_801F7D8C(u8*, u8);
extern "C" void fn_801F7D74(u8*, s32, s32);
extern "C" void fn_802AB30C(void*);
extern "C" s32 fn_802AB230(void*, s32, s32);
extern "C" s32 fn_802AB2D4(void*);
extern "C" s32 fn_802AB2B8(void*);
extern "C" void fn_802C2494(void*) DECOMP_DONT_INLINE;
extern "C" void fn_801F813C(u8*, s32);
extern "C" void fn_802C23BC(void*);
extern "C" void fn_801EE840(void*);

// Extern Functions used by fn_802C2604
extern "C" void fn_802BABE8(RPGolWind948*, s32, s32);
extern "C" u8 fn_8029D0C8(s32);
extern "C" s32 fn_8029CCBC(s32, s32);
extern "C" s32 fn_801F7DE4(u8*, s32);
extern "C" void fn_801F7DC4(u8*, s32, s32);

extern "C" s32 fn_80297088(void*);

extern "C" s32 fn_8029D0E0(void);
extern "C" s32 fn_8029D0B8(void);
extern "C" void fn_8029CE74(void*, s32*, s32*);
extern "C" void fn_80290F98(void*, s32, s32);
extern "C" void fn_8029D100(void*);
extern "C" void fn_802937C8(void*);
extern "C" void fn_8028E2EC(void*, s32);
extern "C" void fn_802AC2A0(void*);

extern "C" void fn_802AB144(void*);
extern "C" void fn_802977C8(void*);
extern "C" void fn_8028EBCC(void);
extern "C" s32 fn_802AB138(void*);
extern "C" s32 fn_802AB198(void*, s32, s32);
extern "C" s32 fn_8029CFF0(u8*);
extern "C" s32 fn_802ABD08();

extern "C" s32 fn_802BAACC(RPGolWind948*, s32);
extern "C" void fn_8028EB20(void);
extern "C" void fn_8029E644(void*);

extern "C" s32 fn_802A25EC(void*);

extern "C" u8* lbl_804BF860;
extern "C" void fn_8028EE18(u8*);
extern "C" void fn_8028E098(void*);
extern "C" void fn_802C2604(u8*);

// fabricated: the object at lbl_804BF850 is RPGolMain's UnkGolMain; only the
// flag byte at 0x11 is touched here
struct GolMainFlag {
    u8 unk00[0x11]; // at 0x0
    u8 field_0x11;  // at 0x11
};

extern "C" void fn_801F5014(void*, s32, s32, f32, f32, s32);
extern "C" s32 fn_801F4FA8(void*, u32);
extern "C" void fn_802C2750(u8*);
extern "C" void fn_802A230C(void);
extern "C" void fn_8029FF70(void*);
extern "C" RPGolWind900* lbl_804BF900;

// fabricated: the manager object at lbl_804BF730 has no header; the two
// pointers at 0x68 and 0x6C are the ones this unit passes on
struct GolPad730 {
    char unk00[0x68]; // at 0x0
    u8* mp68;         // at 0x68
    u8* mp6C;         // at 0x6C
};

// fabricated: the input mode object at lbl_804BF708 has no header; only the
// id at 0xAC is read here
struct GolMode708 {
    char unk00[0xAC]; // at 0x0
    s32 mAC;          // at 0xAC
};

extern "C" GolMode708* lbl_804BF708;

extern "C" nw4r::math::VEC3* fn_80292294(void*);
extern "C" void fn_802BB458(void*, f32);
extern "C" f32 fn_80296FEC(void*);
extern "C" s32 fn_8029E690(void*);
extern "C" s32 fn_802AB078(void*);

extern "C" void fn_8029B29C(void*);
extern "C" void* fn_8028ED90();
extern "C" void fn_802B51C4(void* pCamera);
extern "C" void fn_802A2250(void*);
extern "C" s32 fn_802AB2F4(void*);
extern "C" void fn_802C16A4(RPGolWindGroup08*);
extern "C" void fn_802C1B30(RPGolWindGroup08*);
extern "C" void fn_802C1FC0(void*);
extern "C" f32 fn_802B7448();
extern "C" f32 fn_8029792C();
extern "C" s32 fn_802970BC(void*);
extern "C" void fn_802A39BC(nw4r::math::VEC2* pOut,
                            const nw4r::math::VEC3* pVecA,
                            const nw4r::math::VEC3* pVecB);
extern "C" f32 fn_802A3560(const nw4r::math::VEC2* pVecA,
                           const nw4r::math::VEC2* pVecB);
extern "C" void fn_8029E62C(void*, s32);
extern "C" void fn_802A2620(void*);
extern "C" void fn_802ABD50(void);
extern "C" s32 fn_802ABD38(void);
extern "C" void fn_802AC0E4(s32);
extern "C" void fn_8029FFD8(void*);
extern "C" void fn_8029F0A0(void*, s32, s32);
extern "C" void fn_802A0128(void*, s32);
extern "C" void fn_802A0164(void*, s32);
extern "C" void fn_802A01A0(void*, s32);
extern "C" f32 fn_8029E6D8(void*);
extern "C" f32 fn_8029EAC0(void*);
extern "C" s32 fn_80297124(void*);
extern "C" void fn_802ABD14(void);
extern "C" s32 fn_801EE52C(void*, s32);
extern "C" void fn_802A221C(void*);
extern "C" u32 fn_802B439C(RPGolPowerBar*);
extern "C" EGG::CoreController* fn_802A0CA8(void*);
extern "C" void fn_8019A40C(RPSysTutorialWinMgr*);
extern "C" int fn_8019A458(RPSysTutorialWinMgr*, u8, u16);
extern "C" void fn_8019A644(RPSysTutorialWinMgr*, u32, u32);
extern "C" int fn_8019A5CC(RPSysTutorialWinMgr*, u32, u32, u32);

extern "C" u8 fn_8029CB74(void);
extern "C" void fn_8028EC84(void*);
extern "C" s32 fn_8028ED30(void*);
extern "C" u32 OSGetTick();

/**
 * @brief Initializes two global floats
 */
extern "C" void fn_802C4408(void) {
    lbl_804BF950 = 548.64f;
    lbl_804BF954 = 914.4f;
}

extern "C" s32 fn_802C4348(RPGolClubState* pThis) {
    if (fn_80297088(pThis) != 0) {
        return 0;
    }

    s32 value = pThis->m98;
    if (value == 2) {
        return 5;
    }
    if (value == 3) {
        return 5;
    }
    if (value == 1) {
        return 6;
    }

    switch (pThis->m90) {
    default:
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    case 9:
        return 1;
    case 4:
        return 5;
    case 16:
        return 5;
    }
}

extern "C" void fn_802C425C(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPGolWindSound* pObj = lbl_804BF948->mpSound;
        s32 a = fn_8029D0E0();
        s32 b = fn_8029D0B8();

        pObj->m5C = b;
        pObj->m60 = a;
        pObj->m34 = 3;

        s32 y;
        s32 x;
        fn_8029CE74(lbl_804BF8C4, &x, &y);
        fn_80290F98(lbl_804BF868, x, y);
        fn_8029D100(lbl_804BF8C4);
        fn_802937C8(lbl_804BF868);
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_8028E2EC(lbl_804BF850, 0);
    }

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mState1);
}

/**
 * @brief Updates the golf shot sound state and wind parameters
 *
 * @param pThis Object
 */
// TODO(fork): 94.46% registers: instruction sequence matches retail; left are the
// callee-saved register homes (wind pointer, loop index/offset, entry id).
extern "C" void fn_802C3FC4(void* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_8028EC84(lbl_804BF860);

        RPGolWind948* pWind = lbl_804BF948;
        pWind->mpSound->m4 = lbl_804BF8D0->m338;
        pWind->mpSound->m1C = fn_8029CB74();

        s32 count = lbl_804BF8D0->m338;
        for (s32 i = 0; i < count; i++) {
            pWind->mpSound->m20[i] = fn_8029CCBC(i, 0);
        }

        fn_802BABE8(pWind, 4, 1);
        fn_802BABE8(pWind, 1, 1);

        RPGolWindSndMgr* pSnd = (RPGolWindSndMgr*)RPSndAudioMgr::instance();

        if (pSnd->mpStreamSound != NULL) {
            if ((pSnd->mpStreamSound != NULL ? pSnd->mpStreamSound->GetId()
                                             : 0xFFFFFFFF) == 0x68) {
                goto skipSe;
            }
        }
        if (!pSnd->mIsDisableFanfare) {
            if (pSnd->mpStreamSound != NULL) {
                pSnd->mpStreamSound->Stop(0);
            }
            pSnd->m940 = OSGetTick();
            pSnd->m944 = 0;
            ((RPSndAudioMgrVt*)pSnd)->V44((u8*)pSnd + 0x924, 0x68);
        }
    skipSe:;
    }

    s32 bit = (RPSysCoreController::getActiveController()
                   ->getCoreStatus()
                   ->getTrigger() >>
               11) &
              1;
    if (fn_802AB198(pThis, fn_8028ED30(lbl_804BF860), bit) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        RPGolWind948* pWind = lbl_804BF948;
        fn_802BABE8(pWind, 4, 0);
        fn_802BABE8(pWind, 1, 0);

        nw4r::snd::detail::BasicSound* pHandle =
            ((RPGolWindSndMgr*)RPSndAudioMgr::instance())->mpStreamSound;
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                pHandle->Stop(0x3C);
            }
        }
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802AB144(pThis);
    }

    if (fn_802AB230(pThis, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        if (lbl_804BF8D0->m338 == 1) {
            fn_8028EB20();
        } else {
            fn_8028EBCC();
        }
    }

    if (fn_802AB198(pThis, fn_802AB138(pThis) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mState2);
}

extern "C" void fn_802C3E4C(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPGolWindSound* pObj = lbl_804BF948->mpSound;

        pObj->m0 =
            ((s32)lbl_804BF8D0->mp334 - ((s32)lbl_804BF8D0 + 4)) / 0xCC;
        pObj->m6C = lbl_804BF8D0->mp334->m78;
        fn_802BABE8(lbl_804BF948, 0, 1);
    }

    u32 state = fn_802BAACC(lbl_804BF948, 0);
    if (fn_802AB198(pStream, state == 0, 0) != 0) {
        return;
    }

    if (lbl_804BF8D0->m338 != 1) {
        if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
            fn_802AB144(pStream);
        }
        if (fn_802AB230(pStream, 1, 0) != 0) {
            return;
        }
        if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
            fn_8028EB20();
        }
        if (fn_802AB198(pStream, fn_802AB138(pStream) == 0, 0) != 0) {
            return;
        }
    }

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mState3);
}

/**
 * @brief Updates the golf scene's shot state, groups and wind sound
 *
 * @param pStream Message stream
 */
// TODO(fork): 98.79% registers: the flag temps land in r29 where retail uses r30,
// and retail lays the m24 == 3 body out of line; instruction sequence matches.
extern "C" void fn_802C3AB0(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPGolWindGroup08* pGroup = lbl_804BF920->mpGroup08;

        fn_8029B29C(lbl_804BF890);
        pGroup->mF0 = 0;
        pGroup->mF1 = 0;
        pGroup->mF2 = 0;
        pGroup->mF4 = 0;
        RPGolWind948* pWind = lbl_804BF948;

        fn_802BABE8(pWind, 2, 1);
        pWind->mpSound->m38 = 0;
        lbl_804BF868->m6C = 1;
        lbl_804BF868->m88 = 1;
        fn_802B51C4(fn_8028ED90());
        lbl_804BF8D0->m344 = 1;
        fn_802A2250(lbl_804BF8D0);
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPGolWindGroup08* pGroup = lbl_804BF920->mpGroup08;

        if (lbl_804BF8D0->m4F0 != 0) {
            fn_802BABE8(lbl_804BF948, 0xD, 1);
            lbl_804BF948->mpSound->mC8 = 0;
            pGroup->mE0 = 1;
        } else {
            fn_802BABE8(lbl_804BF948, 0xD, 0);
            pGroup->mE0 = 0;
        }
    }

    if (fn_802AB2F4(pStream) != 0) {
        fn_802C16A4(lbl_804BF920->mpGroup08);
    }

    s32 flag = 0;
    if (lbl_804BF8D0->m4F0 != 0 || fn_802BAACC(lbl_804BF948, 0xD) == 0) {
        flag = 1;
    }

    if (fn_802AB198(pStream, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_8029E62C(lbl_804BF8D0->mp334, 0);
        lbl_804BF8D0->m33D = 1;
    }

    if (fn_802AB2F4(pStream) != 0) {
        fn_802A2620(lbl_804BF8D0);
        fn_802ABD50();
    }

    RPGolSimulateManagerObj* pBall = lbl_804BF890->pCurrent;

    flag = 0;
    if (pBall->field_5C == 0 || fn_802ABD38() == 0) {
        flag = 1;
    }

    if (fn_802AB198(pStream, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802AC0E4(0);
    }

    if (fn_802AB2F4(pStream) != 0) {
        fn_802C1B30(lbl_804BF920->mpGroup08);
    }

    s32 flag2 = 0;
    if (pBall->field_5C != 0 && pBall->field_98 == 0) {
        flag2 = 1;
    }

    if (fn_802AB198(pStream, flag2, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802C1FC0(lbl_804BF920->mpGroup08);
        fn_8029FFD8(lbl_804BF8D0->mp334);
    }

    if (fn_802AB230(pStream, 0x2D, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802BABE8(lbl_804BF948, 2, 0);
        fn_8029F0A0(lbl_804BF8D0->mp334, 0, 0);

        if (lbl_804BF8D0->mp334->m24 == 3) {
            fn_802A0128(lbl_804BF8D0->mp334, 4);
        }
    }

    if (lbl_804BF8D0->mp334->m24 == 2) {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mState4);
    } else {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mState5);
    }
}

/**
 * @brief Updates the golf scene's shot result state
 *
 * @param pStream Message stream
 */
extern "C" void fn_802C3724(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        s32 x = lbl_804BF8D0->mp334->m78;

        if (x != 1 && lbl_804BF900->m1C != 3) {
            fn_801F5014(((GolPad730*)lbl_804BF730)->mp6C, 0, 9, 0.0f, 0.0f, 0);

            switch (x - fn_8029D0E0()) {
            case -3:
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x8B);
                break;
            case -2:
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x8A);
                break;
            case -1:
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x89);
                break;
            default:
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x88);
                break;
            }
        }

        fn_8029FF70(lbl_804BF8D0->mp334);
    }

    if (fn_802AB230(pStream, 0, 0) != 0) {
        return;
    }

    s32 hand = fn_801F4FA8(((GolPad730*)lbl_804BF730)->mp6C, 9);
    if (fn_802AB198(pStream, hand == 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802C2750((u8*)lbl_804BF920->mpGroup08);
        fn_802A230C();
    }

    s32 flag = 0;
    if (fn_802BAACC(lbl_804BF948, 3) == 0 ||
        fn_801F4FA8(((GolPad730*)lbl_804BF730)->mp6C, 8) == 0) {
        flag = 1;
    }

    if (fn_802AB198(pStream, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        if (fn_802A25EC(lbl_804BF8D0) != 0) {
            fn_802AC2A0(&lbl_804BF920->mpGroup08->mState8);
        }
    }

    if (fn_802AB198(pStream, fn_802ABD08() < 0x166, 0) != 0) {
        return;
    }

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mState7);
}

/**
 * @brief Updates the golf scene's shot state and wind sound
 *
 * @param pStream Message stream
 */
// TODO(fork): 97.45% registers: the allocator puts pCtx/pVec in r30/r29 where
// retail has r29/r30, and stream startSound resolves to vtable 0xB4 instead of
// retail's 0xB8; structure and every operand are accounted for.
extern "C" void fn_802C3394(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPGolSimulateManagerObj* pCtx = lbl_804BF890->pCurrent;
        nw4r::math::VEC3* pVec = pCtx->mpUnk4C;
        RPGolWindSound* pSound = lbl_804BF948->mpSound;
        nw4r::math::VEC3* pMark = fn_80292294(lbl_804BF868);

        nw4r::math::VEC2 delta;
        delta.y = pVec->z - pMark->z;
        delta.x = pVec->x - pMark->x;
        f32 len = nw4r::math::VEC2Len(&delta);

        fn_802BB458(pSound, len);

        pSound->m68 = fn_80297088(pCtx);
        pSound->m80 = 0;
        pSound->m78 = 0;
        pSound->m7C = fn_802C4348((RPGolClubState*)pCtx);

        fn_802BABE8(lbl_804BF948, 9, 1);

        if (lbl_804BF8D0->mp334->m24 == 1) {
            RPSndAudioMgr::instance()->startWaveSound(0x77);
        }

        s32 a = fn_8029D0E0();
        s32 b = lbl_804BF8D0->mp334->m78;
        f32 f = fn_80296FEC(lbl_804BF890->pCurrent);

        u16 mode = lbl_804BF8D0->mp334->m6C + 0xFFFA;
        s32 active = 0;
        if (mode <= 5 && ((1 << mode) & 0x31) != 0) {
            active = 1;
        }

        if (active == 0 && b - a <= -1) {
            if (f < 30.0f) {
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x82);
            } else if (fn_80297088(lbl_804BF890->pCurrent) != 0) {
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x7F);
            }
        }

        fn_8029FF70(lbl_804BF8D0->mp334);
    }

    if (fn_802AB230(pStream, 0x78, fn_802AB078(pStream)) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802BABE8(lbl_804BF948, 9, 0);
    }

    s32 state = fn_802BAACC(lbl_804BF948, 9);
    if (fn_802AB198(pStream, state == 0, 0) != 0) {
        return;
    }

    if (fn_8029E690(lbl_804BF8D0->mp334) != 0) {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mState6);
    } else {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mState7);
    }
}

extern "C" void fn_802C3240(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPGolWind948* p = lbl_804BF948;
        fn_802BABE8(p, 8, 1);

        p->mpSound->m74 = fn_8029D0E0() * 3 - fn_8029D0E0();

        RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();

        // TODO(fork): R13 kept, the header's startSound sits one vtable slot
        // before retail's: the real slot at 0xB8 is only declared as the
        // fabricated V44 view in RPSndAudioMgr.h.
        if (pSnd->isFanfareDisabled()) {
            const char* name =
                pSnd->getSoundArchive().GetSoundLabelString(0x3D);
            if (name[7] == 'B' && name[8] == 'G' && name[9] == 'M') {
                goto skip;
            }
        }

        ((RPSndAudioMgrVt*)pSnd)->V44((u8*)pSnd + 0x928, 0x3D);

    skip:
        fn_8029E644(lbl_804BF8D0->mp334);
    }

    s32 state = fn_802BAACC(lbl_804BF948, 8);
    if (fn_802AB198(pStream, state == 0, 0) != 0) {
        return;
    }

    if (fn_802A25EC(lbl_804BF8D0) != 0) {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mState8);
    } else {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mState7);
    }
}

extern "C" void fn_802C3148(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802AB144(pStream);
    }

    if (fn_802AB230(pStream, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPGolSimulateManagerObj* pObj = lbl_804BF890->pCurrent;
        if (pObj->field_5C != 0) {
            fn_802977C8(pObj);
        }
        fn_8028E2EC(lbl_804BF850, 0);
        if (lbl_804BF8D0->m338 != 1) {
            fn_8028EBCC();
        }
    }

    if (fn_802AB198(pStream, fn_802AB138(pStream) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mState2);
}

extern "C" void fn_802C3060(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0 &&
        fn_8029CFF0((u8*)lbl_804BF8C4) == 0) {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mState9);
    }

    if (fn_802AB198(pStream, fn_802ABD08() < 0x102, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPSndObjMgr::stopAllActorSound(0x50);
    }

    if (fn_802AB230(pStream, 0x28, 0) != 0) {
        return;
    }

    RPSysSceneCreator::instance()->changeSceneAfterFade(-1, true);
}

/**
 * @brief Updates the golf scene's stream sound and scene state
 *
 * @param pStream Message stream
 */
// TODO(fork): 99.99% unpairable name: the stream startSound is vtable 0xB8
// (unsigned int overload) in retail; the header only declares it as u32 (0xB4).
extern "C" void fn_802C2E08(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB198(pStream, fn_802ABD08() < 0x12A, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPSndObjMgr::stopAllActorSound(0x3C);
    }

    if (fn_802AB230(pStream, 0x14, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802AB144(pStream);
    }

    if (fn_802AB230(pStream, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        ((GolMainFlag*)lbl_804BF850)->field_0x11 = 1;
        fn_8028EE18(lbl_804BF860);
        fn_8028E098(lbl_804BF850);
        RPSndAudioMgr::instance()->startStreamUnsigned(0x69);
    }

    if (fn_802AB198(pStream, fn_802AB138(pStream) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB230(pStream, 0x1E, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802C2604((u8*)lbl_804BF920->mpGroup08);
    }

    s32 state = fn_802BAACC(lbl_804BF948, 0xB);
    if (fn_802AB198(pStream, state == 0, 0) != 0) {
        return;
    }

    if (fn_802AB230(pStream, 1, 0) != 0) {
        return;
    }

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mState10);
}

/**
 * @brief Updates the golf scene's player entries
 *
 * @param pStream Message stream
 */
extern "C" void fn_802C2D3C(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB230(pStream, 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) == 0) {
        return;
    }

    if (fn_802AB2B8(pStream) == 0) {
        return;
    }

    fn_802C2494(lbl_804BF920->mpGroup08);

    s32 i;
    u16 value;
    s32 entryCount = lbl_804BF8D0->m338;

    value = fn_8029CE58();

    for (i = 0; i < entryCount; i++) {
        fn_801F813C(fn_801F9390((u8*)lbl_804BF740, i), value);
    }

    fn_802C23BC(lbl_804BF920->mpGroup08);
    fn_801EE840(lbl_804BF730);
}

/**
 * @brief Picks the shot sound of the current club position: the wave and the
 * system effect of the frame step, and the id the wind sound keeps
 *
 * @param Unused; the caller passes the state group on
 */
extern "C" void fn_802C2750(u8*) {
    s32 step = fn_8029D0E0();
    RPGolWind334* pPlayer = lbl_804BF8D0->mp334;
    s32 remain = pPlayer->m78;

    if (remain == 1) {
        RPSndAudioMgr::instance()->startWaveSoundUnsigned(0x76u);
        RPSndAudioMgr::instance()->startSystemSeUnsigned(0x81u);
        fn_801F5014(((GolPad730*)lbl_804BF730)->mp6C, 0, 8, 0.0f, 0.0f, 0);
        return;
    }

    //! The id the wind sound plays next; the cases below replace it
    s32 se = remain - step;

    switch (se) {
    case -3:
        se = 0x3E9;
        RPSndAudioMgr::instance()->startWaveSoundUnsigned(0x75u);
        RPSndAudioMgr::instance()->startSystemSeUnsigned(0x86u);
        break;
    case -2:
        se = 0x3EA;
        RPSndAudioMgr::instance()->startWaveSoundUnsigned(0x74u);
        RPSndAudioMgr::instance()->startSystemSeUnsigned(0x85u);
        break;
    case -1:
        se = 0x3EB;
        RPSndAudioMgr::instance()->startWaveSoundUnsigned(0x73u);
        RPSndAudioMgr::instance()->startSystemSeUnsigned(0x84u);
        break;
    case 0:
        se = 0x3EC;
        RPSndAudioMgr::instance()->startWaveSoundUnsigned(0x72u);
        RPSndAudioMgr::instance()->startSystemSeUnsigned(0x83u);
        break;
    case 1:
        se = 0x3ED;
        RPSndAudioMgr::instance()->startWaveSoundUnsigned(0x71u);
        break;
    case 2:
        se = 0x3EE;
        RPSndAudioMgr::instance()->startWaveSoundUnsigned(0x70u);
        break;
    case 3:
        se = 0x3EF;
        RPSndAudioMgr::instance()->startWaveSoundUnsigned(0x70u);
        break;
    default:
        RPSndAudioMgr::instance()->startWaveSoundUnsigned(0x70u);
        break;
    }

    RPGolWind948* pWind = lbl_804BF948;
    fn_802BABE8(pWind, 3, 1);
    pWind->mpSound->m58 = se;
}

// TODO(fork): 98.67% registers: the instruction stream matches retail; the
// callee-saved homes of the wind pointer and the entry count are swapped.
/**
 * @brief Rebuilds the hole-out table and every entry's flag
 */
extern "C" void fn_802C2604(u8*) {
    RPGolWindSound* pSound;
    s32 entryCount;
    RPGolWind948* pWind;
    s32 colCount;
    s32 base;

    pWind = lbl_804BF948;
    fn_802BABE8(pWind, 0xB, 1);
    entryCount = lbl_804BF8D0->m338;
    colCount = fn_8029CE58();
    base = fn_8029CE04(0);
    pSound = pWind->mpSound;

    pSound->m4 = entryCount;
    pSound->m8C = colCount;
    pSound->mB8 = base;
    pSound->m0 = 0;

    for (s32 i = 0; i < 9; i++) {
        pSound->m81[i] = fn_8029D0C8(i);
    }

    for (s32 i = 0; i < colCount; i++) {
        for (s32 j = 0; j < entryCount; j++) {
            pSound->mGrid[j].mValues[base + i] = fn_8029CC54(i, j);
        }
    }

    for (s32 i = 0; i < entryCount; i++) {
        u8* pEntry = fn_801F9390((u8*)lbl_804BF740, i);
        s32 id = lbl_804BF708->mAC;
        s8 value = (s8)fn_801F7DE4(pEntry, id);
        s32 limit = fn_8029CCBC(i, 1);

        if (limit < value) {
            fn_801F7DC4(pEntry, (s8)limit, id);
            pSound->m18[i] = 1;
        } else {
            pSound->m18[i] = 0;
        }
    }
}

// TODO(fork): 99.67% registers: the callee-saved FPR homes match now; the three
// commutative multiplies keep the constant in the first operand slot whatever
// the source order (eight-spelling sweep tied).
/**
 * @brief Accumulates the merged weight of every entry
 */
extern "C" void fn_802C2494(void*) {
    u8* pTable = ((GolPad730*)lbl_804BF730)->mp68;
    s32 entryCount = lbl_804BF8D0->m338;

    for (s32 i = 0; i < entryCount; i++) {
        f32 total = fn_801EFA00(pTable, i);

        for (s32 j = 0; j < fn_8029CE58(); j++) {
            f32 diff = (f32)fn_8029CBD4(j, i);
            diff -= (f32)fn_8029CE04(j) * 0.125f;

            total = 0.97f * total +
                    nw4r::math::detail::FExp(-diff * 0.5f *
                                            nw4r::math::detail::FLog(2.0f)) *
                        30.0f;
        }

        fn_801EF944(pTable, i, total);
    }
}

/**
 * @brief Refreshes every entry's visibility
 */
extern "C" void fn_802C23BC(void* pObj) {
    (void)pObj;

    s32 entryCount = lbl_804BF8D0->m338;

    fn_8029CE58();

    for (s32 i = 0; i < entryCount; i++) {
        u8* pEntry = fn_801F9390((u8*)lbl_804BF740, i);

        for (s32 j = 0; j < fn_8029CE58(); j++) {
            if (fn_8029CC54(j, i) == 1) {
                u32 value = fn_801F7DA8(pEntry);

                if ((u8)value < 0xFF) {
                    fn_801F7D8C(pEntry, (u8)(value + 1));
                }

                fn_801F7D74(pEntry, fn_8029CE04(j) + 1, 1);
            }
        }
    }
}

// TODO(fork): 98.42% registers: every call, constant and branch matches; left
// are the homes of the five 2D offsets (retail builds the y subtract first) and
// the shift of the swing-mode test.
/**
 * @brief Runs the club-head sequence of the current shot state
 *
 * @param pGroup State group passed on by the shot update; no state of it is
 * read here
 */
extern "C" void fn_802C1FC0(void*) {
    RPGolSimulateManagerObj* pCtx = lbl_804BF890->pCurrent;
    RPGolWind334* pPlayer = lbl_804BF8D0->mp334;
    nw4r::math::VEC3* pVec = pCtx->mpUnk4C;
    nw4r::math::VEC3* pMark = fn_80292294(lbl_804BF868);
    s32 kind = fn_8029D0E0();
    s32 remain = pPlayer->m78;

    switch (pCtx->field_90) {
    case 3: {
        nw4r::math::VEC2 toMark;
        toMark.x = pVec->x - pMark->x;
        toMark.y = pVec->z - pMark->z;

        BOOL far = toMark.y * toMark.y + toMark.x * toMark.x >
                   lbl_804BF950 * lbl_804BF950;

        if (far) {
            fn_802A0164(lbl_804BF8D0->mp334, 4);
        } else if (kind != 5 || remain > 2) {
            nw4r::math::VEC2 toCtx;
            toCtx.x = pCtx->field_D8 - pVec->x;
            toCtx.y = pCtx->field_E0 - pVec->z;

            BOOL near = toCtx.y * toCtx.y + toCtx.x * toCtx.x < 900.0f;

            if (near) {
                fn_802A0164(lbl_804BF8D0->mp334, 4);
            }
        }

        break;
    }
    case 1:
    case 9: {
        BOOL putt = fn_8029D0E0() == 3;
        if (!putt && pPlayer->m6C == 0xF && lbl_804BF900->m1C == 0) {
            f32 power = fn_8029EAC0(pPlayer);

            if (lbl_804C4648 < power && power < 1.0f) {
                fn_802A0128(lbl_804BF8D0->mp334, 2);
            }
        }

        nw4r::math::VEC2 toMark;
        toMark.x = pPlayer->m54.x - pMark->x;
        toMark.y = pPlayer->m54.z - pMark->z;

        BOOL nearMark = toMark.y * toMark.y + toMark.x * toMark.x <
                        lbl_804BF950 * lbl_804BF950;

        nw4r::math::VEC2 toVec;
        toVec.x = pPlayer->m54.x - pVec->x;
        toVec.y = pPlayer->m54.z - pVec->z;

        BOOL nearVec = toVec.y * toVec.y + toVec.x * toVec.x <
                       lbl_804BF954 * lbl_804BF954;

        if (nearMark && nearVec) {
            fn_802A0128(lbl_804BF8D0->mp334, 0);
        }

        break;
    }
    case 6: {
        u16 mode = pPlayer->m6C + 0xFFFA;
        s32 active = 0;
        if (mode <= 5 && ((1 << mode) & 0x31) != 0) {
            active = 1;
        }

        if (active == 0) {
            fn_802A0164(lbl_804BF8D0->mp334, 0);

            if (remain - kind <= -1) {
                fn_802A0128(lbl_804BF8D0->mp334, 2);
            }

            nw4r::math::VEC2 toMark;
            toMark.x = pVec->x - pMark->x;
            toMark.y = pVec->z - pMark->z;

            BOOL near = toMark.y * toMark.y + toMark.x * toMark.x < 900.0f;

            if (near) {
                fn_802A0164(lbl_804BF8D0->mp334, 1);
            }
        }

        break;
    }
    }

    u16 mode = pPlayer->m6C + 0xFFFA;
    s32 active = 0;
    if (mode <= 5 && ((1 << mode) & 0x31) != 0) {
        active = 1;
    }

    if (active != 0 && fn_80297088(pCtx) == 0) {
        fn_802A0128(lbl_804BF8D0->mp334, 4);
    }

    if (fn_80297124(pCtx) != 0) {
        fn_802A0164(lbl_804BF8D0->mp334, 0);

        if (fn_8029E6D8(pPlayer) > 100.0f) {
            fn_802A01A0(lbl_804BF8D0->mp334, 1);
        }

        remain -= kind;

        if (remain <= -1) {
            fn_802A0128(lbl_804BF8D0->mp334, 2);
        }

        if (remain <= 0) {
            u16 rest = pPlayer->m6C + 0xFFFA;
            s32 idle = 0;
            if (rest <= 5 && ((1 << rest) & 0x31) != 0) {
                idle = 1;
            }

            if (idle == 0) {
                fn_802A01A0(lbl_804BF8D0->mp334, 7);
            }
        }
    }

    if (pCtx->field_98 == 1) {
        fn_802A01A0(lbl_804BF8D0->mp334, 4);
    }

    fn_802ABD14();
}

//! Whether the shot's ball checks are done: the three laying states (6, 10 and
//! 11), written as one bit test over the state offset, and the hole state (9)
//! leave the club resting
//! fabricated: name; the unit writes the same bit test at its other state
//! checks, this one adds the hole state
static inline BOOL IsSwingDone(u16 state) {
    BOOL done = 1;
    u32 mode = state + 0xFFFA;
    BOOL laying = (u16)mode <= 5 && ((1 << mode) & 0x31) != 0;

    if (!laying && state != 9) {
        done = 0;
    }

    return done;
}

/**
 * @brief Runs the ball checks of the current shot: the hole-out radius, the
 * stroke angle and the counter the state leaves behind
 *
 * @param pGroup State group the shot belongs to (its two flags, its hole-out
 * flag and its counter)
 */
// TODO(fork): 98.70% registers: everything but nine instructions agrees; of
// them, five are the callee-saved pair pGroup/limitFrame (retail keeps the
// parameter in r24 and the frame limit in r23, MWCC colours the parameter
// last), three are the flag `far` of the stroke check (retail starts it
// nowhere and fuses its compare with the branch) and one is the return value
// of the state inline.
extern "C" void fn_802C1B30(RPGolWindGroup08* pGroup) {
    RPGolSimulateManagerObj* pBall = lbl_804BF890->pCurrent;
    RPGolWind334* pPlayer = lbl_804BF8D0->mp334;
    nw4r::math::VEC3* pMark = fn_80292294(lbl_804BF868);

    BOOL active = pBall->field_138 == 0 && pBall->field_114 >= 0;
    if (!active) {
        return;
    }

    s32 posFrame;
    s32 centerFrame;
    nw4r::math::VEC3* pShot;
    nw4r::math::VEC3* pRest;
    s32 limitFrame;

    posFrame = pBall->field_58;
    limitFrame = pBall->field_114;
    pRest = (nw4r::math::VEC3*)&pBall->field_F0;
    centerFrame = pBall->field_118;
    pShot = pBall->mpUnk4C;

    if (fn_8029E6D8(pPlayer) > 100.0f || !IsSwingDone(pPlayer->m6C)) {
        if (pBall->field_128 == 0) {
            nw4r::math::VEC2 shotDir;
            nw4r::math::VEC2 markDir;
            nw4r::math::VEC2 toBall;
            toBall.y = pBall->field_E4.z - pMark->z;
            toBall.x = pBall->field_E4.x - pMark->x;

            f32 dist = toBall.x * toBall.x + toBall.y * toBall.y;

            if (pGroup->mF0 == 0 && dist < 36.0f &&
                limitFrame - posFrame < 0x3C) {
                fn_802A01A0(lbl_804BF8D0->mp334, 6);
                pGroup->mF0 = 1;
            }

            if (pGroup->mF0 == 0 && pGroup->mF1 == 0 && dist < 5625.0f) {
                nw4r::math::VEC2 toRest;
                toRest.y = pRest->z - pMark->z;
                toRest.x = pRest->x - pMark->x;

                BOOL near = toRest.x * toRest.x + toRest.y * toRest.y < 56.25f;

                if (near && centerFrame - posFrame >= 0x14 &&
                    centerFrame - posFrame <= 0x3C) {
                    fn_802A39BC(&shotDir, pRest, pShot);
                    fn_802A39BC(&markDir, pMark, pShot);

                    f32 angle = fn_802A3560(&shotDir, &markDir);
                    angle = 57.29578f * (angle > 0.0f ? angle : -angle);

                    if (angle < 15.0f) {
                        fn_802A01A0(lbl_804BF8D0->mp334, 6);
                        pGroup->mF1 = 1;
                    }
                }
            }
        }
    }

    f32 radius = fn_802B7448();
    radius = 2.0f * fn_8029792C() + radius;

    if (pGroup->mF0 != 0 && pBall->field_5C == 0 &&
        fn_80297124(pBall) == 0) {
        fn_802A01A0(lbl_804BF8D0->mp334, 5);
    }

    if (pGroup->mF0 == 0 && pGroup->mF1 != 0 && fn_802970BC(pBall) == 0) {
        BOOL far = 0;

        if (posFrame >= centerFrame) {
            nw4r::math::VEC2 toShot;
            toShot.y = pShot->z - pMark->z;
            toShot.x = pShot->x - pMark->x;

            far = toShot.x * toShot.x + toShot.y * toShot.y >
                  radius * radius;
        }

        if (far || pBall->field_5C == 0) {
            fn_802A01A0(lbl_804BF8D0->mp334, 5);
        }
    }

    if (pGroup->mF0 != 0 || pGroup->mF1 != 0) {
        BOOL live = pBall->field_138 == 0 && pBall->field_114 >= 0;

        if (live && fn_802970BC(pBall) != 0 && pShot->y < pMark->y) {
            f32 limit = fn_802B7448();
            nw4r::math::VEC2 toShot;
            toShot.y = pShot->z - pMark->z;
            toShot.x = pShot->x - pMark->x;

            BOOL close = toShot.x * toShot.x + toShot.y * toShot.y <
                         limit * limit;

            if (close) {
                fn_802A01A0(lbl_804BF8D0->mp334, 3);
            }
        }
    }

    if (pBall->field_5C == 0 && fn_80297124(pBall) == 0 &&
        fn_8029E6D8(pPlayer) < 20.0f) {
        fn_802A01A0(lbl_804BF8D0->mp334, 4);
    }

    if (pBall->field_90 == 0xA) {
        pGroup->mF2 = 1;
    }

    if (pGroup->mF2 != 0) {
        nw4r::math::VEC2 toShot;
        toShot.y = pShot->z - pMark->z;
        toShot.x = pShot->x - pMark->x;

        BOOL far = toShot.x * toShot.x + toShot.y * toShot.y > radius * radius;

        if (far) {
            if (++pGroup->mF4 > 0x14) {
                fn_802A01A0(lbl_804BF8D0->mp334, 4);
            }
        }
    }
}

/**
 * @brief Advances the club-head sequence of the current shot state
 *
 * @param pGroup State group the sequence belongs to
 */
extern "C" void fn_802C16A4(RPGolWindGroup08* pGroup) {
    fn_802A2620(lbl_804BF8D0);

    s32 swapped = 0;
    if (fn_801EE52C(lbl_804BF730, lbl_804BF8D0->mp334->m84) != 0) {
        swapped = 1;
    }

    if (swapped) {
        fn_802BABE8(lbl_804BF948, 0xD, 0);
        fn_802A221C(lbl_804BF8D0);
        pGroup->mE0 = 0;
        fn_8019A40C(lbl_804BF560);
        return;
    }

    switch (pGroup->mE0) {
    case 0:
        return;
    case 1: {
        RPSysTutorialWinMgr* pWin = lbl_804BF560;

        fn_8019A644(pWin, 0, 0);
        fn_8019A5CC(pWin, lbl_804BF850->mUnk0C, 0x5C30, 0);
        fn_8019A458(pWin, 0, 0);
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0xBE);

        fn_8029E62C(lbl_804BF8D0->mp334, 0);
        pGroup->mE0 = 2;
        pGroup->mE4 = 0;
        break;
    }
    case 2:
        if (++pGroup->mE4 < 10) {
            break;
        }

        if (pGroup->mE4 == 10) {
            RPSndAudioMgr::instance()->startWaveSound("Bgm_Tutorial");
        }

        if (lbl_804BF8D0->mp334->mp8C->field_0x04 > 0.5f) {
            pGroup->mE0 = 3;
        }

        break;
    case 3:
        fn_8019A5CC(lbl_804BF560, lbl_804BF850->mUnk0C, 0x5C31, 0);
        pGroup->mE0 = 4;
        pGroup->mE8 = 0;
        break;
    case 4:
        if (++pGroup->mE8 > 0x12C) {
            pGroup->mE0 = 5;
        }
        break;
    case 5:
        fn_8019A5CC(lbl_804BF560, lbl_804BF850->mUnk0C, 0x5C32, 0);
        pGroup->mE0 = 6;
        pGroup->mE8 = 0;
        break;
    case 6:
        if (++pGroup->mE8 > 0x1C2) {
            pGroup->mE0 = 7;
        }
        break;
    case 7:
        fn_8019A5CC(lbl_804BF560, lbl_804BF850->mUnk0C, 0x5C33, 0);
        pGroup->mE0 = 8;
        pGroup->mE8 = 0;
        break;
    case 8:
        if (++pGroup->mE8 > 0x1C2) {
            pGroup->mE0 = 9;
            fn_8019A40C(lbl_804BF560);
        }
        break;
    case 9: {
        lbl_804BF948->mpSound->mC8 = 1;

        RPSysTutorialWinMgr* pWin = lbl_804BF560;

        fn_8019A644(pWin, 0, 0);
        fn_8019A5CC(pWin, lbl_804BF850->mUnk0C, 0x5C34, 0);
        fn_8019A458(pWin, 0, 0);
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0xBE);
        pGroup->mE0 = 0xA;
        break;
    }
    case 10:
        if (fn_802B439C(lbl_804BF8D0->mp334->mp8C) != 0 &&
            (fn_802A0CA8(lbl_804BF8D0->mp334)
                 ->getCoreStatus()
                 ->getHold() &
             EGG::cCORE_BUTTON_A)) {
            fn_8019A40C(lbl_804BF560);
            RPSndAudioMgr::instance()->startSystemSe((unsigned int)0xBF);
            pGroup->mEC = 0x14;
            pGroup->mE0 = 0xB;
        }
        break;
    case 11:
        if (--pGroup->mEC >= 0) {
            break;
        }

        if (lbl_804BF560->mFlags & 1) {
            break;
        }

        fn_802BABE8(lbl_804BF948, 0xD, 0);
        fn_802A221C(lbl_804BF8D0);
        pGroup->mE0 = 0;
        break;
    }
}
