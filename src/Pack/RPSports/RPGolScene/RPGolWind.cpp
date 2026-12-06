#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802AB30C(void* pThis);
extern "C" void fn_802AC2A0(void* pObj);
extern "C" f32 fn_8020634C(f32 value);

// Extern Data
extern "C" u8* lbl_804BF920;
extern "C" u8* spInstance__17RPSysProjectLocal;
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
extern "C" int fn_802B9624(u8* pThis) {
    s32 value = *(s32*)(pThis + 0xA4 + 4 * *(u32*)(pThis + 0xCC));
    return value != -0x270F;
}

/**
 * @brief Sets one entry's flag and records it as current
 *
 * @param pThis Object
 * @param index Entry index
 * @param enabled Entry flag
 */
extern "C" void fn_802BABE8(u8* pThis, s32 index, s32 enabled) {
    u8* entry = pThis + index * 0xC;

    entry[0xC] = enabled;
    if (enabled != 0) {
        entry[0xD] = 1;
        *(s32*)(pThis + 0xC0) = index;
    }
}

/**
 * @brief Updates the golf field manager's wind
 */
extern "C" void fn_802BA3E0(void* pThis) {
    fn_802AB30C(pThis);
    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x14) + 0x40);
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

class RPSndAudioMgr {
public:
    virtual ~RPSndAudioMgr();
};

extern "C" RPSndAudioMgr* lbl_804BF948;

/**
 * @brief Destroys the global wind instance
 */
extern "C" void fn_802BB390() {
    delete lbl_804BF948;
    lbl_804BF948 = NULL;
}

/**
 * @brief Gets the wind strength for the current project mode
 *
 * @param pThis Object
 * @return Wind strength
 */
extern "C" f32 fn_802BB4BC(u8* pThis) {
    switch (*(s32*)(spInstance__17RPSysProjectLocal + 8)) {
    case 0:
        return *(f32*)(pThis + 0x50);
    case 1:
        return fn_8020634C(*(f32*)(pThis + 0x50));
    case 2:
        return *(f32*)(pThis + 0x50);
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
extern "C" f32 fn_802BB508(u8* pThis) {
    if (*(u8*)(pThis + 0x68) == 0) {
        f32 v = *(f32*)(pThis + 0x54);
        return lbl_804C4A28 * v;
    }

    switch (*(s32*)(spInstance__17RPSysProjectLocal + 8)) {
    case 0: {
        f32 v = *(f32*)(pThis + 0x54);
        return lbl_804C4A18 * v;
    }
    case 1: {
        f32 v = *(f32*)(pThis + 0x54);
        return fn_8020634C(lbl_804C4A18 * v);
    }
    case 2: {
        f32 v = *(f32*)(pThis + 0x54);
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
extern "C" f32 fn_802BB588(u8* pThis) {
    switch (*(s32*)(spInstance__17RPSysProjectLocal + 8)) {
    case 0:
        return *(f32*)(pThis + 0x4C);
    case 1:
        return (f32)((s32)*(f32*)(pThis + 0x4C) * 2);
    case 2:
        return *(f32*)(pThis + 0x4C);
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
class RPGolWindEntry {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
};

extern "C" void fn_802BAED0(u8* pThis) {
    u8* entry = pThis;

    for (int i = 0; i < 0xE; i++) {
        RPGolWindEntry* pObject = *(RPGolWindEntry**)(entry + 8);
        pObject->V2();
        entry[0xD] = 0;
        entry[0xC] = 0;
        *(u32*)(entry + 0x10) = 0;
        entry += 0xC;
    }

    *(s32*)(pThis + 0xC0) = -1;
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

    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x14) + 0x54);
}

extern "C" void fn_8028E2EC(void* pArg, s32 arg1);
extern "C" void fn_802B9688(u8* pThis);
extern "C" u8* lbl_804BF850;
extern "C" u8* lbl_804BF8C4;


// Extern Functions
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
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

// Forward declarations
class RPGolWindEntryObj {
public:
    virtual void V0();
    virtual void V1(u32 arg, s32 flag);
    virtual void V2();
    virtual void V3(u32 value);
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7(u8 flag);
    virtual bool V8();
};

extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);

extern "C" void* fn_802B8F50(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if ((u8*)pObj + 0x64 != NULL) {
            if ((u8*)pObj + 0x64 != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv((u8*)pObj + 0x64, 0);
            }
        }
        if ((u8*)pObj + 0x14 != NULL) {
            if ((u8*)pObj + 0x14 != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv((u8*)pObj + 0x14, 0);
            }
        }
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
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

extern "C" void fn_802B8FDC(u8* pThis) {
    u8* pFlag = *(u8**)((u8*)lbl_804BF948 + 0xBC);

    if (fn_802ABD24(pThis)) {
        s32 timer = *(s32*)(pThis + 0x128);

        if (timer > 0) {
            bool isDiff = lbl_804C49E8 != *(f32*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x74);
            if (!isDiff) {
                *(s32*)(pThis + 0x128) = timer - 1;

                if (timer == 0x5A) {
                    *(u8*)(pThis + 0x12C) = 1;
                    *(u8*)(pFlag + 0xBC) = 1;
                }

                if (*(s32*)(pThis + 0x128) <= 0x5A) {
                    fn_80290C30(lbl_804BF868);
                }
            } else {
                if (*(u8*)(pThis + 0x12C) != 0) {
                    *(s32*)(pThis + 0x128) = timer - 1;
                } else {
                    *(s32*)(pThis + 0x128) = 0x6E;
                }
            }
            return;
        }
    }

    *(u8*)(pFlag + 0xBC) = 0;
}

extern "C" void fn_801C4034(u32 arg1, const char* pStr, u32 value);
extern "C" u8 lbl_8038F020[];

extern "C" void fn_802BAF54(u8* pThis, u32 arg1, u32 arg2, s32 arg3) {
    fn_801C4034(arg1, (const char*)lbl_8038F020, *(u32*)(pThis + 0xB0));
    fn_801C4034(arg2, (const char*)(lbl_8038F020 + 9), *(u32*)(pThis + 0xB4));
    fn_801C4034(arg1, (const char*)(lbl_8038F020 + 0x20), *(u32*)(pThis + 0xB8));

    u8* entry = pThis;
    for (int i = 0; i < 0xE; i++, entry += 0xC) {
        if (i == 0xB) {
            (*(RPGolWindEntryObj**)(entry + 8))->V1(*(u32*)(pThis + 0xB8), arg3);
        } else if (i == 0 || i == 1) {
            (*(RPGolWindEntryObj**)(entry + 8))->V1(*(u32*)(pThis + 0xB4), arg3);
        } else {
            (*(RPGolWindEntryObj**)(entry + 8))->V1(*(u32*)(pThis + 0xB0), arg3);
        }
    }
}


extern "C" void fn_802BDEEC(void* pObj);

extern "C" void fn_802BAC0C(u8* pThis, u32 arg1, s32 arg2) {
    u8* entry;
    if (arg1 == pThis[0x4] && arg2 == 5) {
        entry = pThis + 8;
        for (int i = 0; i < 0xE; i++, entry += 0xC) {
            if (entry[5] != 0 && *(u32*)(entry + 8) != 0) {
                ((RPGolWindEntryObj*)*(void**)entry)->V4();
                ((RPGolWindEntryObj*)*(void**)entry)->V5();
            }
        }
    }

    if (arg1 == pThis[0x6] && arg2 == 5) {
        entry = pThis + 8;
        for (int i = 0; i < 0xE; i++) {
            if (entry[5] != 0 && *(u32*)(entry + 8) != 0) {
                ((RPGolWindEntryObj*)*(void**)entry)->V6();
            }
            entry += 0xC;
        }
    }

    if (arg1 == pThis[0x6] && arg2 == 5) {
        void* pSub = *(void**)(pThis + 0x20);
        if (pThis[0x25] != 0 && *(u32*)(pThis + 0x28) != 0) {
            fn_802BDEEC(pSub);
        }
    }
}

extern "C" u8 lbl_803C8460[];
extern "C" u32 lbl_804BF6E8;
extern "C" RPSndAudioMgr* lbl_804BF948;

extern "C" void fn_802BB3D4() {
    u8* pThis = (u8*)::operator new(0xCC);

    if (pThis != NULL) {
        *(void**)pThis = lbl_803C8460;

        u8* pSub = (u8*)::operator new(0xD0);
        if (pSub != NULL) {
            *(u8*)(pSub + 0xBC) = 0;
            *(u32*)(pSub + 0xC0) = 1;
            *(u8*)(pSub + 0xC4) = 1;
            *(u8*)(pSub + 0xC5) = 0;
            *(u32*)(pSub + 0xC8) = 0;
            *(u8*)(pSub + 0xCC) = 1;
        }

        *(u8**)(pThis + 0xBC) = pSub;
        lbl_804BF6E8 = 1;
    }

    lbl_804BF948 = (RPSndAudioMgr*)pThis;
}

struct Unk30 {
    u32 words[12];
};

extern "C" Unk30 fn_802BDD70(u8* pSrc);
extern "C" f32 lbl_804C4A08;
extern "C" f32 lbl_804C4A0C;

extern "C" s32 fn_802BA7D4(u8* pThis) {
    Unk30 m = fn_802BDD70(*(u8**)(pThis + 0x20));
    return (s32)(((f32*)&m)[5] * lbl_804C4A08);
}

// TODO(fork): 95.65% scheduling: retail schedules the r31 save after the
// argument load of the first call.
extern "C" s32 fn_802BA878(u8* pThis) {
    Unk30 m = fn_802BDD70(*(u8**)(pThis + 0x20));
    s32 value = (s32)(((f32*)&m)[0] * lbl_804C4A0C);
    if (value <= 0) {
        value = 1;
    }
    return value;
}

struct Vec2 {
    f32 x;
    f32 y;

    Vec2() {}
    Vec2(f32 argX, f32 argY) : x(argX), y(argY) {}
};

extern "C" f32 lbl_804C4A10;
extern "C" f32 lbl_804C4A14;

extern "C" Vec2 fn_802BA930(u8* pThis) {
    if (*(u32*)(pThis + 0x28) == 0) {
        Vec2 v;
        v.x = lbl_804C4A10;
        v.y = lbl_804C4A14;
        return v;
    }

    Unk30 m = fn_802BDD70(*(u8**)(pThis + 0x20));
    return Vec2(((f32*)&m)[3], ((f32*)&m)[7]);
}

extern "C" Unk30 fn_802BDE24(u8* pBase, s32 index);

extern "C" Vec2 fn_802BA9F8(u8* pThis) {
    if (*(u32*)(pThis + 0x28) == 0) {
        Vec2 v;
        v.x = lbl_804C4A10;
        v.y = lbl_804C4A14;
        return v;
    }

    Unk30 m = fn_802BDE24(*(u8**)(pThis + 0x20), *(u8*)(*(u8**)(pThis + 0xBC) + 0x40));
    return Vec2(((f32*)&m)[3], ((f32*)&m)[7]);
}

struct Order6 {
    s32 values[6];
};

extern "C" Order6 lbl_8038F008;

// TODO(fork): 99.20% registers: retail keeps the scaled entry offset in a
// callee-saved temp (stmw r26, r28 = values[i] * 0xC); every instruction
// matches otherwise.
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

extern "C" const char* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(void* pArchive, u32 id);
extern "C" u8* spInstance__13RPSndAudioMgr;

class RPSndAudioMgrVt {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(u32 arg); virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual bool V44(u8* pHandle, unsigned int id);
};

static void PlayWindSe(u8* pMgr, unsigned int id) {
    if (*(u8*)(pMgr + 0x970) != 0) {
        u8* pName = (u8*)GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(*(void**)(pMgr + 0x100), id);
        if (pName[0] == 'B' && pName[1] == 'g' && pName[2] == 'm') {
            return;
        }
    }

    ((RPSndAudioMgrVt*)pMgr)->V44(pMgr + 0x92C, id);
}static void PlayWindSeSystem(u8* pMgr, unsigned int id) {
    if (*(u8*)(pMgr + 0x970) != 0) {
        u8* pName = (u8*)GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(*(void**)(pMgr + 0x100), id);
        if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
            return;
        }
    }

    ((RPSndAudioMgrVt*)pMgr)->V44(pMgr + 0x928, id);
}
extern "C" void fn_802B90B4(u8* pThis) {
    switch (*(s32*)(pThis + 0xA4 + *(u32*)(pThis + 0xCC) * 4)) {
    case 0x0:
        PlayWindSe((u8*)spInstance__13RPSndAudioMgr, 0x78);
        break;
    case 0xA:
        PlayWindSe((u8*)spInstance__13RPSndAudioMgr, 0x79);
        break;
    case 0x19:
        PlayWindSe((u8*)spInstance__13RPSndAudioMgr, 0x7A);
        break;
    case 0x32:
        PlayWindSe((u8*)spInstance__13RPSndAudioMgr, 0x7B);
        break;
    case 0x4B:
        PlayWindSe((u8*)spInstance__13RPSndAudioMgr, 0x7C);
        break;
    case 0x64:
        PlayWindSe((u8*)spInstance__13RPSndAudioMgr, 0x7D);
        break;
    }
}

extern "C" void fn_802B936C(u8* pThis) {
    switch (*(s32*)(pThis + 0xA4 + *(u32*)(pThis + 0xCC) * 4)) {
    case 0x0:
        PlayWindSeSystem((u8*)spInstance__13RPSndAudioMgr, 0x44);
        break;
    case 0xA:
        PlayWindSeSystem((u8*)spInstance__13RPSndAudioMgr, 0x45);
        break;
    case 0x19:
        PlayWindSeSystem((u8*)spInstance__13RPSndAudioMgr, 0x46);
        break;
    case 0x32:
        PlayWindSeSystem((u8*)spInstance__13RPSndAudioMgr, 0x47);
        break;
    case 0x4B:
        PlayWindSeSystem((u8*)spInstance__13RPSndAudioMgr, 0x48);
        break;
    case 0x64:
        PlayWindSeSystem((u8*)spInstance__13RPSndAudioMgr, 0x49);
        break;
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

        u8* pSnd = (u8*)spInstance__13RPSndAudioMgr;
        u8* pHandle = *(u8**)(pSnd + 0x924);

        if (pHandle == NULL ||
            (pHandle != NULL ? *(u32*)(pHandle + 0x78) : 0xFFFFFFFF) != 0x6F) {
            if (*(u8*)(pSnd + 0x970) == 0) {
                u8* pCurrent = *(u8**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
                if (pCurrent != NULL) {
                    ((RPSndAudioMgrVt*)pCurrent)->V04(0);
                }

                *(u32*)(pSnd + 0x940) = OSGetTick();
                *(u32*)(pSnd + 0x944) = 0;
                ((RPSndAudioMgrVt*)pSnd)->V44((u8*)pSnd + 0x924, 0x6F);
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
        u8* pHandle = *(u8**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                ((RPSndAudioMgrVt*)pHandle)->V04(0x3C);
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

    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x14) + 0x40);
}

/**
 * @brief Steps every wind entry and refreshes the active entry's state
 *
 * @param pThis Object
 */
extern "C" void fn_802BAD34(u8* pThis) {
    if (*(u32*)(pThis + 0xBC) == 0) {
        return;
    }

    u8* entry = pThis + 8;
    for (int i = 0; i < 0xE; i++, entry += 0xC) {
        ((RPGolWindEntryObj*)*(void**)entry)->V7(entry[4]);

        if (entry[5] != 0) {
            ((RPGolWindEntryObj*)*(void**)entry)->V3(*(u32*)(pThis + 0xBC));
            *(u32*)(entry + 8) = *(u32*)(entry + 8) + 1;
        } else {
            *(u32*)(entry + 8) = 0;
        }

        if (entry[4] == 0) {
            if (((RPGolWindEntryObj*)*(void**)entry)->V8()) {
                entry[5] = 0;
            }
        }
    }

    *(u8*)(pThis + 0x54) = *(u8*)(pThis + 0xD);
    if (*(u8*)(pThis + 0xD) != 0) {
        *(u8*)(pThis + 0x55) = 1;
        *(u32*)(pThis + 0xC0) = 6;
    }

    if (*(u8*)(pThis + 0xD) != 0) {
        bool valid = true;
        s32 state = *(s32*)(*(u8**)(pThis + 8) + 0x18);
        if (state != 3 && state != 0) {
            valid = false;
        }
        if (valid) {
            *(u8*)(pThis + 0x54) = 0;
        }
    }

    *(u8*)(pThis + 0x84) = *(u8*)(pThis + 0x91);
    if (*(u8*)(pThis + 0x91) != 0) {
        *(u8*)(pThis + 0x85) = 1;
        *(u32*)(pThis + 0xC0) = 0xA;
    }

    if (*(u8*)(pThis + 0x91) != 0) {
        bool valid = true;
        s32 state = *(s32*)(*(u8**)(pThis + 0x8C) + 0x114);
        if (state != 3 && state != 0) {
            valid = false;
        }
        if (valid) {
            *(u8*)(pThis + 0x84) = 0;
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
        fn_8029F0A0(*(u8**)(lbl_804BF8D0 + 0x334), 0, 0);
        ((void (*)(u8*, s32, s32))fn_802BABE8)((u8*)lbl_804BF948, 2, 0);

        u8* pObj = *(u8**)(lbl_804BF890 + 0x6B4);
        if (*(u8*)(pObj + 0x5C) != 0) {
            fn_802977C8(pObj);
        }

        fn_8028E2EC(lbl_804BF850, 0);

        u8* pSnd = (u8*)spInstance__13RPSndAudioMgr;
        u8* pHandle = *(u8**)(pSnd + 0x924);

        if (pHandle == NULL ||
            (pHandle != NULL ? *(u32*)(pHandle + 0x78) : 0xFFFFFFFF) != 0x6E) {
            if (*(u8*)(pSnd + 0x970) == 0) {
                u8* pCurrent = *(u8**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
                if (pCurrent != NULL) {
                    ((RPSndAudioMgrVt*)pCurrent)->V04(0);
                }

                *(u32*)(pSnd + 0x940) = OSGetTick();
                *(u32*)(pSnd + 0x944) = 0;
                ((RPSndAudioMgrVt*)pSnd)->V44((u8*)pSnd + 0x924, 0x6E);
            }
        }
    }

    if (fn_802AB198(pThis, fn_802AB138(pThis) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x14) + 0x54);
}
