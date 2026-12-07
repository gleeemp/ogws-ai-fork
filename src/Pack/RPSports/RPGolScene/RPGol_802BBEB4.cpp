#include <Pack/types_pack.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern u8* spInstance__17RPSysProjectLocal;
extern u8* spInstance__13RPSndAudioMgr;

// Extern Functions
extern "C" void fn_802AB30C(void);
extern "C" void fn_802AC2A0(void* pObj);
extern "C" s32 fn_802AB2D4(void* pObj);
extern "C" s32 fn_802AB2B8(void* pObj);
extern "C" void fn_8029F0A0(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802BABE8(void* pObj, s32 arg1, s32 arg2);
extern "C" s32 fn_802AB230(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802AB114(void* pObj, s32 arg1);
extern "C" s32 fn_802AB0E4(void* pObj);
extern "C" s32 fn_802AB198(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8028EBCC(void);
extern "C" void fn_8028EB20(void);
extern "C" void fn_802AB12C(void* pObj);
extern "C" void fn_802AB144(void* pObj);
extern "C" s32 fn_802AB120(void* pObj);
extern "C" s32 fn_802AB138(void* pObj);

// Forward declarations
struct Unk30 {
    u32 words[12];
};

struct VtObj {
    virtual void v0(); // at 0x8
    virtual void v1(); // at 0xC
    virtual void v2(void* pArg); // at 0x10
    virtual void v3(); // at 0x14
    virtual void v4(s32 arg); // at 0x18
};

extern "C" void fn_8029D2C4(void* a, s32 index, void* b, void* c);
extern "C" void fn_802977C8();
extern "C" void fn_8029D238(void* a, u32 b, u32 c);
extern "C" void fn_802937C8(void* pObj);
extern "C" void fn_802A0674(void* pObj, u32 a, u32 b);
extern "C" void fn_8028E2EC(void* pObj, u32 a);

// Extern Data
extern u8* lbl_804BF920;
extern u8* lbl_804BF8D0;
extern u8* lbl_804BF948;
extern u8* lbl_804BF8C4;
extern u8* lbl_804BF890;
extern u8* lbl_804BF868;
extern u8* lbl_804BF850;
extern f32 lbl_804C4A40;


/**
 * @brief Updates the golf scene's shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BC6FC(void* pObj) {
    fn_802AB30C();

    if (fn_802AB230(pObj, 10, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB114(pObj, 0x6C);
    }

    if (fn_802AB198(pObj, fn_802AB0E4(pObj) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[5]);
}

/**
 * @brief Updates the golf scene's shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BD9F8(void* pObj) {
    fn_802AB30C();

    if (fn_802AB230(pObj, 10, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB114(pObj, 0x6D);
    }

    if (fn_802AB198(pObj, fn_802AB0E4(pObj) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[6]);
}

/**
 * @brief Copies a matrix out of the golf object after updating it
 *
 * @param pDst Destination matrix
 * @param pSrc Source object
 */
extern "C" void fn_802BDD70(u8* pDst, u8* pSrc) {
    VtObj* pObj = *(VtObj**)(pSrc + 0x29C);
    u8* pOther = *(u8**)(pSrc + 0xC);

    pObj->v2(*(void**)(pOther + 0x1C));

    u8* pData = *(u8**)(pSrc + 0x29C);
    *(Unk30*)pDst = *(Unk30*)(pData + 0x84);
}

/**
 * @brief Copies a matrix out of one golf object entry after updating it
 *
 * @param pDst Destination matrix
 * @param pBase Base object
 * @param index Entry index
 */
extern "C" void fn_802BDE24(u8* pDst, u8* pBase, s32 index) {
    u8* pEntry = pBase + index * 0x24;
    u8* pOther = *(u8**)(pBase + 0xC);

    VtObj* pObj = *(VtObj**)(pEntry + 0x48);
    pObj->v2(*(void**)(pOther + 0x1C));

    u8* pData = *(u8**)(pEntry + 0x48);
    *(Unk30*)pDst = *(Unk30*)(pData + 0x84);
}

/**
 * @brief Runs the golf scene's object state machine
 *
 * @param pObj Object
 */
extern "C" void fn_802BC7D0(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8028EBCC();
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB12C(pObj);
    }

    if (fn_802AB198(pObj, fn_802AB120(pObj) == 0, 0) == 0) {
        if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
            fn_802AB144(pObj);
        }

        if (fn_802AB230(pObj, 1, 0) == 0) {
            if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
                fn_8028EB20();
            }

            if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) == 0) {
                fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[3]);
            }
        }
    }
}

/**
 * @brief Runs the golf scene's object state machine
 *
 * @param pObj Object
 */
extern "C" void fn_802BDACC(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8028EBCC();
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB12C(pObj);
    }

    if (fn_802AB198(pObj, fn_802AB120(pObj) == 0, 0) == 0) {
        if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
            fn_802AB144(pObj);
        }

        if (fn_802AB230(pObj, 1, 0) == 0) {
            if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
                fn_8028EB20();
            }

            if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) == 0) {
                fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[3]);
            }
        }
    }
}

/**
 * @brief Updates the golf object at 0x10
 */
extern "C" void fn_802BC7A0(void) {
    fn_802AB30C();
    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[3]);
}

/**
 * @brief Updates the golf object at 0xC
 */
extern "C" void fn_802BDA9C(void) {
    fn_802AB30C();
    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[3]);
}

/**
 * @brief Resets the shot state and forwards it to the scene
 *
 * @param pObj Object
 */
extern "C" void fn_802BC904(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* p = *(u8**)(lbl_804BF920 + 0x10);

        for (s32 i = 0; i < 10; i++) {
            fn_8029D2C4(lbl_804BF8C4, i + 1, p + 0xD8 + i * 4,
                        p + 0x100 + i * 4);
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
        fn_8029D238(lbl_804BF8C4, *(u32*)(pBase + 0xD8 + index * 4),
                    *(u32*)(pBase + 0x100 + index * 4));

        fn_802937C8(lbl_804BF868);
        fn_802A0674(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
        fn_8028E2EC(lbl_804BF850, 0);
    }

    switch (*(s32*)(lbl_804BF8C4 + 0x94)) {
    case 4:
        fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[1]);
        break;
    case 7:
        fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[2]);
        break;
    }
}

/**
 * @brief Updates the golf scene state
 *
 * @param pObj Object
 */
extern "C" void fn_802BD0F8(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8029F0A0(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802BABE8(lbl_804BF948, 2, 0);
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[10]);
}

/**
 * @brief Initializes the golf scene's shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BCCE0(RPGolWindGroup0C* pObj) {
    fn_802BABE8(lbl_804BF948, 2, 1);

    RPGolWindSound* pState = ((RPGolWind948*)lbl_804BF948)->mpSound;
    pState->m34 = 2;
    pState->m38 = 0;

    for (s32 i = 0; i < 5; i++) {
        s32 value = pObj->mEC + i;
        s32 offset = 4 - i;

        if (value > 5) {
            pState->mStates[offset] = 0;
        } else if (value == 5) {
            pState->mStates[offset] = 5;
        } else {
            pState->mStates[offset] = 1;
        }
    }
}

// Extern Functions
extern "C" s32 fn_80297124(void* pObj);
extern "C" s32 fn_80297088(void* pObj);
extern "C" u8* fn_80292294(void* pArg);
extern "C" u32 fn_802AB2F4(void* pObj);
extern "C" s32 fn_802AB078(void* pObj);
extern "C" void fn_802BB608(void* pObj);
extern "C" void fn_802BBACC(void* pObj);
extern "C" s32 fn_802BAACC(void* pObj, s32 arg1);
extern "C" s32 fn_801F4FA8(void* pObj, u32 index);
extern "C" void fn_802AC0E4(s32 arg);
extern "C" void fn_80290F98(void* pObj, s32 arg1, s32 arg2);
extern "C" f32 fn_802BB8E4(void* pObj, s32 arg1);
extern "C" void* fn_8028ED90();
extern "C" void fn_802B51C4();
extern "C" void fn_8029E62C(void* pObj, int flag);
extern "C" void fn_802A2620(void* pObj);
extern "C" void fn_802ABD50();
extern "C" s32 fn_802ABD38();
extern "C" void fn_8029F0A0(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802AB144(void* pObj);
extern "C" s32 fn_802AB138(void* pObj);
extern "C" u32 OSGetTick();
extern "C" const char* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(void* pArchive, u32 id);

// TODO(fork): stand-in for the sound manager's vtable slots the two functions
// that are still below 100% call (fn_802BC45C, fn_802BD758); the matched
// functions call RPSndAudioMgr::startStream/startSystemSe instead.
class RPSndAudioMgrSlots {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(u32 arg); virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(u8* pHandle, u32 id);
};

/**
 * @brief Updates the golf shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BC45C(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB144(pObj);
    }

    if (fn_802AB230(pObj, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8029F0A0(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
        fn_802BABE8(lbl_804BF948, 2, 0);

        u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
        u8* pState = *(u8**)(lbl_804BF920 + 0x10);
        if (*(u8*)(pCtx + 0x5C) != 0) {
            fn_802977C8();
        }

        u32 index = *(u32*)(pState + 0xCC);
        fn_8029D238(lbl_804BF8C4, *(u32*)(pState + 0xD8 + index * 4),
                    *(u32*)(pState + 0x100 + index * 4));

        fn_802937C8(lbl_804BF868);
        fn_802A0674(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
        fn_8028E2EC(lbl_804BF850, 0);

        u8* pSnd = spInstance__13RPSndAudioMgr;
        u8* pHandle = *(u8**)(pSnd + 0x924);
        if (pHandle == NULL ||
            (pHandle != NULL ? *(u32*)(pHandle + 0x78) : 0xFFFFFFFF) != 0x6C) {
            if (*(u8*)(pSnd + 0x970) == 0) {
                u8* pCurrent = *(u8**)(pSnd + 0x924);
                if (pCurrent != NULL) {
                    ((RPSndAudioMgrSlots*)pCurrent)->V04(0);
                }

                *(u32*)(pSnd + 0x940) = OSGetTick();
                *(u32*)(pSnd + 0x944) = 0;
                ((RPSndAudioMgrSlots*)pSnd)->V44((u8*)pSnd + 0x924, 0x6C);
            }
        }
    }

    if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* pState = *(u8**)(lbl_804BF920 + 0x10);
        s32 index = *(s32*)(pState + 0xCC) + 1;
        ((RPGolWind948*)lbl_804BF948)->mpSound->m70 = index;
        fn_802BABE8(lbl_804BF948, 7, 1);

        u8* pSnd = spInstance__13RPSndAudioMgr;
        if (*(u8*)(pSnd + 0x970) != 0) {
            u8* pName = (u8*)GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
                *(void**)(pSnd + 0x100), 0x57);
            if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
                goto skip;
            }
        }

        ((RPSndAudioMgrSlots*)pSnd)->V44((u8*)pSnd + 0x928, 0x57);
    }

skip:
    if (fn_802AB198(pObj, fn_802BAACC(lbl_804BF948, 7) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[5]);
}

// Extern Data
extern u8* spInstance__17RPSysProjectLocal;
extern u8* spInstance__13RPSndAudioMgr;
extern u8* lbl_804BF730;
extern f32 lbl_804C4A38;
extern f32 lbl_804C4A3C;
extern f32 lbl_804C4A44;

/**
 * @brief Initializes the golf shot state
 *
 * @param pObj Object
 */
// TODO(fork): 98.20% registers: the three constant FPRs load as f1/f2/f3 where retail uses f2/f1/f0 and
// `li r0, 5` lands after the stfs; only register allocation differs, the code is instruction-identical
// except offset++ in the state loop (s32, post-increment, which is what retail emits).
extern "C" void fn_802BC1B4(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AC0E4(*(u32*)(*(u8**)(lbl_804BF920 + 0x10) + 0xCC) == 0);
        fn_80290F98(lbl_804BF868, 0, 0);

        u8* pState = *(u8**)(lbl_804BF920 + 0x10);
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

        *(u8*)(lbl_804BF868 + 0x6C) = 1;
        *(u8*)(lbl_804BF868 + 0x88) = 1;
        fn_8028ED90();
        fn_802B51C4();

        ((RPGolWind8D0*)lbl_804BF8D0)->m344 = 1;
        u8* pMgr = lbl_804BF8D0;
        fn_8029E62C(*(u8**)(pMgr + 0x334), 0);
        ((RPGolWind8D0*)pMgr)->m33D = 1;
    }

    if (fn_802AB2F4(pObj) != 0) {
        fn_802A2620(lbl_804BF8D0);
        fn_802ABD50();
    }

    u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
    s32 flag = 0;
    if (*(u8*)(pCtx + 0x5C) == 0 || fn_802ABD38() != 0) {
        flag = 1;
    }

    if (fn_802AB198(pObj, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AC0E4(0);

        u8* pHandle = *(u8**)(spInstance__13RPSndAudioMgr + 0x924);
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                ((VtObj*)pHandle)->v4(5);
            }
        }
    }

    u8* pScene = *(u8**)(lbl_804BF890 + 0x6B4);
    s32 arg;
    if (*(s32*)(pScene + 0x98) != 0 && *(s32*)(pScene + 0x9C) / 4 > 0x3C) {
        arg = 0;
    } else {
        arg = *(u8*)(pScene + 0x5C);
    }

    if (fn_802AB198(pObj, arg, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[6]);
}

/**
 * @brief Updates the golf shot's distance state
 *
 * @param pObj Object
 */
extern "C" void fn_802BBEB4(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
        u8* pState = *(u8**)(lbl_804BF920 + 0x10);

        if (fn_80297124(pCtx) != 0) {
            *(f32*)(pState + 0xA4 + *(u32*)(pState + 0xCC) * 4) = lbl_804C4A38;
        } else if (fn_80297088(pCtx) == 0) {
            *(f32*)(pState + 0xA4 + *(u32*)(pState + 0xCC) * 4) = lbl_804C4A44;
        } else {
            struct Vec2 {
                f32 x;
                f32 z;
            } v;

            u8* pSelf = *(u8**)(*(u8**)(lbl_804BF890 + 0x6B4) + 0x4C);
            u8* pTarget = (u8*)fn_80292294(lbl_804BF868);
            v.z = *(f32*)(pSelf + 0x8) - *(f32*)(pTarget + 0x8);
            v.x = *(f32*)(pSelf + 0x0) - *(f32*)(pTarget + 0x0);

            f32 sq = v.x * v.x + v.z * v.z;
            f32 dist =
                sq <= lbl_804C4A3C ? lbl_804C4A3C : sq * nw4r::math::FrSqrt(sq);

            if (*(s32*)(spInstance__17RPSysProjectLocal + 8) != 1) {
                dist = (f32)(s32)dist;
            }

            *(f32*)(pState + 0xA4 + *(u32*)(pState + 0xCC) * 4) = dist;
        }
    }

    u8* pState2 = *(u8**)(lbl_804BF920 + 0x10);
    s32 same = lbl_804C4A38 ==
               *(f32*)(pState2 + 0xA4 + *(u32*)(pState2 + 0xCC) * 4);

    if (fn_802AB230(pObj, 0x2D, same) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802BB608(*(u8**)(lbl_804BF920 + 0x10));
        fn_802BBACC(*(u8**)(lbl_804BF920 + 0x10));
    }

    fn_802AB2F4(pObj);
    s32 arg = fn_802AB078(pObj);

    if (fn_802AB230(pObj, 0x78, arg) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802BABE8(lbl_804BF948, 9, 0);
    }

    s32 flag = 0;
    if (fn_802BAACC(lbl_804BF948, 9) == 0 ||
        fn_801F4FA8(*(u8**)(lbl_804BF730 + 0x6C), 9) == 0 ||
        fn_801F4FA8(*(u8**)(lbl_804BF730 + 0x6C), 0xB) == 0) {
        flag = 1;
    }

    if (fn_802AB198(pObj, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* pState = *(u8**)(lbl_804BF920 + 0x10);
        s32 index = *(s32*)(pState + 0xCC) + 1;
        *(s32*)(pState + 0xCC) = index;

        if (index >= 10) {
            fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[7]);
        } else {
            fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mStates[4]);
        }
    }
}

extern "C" void fn_801F5014(void* pObj, s32 arg1, s32 arg2, f32 value, s32 arg3);
extern "C" void fn_802BB458(void* pObj, f32 value);
extern f32 lbl_804C4A80;

/**
 * @brief Plays a golf sound unless the current BGM entry is already loaded
 *
 * @param pSnd Sound manager
 * @param id Sound label id
 */
static void PlayGolfSe(u8* pSnd, u32 id) {
    if (*(u8*)(pSnd + 0x970) != 0) {
        u8* pName = (u8*)GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
            *(void**)(pSnd + 0x100), id);
        if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
            return;
        }
    }

    ((RPSndAudioMgrSlots*)pSnd)->V44((u8*)pSnd + 0x928, id);
}

/**
 * @brief Updates the golf sound state
 *
 * @param pObj Object
 */
extern "C" void fn_802BCA94(void* pObj) {
    if (lbl_804C4A80 == *(f32*)((u8*)pObj + 0xE0)) {
        fn_801F5014(*(u8**)(lbl_804BF730 + 0x6C), 0, 0xA, lbl_804C4A80, 0);

        u8* pSnd = spInstance__13RPSndAudioMgr;
        PlayGolfSe(pSnd, 0x54);
        PlayGolfSe(pSnd, 0x80);
    } else {
        u8* pSnd = spInstance__13RPSndAudioMgr;
        RPGolWindSound* pState = ((RPGolWind948*)lbl_804BF948)->mpSound;

        PlayGolfSe(pSnd, 0x3E);

        if (*(s32*)((u8*)pObj + 0xEC) > 0) {
            pState->m78 = 1;
            PlayGolfSe(pSnd, 0x87);
        } else {
            pState->m78 = 0;
        }

        s32 result = fn_80297088(*(u8**)(lbl_804BF890 + 0x6B4));
        fn_802BB458(pState, *(f32*)((u8*)pObj + 0xE0));

        pState->m68 = result;
        pState->m80 = 0;
        pState->m7C = result != 0 ? 7 : 0;

        fn_802BABE8(lbl_804BF948, 9, 1);
    }
}

/**
 * @brief Updates the golf scene state
 *
 * @param pObj Object
 */
extern "C" void fn_802BCF28(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB144(pObj);
    }

    if (fn_802AB230(pObj, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8029F0A0(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 1, 0);
        fn_802BABE8(lbl_804BF948, 2, 0);

        RPGolWindCtx* pCtx = ((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx;
        RPGolWindGroup0C* pState = ((RPGolWindManager*)lbl_804BF920)->mpGroup0C;
        if (pCtx->m5C != 0) {
            fn_802977C8();
        }

        u32 index = pState->mE4;
        fn_8029D238(lbl_804BF8C4, pState->mF0[index], pState->m118[index]);

        fn_802937C8(lbl_804BF868);
        fn_802A0674(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 1, 1);
        fn_8028E2EC(lbl_804BF850, 0);

        // TODO(fork): R4/R13 kept: RPSndAudioMgr::startStream(0x6D) expands to this
        // block but scores 99.99% (one instruction off), so the expanded form stays.
        u8* pSnd = spInstance__13RPSndAudioMgr;
        u8* pHandle = *(u8**)(pSnd + 0x924);
        if (pHandle == NULL ||
            (pHandle != NULL ? *(u32*)(pHandle + 0x78) : 0xFFFFFFFF) != 0x6D) {
            if (*(u8*)(pSnd + 0x970) == 0) {
                u8* pCurrent = *(u8**)(pSnd + 0x924);
                if (pCurrent != NULL) {
                    ((RPSndAudioMgrSlots*)pCurrent)->V04(0);
                }

                *(u32*)(pSnd + 0x940) = OSGetTick();
                *(u32*)(pSnd + 0x944) = 0;
                ((RPSndAudioMgrSlots*)pSnd)->V44((u8*)pSnd + 0x924, 0x6D);
            }
        }
    }

    if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[6]);
}

/**
 * @brief Updates the golf sound and shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BD198(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8029F0A0(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802BABE8(lbl_804BF948, 2, 0);
        fn_802BABE8(lbl_804BF948, 0xC, 1);
        PlayGolfSe(spInstance__13RPSndAudioMgr, 0x8C);
    }

    if (fn_802AB230(pObj, 0x78, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802BABE8(lbl_804BF948, 0xC, 0);
    }

    s32 result = fn_802BAACC(lbl_804BF948, 0xC);
    if (fn_802AB198(pObj, result == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[10]);
}

/**
 * @brief Updates the golf shot distance and state
 *
 * @param pObj Object
 */
extern "C" void fn_802BD320(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* pSelf;
        RPGolWindGroup0C* pState = ((RPGolWindManager*)lbl_804BF920)->mpGroup0C;

        if (fn_80297124(*(u8**)(lbl_804BF890 + 0x6B4)) != 0) {
            pState->mE0 = lbl_804C4A80;
        } else {
            pSelf = *(u8**)(*(u8**)(lbl_804BF890 + 0x6B4) + 0x4C);
            u8* pTarget = (u8*)fn_80292294(lbl_804BF868);

            nw4r::math::VEC2 v;

            v.y = *(f32*)(pSelf + 0x8) - *(f32*)(pTarget + 0x8);
            v.x = *(f32*)(pSelf + 0x0) - *(f32*)(pTarget + 0x0);

            f32 sq = v.x * v.x + v.y * v.y;
            f32 dist = sq <= lbl_804C4A80 ? lbl_804C4A80 : sq * nw4r::math::FrSqrt(sq);

            pState->mE0 = dist;
        }

        if (lbl_804C4A80 == pState->mE0) {
            pState->mE4 += 1;
        } else {
            pState->mEC -= 1;
        }

        fn_802BCA94(((RPGolWindManager*)lbl_804BF920)->mpGroup0C);
    }

    fn_802AB2F4(pObj);
    s32 arg = fn_802AB078(pObj);

    if (fn_802AB230(pObj, 0x78, arg) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802BABE8(lbl_804BF948, 9, 0);
    }

    s32 flag = fn_802BAACC(lbl_804BF948, 9) == 0 ||
               fn_801F4FA8(*(u8**)(lbl_804BF730 + 0x6C), 0xA) == 0;

    if (fn_802AB198(pObj, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        RPGolWindGroup0C* pState = ((RPGolWindManager*)lbl_804BF920)->mpGroup0C;

        if (pState->mE4 >= 10) {
            fn_802AC2A0(&pState->mStates[9]);
        } else if (pState->mEC == 0) {
            fn_802AC2A0(&pState->mStates[8]);
        } else if (lbl_804C4A80 == pState->mE0) {
            fn_802AC2A0(&pState->mStates[4]);
        } else {
            fn_802AC2A0(&pState->mStates[5]);
        }
    }
}

/**
 * @brief Resets a golf object's shot state and forwards it to the scene
 *
 * @param pObj Object
 */
// TODO(fork): 99.84% registers: only the post-loop base pointer's register differs (r28 vs retail r30); instruction-identical otherwise.
extern "C" void fn_802BDC00(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* p = *(u8**)(lbl_804BF920 + 0xC);

// BEGIN LOOP
        s32 i = 0;
        u8* pTable = lbl_804BF8C4;
        u8* pValue = p + 0x118;
        u8* pEntry = p + 0xF0;
        for (; i < 10; i++) {
            fn_8029D2C4(pTable, i + 1, pEntry, pValue);
            pValue += 4;
            pEntry += 4;
        }
// END LOOP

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

extern "C" void fn_802B51B0();

/**
 * @brief Updates the golf shot state and plays its result sound
 *
 * @param pObj Object
 */
// TODO(fork): 99.88% registers: only the flag's register differs (r29 vs retail r30); instruction-identical otherwise.
extern "C" void fn_802BD56C(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AC0E4(*(s32*)(*(u8**)(lbl_804BF920 + 0xC) + 0xE4) == 0 &&
                    *(s32*)(*(u8**)(lbl_804BF920 + 0xC) + 0xEC) == 5);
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

    u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
    s32 flag = 0;
    if (*(u8*)(pCtx + 0x5C) == 0 || fn_802ABD38() != 0) {
        flag = 1;
    }

    if (fn_802AB198(pObj, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AC0E4(0);

        u8* pHandle = *(u8**)(spInstance__13RPSndAudioMgr + 0x924);
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                ((VtObj*)pHandle)->v4(5);
            }
        }
    }

    u8* pScene = *(u8**)(lbl_804BF890 + 0x6B4);
    s32 arg;
    if (*(s32*)(pScene + 0x98) != 0 && *(s32*)(pScene + 0x9C) / 4 > 0x3C) {
        arg = 0;
    } else {
        arg = *(u8*)(pScene + 0x5C);
    }

    if (fn_802AB198(pObj, arg, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[7]);
}

/**
 * @brief Updates the golf shot state and plays its result sound
 *
 * @param pObj Object
 */
// TODO(fork): 97.02% registers: instruction-identical except register allocation in the third block and one cntlzw/srwi schedule swap (same residue as template fn_802BC45C).
extern "C" void fn_802BD758(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB144(pObj);
    }

    if (fn_802AB230(pObj, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8029F0A0(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
        fn_802BABE8(lbl_804BF948, 2, 0);

        u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
        u8* pState = *(u8**)(lbl_804BF920 + 0xC);
        if (*(u8*)(pCtx + 0x5C) != 0) {
            fn_802977C8();
        }

        u32 index = *(u32*)(pState + 0xE4);
        fn_8029D238(lbl_804BF8C4, *(u32*)(pState + 0xF0 + index * 4),
                    *(u32*)(pState + 0x118 + index * 4));

        fn_802937C8(lbl_804BF868);
        fn_802A0674(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 1);
        fn_8028E2EC(lbl_804BF850, 0);

        u8* pSnd = spInstance__13RPSndAudioMgr;
        u8* pHandle = *(u8**)(pSnd + 0x924);
        if (pHandle == NULL ||
            (pHandle != NULL ? *(u32*)(pHandle + 0x78) : 0xFFFFFFFF) != 0x6D) {
            if (*(u8*)(pSnd + 0x970) == 0) {
                u8* pCurrent = *(u8**)(pSnd + 0x924);
                if (pCurrent != NULL) {
                    ((RPSndAudioMgrSlots*)pCurrent)->V04(0);
                }

                *(u32*)(pSnd + 0x940) = OSGetTick();
                *(u32*)(pSnd + 0x944) = 0;
                ((RPSndAudioMgrSlots*)pSnd)->V44((u8*)pSnd + 0x924, 0x6D);
            }
        }
    }

    if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* pState = *(u8**)(lbl_804BF920 + 0xC);
        s32 index = *(s32*)(pState + 0xE4) + 1;
        ((RPGolWind948*)lbl_804BF948)->mpSound->m70 = index;
        fn_802BABE8(lbl_804BF948, 7, 1);

        u8* pSnd = spInstance__13RPSndAudioMgr;
        if (*(u8*)(pSnd + 0x970) != 0) {
            u8* pName = (u8*)GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
                *(void**)(pSnd + 0x100), 0x57);
            if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
                goto skip;
            }
        }

        ((RPSndAudioMgrSlots*)pSnd)->V44((u8*)pSnd + 0x928, 0x57);
    }

skip:
    if (fn_802AB198(pObj, fn_802BAACC(lbl_804BF948, 7) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mStates[6]);
}
