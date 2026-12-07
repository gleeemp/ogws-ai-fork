#include <Pack/types_pack.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <revolution/MTX/mtxtypes.h>

// Extern Functions
extern "C" void fn_802AB30C(void* pThis);
extern "C" void fn_802AC2A0(void* pObj);
extern "C" f32 fn_8020634C(f32 value);

// Extern Data
extern "C" u8* lbl_804BF920;
extern "C" f32 lbl_804C4A18;
extern "C" f32 lbl_804C4A24;
extern "C" f32 lbl_804C4A28;
extern "C" f32 lbl_804C4A1C;
extern "C" f32 lbl_804C4A20;
extern "C" f64 lbl_804C4A30;

/**
 * @brief Tests whether the current entry's value is valid
 *
 * @param pThis Object
 * @return Whether the value is not the invalid sentinel
 */
extern "C" int fn_802B9624(RPGolWindField* pThis) {
    s32 value = pThis->mEntries[pThis->mIndex];
    return value != -0x270F;
}

/**
 * @brief Sets one entry's flag and records it as current
 *
 * @param pThis Object
 * @param index Entry index
 * @param enabled Entry flag
 */
extern "C" void fn_802BABE8(RPGolWind948* pThis, s32 index, s32 enabled) {
    pThis->mEntries[index].m4 = enabled;
    if (enabled != 0) {
        pThis->mEntries[index].m5 = 1;
        pThis->mC0 = index;
    }
}

/**
 * @brief Updates the golf field manager's wind
 */
extern "C" void fn_802BA3E0(void* pThis) {
    fn_802AB30C(pThis);
    fn_802AC2A0(((RPGolWindManager*)lbl_804BF920)->mpField->unk40);
}

/**
 * @brief Frees a block and returns it
 *
 * @param pBlock Block to free
 * @param freeFlag Whether to free the block
 * @return The block
 */
extern "C" void* fn_802BB350(void* pBlock, s32 freeFlag) {
    if (pBlock != NULL && freeFlag > 0) {
        ::operator delete(pBlock);
    }

    return pBlock;
}

extern "C" RPGolWind948* lbl_804BF948;

/**
 * @brief Destroys the global wind instance
 */
extern "C" void fn_802BB390() {
    delete lbl_804BF948;
    lbl_804BF948 = NULL;
}

/**
 * @brief Sets the wind strength and returns it in the game's units
 *
 * @param pThis Object
 * @param value Wind strength
 * @return The wind value in the game's units, or the invalid sentinel
 */
extern "C" s32 fn_802BB458(RPGolWindParams* pThis, f32 value) {
    pThis->m54 = value;
    if (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion() ==
        RPSysProjectLocal::ERegion_NTSC_U) {
        f32 scaled = (f32)(f64)value;
        return (s32)(lbl_804C4A1C *
                     (lbl_804C4A20 + fn_8020634C(lbl_804C4A18 * scaled)));
    }

    return -0x270F;
}

/**
 * @brief Gets the wind strength for the current project mode
 *
 * @param pThis Object
 * @return Wind strength
 */
extern "C" f32 fn_802BB4BC(RPGolWindParams* pThis) {
    switch (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion()) {
    case RPSysProjectLocal::ERegion_NTSC_J:
        return pThis->m50;
    case RPSysProjectLocal::ERegion_NTSC_U:
        return fn_8020634C(pThis->m50);
    case RPSysProjectLocal::ERegion_PAL:
        return pThis->m50;
    default:
        return lbl_804C4A24;
    }
}

/**
 * @brief Gets the scaled wind strength for the current project mode
 *
 * @param pThis Object
 * @return Scaled wind strength
 */
extern "C" f32 fn_802BB508(RPGolWindParams* pThis) {
    if (pThis->m68 == 0) {
        f32 v = pThis->m54;
        return lbl_804C4A28 * v;
    }

    switch (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion()) {
    case RPSysProjectLocal::ERegion_NTSC_J: {
        f32 v = pThis->m54;
        return lbl_804C4A18 * v;
    }
    case RPSysProjectLocal::ERegion_NTSC_U: {
        f32 v = pThis->m54;
        return fn_8020634C(lbl_804C4A18 * v);
    }
    case RPSysProjectLocal::ERegion_PAL: {
        f32 v = pThis->m54;
        return lbl_804C4A18 * v;
    }
    default:
        return lbl_804C4A24;
    }
}

/**
 * @brief Gets the wind angle for the current project mode
 *
 * @param pThis Object
 * @return Wind angle
 */
extern "C" f32 fn_802BB588(RPGolWindParams* pThis) {
    switch (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion()) {
    case RPSysProjectLocal::ERegion_NTSC_J:
        return pThis->m4C;
    case RPSysProjectLocal::ERegion_NTSC_U:
        return (f32)((s32)pThis->m4C * 2);
    case RPSysProjectLocal::ERegion_PAL:
        return pThis->m4C;
    default:
        return lbl_804C4A24;
    }
}

extern "C" s32 fn_802ABD24(u8* pThis);
extern "C" void fn_80290C30(void* pArg);
extern "C" void fn_80290BAC(void* pArg);
extern "C" u8* lbl_804BF868;
extern "C" u8* lbl_804BF8D0;
extern "C" f32 lbl_804C49E0;
extern "C" f32 lbl_804C49E4;
extern "C" f64 lbl_804C49B8;
extern "C" f32 lbl_804C49E8;

extern "C" void fn_80290C48(void* pArg, u32 index);

/**
 * @brief Resets every wind entry and clears the current one
 *
 * @param pThis Object
 */
extern "C" void fn_802BAED0(RPGolWind948* pThis) {
    for (int i = 0; i < 0xE; i++) {
        pThis->mEntries[i].mpObj->V2();
        pThis->mEntries[i].m5 = 0;
        pThis->mEntries[i].m4 = 0;
        pThis->mEntries[i].m8 = 0;
    }

    pThis->mC0 = -1;
}

extern "C" s32 fn_802AB230(u8* pThis, s32 arg1, s32 arg2);
extern "C" s32 fn_802AB2D4(u8* pThis);
extern "C" s32 fn_802AB2B8(u8* pThis);
extern "C" void fn_802AB114(u8* pThis, s32 arg1);
extern "C" s32 fn_802AB0E4(u8* pThis);
extern "C" s32 fn_802AB198(u8* pThis, s32 arg1, s32 arg2);

/**
 * @brief Updates the wind state and notifies the field manager
 *
 * @param pThis Object
 */
extern "C" void fn_802BA33C(u8* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB230(pThis, 0xA, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802AB114(pThis, 0x6E);
    }

    if (fn_802AB198(pThis, fn_802AB0E4(pThis) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(((RPGolWindManager*)lbl_804BF920)->mpField->unk54);
}

extern "C" void fn_8028E2EC(void* pArg, s32 arg1);
extern "C" void fn_802B9688(u8* pThis);
extern "C" u8* lbl_804BF850;
extern "C" u8* lbl_804BF8C4;


// Extern Functions
extern "C" void fn_802BDEEC(void* pObj);
extern "C" void fn_801C4034(u32 arg1, const char* pStr, u32 value);
extern "C" s32 fn_802ABD24(u8* pThis);
extern "C" void fn_80290C30(void* pArg);

// Extern Data
extern "C" u8 lbl_803C8460[];
extern "C" u32 lbl_804BF6E8;
extern "C" u8 lbl_8038F020[];
extern "C" u8* lbl_804BF868;
extern "C" u8* lbl_804BF8D0;
extern "C" f32 lbl_804C49E8;

extern "C" void* fn_802B8F50(RPGolWindStubObj* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (&pObj->m64 != NULL) {
            pObj->m64.RPGolWindStubMember::~RPGolWindStubMember();
        }
        if (&pObj->m14 != NULL) {
            pObj->m14.RPGolWindStubMember::~RPGolWindStubMember();
        }
        ((RPGolWindStubMember*)pObj)->RPGolWindStubMember::~RPGolWindStubMember();
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" s32 fn_802ABD24(u8* pThis);
extern "C" void fn_80290C30(void* pArg);
extern "C" u8* lbl_804BF868;
extern "C" u8* lbl_804BF8D0;
extern "C" f32 lbl_804C49E8;

extern "C" void fn_802B8FDC(RPGolWindField* pThis) {
    RPGolWindSound* pSound = lbl_804BF948->mpSound;

    if (fn_802ABD24((u8*)pThis)) {
        s32 timer = pThis->m128;

        if (timer > 0) {
            bool isDiff = lbl_804C49E8 != ((RPGolWind8D0*)lbl_804BF8D0)->mp334->m74;
            if (!isDiff) {
                pThis->m128 = timer - 1;

                if (timer == 0x5A) {
                    pThis->m12C = 1;
                    pSound->mBC = 1;
                }

                if (pThis->m128 <= 0x5A) {
                    fn_80290C30(lbl_804BF868);
                }
            } else {
                if (pThis->m12C != 0) {
                    pThis->m128 = timer - 1;
                } else {
                    pThis->m128 = 0x6E;
                }
            }
            return;
        }
    }

    pSound->mBC = 0;
}

extern "C" void fn_801C4034(u32 arg1, const char* pStr, u32 value);
extern "C" u8 lbl_8038F020[];

extern "C" void fn_802BAF54(RPGolWind948* pThis, u32 arg1, u32 arg2, s32 arg3) {
    fn_801C4034(arg1, (const char*)lbl_8038F020, pThis->mB[0]);
    fn_801C4034(arg2, (const char*)(lbl_8038F020 + 9), pThis->mB[1]);
    fn_801C4034(arg1, (const char*)(lbl_8038F020 + 0x20), pThis->mB[2]);

    for (int i = 0; i < 0xE; i++) {
        if (i == 0xB) {
            pThis->mEntries[i].mpObj->V1(pThis->mB[2], arg3);
        } else if (i == 0 || i == 1) {
            pThis->mEntries[i].mpObj->V1(pThis->mB[1], arg3);
        } else {
            pThis->mEntries[i].mpObj->V1(pThis->mB[0], arg3);
        }
    }
}


extern "C" void fn_802BDEEC(void* pObj);

extern "C" void fn_802BAC0C(RPGolWind948* pThis, u32 arg1, s32 arg2) {
    RPGolWindEntry* pEntry;
    if (arg1 == pThis->m4 && arg2 == 5) {
        pEntry = pThis->mEntries;
        for (int i = 0; i < 0xE; i++, pEntry++) {
            if (pEntry->m5 != 0 && pEntry->m8 != 0) {
                pEntry->mpObj->V4();
                pEntry->mpObj->V5();
            }
        }
    }

    if (arg1 == pThis->m6 && arg2 == 5) {
        pEntry = pThis->mEntries;
        for (int i = 0; i < 0xE; i++) {
            if (pEntry->m5 != 0 && pEntry->m8 != 0) {
                pEntry->mpObj->V6();
            }
            pEntry++;
        }
    }

    if (arg1 == pThis->m6 && arg2 == 5) {
        void* pSub = pThis->mEntries[2].mpObj;
        if (pThis->mEntries[2].m5 != 0 && pThis->mEntries[2].m8 != 0) {
            fn_802BDEEC(pSub);
        }
    }
}

extern "C" u8 lbl_803C8460[];
extern "C" u32 lbl_804BF6E8;
extern "C" RPGolWind948* lbl_804BF948;

extern "C" void fn_802BB3D4() {
    RPGolWind948* pThis = (RPGolWind948*)::operator new(0xCC);

    if (pThis != NULL) {
        *(void**)pThis = lbl_803C8460;

        RPGolWindSound* pSub = (RPGolWindSound*)::operator new(0xD0);
        if (pSub != NULL) {
            pSub->mBC = 0;
            pSub->mC0 = 1;
            pSub->mC4 = 1;
            pSub->mC5 = 0;
            pSub->mC8 = 0;
            pSub->mCC = 1;
        }

        pThis->mpSound = pSub;
        lbl_804BF6E8 = 1;
    }

    lbl_804BF948 = pThis;
}

extern "C" RPGolWindMatrix fn_802BDD70(void* pSrc);
extern "C" f32 lbl_804C4A08;
extern "C" f32 lbl_804C4A0C;

extern "C" s32 fn_802BA7D4(RPGolWind948* pThis) {
    RPGolWindMatrix m = fn_802BDD70(pThis->mEntries[2].mpObj);
    return (s32)(m.m[5] * lbl_804C4A08);
}

// TODO(fork): 95.65% scheduling: retail schedules the r31 save after the
// argument load of the first call.
extern "C" s32 fn_802BA878(RPGolWind948* pThis) {
    RPGolWindMatrix m = fn_802BDD70(pThis->mEntries[2].mpObj);
    s32 value = (s32)(m.m[0] * lbl_804C4A0C);
    if (value <= 0) {
        value = 1;
    }
    return value;
}

extern "C" f32 lbl_804C4A10;
extern "C" f32 lbl_804C4A14;

extern "C" RPGolWindVec2 fn_802BA930(RPGolWind948* pThis) {
    if (pThis->mEntries[2].m8 == 0) {
        RPGolWindVec2 v;
        v.x = lbl_804C4A10;
        v.y = lbl_804C4A14;
        return v;
    }

    RPGolWindMatrix m = fn_802BDD70(pThis->mEntries[2].mpObj);
    return RPGolWindVec2(m.m[3], m.m[7]);
}

extern "C" RPGolWindMatrix fn_802BDE24(void* pBase, s32 index);

extern "C" RPGolWindVec2 fn_802BA9F8(RPGolWind948* pThis) {
    if (pThis->mEntries[2].m8 == 0) {
        RPGolWindVec2 v;
        v.x = lbl_804C4A10;
        v.y = lbl_804C4A14;
        return v;
    }

    RPGolWindMatrix m = fn_802BDE24(pThis->mEntries[2].mpObj, pThis->mpSound->m40);
    return RPGolWindVec2(m.m[3], m.m[7]);
}

struct Order6 {
    s32 values[6];
};

extern "C" Order6 lbl_8038F008;

// TODO(fork): 99.20% registers: retail keeps the scaled entry offset in a
// callee-saved temp (stmw r26, r28 = values[i] * 0xC); every instruction
// matches otherwise. The typed-entry form (RPGolWindEntry*) drops this to
// 98.42% and the indexed form to 62%, so the byte-pointer entry stays.
extern "C" bool fn_802BAACC(u8* pThis, s32 index) {
    Order6 order = lbl_8038F008;
    u8* entry;

    for (u32 i = 0; i < 6; i++) {
        entry = pThis + order.values[i] * 0xC;
        if (entry[0xD] != 0) {
            if (((RPGolWindEntryObj*)*(void**)(entry + 8))->V8() != 0 &&
                *(s32*)(entry + 0x10) > 0) {
                entry[0xC] = 0;
                ((RPGolWindEntryObj*)*(void**)(entry + 8))->V7(0);
                entry[0xD] = 0;
                return 1;
            }
        }
    }

    if (index != -1) {
        return *(u8*)(pThis + index * 0xC + 0xD) == 0;
    }
    return *(u8*)(pThis + *(s32*)(pThis + 0xC0) * 0xC + 0xD) == 0;
}

static void PlayWindSe(RPSndAudioMgr* pMgr, unsigned int id) {
    RPGolWindSndMgr* pSnd = (RPGolWindSndMgr*)pMgr;
    if (pSnd->mIsDisableFanfare) {
        const char* pName = pMgr->getSoundArchive().GetSoundLabelString(id);
        if (pName[0] == 'B' && pName[1] == 'g' && pName[2] == 'm') {
            return;
        }
    }

    pMgr->startSound((nw4r::snd::SoundHandle*)&pSnd->mpWaveSound, id);
}

static void PlayWindSeSystem(RPSndAudioMgr* pMgr, unsigned int id) {
    RPGolWindSndMgr* pSnd = (RPGolWindSndMgr*)pMgr;
    if (pSnd->mIsDisableFanfare) {
        const char* pName = pMgr->getSoundArchive().GetSoundLabelString(id);
        if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
            return;
        }
    }

    pMgr->startSound((nw4r::snd::SoundHandle*)&pSnd->mpSystemSound, id);
}
extern "C" void fn_802B90B4(RPGolWindField* pThis) {
    switch (pThis->mEntries[pThis->mIndex]) {
    case 0x0:
        PlayWindSe(RPSndAudioMgr::instance(), 0x78);
        break;
    case 0xA:
        PlayWindSe(RPSndAudioMgr::instance(), 0x79);
        break;
    case 0x19:
        PlayWindSe(RPSndAudioMgr::instance(), 0x7A);
        break;
    case 0x32:
        PlayWindSe(RPSndAudioMgr::instance(), 0x7B);
        break;
    case 0x4B:
        PlayWindSe(RPSndAudioMgr::instance(), 0x7C);
        break;
    case 0x64:
        PlayWindSe(RPSndAudioMgr::instance(), 0x7D);
        break;
    }
}

extern "C" void fn_802B936C(RPGolWindField* pThis) {
    switch (pThis->mEntries[pThis->mIndex]) {
    case 0x0:
        PlayWindSeSystem(RPSndAudioMgr::instance(), 0x44);
        break;
    case 0xA:
        PlayWindSeSystem(RPSndAudioMgr::instance(), 0x45);
        break;
    case 0x19:
        PlayWindSeSystem(RPSndAudioMgr::instance(), 0x46);
        break;
    case 0x32:
        PlayWindSeSystem(RPSndAudioMgr::instance(), 0x47);
        break;
    case 0x4B:
        PlayWindSeSystem(RPSndAudioMgr::instance(), 0x48);
        break;
    case 0x64:
        PlayWindSeSystem(RPSndAudioMgr::instance(), 0x49);
        break;
    }
}

extern "C" RPGolWind900* lbl_804BF900;

/**
 * @brief Plays the wind sound effect that matches the current entry's value
 *
 * @param pThis Object
 */
extern "C" void fn_802BBACC(RPGolWind10* pThis) {
    f32 value = pThis->mEntries[pThis->mIndex];

    if (9999.0f == value) {
        PlayWindSeSystem(RPSndAudioMgr::instance(), 0x40);
    } else if (-9999.0f == value) {
        if (lbl_804BF900->m1C == 3) {
            PlayWindSeSystem(RPSndAudioMgr::instance(), 0x80);
        } else {
            PlayWindSeSystem(RPSndAudioMgr::instance(), 0x88);
        }
    } else if (value < 30.0f) {
        PlayWindSeSystem(RPSndAudioMgr::instance(), 0x82);
    } else {
        PlayWindSeSystem(RPSndAudioMgr::instance(), 0x7F);
    }
}

extern "C" s32 fn_80297088(void* pArg);
extern "C" void fn_801F5014(void* pArg, s32 arg1, f32 arg2, f32 arg3,
                           s32 arg4, s32 arg5);
extern "C" u8* lbl_804BF730;
extern "C" u8* lbl_804BF890;
extern "C" f32 lbl_804C4A38;
extern "C" f32 lbl_804C4A3C;
extern "C" f32 lbl_804C4A40;
extern "C" f32 lbl_804C4A44;
extern "C" f32 lbl_804C4A48;
extern "C" f32 lbl_804C4A4C;
extern "C" f32 lbl_804C4A50;

/**
 * @brief Plays the wind sound for the current entry and feeds the wind state
 *
 * @param pThis Object
 */
extern "C" void fn_802BB608(RPGolWind10* pThis) {
    f32 value = pThis->mEntries[pThis->mIndex];

    if (-9999.0f == value) {
        if (lbl_804BF900->m1C == 3) {
            fn_801F5014(*(void**)(lbl_804BF730 + 0x6C), 0, 0.0f, 0.0f, 0xA, 0);
            PlayWindSeSystem(RPSndAudioMgr::instance(), 0x54);
        } else {
            fn_801F5014(*(void**)(lbl_804BF730 + 0x6C), 0, 0.0f, 0.0f, 0x9, 0);
            PlayWindSeSystem(RPSndAudioMgr::instance(), 0x56);
        }
    } else {
        s32 state = fn_80297088(((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx);
        RPGolWindSound* pSound = lbl_804BF948->mpSound;
        f32 v = pThis->mEntries[pThis->mIndex];
        f32 scale;

        if (-99999.0f == v) {
            scale = 0.0f;
        } else if (-9999.0f == v) {
            scale = 0.0f;
        } else if (9999.0f == v) {
            if (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion() ==
                RPSysProjectLocal::ERegion_NTSC_U) {
                scale = 304.8f;
            } else {
                scale = 300.0f;
            }
        } else {
            scale = 1.0f;
            if (v >= scale) {
                scale = v;
            }
        }

        pThis->mD4 += fn_802BB458((RPGolWindParams*)pSound, scale);
        pSound->m68 = state;
        pSound->m80 = state == 0;
        pSound->m78 = 0;
        pSound->m7C = state == 0 ? 7 : 0;
        fn_802BABE8(lbl_804BF948, 9, 1);

        if (9999.0f != value) {
            fn_801F5014(*(void**)(lbl_804BF730 + 0x6C), 0, 0.0f, 0.0f, 0xB, 0);
            PlayWindSeSystem(RPSndAudioMgr::instance(), 0x55);
        }
    }
}

extern "C" u8* spInstance__13RPSndAudioMgr;
extern "C" u32 OSGetTick();
extern "C" u8* lbl_804BF860;
extern "C" void fn_8028EC84(void* pArg);
extern "C" s32 fn_8028ED30(void* pArg);
extern "C" s32 fn_802AB078(u8* pThis);
extern "C" void fn_8028EBCC();
extern "C" void fn_8028EB20();
extern "C" void fn_802AB12C(u8* pThis);
extern "C" s32 fn_802AB120(u8* pThis);
extern "C" void fn_802AB144(u8* pThis);
extern "C" s32 fn_802AB138(u8* pThis);

/**
 * @brief Plays the wind sound and steps the wind timeline
 *
 * @param pThis Object
 */
extern "C" void fn_802BA410(u8* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_8028EC84(lbl_804BF860);

        RPGolWindSndMgr* pSnd = (RPGolWindSndMgr*)spInstance__13RPSndAudioMgr;
        nw4r::snd::detail::BasicSound* pHandle = pSnd->mpStreamSound;

        if (pHandle == NULL ||
            (pHandle != NULL ? pHandle->GetId() : 0xFFFFFFFF) != 0x6F) {
            if (!pSnd->mIsDisableFanfare) {
                nw4r::snd::detail::BasicSound* pCurrent =
                    ((RPGolWindSndMgr*)spInstance__13RPSndAudioMgr)->mpStreamSound;
                if (pCurrent != NULL) {
                    pCurrent->Stop(0);
                }

                pSnd->m940 = OSGetTick();
                pSnd->m944 = 0;
                ((RPSndAudioMgr*)pSnd)->startSound(
                    (nw4r::snd::SoundHandle*)&pSnd->mpStreamSound, (unsigned int)0x6F);
            }
        }
    }

    s32 index = fn_8028ED30(lbl_804BF860);
    s32 value = fn_802AB078(pThis);

    if (fn_802AB198(pThis, index, value) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802AB144(pThis);
    }

    if (fn_802AB230(pThis, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        nw4r::snd::detail::BasicSound* pHandle =
            ((RPGolWindSndMgr*)spInstance__13RPSndAudioMgr)->mpStreamSound;
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                pHandle->Stop(0x3C);
            }
        }
        fn_8028EBCC();
    }

    if (fn_802AB198(pThis, fn_802AB138(pThis) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802AB12C(pThis);
    }

    if (fn_802AB198(pThis, fn_802AB120(pThis) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802AB144(pThis);
    }

    if (fn_802AB230(pThis, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_8028EB20();
    }

    if (fn_802AB198(pThis, fn_802AB138(pThis) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(((RPGolWindManager*)lbl_804BF920)->mpField->unk40);
}

/**
 * @brief Steps every wind entry and refreshes the active entry's state
 *
 * @param pThis Object
 */
extern "C" void fn_802BAD34(RPGolWind948* pThis) {
    if (pThis->mpSound == NULL) {
        return;
    }

    RPGolWindEntry* pEntry = pThis->mEntries;
    for (int i = 0; i < 0xE; i++, pEntry++) {
        pEntry->mpObj->V7(pEntry->m4);

        if (pEntry->m5 != 0) {
            pEntry->mpObj->V3((u32)pThis->mpSound);
            pEntry->m8 = pEntry->m8 + 1;
        } else {
            pEntry->m8 = 0;
        }

        if (pEntry->m4 == 0) {
            if (pEntry->mpObj->V8()) {
                pEntry->m5 = 0;
            }
        }
    }

    pThis->mEntries[6].m4 = pThis->mEntries[0].m5;
    if (pThis->mEntries[0].m5 != 0) {
        pThis->mEntries[6].m5 = 1;
        pThis->mC0 = 6;
    }

    if (pThis->mEntries[0].m5 != 0) {
        bool valid = true;
        s32 state = pThis->mEntries[0].mpObj->m18;
        if (state != 3 && state != 0) {
            valid = false;
        }
        if (valid) {
            pThis->mEntries[6].m4 = 0;
        }
    }

    pThis->mEntries[10].m4 = pThis->mEntries[11].m5;
    if (pThis->mEntries[11].m5 != 0) {
        pThis->mEntries[10].m5 = 1;
        pThis->mC0 = 0xA;
    }

    if (pThis->mEntries[11].m5 != 0) {
        bool valid = true;
        s32 state = pThis->mEntries[11].mpObj->m114;
        if (state != 3 && state != 0) {
            valid = false;
        }
        if (valid) {
            pThis->mEntries[10].m4 = 0;
        }
    }
}

extern "C" void fn_8029F0A0(void* pArg, s32 arg1, s32 arg2);
extern "C" void fn_802977C8(void* pArg);
extern "C" u8* lbl_804BF890;

extern "C" void fn_802B9BBC(u8* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802AB144(pThis);
    }

    if (fn_802AB230(pThis, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_8029F0A0(((RPGolWind8D0*)lbl_804BF8D0)->mp334, 0, 0);
        ((void (*)(u8*, s32, s32))fn_802BABE8)((u8*)lbl_804BF948, 2, 0);

        RPGolWindCtx* pObj = ((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx;
        if (pObj->m5C != 0) {
            fn_802977C8(pObj);
        }

        fn_8028E2EC(lbl_804BF850, 0);

        RPGolWindSndMgr* pSnd = (RPGolWindSndMgr*)spInstance__13RPSndAudioMgr;
        nw4r::snd::detail::BasicSound* pHandle = pSnd->mpStreamSound;

        if (pHandle == NULL ||
            (pHandle != NULL ? pHandle->GetId() : 0xFFFFFFFF) != 0x6E) {
            if (!pSnd->mIsDisableFanfare) {
                nw4r::snd::detail::BasicSound* pCurrent =
                    ((RPGolWindSndMgr*)spInstance__13RPSndAudioMgr)->mpStreamSound;
                if (pCurrent != NULL) {
                    pCurrent->Stop(0);
                }

                pSnd->m940 = OSGetTick();
                pSnd->m944 = 0;
                ((RPSndAudioMgr*)pSnd)->startSound(
                    (nw4r::snd::SoundHandle*)&pSnd->mpStreamSound, (unsigned int)0x6E);
            }
        }
    }

    if (fn_802AB198(pThis, fn_802AB138(pThis) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(((RPGolWindManager*)lbl_804BF920)->mpField->unk54);
}

#include <Pack/RPKernel/IRPSysHostIOSocket.h>
namespace EGG {
class Heap;
}

// Only create() is used here; declare the class locally rather than
// pulling in its full header.
class RPSysLytResAccessor {
public:
    static RPSysLytResAccessor* create(EGG::Heap* pHeap);
};


extern "C" s32 fn_802AB2F4(u8* pThis);
extern "C" s32 fn_80290C38(void* pObj, s32 index);
extern "C" void fn_802AC0E4(s32 arg);
extern "C" void fn_80290F98(void* pObj, s32 arg1, s32 arg2);
extern "C" void* fn_8028ED90();
extern "C" void fn_802B51C4();
extern "C" void fn_8029E62C(void* pObj, int flag);
extern "C" void fn_802A2620(void* pObj);
extern "C" void fn_802ABD50();
extern "C" s32 fn_802ABD38();

/**
 * @brief Updates the wind object and syncs the field manager's state
 *
 * @param pThis Object
 */
extern "C" void fn_802BA6AC(u8* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_8028E2EC(lbl_804BF850, 0);
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        RPGolWindField* pField = ((RPGolWindManager*)lbl_804BF920)->mpField;

        for (int i = 0; i < 10; i++) {
            pField->mEntries[i] = -0x270F;
        }
        pField->mIndex = 0;
        pField->mD0 = 0;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802B9688((u8*)((RPGolWindManager*)lbl_804BF920)->mpField);
    }

    switch (((RPGolWindMode*)lbl_804BF8C4)->m94) {
    case 5:
        fn_802AC2A0(((RPGolWindManager*)lbl_804BF920)->mpField->unk18);
        break;
    case 8:
        fn_802AC2A0(((RPGolWindManager*)lbl_804BF920)->mpField->unk2C);
        break;
    }
}

/**
 * @brief Updates the wind sound and steps the entry index
 *
 * @param pThis Object
 */
extern "C" void fn_802B9D4C(u8* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        ((void (*)(RPGolWindField*))fn_802B90B4)(((RPGolWindManager*)lbl_804BF920)->mpField);

        RPGolWind948* p948 = (RPGolWind948*)lbl_804BF948;
        RPGolWindSound* pSound = p948->mpSound;
        RPGolWindField* pField = ((RPGolWindManager*)lbl_804BF920)->mpField;
        pSound->m64 = pField->mEntries[pField->mIndex];
        ((void (*)(u8*, s32, s32))fn_802BABE8)((u8*)p948, 5, 1);
    }

    if (fn_802AB2F4(pThis) != 0) {
        if (fn_80290C38(lbl_804BF868,
                        ((RPGolWindManager*)lbl_804BF920)->mpField->mIndex) == 0x64) {
            PlayWindSeSystem(RPSndAudioMgr::instance(), 0x58);
        }
    }

    s32 res = fn_802BAACC((u8*)lbl_804BF948, 5);
    if (fn_802AB198(pThis, res == 0, 0) != 0) {
        return;
    }

    s32 arg;
    RPGolWindField* pField = ((RPGolWindManager*)lbl_804BF920)->mpField;
    if (pField->mEntries[pField->mIndex] == 0) {
        arg = 0;
    } else {
        arg = fn_80290C38(lbl_804BF868, pField->mIndex) < 0x10E;
    }

    if (fn_802AB198(pThis, arg, 0) != 0) {
        return;
    }

    RPGolWindCtx* pObj = ((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx;
    if (pObj->m98 != 0 && pObj->m9C / 4 > 0x3C) {
        arg = 0;
    } else {
        arg = pObj->m5C;
    }

    if (fn_802AB198(pThis, arg, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        if (++((RPGolWindManager*)lbl_804BF920)->mpField->mIndex >= 10) {
            fn_802AC2A0(((RPGolWindManager*)lbl_804BF920)->mpField->unk90);
        } else {
            fn_802AC2A0(((RPGolWindManager*)lbl_804BF920)->mpField->unk7C);
        }
    }
}

extern "C" void fn_802AC0E4(s32 arg);
extern "C" void fn_80290F98(void* pObj, s32 arg1, s32 arg2);
extern "C" void* fn_8028ED90();
extern "C" void fn_802B51C4();
extern "C" void fn_8029E62C(void* pObj, int flag);
extern "C" void fn_802A2620(void* pObj);
extern "C" void fn_802ABD50();
extern "C" s32 fn_802ABD38();
extern "C" u8* lbl_804BF868;

// TODO(fork): 99.68% other: the instruction stream matches retail (235 vs 235);
// the residue is the s32-to-f32 magic double, which retail's object names
// lbl_804C49F0 and ours pools as an anonymous .sdata2 literal.
/**
 * @brief Initializes the wind state and updates the shot
 *
 * @param pThis Object
 */
extern "C" void fn_802B9F90(u8* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        RPGolWindField* pField = ((RPGolWindManager*)lbl_804BF920)->mpField;
        fn_802AC0E4(pField->mIndex == 0);
        fn_80290F98(lbl_804BF868, pField->mD8[pField->mIndex],
                    pField->m100[pField->mIndex]);
        pField->mD4 = 0;
        pField = ((RPGolWindManager*)lbl_804BF920)->mpField;
        ((void (*)(u8*, s32, s32))fn_802BABE8)((u8*)lbl_804BF948, 2, 1);

        RPGolWindSound* pSound = ((RPGolWind948*)lbl_804BF948)->mpSound;
        pSound->m34 = 0;
        pSound->m38 = 0;

        s32 sum = 0;
        for (int i = 0; i < 10; i++) {
            s32 value = pField->mEntries[i];
            if (value != -0x270F) {
                sum += value;
            }
        }
        pSound->m50 = (f32)sum;

        s32 offset = 0;
        s32 entry = 0;
        for (int i = 0; i < 5; i++) {
            s32 state;
            s32 value = pField->mEntries[entry];
            if (value == -0x270F) {
                state = 0;
            } else if (value == 0) {
                state = 2;
            } else {
                state = 3;
                if (value == 100) {
                    state = 4;
                }
            }
            pSound->mStates[offset++] = state;

            value = pField->mEntries[entry + 1];
            if (value == -0x270F) {
                state = 0;
            } else if (value == 0) {
                state = 2;
            } else {
                state = 3;
                if (value == 100) {
                    state = 4;
                }
            }
            pSound->mStates[offset++] = state;

            entry += 2;
        }

        pSound->mBC = 0;
        pField->m128 = 0x6E;
        pField->m12C = 0;
        ((RPGolWind868*)lbl_804BF868)->m6C = 1;
        ((RPGolWind868*)lbl_804BF868)->m88 = 1;
        fn_8028ED90();
        fn_802B51C4();

        ((RPGolWind8D0*)lbl_804BF8D0)->m344 = 1;
        RPGolWind8D0* p8D0 = (RPGolWind8D0*)lbl_804BF8D0;
        fn_8029E62C(p8D0->mp334, 0);
        p8D0->m33D = 1;
    }

    if (fn_802AB2F4(pThis) != 0) {
        fn_802A2620(lbl_804BF8D0);
        fn_802ABD50();
        fn_802B8FDC(((RPGolWindManager*)lbl_804BF920)->mpField);
    }

    RPGolWindCtx* pCtx = ((RPGolWindCtxHolder*)lbl_804BF890)->mpCtx;
    s32 flag = 0;
    if (pCtx->m5C == 0 || fn_802ABD38() != 0) {
        flag = 1;
    }

    if (fn_802AB198(pThis, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802AC0E4(0);

        nw4r::snd::detail::BasicSound* pHandle =
            ((RPGolWindSndMgr*)spInstance__13RPSndAudioMgr)->mpStreamSound;
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                pHandle->Stop(5);
            }
        }
    }

    if (fn_802AB198(pThis,
                    ((RPGolWindManager*)lbl_804BF920)->mpField->mEntries[((RPGolWindManager*)lbl_804BF920)->mpField->mIndex] == -0x270F,
                    0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        ((void (*)(u8*))fn_802B936C)((u8*)((RPGolWindManager*)lbl_804BF920)->mpField);
    }

    if (fn_802AB230(pThis, 0x2D, 0) != 0) {
        return;
    }

    fn_802AC2A0(((RPGolWindManager*)lbl_804BF920)->mpField->unk68);
}

extern "C" u8 lbl_803C1BF0[];
extern "C" u8 lbl_803C1C20[];
extern "C" u8 lbl_803C85A0[];
extern "C" u8 lbl_803C86C0[];
extern "C" u8 lbl_803C86F0[];
extern "C" u8 lbl_803C8690[];
extern "C" u8 lbl_803C8660[];
extern "C" u8 lbl_803C8630[];
extern "C" u8 lbl_803C8600[];
extern "C" u8 lbl_803C85D0[];
extern "C" u8 lbl_803C8720[];
extern "C" u8 lbl_803C8430[];
extern "C" u8 lbl_803C1CD0[];
extern "C" u8 lbl_803C1C70[];
extern "C" u8 lbl_803C88F8[];


// TODO(fork): 99.49% scheduling: placement new of the socket holder keeps
// one null-test branch retail does not have (195 vs 196 instructions).
/**
 * @brief Creates the wind entries and their sub-objects
 *
 * @param pThis Object
 */
extern "C" void fn_802BB044(RPGolWind948* pThis, u8 arg4, u8 arg5, s32 arg6, s32 arg7,
                            u8 arg8, void* pArg9) {
    pThis->mC4 = arg6;
    pThis->mC8 = arg7;
    pThis->m4 = arg4;
    pThis->m5 = arg5;
    pThis->m6 = arg8;

    for (int i = 0; i < 3; i++) {
        pThis->mB[i] = (u32)RPSysLytResAccessor::create(NULL);
    }

    memset(pThis->mEntries, 0, 0xA8);

    u8* pObj = (u8*)::operator new(0x78);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C1BF0;
    }
    pThis->mEntries[0].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0xF8);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C1C20;
    }
    pThis->mEntries[1].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x2F8);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C85A0;
    }
    pThis->mEntries[2].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x68);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C86C0;
    }
    pThis->mEntries[3].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x28);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C86F0;
    }
    pThis->mEntries[4].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x24);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C8690;
    }
    pThis->mEntries[5].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x2C);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C8660;
    }
    pThis->mEntries[6].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x28);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C8630;
    }
    pThis->mEntries[7].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x34);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C8600;
    }
    pThis->mEntries[8].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x38);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C85D0;
    }
    pThis->mEntries[9].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x490);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C8720;
    }
    pThis->mEntries[10].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x144);
    if (pObj != NULL) {
        *(void**)pObj = lbl_803C8430;
        *(u8*)(pObj + 4) = 0;
        struct SocketHolder {
            char unk0[0xC];
            IRPSysHostIOSocket mSocket;
            SocketHolder() : mSocket() {}
        };
        new ((SocketHolder*)pObj) SocketHolder();
        *(void**)pObj = lbl_803C1CD0;
        *(void**)(pObj + 0xC) = lbl_803C1CD0 + 0x30;
    }
    pThis->mEntries[11].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x24);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C1C70;
    }
    pThis->mEntries[12].mpObj = (RPGolWindEntryObj*)pObj;

    pObj = (u8*)::operator new(0x58);
    if (pObj != NULL) {
        *(u8*)(pObj + 4) = 0;
        *(void**)pObj = lbl_803C88F8;
    }
    pThis->mEntries[13].mpObj = (RPGolWindEntryObj*)pObj;

    for (int i = 0; i < 0xE; i++) {
        pThis->mEntries[i].mpObj->V0();
        pThis->mEntries[i].mpObj->m8 = pArg9;
    }
}
