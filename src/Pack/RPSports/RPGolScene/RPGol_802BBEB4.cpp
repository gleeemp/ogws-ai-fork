#include <Pack/types_pack.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>

extern u8* spInstance__17RPSysProjectLocal;
extern u8* spInstance__13RPSndAudioMgr;

// Extern Functions
extern "C" void fn_802AB30C(void* pObj);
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
extern "C" void fn_802977C8(void* pCtx);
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

/**
 * @brief Updates the golf scene's shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BC6FC(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB230(pObj, 10, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB114(pObj, 0x6C);
    }

    if (fn_802AB198(pObj, fn_802AB0E4(pObj) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mState5);
}

/**
 * @brief Updates the golf scene's shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BD9F8(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB230(pObj, 10, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB114(pObj, 0x6D);
    }

    if (fn_802AB198(pObj, fn_802AB0E4(pObj) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mState6);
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
    fn_802AB30C(pObj);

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
                fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mState3);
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
    fn_802AB30C(pObj);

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
                fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mState3);
            }
        }
    }
}

/**
 * @brief Updates the golf object at 0x10
 */
extern "C" void fn_802BC7A0(void* pObj) {
    fn_802AB30C(pObj);
    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mState3);
}

/**
 * @brief Updates the golf object at 0xC
 */
extern "C" void fn_802BDA9C(void* pObj) {
    fn_802AB30C(pObj);
    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mState3);
}

//! Loads the ten hole numbers and pars of the second state group
static inline void LoadHoles10() {
    RPGolWind10* p = ((RPGolWindManager*)lbl_804BF920)->mpGroup10;
    u8* pMode = lbl_804BF8C4;
    for (s32 i = 0; i < 10; i++) {
        fn_8029D2C4(pMode, i + 1, &p->mD8[i], &p->m100[i]);
    }
}

//! Starts the current hole of the second state group
static inline void SetFirstHole10() {
    RPGolWind10* pBase = ((RPGolWindManager*)lbl_804BF920)->mpGroup10;
    RPGolWindCtx* pCtx = ((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx;
    if (pCtx->m5C != 0) {
        fn_802977C8(pCtx);
    }

    u32 index = pBase->mIndex;
    fn_8029D238(lbl_804BF8C4, pBase->mD8[index], pBase->m100[index]);
}

/**
 * @brief Resets the shot state and forwards it to the scene
 *
 * @param pObj Object
 */
extern "C" void fn_802BC904(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        LoadHoles10();
        RPGolWind10* pState = ((RPGolWindManager*)lbl_804BF920)->mpGroup10;
        f32 zero = -99999.0f;
        for (s32 i = 0; i < 10; i++) {
            pState->mEntries[i] = zero;
        }
        pState->mIndex = 0;
        pState->mD0 = 0;
        pState->mD4 = 0;

        SetFirstHole10();
        fn_802937C8(lbl_804BF868);
        fn_802A0674(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
        fn_8028E2EC(lbl_804BF850, 0);
    }

    switch (((RPGolWindMode*)lbl_804BF8C4)->m94) {
    case 4:
        fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mState1);
        break;
    case 7:
        fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mState2);
        break;
    }
}

extern "C" void fn_802AB0D8(void* pObj);
extern "C" s32 fn_802AB0A8(void* pObj);
extern "C" void* fn_801F9390(void* pMgr, s32 index);
extern "C" u8 fn_801F7FE4(void* pEntry);
extern "C" void fn_802AAF88(void* pObj, s32 arg1, s32 arg2, s32 arg3);
extern u8* lbl_804BF740;

/**
 * @brief Updates the golf scene's score state
 *
 * @param pObj Object
 */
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
        s32 total;
        RPGolWindGroup0C* pState = ((RPGolWindManager*)lbl_804BF920)->mpGroup0C;

        s32 score = pState->mE4 * 0x5A + pState->mEC * 0xA;
        s32 range = 0x32 - (((RPGolWind8D0*)lbl_804BF8D0)->m348 << 2);
        total = score + (range < 0 ? 0 : range);

        if (total < 0) {
            total = 0;
        } else if (total > 0x3E8) {
            total = 0x3E8;
        }

        s32 arg = pState->GetE4();
        s32 playerIndex = ((RPGolPlayerManager*)lbl_804BF8D0)->mpCurrentPlayer -
                          ((RPGolPlayerManager*)lbl_804BF8D0)->mPlayers;
        bool isMedal = fn_801F7FE4(fn_801F9390(lbl_804BF740, playerIndex)) == 4;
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

/**
 * @brief Updates the golf scene state
 *
 * @param pObj Object
 */
extern "C" void fn_802BD0F8(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8029F0A0(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802BABE8(lbl_804BF948, 2, 0);
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mState10);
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
extern "C" bool fn_802BAACC(void* pObj, s32 arg1);
extern "C" s32 fn_801F4FA8(void* pObj, u32 index);
extern "C" void fn_802AC0E4(s32 arg);
extern "C" void fn_80290F98(void* pObj, s32 arg1, s32 arg2);
extern "C" f32 fn_802BB8E4(void* pObj, s32 arg1);
extern "C" void* fn_8028ED90();
extern "C" void fn_802B51C4(void* pCamera);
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

// TODO(fork): 97.02% registers: register allocation in the third block and a schedule swap leave the
// function instruction-identical to retail except for those register choices.
/**
 * @brief Updates the golf shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BC45C(void* pObj) {
    fn_802AB30C(pObj);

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
            fn_802977C8(pCtx);
        }

        u32 index = *(u32*)(pState + 0xCC);
        fn_8029D238(lbl_804BF8C4, *(u32*)(pState + 0xD8 + index * 4),
                    *(u32*)(pState + 0x100 + index * 4));

        fn_802937C8(lbl_804BF868);
        fn_802A0674(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
        fn_8028E2EC(lbl_804BF850, 0);

        RPSndAudioMgr::instance()->startStreamUnsigned(0x6C);
    }

    if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* pState = *(u8**)(lbl_804BF920 + 0x10);
        s32 index = *(s32*)(pState + 0xCC) + 1;
        RPGolWind948* pWind = (RPGolWind948*)lbl_804BF948;
        pWind->mpSound->m70 = index;
        fn_802BABE8(pWind, 7, 1);

        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x57);
    }

    bool playing = fn_802BAACC(lbl_804BF948, 7);
    if (fn_802AB198(pObj, !playing, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mState5);
}

// Extern Data
extern u8* spInstance__17RPSysProjectLocal;
extern u8* spInstance__13RPSndAudioMgr;
extern u8* lbl_804BF730;

/**
 * @brief Initializes the golf shot state
 *
 * @param pObj Object
 */
// TODO(fork): 98.74% registers: only a li 4, 0 / lfs schedule swap and the flag's register (r29 vs retail
// r30) differ; the constants are literals and the code is otherwise instruction-identical.
extern "C" void fn_802BC1B4(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AC0E4(*(u32*)(*(u8**)(lbl_804BF920 + 0x10) + 0xCC) == 0);
        fn_80290F98(lbl_804BF868, 0, 0);

        u8* pState = *(u8**)(lbl_804BF920 + 0x10);
        fn_802BABE8(lbl_804BF948, 2, 1);

        RPGolWindSound* pSound = ((RPGolWind948*)lbl_804BF948)->mpSound;
        pSound->m34 = 1;
        pSound->m38 = 0;
        pSound->m50 = fn_802BB8E4(pState, 0);

        s32 offset = 0;
        for (s32 i = 0; i < 5; i++) {
            f32 value = *(f32*)(pState + 0xA4);
            s32 state;

            if (-99999.0f == value) {
                state = 0;
            } else if (9999.0f == value) {
                state = 2;
            } else if (-9999.0f == value) {
                state = 4;
            } else {
                state = 3;
            }
            pSound->mStates[offset++] = state;

            value = *(f32*)(pState + 0xA8);
            if (-99999.0f == value) {
                state = 0;
            } else if (9999.0f == value) {
                state = 2;
            } else if (-9999.0f == value) {
                state = 4;
            } else {
                state = 3;
            }
            pSound->mStates[offset++] = state;

            pState += 8;
        }

        *(u8*)(lbl_804BF868 + 0x6C) = 1;
        *(u8*)(lbl_804BF868 + 0x88) = 1;
        fn_802B51C4(fn_8028ED90());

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

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mState6);
}

// TODO(fork): 99.64% registers: the float temp for the 0.0f clamp sits in f3
// where retail uses f2, and one global load uses r3/r4 swapped.
/**
 * @brief Updates the golf shot's distance state
 *
 * @param pObj Object
 */
extern "C" void fn_802BBEB4(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        RPGolWindCtx* pCtx = ((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx;
        RPGolWind10* pState = ((RPGolWindManager*)lbl_804BF920)->mpGroup10;

        if (fn_80297124(pCtx) != 0) {
            pState->mEntries[pState->mIndex] = -9999.0f;
        } else if (fn_80297088(pCtx) == 0) {
            pState->mEntries[pState->mIndex] = 9999.0f;
        } else {
            struct Vec2 {
                f32 x;
                f32 z;
            } v;

            RPGolWindVec3* pSelf =
                ((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx->mpUnk4C;
            RPGolWindVec3* pTarget = (RPGolWindVec3*)fn_80292294(lbl_804BF868);
            v.z = pSelf->z - pTarget->z;
            v.x = pSelf->x - pTarget->x;

            f32 sq = v.x * v.x + v.z * v.z;
            f32 dist =
                sq <= 0.0f ? 0.0f : sq * nw4r::math::FrSqrt(sq);

            if (*(s32*)(spInstance__17RPSysProjectLocal + 8) != 1) {
                dist = (f32)(s32)dist;
            }

            pState->mEntries[pState->mIndex] = dist;
        }
    }

    RPGolWind10* pState2 = ((RPGolWindManager*)lbl_804BF920)->mpGroup10;
    s32 same = -9999.0f == pState2->mEntries[pState2->mIndex];

    if (fn_802AB230(pObj, 0x2D, same) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802BB608(((RPGolWindManager*)lbl_804BF920)->mpGroup10);
        fn_802BBACC(((RPGolWindManager*)lbl_804BF920)->mpGroup10);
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
               fn_801F4FA8(*(u8**)(lbl_804BF730 + 0x6C), 9) == 0 ||
               fn_801F4FA8(*(u8**)(lbl_804BF730 + 0x6C), 0xB) == 0;

    if (fn_802AB198(pObj, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        RPGolWind10* pState = ((RPGolWindManager*)lbl_804BF920)->mpGroup10;
        s32 index = pState->mIndex + 1;
        pState->mIndex = index;

        if (index >= 10) {
            fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mState7);
        } else {
            fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup10->mState4);
        }
    }
}

extern "C" void fn_801F5014(void* pObj, s32 arg1, s32 arg2, f32 value1, f32 value2, s32 arg3);
extern "C" void fn_802BB458(void* pObj, f32 value);

// TODO(fork): registers: retail copies the zero stored in m80 into the m7C
// select, ours loads it again.
/**
 * @brief Updates the golf sound state
 *
 * @param pObj Object
 */
extern "C" void fn_802BCA94(RPGolWindGroup0C* pObj) {
    if (0.0f == pObj->mE0) {
        fn_801F5014(*(u8**)(lbl_804BF730 + 0x6C), 0, 0xA, 0.0f,
                    0.0f, 0);

        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x54);
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x80);
    } else {
        RPGolWindSound* pState = ((RPGolWind948*)lbl_804BF948)->mpSound;

        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x3E);

        if (pObj->mEC > 0) {
            pState->m78 = 1;
            RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x87);
        } else {
            pState->m78 = 0;
        }

        s32 result = fn_80297088(*(u8**)(lbl_804BF890 + 0x6B4));
        fn_802BB458(pState, pObj->mE0);

        pState->m68 = result;
        pState->m80 = 0;
        s32 state = 7;
        if (result != 0) {
            state = 0;
        }
        pState->m7C = state;

        fn_802BABE8(lbl_804BF948, 9, 1);
    }
}

/**
 * @brief Updates the golf scene state
 *
 * @param pObj Object
 */
extern "C" void fn_802BCF28(void* pObj) {
    fn_802AB30C(pObj);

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
            fn_802977C8(pCtx);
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

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mState6);
}

/**
 * @brief Updates the golf sound and shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BD198(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8029F0A0(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802BABE8(lbl_804BF948, 2, 0);
        fn_802BABE8(lbl_804BF948, 0xC, 1);
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x8C);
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

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mState10);
}

/**
 * @brief Updates the golf shot distance and state
 *
 * @param pObj Object
 */
extern "C" void fn_802BD320(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* pSelf;
        RPGolWindGroup0C* pState = ((RPGolWindManager*)lbl_804BF920)->mpGroup0C;

        if (fn_80297124(*(u8**)(lbl_804BF890 + 0x6B4)) != 0) {
            pState->mE0 = 0.0f;
        } else {
            pSelf = *(u8**)(*(u8**)(lbl_804BF890 + 0x6B4) + 0x4C);
            u8* pTarget = (u8*)fn_80292294(lbl_804BF868);

            nw4r::math::VEC2 v;

            v.y = *(f32*)(pSelf + 0x8) - *(f32*)(pTarget + 0x8);
            v.x = *(f32*)(pSelf + 0x0) - *(f32*)(pTarget + 0x0);

            f32 sq = v.x * v.x + v.y * v.y;
            f32 dist = sq <= 0.0f ? 0.0f : sq * nw4r::math::FrSqrt(sq);

            pState->mE0 = dist;
        }

        if (0.0f == pState->mE0) {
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
            fn_802AC2A0(&pState->mState9);
        } else if (pState->mEC == 0) {
            fn_802AC2A0(&pState->mState8);
        } else if (0.0f == pState->mE0) {
            fn_802AC2A0(&pState->mState4);
        } else {
            fn_802AC2A0(&pState->mState5);
        }
    }
}

//! Loads the ten hole numbers and pars of the first state group
static inline void LoadHoles0C() {
    RPGolWindGroup0C* p = ((RPGolWindManager*)lbl_804BF920)->mpGroup0C;
    u8* pMode = lbl_804BF8C4;
    for (s32 i = 0; i < 10; i++) {
        fn_8029D2C4(pMode, i + 1, &p->mF0[i], &p->m118[i]);
    }
}

//! Starts the current hole of the first state group
static inline void SetFirstHole0C() {
    RPGolWindGroup0C* pBase = ((RPGolWindManager*)lbl_804BF920)->mpGroup0C;
    RPGolWindCtx* pCtx = ((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx;
    if (pCtx->m5C != 0) {
        fn_802977C8(pCtx);
    }

    u32 index = pBase->mE4;
    fn_8029D238(lbl_804BF8C4, pBase->mF0[index], pBase->m118[index]);
}

/**
 * @brief Resets a golf object's shot state and forwards it to the scene
 *
 * @param pObj Object
 */
extern "C" void fn_802BDC00(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        LoadHoles0C();
        RPGolWindGroup0C* pState = ((RPGolWindManager*)lbl_804BF920)->mpGroup0C;
        pState->mE0 = 0.0f;
        pState->mE4 = 0;
        pState->mE8 = 0;
        pState->mEC = 5;

        SetFirstHole0C();
        fn_802937C8(lbl_804BF868);
        fn_802A0674(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 1);
        fn_8028E2EC(lbl_804BF850, 0);
    }

    switch (((RPGolWindMode*)lbl_804BF8C4)->m94) {
    case 3:
        fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mState1);
        break;
    case 6:
        fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mState2);
        break;
    }
}

extern "C" void fn_802B51B0();

//! Whether the ball rests or its wait is over
static inline s32 IsBallReady() {
    s32 ready = 0;
    if (((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx->m5C == 0 || fn_802ABD38() != 0) {
        ready = 1;
    }
    return ready;
}

/**
 * @brief Updates the golf shot state and plays its result sound
 *
 * @param pObj Object
 */
extern "C" void fn_802BD56C(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AC0E4(((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mE4 == 0 &&
                    ((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mEC == 5);
        fn_80290F98(lbl_804BF868, 0, 0);

        fn_802BCCE0(((RPGolWindManager*)lbl_804BF920)->mpGroup0C);

        ((RPGolWind868*)lbl_804BF868)->m6C = 1;
        ((RPGolWind868*)lbl_804BF868)->m88 = 1;
        fn_8028ED90();
        fn_802B51B0();

        ((RPGolWind8D0*)lbl_804BF8D0)->mp334->m36 = 1;
        ((RPGolWind8D0*)lbl_804BF8D0)->m344 = 1;
        RPGolWind8D0* pMgr = (RPGolWind8D0*)lbl_804BF8D0;
        fn_8029E62C(pMgr->mp334, 0);
        pMgr->m33D = 1;
    }

    if (fn_802AB2F4(pObj) != 0) {
        fn_802A2620(lbl_804BF8D0);
        fn_802ABD50();
    }

    if (fn_802AB198(pObj, IsBallReady(), 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AC0E4(0);

        RPSndAudioMgr::instance()->stopStream(5);
    }

    RPGolWindCtx* pScene = ((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx;
    s32 arg;
    if (pScene->m98 != 0 && pScene->m9C / 4 > 0x3C) {
        arg = 0;
    } else {
        arg = pScene->m5C;
    }

    if (fn_802AB198(pObj, arg, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mState7);
}

/**
 * @brief Updates the golf shot state and plays its result sound
 *
 * @param pObj Object
 */
extern "C" void fn_802BD758(void* pObj) {
    fn_802AB30C(pObj);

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
            fn_802977C8(pCtx);
        }

        u32 index = *(u32*)(pState + 0xE4);
        fn_8029D238(lbl_804BF8C4, *(u32*)(pState + 0xF0 + index * 4),
                    *(u32*)(pState + 0x118 + index * 4));

        fn_802937C8(lbl_804BF868);
        fn_802A0674(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 1);
        fn_8028E2EC(lbl_804BF850, 0);

        RPSndAudioMgr::instance()->startStreamUnsigned(0x6D);
    }

    if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* pState = *(u8**)(lbl_804BF920 + 0xC);
        s32 index = *(s32*)(pState + 0xE4) + 1;
        RPGolWind948* pWind = (RPGolWind948*)lbl_804BF948;
        pWind->mpSound->m70 = index;
        fn_802BABE8(pWind, 7, 1);

        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x57);
    }

    bool playing = fn_802BAACC(lbl_804BF948, 7);
    if (fn_802AB198(pObj, !playing, 0) != 0) {
        return;
    }

    fn_802AC2A0(&((RPGolWindManager*)lbl_804BF920)->mpGroup0C->mState6);
}
