#include <types.h>
#include <Pack/RPUtility/RPUtlRandom.h>


//! @brief Sound handle list embedded in the player object
struct GolSoundList {
    u8 pad_00[0x40];
    s32 count;      // at 0x40
    u8 pad_44[4];
    u8* entries[1]; // at 0x48
};

//! @brief Dummy polymorphic view of a sound startable object
class IGolSoundStartable {
public:
    virtual int V0();
};

//! @brief Dummy polymorphic view of a sound startable with float getters
class IGolSoundStart {
public:
    virtual f32 V0();
    virtual f32 V1();
};

//! @brief Dummy polymorphic view of a sound that was started
class IGolStartedSound {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12(s32 arg, f32 value);
    virtual void V13(f32 value);
};

//! @brief Object holding the golfer's sound handle list
struct GolSoundHolder {
    u8 pad_00[0x10];
    u8 flag;                      // at 0x10
    u8 pad_11[0x2B];
    IGolSoundStart startable;    // at 0x3C
    s32 count;                    // at 0x40
    u8 pad_44[4];
    void* entries[1];             // at 0x48
};

//! @brief Dummy polymorphic view of an object in the sound handle list
class IGolSoundActor {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4(s32 arg);
};

//! @brief Dummy polymorphic view of the player's action object
class IGolPlayerAction {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17(s32 arg);
};


// Extern Functions
extern "C" void* fn_801F9390(void* pMgr);
extern "C" void* fn_802B18B4(void* pObj, void* pInfo);
extern "C" void* __ct__16RPSysKokeshiIconFPC19RPSysKokeshiGenInfo(void* pObj,
                                                               void* pInfo);
extern "C" void* GetResTIMG__16RPSysKokeshiIconFv(void* pIcon);
extern "C" int fn_801F8494(void* pMgr);
extern "C" int fn_801F93C4(void* pMgr, int playerNo);
extern "C" void __ct__19RPSysKokeshiGenInfoFv(void* pInfo);
extern "C" void __dt__19RPSysKokeshiGenInfoFv(void* pInfo, int freeFlag);
extern "C" void fn_802B1A34(void* pObj);
extern "C" void fn_802B2644(void* pObj);
extern "C" void fn_802B4988(void* pObj);
extern "C" void fn_802B1648(void* pObj);
extern "C" void fn_802B2A40(void* pObj, int arg);
extern "C" int fn_8029D0E0(void* pObj);
extern "C" void moveValue__17RPSndMoveValueF32FfUl(void* pObj, float value, u32 time);
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr, int idx);
extern "C" void __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle(void* pHandle, void* pSoundHandle);
extern "C" void SetTrackVolume__Q44nw4r3snd6detail8SeqSoundFUlf(void* pSound, u32 arg, float volume);
extern "C" void DetachSound__Q34nw4r3snd14SeqSoundHandleFv(void* pHandle);
extern "C" void* fn_80292294(s32 id);
extern "C" f32 FrSqrt__Q24nw4r4mathFf(f32 x);
extern "C" f32 PSVECSquareDistance(void* a, void* b);
extern "C" int fn_802A9898(int arg);
extern "C" void fn_802B0F94(void* pObj, int arg, u8 arg2);
extern "C" int fn_802A2710();
extern "C" void fn_802B23C8(void* pObj);
extern "C" void fn_802B1F78(void* pObj);
extern "C" void fn_802B2350(void* pObj);
extern "C" void detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(void* pThis, void* pHandle, u32 id, void* pArg, void* pPlayer, void* pInfo);
extern "C" u32 getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(void* pThis, void* pArchive, u32 id);
extern "C" void setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(void* pThis, void* pHandle, u32 arg, f32 a, f32 b, f32 c);
extern "C" void fn_8029FC08(u8* pThis, void* pOut);
extern "C" void fn_8029F788(void* pThis, void* pIn, s32 arg);
extern "C" void* fn_802922EC(s32 id);
extern "C" void fn_80296E30(void* pOut, void* pSrc, void* pVec);
extern "C" void fn_802A37C8(void* pObj, void* pIn);
extern "C" f32 fn_802A3864(void* pObj);
extern "C" void fn_802A39E0(void* pOut, void* pVec);
extern "C" f32 fn_802A3CF4(f32 a, f32 b);
extern "C" void fn_802A3DE4(void* pObj, void* pIn, int a, int b, void* pOut, int c);
extern "C" int fn_8029D490();
extern "C" int fn_8029D464();
extern "C" void fn_802B0DD0(void* pObj, f32 value);
extern "C" void fn_802B0950(void* pObj, f32 a, f32 b, f32 c);
extern "C" int fn_802B1A0C(void* pObj);
extern "C" int fn_802B4794(void* pObj, void* pCtrl, void* pOut);
extern "C" void fn_802B7E8C(void* pObj, int id);
extern "C" void fn_80291690(void* p);
extern "C" void fn_802B4AAC(void* pObj, u8 arg);
extern "C" void fn_802B08E8(void* pObj);
extern "C" int fn_80290FAC(void* p, void* pPos, f32 f);
extern "C" void fn_802A3894(void* p, f32 a, f32 b, f32 c);
extern "C" void fn_802A8E34(void* p, f32 value);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" void fn_802A0040(u8* pThis, int idx);
extern "C" void fn_802B134C(void* pObj);
extern "C" void fn_802B1290(void* pObj);
extern "C" u32 ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(void* pArchive, char* pLabel);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
extern "C" void __dt__Q23EGG8DisposerFv(void* pObj, s32 freeFlag);
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle);
extern "C" void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList,
                                                          void* pObj);
extern "C" void* GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(void* pPlayer);
extern "C" void detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(void* pThis, void* pHandle, u32 id, void* pArg, void* pPlayer, void* pInfo);
extern "C" void detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(void* pThis, void* pHandle, u32 id, void* pArg, void* pPlayer, void* pInfo);
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" u8 lbl_803C7DAC[];
extern "C" u8 lbl_803C7DC0[];

// Extern Data
extern "C" {
void* lbl_804BF740;
u8 __vt__19RPSndAudioActorBase[];
u8 sActorList__19RPSndAudioActorBase[];
void* sInstance__Q23EGG17CoreControllerMgr;
float lbl_804C4230;
float lbl_804C42B4;
float lbl_804BF8C8;
float lbl_804C4228;
float lbl_804C4250;
void* spSoundArchivePlayer__12RPSndUtility;
void* spInstance__13RPSndAudioMgr;
void* spInstance__15RPSndSpeakerMgr;
s32 lbl_804BF868;
void* lbl_804BF900;
void* lbl_804BF890;
void* lbl_804BF948;
void* lbl_804BF8D0;
float lbl_804C42A4;
float lbl_804C4254;
float lbl_804C4258;
float lbl_804C425C;
float lbl_804C4240;
float lbl_804C4244;
float lbl_804C4248;
void* lbl_804BF908;
float lbl_804C4270;
float lbl_804C42A8;
float lbl_804C42AC;
float lbl_804C4234;
}

extern "C" {

void fn_8029E62C(u8* pThis, u8 flag) {
    *(u8*)(pThis + 0x35) = flag;
    *(u8*)(pThis + 0x34) = 0;
}

void fn_8029E63C(u8* pThis) {
    fn_802B1A34(*(void**)(pThis + 0x8C));
}

void fn_8029E644(u8* pThis) {
    *(u8*)(pThis + 0x37) = 1;
    *(s32*)(pThis + 0x78) = fn_8029D0E0(pThis) * 3;
}

void fn_8029E684(u8* pThis) {
    *(u8*)(pThis + 0x37) = 1;
}

bool fn_8029E690(u8* pThis) {
    return fn_8029D0E0(pThis) * 3 <= *(s32*)(pThis + 0x7C);
}

bool fn_8029EA9C(u8* pThis) {
    s32 state = *(s32*)(*(u8**)(pThis + 0x8C) + 0x1A4);
    bool result = true;
    if (state != 0 && state != 4) {
        result = false;
    }
    return result;
}

void fn_8029EA94(u8* pThis) {
    fn_802B2644(*(void**)(pThis + 0x8C));
}

void fn_8029EAC0(u8* pThis) {
    fn_802B2A40(*(void**)(pThis + 0x8C), 1);
}


void fn_802A0200(u8* pThis, s32 flag) {
    u8 sp8[0x10];

    if (flag == 0) {
        fn_80291690((void*)lbl_804BF868);
    }
    if (flag == 0) {
        f32 zero = lbl_804C4228;
        *(f32*)(pThis + 0x74) = zero;
        *(f32*)(pThis + 0x90) = zero;
        fn_802B4AAC(*(void**)(pThis + 0x8C), *(u8*)(pThis + 0x80));
        fn_802B08E8(*(void**)(pThis + 0x28));
    }
    fn_8029FC08(pThis, sp8);
    fn_8029F788(pThis, sp8, flag == 0);
    *(s32*)(pThis + 0x70) = fn_80290FAC((void*)lbl_804BF868, pThis + 0x54, lbl_804C42A4);

    u8* pCtl = *(u8**)((u8*)lbl_804BF948 + 0xBC);
    *(bool*)(pCtl + 0x40) = *(u8*)(pThis + 0x80) == 0;

    bool b = false;
    u32 mode = *(u16*)(pThis + 0x6C) + 0xFFFA;
    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
        b = true;
    }
    *(bool*)(pCtl + 0xC4) = !b;

    *(s32*)(pThis + 0x04) = 0;
    *(s32*)(pThis + 0x08) = 0;
    *(s32*)(pThis + 0x0C) = 0;
    *(s32*)(pThis + 0x10) = 0;
    *(s32*)(pThis + 0x14) = 0;
    *(s32*)(pThis + 0x18) = 0;
    *(s32*)(pThis + 0x1C) = 0;
    *(s32*)(pThis + 0x20) = 0;
}

void fn_802A0318(u8* pThis) {
    fn_802B4988(*(void**)(pThis + 0x8C));
}


void fn_802A0674(u8* pThis, s32 arg1, s32 arg2) {
    if (arg1 == 0) {
        u8 sp1C[0xC];
        u8* pPos = (u8*)fn_802922EC(lbl_804BF868);
        *(f32*)(pThis + 0x54) = *(f32*)(pPos + 0x0);
        *(f32*)(pThis + 0x58) = *(f32*)(pPos + 0x4);
        *(f32*)(pThis + 0x5C) = *(f32*)(pPos + 0x8);
        fn_80296E30(sp1C, fn_80292294(lbl_804BF868), pThis + 0x54);
        fn_802A37C8(pThis + 0x40, sp1C);
        *(f32*)(pThis + 0x3C) = fn_802A3864(pThis + 0x40);
        if (arg2 == 0) {
            bool ok = true;
            bool inRange = false;
            u32 state = *(u16*)(pThis + 0x6C);
            u32 mode = state + 0xFFFA;

            if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
                inRange = true;
            }
            if (!inRange && state != 9) {
                ok = false;
            }
            if (!ok) {
                f32 t3 = lbl_804C4230 -
                         lbl_804C4244 * fn_802A3CF4(lbl_804C42A8,
                                                   lbl_804C4230 * RPUtlRandom::getF32());
                f32 t2 = lbl_804C42AC * t3;
                f32 m = lbl_804C4270 * t2;
                f32 t1 = *(f32*)(pThis + 0x3C) + m;
                *(f32*)(pThis + 0x3C) = t1;
                fn_802A3894(pThis + 0x40, t1, t2, t3);
            }
        }
        f32 t = -*(f32*)(pThis + 0x44);
        *(f32*)(pThis + 0x4C) = *(f32*)(pThis + 0x40);
        *(f32*)(pThis + 0x48) = t;
        fn_802A8E34(lbl_804BF900, t);
    }
    u8 sp8[8];
    fn_802A39E0(sp8, pThis + 0x54);
    fn_802A3DE4(lbl_804BF908, sp8, 0, 0, pThis + 0x6C, 0);
    u8* p88 = *(u8**)(pThis + 0x88);
    u8* q = *(u8**)(p88 + 0x4C);
    *(f32*)(q + 0x0) = *(f32*)(pThis + 0x54);
    *(f32*)(q + 0x4) = *(f32*)(pThis + 0x58);
    *(f32*)(q + 0x8) = *(f32*)(pThis + 0x5C);
    u8* p88b = *(u8**)(pThis + 0x88);
    u16 s = *(u16*)(pThis + 0x6C);
    *(u16*)(p88b + 0x92) = s;
    *(u16*)(p88b + 0x90) = s;
    f32 c;
    f32 b;
    f32 a;
    a = *(f32*)(pThis + 0x54);
    b = *(f32*)(pThis + 0x58);
    c = *(f32*)(pThis + 0x5C);
    u16 s2 = *(u16*)(pThis + 0x6C);
    *(f32*)(pThis + 0x60) = a;
    *(f32*)(pThis + 0x64) = b;
    *(f32*)(pThis + 0x68) = c;
    *(u16*)(pThis + 0x6E) = s2;
    u8 sp10[0xC];
    fn_8029FC08(pThis, sp10);
    fn_8029F788(pThis, sp10, 1);
}

void fn_802A0B94(u8* pThis) {
    fn_802B1648(*(void**)(pThis + 0x28));
}

void fn_8029FBEC(float* pDst, float* pSrc) {
    float y = -pSrc[1];
    float x = -pSrc[0];
    pDst[1] = y;
    pDst[0] = x;
}

void fn_802A0128(u8* pThis, int idx) {
    int* pEntry = (int*)(pThis + idx * 4);
    if (pEntry[1] >= 1 || *(int*)(pThis + 0x14) != 0 || *(int*)(pThis + 0x18) != 0) {
        return;
    }
    pEntry[1] = 1;
}

void fn_802A0164(u8* pThis, int idx) {
    int* pEntry = (int*)(pThis + idx * 4);
    if (pEntry[1] >= 2 || *(int*)(pThis + 0x14) != 0 || *(int*)(pThis + 0x18) != 0) {
        return;
    }
    pEntry[1] = 2;
}

float fn_802A0F18() {
    return lbl_804C4230;
}

float fn_802A0F20() {
    return lbl_804C4230;
}

int fn_802A0F28() {
    return 0;
}

float fn_802A0F30(u8* pThis) {
    return *(float*)(pThis + 0x34);
}

void fn_802A0F38(u8* pThis, u32 time, float value) {
    moveValue__17RPSndMoveValueF32FfUl(pThis + 0x20, value, time);
}

void fn_802A21FC() {
    lbl_804BF8C8 = lbl_804C42B4;
}

float fn_802A2208(u8* pThis) {
    float (*pfn)(u8*) = fn_802A0F30;
    return pfn(pThis - 0x3C);
}

void* fn_802A0CA8(u8* pThis) {
    u8* pObj = pThis;
    return getNthController__Q23EGG17CoreControllerMgrFi(
        sInstance__Q23EGG17CoreControllerMgr, *(int*)(pObj + 0x84));
}

void fn_8029F73C(u8* pThis, s32 arg) {
    u8 sp8[0x10];
    fn_8029FC08(pThis, sp8);
    fn_8029F788(pThis, sp8, arg);
}

void* fn_802A20EC(u8* pThis, s32 freeFlag) {
    if (pThis != NULL) {
        if (pThis != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pThis, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pThis);
        }
    }
    return pThis;
}

void fn_802A01A0(u8* pThis, int idx) {
    int* pEntry = (int*)(pThis + idx * 4);
    if (pEntry[1] >= 3 || *(int*)(pThis + 0x14) != 0 || *(int*)(pThis + 0x18) != 0) {
        return;
    }
    fn_802A0040(pThis, idx);
    pEntry[1] = 3;
}

void fn_8029FF70(u8* pThis) {
    for (s32 i = 0; i < 8; i++) {
        if (*(s32*)(pThis + i * 4 + 4) == 1) {
            fn_802A0040(pThis, i);
        }
    }
}

void fn_8029FFD8(u8* pThis) {
    for (s32 i = 0; i < 8; i++) {
        if (*(s32*)(pThis + i * 4 + 4) == 2) {
            fn_802A0040(pThis, i);
        }
    }
}

void fn_802A0F40(u8* pThis, s32 arg) {
    for (s32 i = 0; i < ((GolSoundList*)pThis)->count; i++) {
        u8* pObj = ((GolSoundList*)pThis)->entries[i];
        if (pObj != NULL) {
            if (pObj != NULL) {
                ((IGolSoundActor*)pObj)->V4(arg);
            }
        }
    }
}

void fn_802A1078(u8* pThis, u32 id, s32 arg) {
    for (s32 i = 0; i < ((GolSoundList*)pThis)->count; i++) {
        u8* pObj = ((GolSoundList*)pThis)->entries[i];
        if (pObj != NULL &&
            (pObj != NULL ? *(u32*)(pObj + 0x78) : 0xFFFFFFFF) == id && pObj != NULL) {
            ((IGolSoundActor*)pObj)->V4(arg);
        }
    }
}

void fn_802A1108(u8* pThis, u32 id, s32 arg) {
    for (s32 i = 0; i < ((GolSoundList*)pThis)->count; i++) {
        u8* pObj = ((GolSoundList*)pThis)->entries[i];
        if (pObj != NULL &&
            (pObj != NULL ? *(u32*)(pObj + 0x78) : 0xFFFFFFFF) == id && pObj != NULL) {
            ((IGolSoundActor*)pObj)->V4(arg);
        }
    }
}


//! @brief Finds the first free entry of the sound handle list
static inline void** GolFindFreeEntry(GolSoundHolder* pObj) {
    for (s32 i = 0; i < pObj->count; i++) {
        if (pObj->entries[i] == NULL) {
            return &pObj->entries[i];
        }
    }
    return NULL;
}

//! @brief Starts the given sound in the first free handle and sets its remotes
void* fn_802A1D30(u8* pThis, u32 id, s32 arg) {
    GolSoundHolder* pObj = (GolSoundHolder*)pThis;

    if (pObj->flag != 0) {
        return NULL;
    }
    void** pHandle = GolFindFreeEntry(pObj);
    if (pHandle != NULL) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (u8*)spSoundArchivePlayer__12RPSndUtility + 0xC, pHandle, id, NULL, NULL, NULL);
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->startable.V0();
            if (*(void**)pHandle != NULL) {
                ((IGolStartedSound*)*(void**)pHandle)->V12(0, value);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->startable.V1();
            if (*(void**)pHandle != NULL) {
                ((IGolStartedSound*)*(void**)pHandle)->V13(value);
            }
        }
        void* pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 255.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 255.0f;
            f32 fC = (f32)(param >> 24) / 255.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, pHandle, arg, fA, fC, fB);
        }
        return pHandle;
    }
    return NULL;
}

/**
 * @brief Starts the given sound in the first free handle and sets its remotes
 *
 * @param pThis Golfer
 * @param id Sound id
 */
void* fn_802A1F10(u8* pThis, u32 id) {
    GolSoundHolder* pObj = (GolSoundHolder*)pThis;

    if (pObj->flag != 0) {
        return NULL;
    }
    void** pHandle = GolFindFreeEntry(pObj);
    if (pHandle != NULL) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (u8*)spSoundArchivePlayer__12RPSndUtility + 0xC, pHandle, id, NULL,
            NULL, NULL);
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->startable.V0();
            if (*(void**)pHandle != NULL) {
                ((IGolStartedSound*)*(void**)pHandle)->V12(0, value);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->startable.V1();
            if (*(void**)pHandle != NULL) {
                ((IGolStartedSound*)*(void**)pHandle)->V13(value);
            }
        }
        void* pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 255.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 255.0f;
            f32 fC = (f32)(param >> 24) / 255.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, pHandle, *(u32*)(pThis + 0x70),
                fA, fC, fB);
        }
        return pHandle;
    }
    return NULL;
}

/**
 * @brief Starts the given sound in the first free handle and sets its remotes
 *
 * @param pThis Golfer
 * @param id Sound id
 */
void* fn_802A13A0(u8* pThis, u32 id) {
    GolSoundHolder* pObj = (GolSoundHolder*)pThis;

    if (pObj->flag != 0) {
        return NULL;
    }
    void** pHandle = GolFindFreeEntry(pObj);
    if (pHandle != NULL) {
        detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (u8*)spSoundArchivePlayer__12RPSndUtility + 0xC, pHandle, id, NULL,
            NULL, NULL);
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->startable.V0();
            if (*(void**)pHandle != NULL) {
                ((IGolStartedSound*)*(void**)pHandle)->V12(0, value);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->startable.V1();
            if (*(void**)pHandle != NULL) {
                ((IGolStartedSound*)*(void**)pHandle)->V13(value);
            }
        }
        void* pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 255.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 255.0f;
            f32 fC = (f32)(param >> 24) / 255.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, pHandle, *(u32*)(pThis + 0x70),
                fA, fC, fB);
        }
        return pHandle;
    }
    return NULL;
}



/**
 * @brief Starts the sound in the handle at an index and sets its remotes
 *
 * @param pThis Golfer
 * @param id Sound id
 * @param index Handle index
 */
void* fn_802A1198(u8* pThis, u32 id, s32 index) {
    GolSoundHolder* pObj = (GolSoundHolder*)pThis;

    if (pObj->flag != 0) {
        return NULL;
    }
    void* pMgr;
    void** pHandle;
    if (index >= pObj->count) {
        system_halt((char*)lbl_803C7DC0, 0x9F, (char*)lbl_803C7DAC);
    }
    if (index < pObj->count) {
        pHandle = &pObj->entries[index];
        u8* pSound = (u8*)*pHandle;
        if (pSound != NULL && pSound != NULL) {
            ((IGolSoundActor*)pSound)->V4(0);
        }
    } else {
        pHandle = NULL;
    }
    if (pHandle != NULL) {
        detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (u8*)spSoundArchivePlayer__12RPSndUtility + 0xC, pHandle, id, NULL, NULL,
            NULL);
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->startable.V0();
            if (*(void**)pHandle != NULL) {
                ((IGolStartedSound*)*(void**)pHandle)->V12(0, value);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->startable.V1();
            if (*(void**)pHandle != NULL) {
                ((IGolStartedSound*)*(void**)pHandle)->V13(value);
            }
        }
        pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C4234;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C4234;
            f32 fC = (f32)(param >> 24) / lbl_804C4234;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, pHandle, *(u32*)(pThis + 0x70), fA,
                fC, fB);
        }
        return pHandle;
    }
    return NULL;
}

s32 fn_8029EB80(u8* pThis, s32 dir) {
    if (dir != 0) {
        if (lbl_804C4228 == *(float*)(pThis + 0x74)) {
            fn_802B134C(*(void**)(pThis + 0x28));
        }
        float f = *(float*)(pThis + 0x74) + lbl_804C4250;
        *(float*)(pThis + 0x74) = (f > lbl_804C4230) ? lbl_804C4230 : f;
    } else {
        if (lbl_804C4230 == *(float*)(pThis + 0x74)) {
            fn_802B1290(*(void**)(pThis + 0x28));
        }
        float f = *(float*)(pThis + 0x74) - lbl_804C4250;
        *(float*)(pThis + 0x74) = (f < lbl_804C4228) ? lbl_804C4228 : f;
    }
    return 1;
}

void fn_802A0FC8(u8* pThis, char* pLabel, s32 arg) {
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(spSoundArchivePlayer__12RPSndUtility), pLabel);
    if (id != 0xFFFFFFFF) {
        GolSoundList* pList = (GolSoundList*)pThis;
        for (s32 i = 0; i < pList->count; i++) {
            u8* pObj = pList->entries[i];
            if (pObj != NULL &&
                (pObj != NULL ? *(u32*)(pObj + 0x78) : 0xFFFFFFFF) == id && pObj != NULL) {
                ((IGolSoundActor*)pObj)->V4(arg);
            }
        }
    }
}

void fn_802A0DB8(u8* pThis) {
    if (((IGolSoundStartable*)(pThis + 0x20))->V0() != 0) {
        for (s32 i = 0; i < ((GolSoundList*)pThis)->count; i++) {
            if (((GolSoundList*)pThis)->entries[i] != NULL) {
                u8 handle[8];
                __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle(
                    handle, &((GolSoundList*)pThis)->entries[i]);
                float volume = *(float*)(pThis + 0x34);
                if (*(void**)handle != NULL) {
                    SetTrackVolume__Q44nw4r3snd6detail8SeqSoundFUlf(*(void**)handle, 0xFFFF, volume);
                }
                DetachSound__Q34nw4r3snd14SeqSoundHandleFv(handle);
            }
        }
    }
}

void fn_802A0E68(u8* pThis) {
    if (((IGolSoundStartable*)(pThis + 0x20))->V0() != 0) {
        for (s32 i = 0; i < ((GolSoundList*)pThis)->count; i++) {
            if (((GolSoundList*)pThis)->entries[i] != NULL) {
                u8 handle[8];
                __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle(
                    handle, &((GolSoundList*)pThis)->entries[i]);
                float volume = *(float*)(pThis + 0x34);
                if (*(void**)handle != NULL) {
                    SetTrackVolume__Q44nw4r3snd6detail8SeqSoundFUlf(*(void**)handle, 0xFFFF, volume);
                }
                DetachSound__Q34nw4r3snd14SeqSoundHandleFv(handle);
            }
        }
    }
}



u8* fn_8029E8DC(u8* pThis, u32 id) {
    GolSoundList* pList = (GolSoundList*)pThis;
    s32 count = pList->count;
    u8* pSlot = NULL;
    s32 i;

    for (i = 0; i < count; i++) {
        u8* pObj = *(u8**)(pThis + 0x48 + i * 4);
        if (pObj != NULL &&
            (pObj != NULL ? *(u32*)(pObj + 0x78) : 0xFFFFFFFF) == id) {
            pSlot = pThis + 0x48 + i * 4;
            break;
        }
    }
    if (pSlot == NULL) {
        if (*(u8*)(pThis + 0x10) != 0) {
            return NULL;
        }
        for (i = 0; i < count; i++) {
            if (*(u8**)(pThis + 0x48 + i * 4) == NULL) {
                pSlot = pThis + 0x48 + i * 4;
                break;
            }
        }
    }
    if (pSlot == NULL) {
        return NULL;
    }
    detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        (u8*)spSoundArchivePlayer__12RPSndUtility + 0xC, pSlot, id, NULL, NULL, NULL);
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        spInstance__13RPSndAudioMgr, GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(spSoundArchivePlayer__12RPSndUtility), id);
    if ((param & 0xFFFF0000) != 0) {
        f32 a = (f32)((param >> 9) & 0x7F) / 255.0f;
        f32 b = (f32)((param >> 17) & 0x7F) / 255.0f;
        f32 c = (f32)(param >> 24) / 255.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pSlot, *(u32*)(pThis + 0x70), a, b, c);
    }
    return pSlot;
}


//! @brief Finds the handle slot holding a sound id
static inline void** GolFindById(GolSoundHolder* pObj, u32 id) {
    for (s32 i = 0; i < pObj->count; i++) {
        if (pObj->entries[i] != NULL &&
            (pObj->entries[i] != NULL ? *(u32*)((u8*)pObj->entries[i] + 0x78)
                                      : (u32)-1) == id) {
            return &pObj->entries[i];
        }
    }
    return NULL;
}

/**
 * @brief Starts a sound by id and sends its remote parameters
 *
 * @param pThis Golfer
 * @param id Sound id
 * @param arg Remote send argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_8029EEE8(u8* pThis, u32 id, u32 arg) {
    GolSoundHolder* pObj = (GolSoundHolder*)pThis;
    void* pMgr;
    void** pHandle = NULL;
    pHandle = GolFindById(pObj, id);
    if (pHandle == NULL) {
        if (pObj->flag) {
            return NULL;
        }
        pHandle = GolFindFreeEntry(pObj);
    }
    if (pHandle != NULL) {
        detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (u8*)spSoundArchivePlayer__12RPSndUtility + 0xC, pHandle, id, NULL,
            NULL, NULL);
        pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 255.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 255.0f;
            f32 fC = (f32)(param >> 24) / 255.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, pHandle, arg, fA, fC, fB);
        }
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Holds the sound matching a label and sets its remotes
 *
 * @param pThis Golfer
 * @param pLabel Sound label
 * @param arg Remote send argument
 */
void* fn_802A157C(u8* pThis, char* pLabel, u32 arg) {
    GolSoundHolder* pObj = (GolSoundHolder*)pThis;
    void** pHandle = NULL;
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id != (u32)-1) {
        pHandle = GolFindById(pObj, id);
        if (pHandle == NULL) {
            if (pObj->flag) {
                return NULL;
            }
            pHandle = GolFindFreeEntry(pObj);
        }
        if (pHandle != NULL) {
            detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                (u8*)spSoundArchivePlayer__12RPSndUtility + 0xC, pHandle, id,
                NULL, NULL, NULL);
            id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
                GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                    spSoundArchivePlayer__12RPSndUtility),
                pLabel);
            u32 param = 0;
            if (id != (u32)-1) {
                void* pMgr = spInstance__13RPSndAudioMgr;
                void* pArchive =
                    GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                        spSoundArchivePlayer__12RPSndUtility);
                param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
                    pMgr, pArchive, id);
            }
            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C4234;
                f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C4234;
                f32 fC = (f32)(param >> 24) / lbl_804C4234;
                setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                    spInstance__15RPSndSpeakerMgr, pHandle, arg, fA, fC, fB);
            }
            return pHandle;
        }
    }
    return NULL;
}


/**
 * @brief Holds the sound matching a label and sets its remotes
 *
 * @param pThis Golfer
 * @param pLabel Sound label
 */
void* fn_802A1778(u8* pThis, char* pLabel) {
    GolSoundHolder* pObj = (GolSoundHolder*)pThis;
    void* pMgr;
    void** pHandle = NULL;
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id != (u32)-1) {
        pHandle = GolFindById(pObj, id);
        if (pHandle == NULL) {
            if (pObj->flag) {
                return NULL;
            }
            pHandle = GolFindFreeEntry(pObj);
        }
        if (pHandle != NULL) {
            detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                (u8*)spSoundArchivePlayer__12RPSndUtility + 0xC, pHandle, id,
                NULL, NULL, NULL);
            id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
                GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                    spSoundArchivePlayer__12RPSndUtility),
                pLabel);
            u32 param = 0;
            if (id != (u32)-1) {
                pMgr = spInstance__13RPSndAudioMgr;
                void* pArchive =
                    GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                        spSoundArchivePlayer__12RPSndUtility);
                param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
                    pMgr, pArchive, id);
            }
            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C4234;
                f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C4234;
                f32 fC = (f32)(param >> 24) / lbl_804C4234;
                setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                    spInstance__15RPSndSpeakerMgr, pHandle,
                    *(u32*)(pThis + 0x70), fA, fC, fB);
            }
            return pHandle;
        }
    }
    return NULL;
}


/**
 * @brief Holds the given sound in the matching or first free handle and sets
 * its remotes
 *
 * @param pThis Golfer
 * @param id Sound id
 */
void* fn_802A1970(u8* pThis, u32 id) {
    GolSoundHolder* pObj = (GolSoundHolder*)pThis;
    void* pMgr;
    void** pHandle = NULL;
    pHandle = GolFindById(pObj, id);
    if (pHandle == NULL) {
        if (pObj->flag) {
            return NULL;
        }
        pHandle = GolFindFreeEntry(pObj);
    }
    if (pHandle != NULL) {
        detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (u8*)spSoundArchivePlayer__12RPSndUtility + 0xC, pHandle, id, NULL,
            NULL, NULL);
        pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C4234;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C4234;
            f32 fC = (f32)(param >> 24) / lbl_804C4234;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, pHandle, *(u32*)(pThis + 0x70),
                fA, fC, fB);
        }
        return pHandle;
    }
    return NULL;
}


f32 fn_8029E6D8(u8* pThis) {
    struct Vec2 {
        f32 x;
        f32 z;
    } v;
    u8* pPos = (u8*)fn_80292294(lbl_804BF868);
    v.z = *(f32*)(pThis + 0x5C) - *(f32*)(pPos + 0x8);
    v.x = *(f32*)(pThis + 0x54) - *(f32*)(pPos + 0x0);
    f32 sq = v.x * v.x + v.z * v.z;
    return sq <= lbl_804C4228 ? lbl_804C4228 : sq * FrSqrt__Q24nw4r4mathFf(sq);
}

f32 fn_8029E760(u8* pThis) {
    u8* pPos = (u8*)fn_80292294(lbl_804BF868);
    f32 sq = PSVECSquareDistance(pThis + 0x54, pPos);
    return sq <= lbl_804C4228 ? lbl_804C4228 : sq * FrSqrt__Q24nw4r4mathFf(sq);
}

void fn_8029F41C(u8* pThis) {
    fn_802B0F94(*(void**)(pThis + 0x28), fn_802A9898(0), *(u8*)(pThis + 0x80));
    if (fn_802A2710() == 0) {
        fn_802B23C8(*(void**)(pThis + 0x8C));
        fn_802B1F78(*(void**)(pThis + 0x8C));
        return;
    }
    fn_802B2350(*(void**)(pThis + 0x8C));
}

void fn_802A0040(u8* pThis, int idx) {
    if (idx != 4 && idx != 5) {
        if (*(s32*)(pThis + 0x14) != 0) {
            return;
        }
        if (*(s32*)(pThis + 0x18) != 0) {
            return;
        }
    } else {
        if (idx != 4 && *(s32*)(pThis + 0x18) != 0) {
            return;
        }
    }
    if (*(s32*)(pThis + 0x1C) != 0 && idx != 3 && idx != 0 && idx != 5) {
        return;
    }
    switch (idx) {
    case 0:
        fn_802B7E8C(*(void**)(pThis + 0xC4), 0x59);
        break;
    case 1:
        fn_802B7E8C(*(void**)(pThis + 0xC4), 0x5A);
        break;
    case 2:
        fn_802B7E8C(*(void**)(pThis + 0xC4), 0x5B);
        break;
    case 3:
        fn_802B7E8C(*(void**)(pThis + 0xC4), 0x60);
        break;
    case 4:
        fn_802B7E8C(*(void**)(pThis + 0xC4), 0x5C);
        break;
    case 5:
        fn_802B7E8C(*(void**)(pThis + 0xC4), 0x5D);
        break;
    case 6:
        fn_802B7E8C(*(void**)(pThis + 0xC4), 0x5F);
        break;
    case 7:
        fn_802B7E8C(*(void**)(pThis + 0xC4), 0x5E);
        break;
    }
}

int fn_8029EC30(u8* pThis) {
    u8* p5 = *(u8**)((u8*)lbl_804BF890 + 0x6B4);
    u8* pObj = *(u8**)(pThis + 0x8C);
    if (*(u8*)(pObj + 0x40) != 0) {
        if (*(s32*)((u8*)lbl_804BF900 + 0x1C) == 3) {
            if (fn_802B1A0C(pObj)) {
                *(u8*)(pThis + 0x34) = 1;
                *(u8*)(pThis + 0x35) = 0;
            }
        } else {
            bool cond = *(s32*)(p5 + 0x138) == 0 && *(s32*)(p5 + 0x114) >= 0;
            if (cond) {
                if (*(s32*)(p5 + 0x58) > *(s32*)(p5 + 0x11C)) {
                    *(u8*)(pThis + 0x34) = 1;
                    *(u8*)(pThis + 0x35) = 0;
                }
            }
        }
    }
    void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
        sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pThis + 0x84));
    if (fn_802B4794(*(void**)(pThis + 0x8C), pCtrl, pThis + 0x90)) {
        *(u8*)(pThis + 0x34) = 0;
        *(u8*)(pThis + 0x35) = 1;
        return 1;
    }
    return 0;
}

void fn_8029EACC(u8* pThis) {
    void* pObj = *(void**)(pThis + 0x28);
    s32 frames = 0x78;
    if (*(s32*)((u8*)lbl_804BF900 + 0x1C) == 3) {
        frames = 0x3C;
    }
    fn_802B0DD0(pObj, *(f32*)(pThis + 0x90) * (f32)frames);

    f32 x = lbl_804C4230 - *(f32*)(pThis + 0xC0) / lbl_804C4240;
    if (x > lbl_804C4230) {
        fn_802B0950(*(void**)(pThis + 0x28), x - lbl_804C4230, lbl_804C4244 - x, lbl_804C4228);
    } else {
        fn_802B0950(*(void**)(pThis + 0x28), lbl_804C4228, x, lbl_804C4230 - x);
    }
}

void fn_8029E7D0(u8* pThis) {
    switch (*(u16*)(pThis + 0x6C)) {
    case 15:
        (*(IGolPlayerAction**)(pThis + 0xC4))->V17(0x62);
        break;
    case 6:
    case 9:
        (*(IGolPlayerAction**)(pThis + 0xC4))->V17(0x63);
        break;
    case 2:
        if (*(s32*)(pThis + 0x70) >= 3) {
            (*(IGolPlayerAction**)(pThis + 0xC4))->V17(0x61);
            break;
        }
        // fallthrough
    default:
        (*(IGolPlayerAction**)(pThis + 0xC4))->V17(0x64);
        break;
    }

    if (fn_8029D490()) {
        (*(IGolPlayerAction**)(pThis + 0xC4))->V17(0x65);
    }
    if (fn_8029D464()) {
        (*(IGolPlayerAction**)(pThis + 0xC4))->V17(0x66);
    }
}


}

/**
 * @brief Destroys the golfer, releasing its sound handles and list entry
 */
extern "C" u8* fn_802A2148(u8* pObj, s32 deleteFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                if (pObj + 0x3C != NULL) {
                    *(u32*)(pObj + 0x40) = 0;
                    *(u32*)(pObj + 0x44) = 0;
                    __destroy_arr(pObj + 0x48,
                                  (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4,
                                  0xA);
                }

                if (pObj != NULL) {
                    *(void**)pObj = __vt__19RPSndAudioActorBase;
                    List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                        sActorList__19RPSndAudioActorBase, pObj);
                    __dt__Q23EGG8DisposerFv(pObj, 0);
                }
            }
        }

        if (deleteFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Creates the golfer's Mii model and icon
 *
 * @param pThis Golfer
 * @param playerNo Player slot
 */
extern "C" void fn_802A0B9C(u8* pThis, u8 playerNo) {
    u8* pKokeshiMgr = (u8*)fn_801F9390(lbl_804BF740);
    // Mii generation parameters (RPSysKokeshiGenInfo layout; its header
    // cannot be included here because of a PSVECSquareDistance clash)
    u8 info[0x68];

    __ct__19RPSysKokeshiGenInfoFv(info);
    *(s32*)((u8*)&info + 0x0) = 0;
    *(u8*)((u8*)&info + 0x4) = playerNo;
    *(u16*)((u8*)&info + 0x18) = 2;
    *(u32*)((u8*)&info + 0x1C) = 1;
    *(u16*)((u8*)&info + 0x2C) = 0x80;
    *(u16*)((u8*)&info + 0x2E) = 0x80;
    *(u32*)((u8*)&info + 0x30) = 0xE0;
    *(u32*)((u8*)&info + 0x38) = 1;
    *(u32*)((u8*)&info + 0x3C) = 0;
    *(u32*)((u8*)&info + 0x4C) = 0;
    *(u32*)((u8*)&info + 0x44) = 0;
    *(u32*)((u8*)&info + 0x34) = 0x21;

    u8* pModel = (u8*)::operator new(0x100);
    if (pModel != NULL) {
        pModel = (u8*)fn_802B18B4(pModel, &info);
    }
    *(void**)(pThis + 0x28) = pModel;

    u8* pIcon = (u8*)::operator new(0xA8);
    if (pIcon != NULL) {
        pIcon = (u8*)__ct__16RPSysKokeshiIconFPC19RPSysKokeshiGenInfo(pIcon,
                                                                      &info);
    }
    *(void**)(pThis + 0x2C) = GetResTIMG__16RPSysKokeshiIconFv(pIcon);

    *(u8*)(pThis + 0x80) = (u8)fn_801F8494(pKokeshiMgr);

    s32 idx = fn_801F93C4(lbl_804BF740, playerNo);
    *(s32*)(pThis + 0x84) = idx;
    u8* pAction = *(u8**)(pThis + 0xC4);
    *(u32*)(pAction + 0x70) = 1 << idx;

    __dt__19RPSysKokeshiGenInfoFv(info, -1);
}
