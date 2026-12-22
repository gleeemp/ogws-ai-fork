#include <Pack/types_pack.h>

#include <egg/math/eggVector.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C16A4.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Extern Data
f32 lbl_804BF950;
f32 lbl_804BF954;
extern const f32 lbl_804C4B00;
extern const f32 lbl_804C4B04;
extern const f32 lbl_804C4B08;
extern const f32 lbl_804C4B38;

extern "C" RPGolWind8D0* lbl_804BF8D0;
extern "C" RPGolEntryHolder* lbl_804BF740;
extern "C" RPGolWindManager* lbl_804BF920;
extern "C" RPGolWind948* lbl_804BF948;
extern "C" RPGolWindCtxHolder* lbl_804BF890;
extern "C" RPGolWindMode* lbl_804BF8C4;
extern "C" RPGolWind868* lbl_804BF868;
extern "C" u8* lbl_804BF730;
extern "C" u8* lbl_804BF850;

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
extern "C" void fn_8028E098(u8*);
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
extern const f32 lbl_804C4AE8;

extern "C" void fn_8029B29C(void*);
extern "C" void fn_8028ED90(void);
extern "C" void fn_802B51C4(void);
extern "C" void fn_802A2250(void*);
extern "C" s32 fn_802AB2F4(void*);
extern "C" void fn_802C16A4(void*);
extern "C" void fn_802C1B30(void*);
extern "C" void fn_802C1FC0(void*);
extern "C" void fn_8029E62C(void*, s32);
extern "C" void fn_802A2620(void*);
extern "C" void fn_802ABD50(void);
extern "C" s32 fn_802ABD38(void);
extern "C" void fn_802AC0E4(s32);
extern "C" void fn_8029FFD8(void*);
extern "C" void fn_8029F0A0(void*, s32, s32);
extern "C" void fn_802A0128(void*, s32);

extern "C" u8 fn_8029CB74(void);
extern "C" void fn_8028EC84(void*);
extern "C" s32 fn_8028ED30(void*);
extern "C" u32 OSGetTick();

extern "C" void fn_802C442C(EGG::Vector3f* pOut, const EGG::Vector3f* pA,
                           const EGG::Vector3f* pB) {
    nw4r::math::VEC3Lerp(pOut, pA, pB, lbl_804C4B38);
}

/**
 * @brief Sets an object's field and clears its float
 *
 * @param pObj Object
 * @param value Value stored in the object
 */
extern "C" void fn_802C441C(RPGolCameraObj* pObj, void* value) {
    pObj->m78 = value;
    pObj->m7C = lbl_804C4B08;
}

/**
 * @brief Initializes two global floats
 */
extern "C" void fn_802C4408(void) {
    lbl_804BF950 = lbl_804C4B00;
    lbl_804BF954 = lbl_804C4B04;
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

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[1]);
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

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[2]);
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

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[3]);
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
        fn_8028ED90();
        fn_802B51C4();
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

    RPGolWindCtx* pCtx = lbl_804BF890->mpCtx;

    flag = 0;
    if (pCtx->m5C == 0 || fn_802ABD38() == 0) {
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
    if (pCtx->m5C != 0 && pCtx->m98 == 0) {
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
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[4]);
    } else {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[5]);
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
            fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[8]);
        }
    }

    if (fn_802AB198(pStream, fn_802ABD08() < 0x166, 0) != 0) {
        return;
    }

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[7]);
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
        RPGolWindCtx* pCtx = lbl_804BF890->mpCtx;
        RPGolWindVec3* pVec = pCtx->mpUnk4C;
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
        f32 f = fn_80296FEC(lbl_804BF890->mpCtx);

        u16 mode = lbl_804BF8D0->mp334->m6C + 0xFFFA;
        s32 active = 0;
        if (mode <= 5 && ((1 << mode) & 0x31) != 0) {
            active = 1;
        }

        if (active == 0 && b - a <= -1) {
            if (f < lbl_804C4AE8) {
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x82);
            } else if (fn_80297088(lbl_804BF890->mpCtx) != 0) {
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
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[6]);
    } else {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[7]);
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
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[8]);
    } else {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[7]);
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
        RPGolWindCtx* pObj = lbl_804BF890->mpCtx;
        if (pObj->m5C != 0) {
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

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[2]);
}

extern "C" void fn_802C3060(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0 &&
        fn_8029CFF0((u8*)lbl_804BF8C4) == 0) {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[9]);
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

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[10]);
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

// TODO(fork): 99.08% registers: only the callee-saved FPR homes differ (the
// accumulator, the int-conversion double and the diff temp); every operand matches.
/**
 * @brief Accumulates the merged weight of every entry
 */
extern "C" void fn_802C2494(void*) {
    u8* pTable = ((GolPad730*)lbl_804BF730)->mp68;
    s32 entryCount = lbl_804BF8D0->m338;

    for (s32 i = 0; i < entryCount; i++) {
        f32 total = fn_801EFA00(pTable, i);

        for (s32 j = 0; j < fn_8029CE58(); j++) {
            f32 diff = (f32)fn_8029CBD4(j, i) - (f32)fn_8029CE04(j) * 0.125f;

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
