#include <Pack/types_pack.h>

#include <egg/math/eggVector.h>
#include <nw4r/math/math_types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C16A4.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Extern Data
extern f32 lbl_804BF950;
extern f32 lbl_804BF954;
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

/**
 * @brief Initializes two global floats
 */
extern "C" void fn_802C4408(void) {
    lbl_804BF950 = lbl_804C4B00;
    lbl_804BF954 = lbl_804C4B04;
}

/**
 * @brief Sets an object's field and clears its float
 *
 * @param pObj Object
 * @param value Value stored in the object
 */
extern "C" void fn_802C441C(RPGolCameraObj* pObj, s32 value) {
    pObj->m78 = value;
    pObj->m7C = lbl_804C4B08;
}

// Extern Functions
extern "C" s32 fn_8029CE58(void);
extern "C" s32 fn_8029CC54(s32, s32);
extern "C" s32 fn_8029CE04(s32);
extern "C" u8* fn_801F9390(u8*, s32);
extern "C" u8 fn_801F7DA8(u8*);
extern "C" void fn_801F7D8C(u8*, u8);
extern "C" void fn_801F7D74(u8*, s32, s32);
extern "C" void fn_802AB30C(void*);
extern "C" s32 fn_802AB230(void*, s32, s32);
extern "C" s32 fn_802AB2D4(void*);
extern "C" s32 fn_802AB2B8(void*);
extern "C" void fn_802C2494(void*);
extern "C" void fn_801F813C(u8*, s32);
extern "C" void fn_802C23BC(void*);
extern "C" void fn_801EE840(void*);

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

// Extern Functions used by fn_802C2604
extern "C" void fn_802BABE8(RPGolWind948*, s32, s32);
extern "C" u8 fn_8029D0C8(s32);
extern "C" s32 fn_8029CCBC(s32, s32);
extern "C" s32 fn_801F7DE4(u8*, s32);
extern "C" void fn_801F7DC4(u8*, s32, s32);

extern "C" void fn_802C442C(EGG::Vector3f* pOut, const EGG::Vector3f* pA,
                           const EGG::Vector3f* pB) {
    nw4r::math::VEC3Lerp(pOut, pA, pB, lbl_804C4B38);
}

extern "C" s32 fn_80297088(void*);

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

extern "C" s32 fn_8029D0E0(void);
extern "C" s32 fn_8029D0B8(void);
extern "C" void fn_8029CE74(void*, s32*, s32*);
extern "C" void fn_80290F98(void*, s32, s32);
extern "C" void fn_8029D100(void*);
extern "C" void fn_802937C8(void*);
extern "C" void fn_8028E2EC(void*, s32);
extern "C" void fn_802AC2A0(void*);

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

extern "C" void fn_802AB144(void*);
extern "C" void fn_802977C8(void*);
extern "C" void fn_8028EBCC(void);
extern "C" s32 fn_802AB138(void*);
extern "C" s32 fn_802AB198(void*, s32, s32);
extern "C" s32 fn_8029CFF0(u8*);
extern "C" s32 fn_802ABD08();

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

extern "C" s32 fn_802BAACC(RPGolWind948*, s32);
extern "C" void fn_8028EB20(void);
extern "C" void fn_8029E644(void*);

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

extern "C" s32 fn_802A25EC(void*);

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
