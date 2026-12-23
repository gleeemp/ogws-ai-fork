#include <types.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerModel.h>
#include <Pack/RPSports/RPGolScene/RPGolPowerBar.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

#include <egg/core/eggController.h>

#include <nw4r/math.h>
#include <nw4r/snd.h>
#include <nw4r/ut.h>




//! @brief Dummy polymorphic view of a sound startable with float getters
class IGolSoundStart {
public:
    virtual f32 V0();
    virtual f32 V1();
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




// Extern Functions
extern "C" void* fn_801F9390(void* pMgr);
extern "C" void* fn_802B18B4(void* pObj, void* pInfo);
extern "C" int fn_801F8494(void* pMgr);
extern "C" int fn_801F93C4(void* pMgr, int playerNo);
extern "C" void fn_802B1A34(void* pObj);
extern "C" void fn_802B2644(void* pObj);
extern "C" void fn_802B4988(void* pObj);
extern "C" void fn_802B1648(void* pObj);
extern "C" void fn_802B2A40(void* pObj, int arg);
extern "C" int fn_8029D0E0(void* pObj);
extern "C" nw4r::math::VEC3* fn_80292294(s32 id);
extern "C" int fn_802A9898(int arg);
extern "C" void fn_802B0F94(void* pObj, int arg, u8 arg2);
extern "C" int fn_802A2710();
extern "C" void fn_802B23C8(void* pObj);
extern "C" void fn_802B1F78(void* pObj);
extern "C" void fn_802B2350(void* pObj);
extern "C" u32 getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(void* pThis, void* pArchive, u32 id);
extern "C" void fn_8029FC08(RPGolPlayer* pThis, void* pOut);
extern "C" void fn_8029F788(RPGolPlayer* pThis, const nw4r::math::VEC3* pIn, s32 arg);
extern "C" int fn_80297074(RPGolSimulateManagerObj* pObj);
extern "C" f32 fn_802A35A8(const nw4r::math::VEC2* pVecA,
                           const nw4r::math::VEC3* pVecB);
extern "C" nw4r::math::VEC3* fn_802922EC(s32 id);
extern "C" void fn_80296E30(void* pOut, const void* pSrc, void* pVec);
extern "C" f32 fn_8029605C(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut);
extern "C" void fn_802A37C8(void* pObj, void* pIn);
extern "C" f32 fn_802A3864(void* pObj);
extern "C" void fn_802A39E0(void* pOut, void* pVec);
extern "C" f32 fn_802A3CF4(f32 a, f32 b);
extern "C" s32 fn_802A3DE4(void* pObj, void* pIn, void* pArg3, int b, void* pOut, int c);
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
extern "C" void fn_802A0040(RPGolPlayer* pThis, int idx);
extern "C" void fn_802B134C(void* pObj);
extern "C" void fn_802B1290(void* pObj);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__Q23EGG8DisposerFv(void* pObj, s32 freeFlag);
// TODO(fork): mangled dtor kept: this unit passes its address to __destroy_arr, and a
// destructor's address has no C++ spelling.
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle);
extern "C" void* GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(void* pPlayer);
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" u8 lbl_803C7DAC[];
extern "C" u8 lbl_803C7DC0[];
extern "C" void fn_802B4CB0(void* pObj);
extern "C" int fn_802922B4(s32 id);
extern "C" void* fn_802922C8(s32 id);
extern "C" f32 fn_801F8360(void* pMgr, int arg);
extern "C" void fn_802B08A0(void* pObj, u8 arg);
extern "C" s32 fn_80297124(RPGolSimulateManagerObj* pObj);
extern "C" u32 fn_802973C0(RPGolSimulateManagerObj* pObj);
extern "C" s32 fn_802974B0(u8* pObj, nw4r::math::VEC3* pOutPos, u16* pOutType);
extern "C" f32 fn_8029792C();
extern "C" u32 fn_802AA614(RPGolClub7E88* pObj, nw4r::math::VEC3* pPos, u16 mode);
extern "C" s32 fn_8029D3AC();
extern "C" s32 fn_802A53BC(RPGolClub7E88* pObj, const f32* pA, const f32* pB,
                           s32 arg6, f32* pOutPos, f32* pOutVec,
                           u16* pOutIndex, f32* pOutAngle, f32 value0,
                           f32 angle, f32 endAngle, f32 value3);
extern "C" void fn_80295680(f32* pMtx, const nw4r::math::VEC3* pVecA,
                            const nw4r::math::VEC3* pVecB);
extern "C" void fn_80295388(f32* pMtx, const f32* pMtx2);
extern "C" void fn_802955D0(nw4r::math::VEC3* pMtx,
                            const nw4r::math::VEC3* pVecA,
                            const nw4r::math::VEC3* pVecB);
extern "C" void fn_802959D0(f32* pOut, const f32* pMtxA, const f32* pMtxB);
extern "C" void fn_80295304(const f32* pMtx, Quaternion* pOut);
extern "C" void fn_80295994(f32* pMtx, const f32* pVec);
extern "C" f32 fn_80295D74(const nw4r::math::VEC3* pVecA,
                           const nw4r::math::VEC3* pVecB,
                           const nw4r::math::VEC3* pVecC);
extern "C" f32 fn_802A3B84(f32 x);

// Extern Data
extern "C" {
void* lbl_804BF740;
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside the
// class's own constructor.
u8 __vt__19RPSndAudioActorBase[];
float lbl_804C4230;
float lbl_804C42B4;
float lbl_804BF8C8;
float lbl_804C4228;
float lbl_804C4250;
void* spSoundArchivePlayer__12RPSndUtility;
void* spInstance__13RPSndAudioMgr;
s32 lbl_804BF868;
RPGolClub* lbl_804BF900;
RPGolSimulateManager* lbl_804BF890;
RPGolPlayerUnk948* lbl_804BF948;
void* lbl_804BF8D0;
RPGolConfig* lbl_804BF8C4;
float lbl_804C42A4;
float lbl_804C4254;
float lbl_804C4258;
float lbl_804C425C;
float lbl_804C4240;
float lbl_804C4244;
float lbl_804C4248;
RPGolClub7E88* lbl_804BF908;
float lbl_804C4270;
u32 lbl_804C4450;
float lbl_804C42A8;
float lbl_804C42AC;
float lbl_804C4234;
float lbl_804C4260;
float lbl_804C42B0;
float lbl_804C422C;
}

extern "C" {

void fn_8029E62C(RPGolPlayer* pThis, u8 flag) {
    pThis->mUnk35 = flag;
    pThis->mUnk34 = 0;
}

void fn_8029E63C(RPGolPlayer* pThis) {
    fn_802B1A34(pThis->mpUnk8C);
}

void fn_8029E644(RPGolPlayer* pThis) {
    pThis->mUnk37 = 1;
    pThis->mUnk78 = fn_8029D0E0(pThis) * 3;
}

void fn_8029E684(RPGolPlayer* pThis) {
    pThis->mUnk37 = 1;
}

bool fn_8029E690(RPGolPlayer* pThis) {
    return fn_8029D0E0(pThis) * 3 <= pThis->mUnk7C;
}

bool fn_8029EA9C(RPGolPlayer* pThis) {
    s32 state = pThis->mpUnk8C->field_0x1A4;
    bool result = true;
    if (state != 0 && state != 4) {
        result = false;
    }
    return result;
}

void fn_8029EA94(RPGolPlayer* pThis) {
    fn_802B2644(pThis->mpUnk8C);
}

void fn_8029EAC0(RPGolPlayer* pThis) {
    fn_802B2A40(pThis->mpUnk8C, 1);
}


void fn_802A0200(RPGolPlayer* pThis, s32 flag) {
    u8 sp8[0x10];

    if (flag == 0) {
        fn_80291690((void*)lbl_804BF868);
    }
    if (flag == 0) {
        f32 zero = lbl_804C4228;
        pThis->mUnk74 = zero;
        pThis->mUnk90 = zero;
        fn_802B4AAC(pThis->mpUnk8C, pThis->mUnk80);
        fn_802B08E8(pThis->mpUnk28);
    }
    fn_8029FC08(pThis, sp8);
    fn_8029F788(pThis, (const nw4r::math::VEC3*)sp8, flag == 0);
    pThis->mUnk70 = fn_80290FAC((void*)lbl_804BF868, &pThis->mUnk54, lbl_804C42A4);

    RPGolPlayerCtl* pCtl = lbl_804BF948->mpCtl;
    pCtl->mUnk40 = pThis->mUnk80 == 0;

    bool b = false;
    u32 mode = pThis->mUnk6C + 0xFFFA;
    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
        b = true;
    }
    pCtl->mUnkC4 = !b;

    pThis->mUnk04[0] = 0;
    pThis->mUnk04[1] = 0;
    pThis->mUnk04[2] = 0;
    pThis->mUnk04[3] = 0;
    pThis->mUnk04[4] = 0;
    pThis->mUnk04[5] = 0;
    pThis->mUnk04[6] = 0;
    pThis->mUnk04[7] = 0;
}

void fn_802A0318(RPGolPlayer* pThis) {
    fn_802B4988(pThis->mpUnk8C);
}


void fn_802A0674(RPGolPlayer* pThis, s32 arg1, s32 arg2) {
    if (arg1 == 0) {
        u8 sp1C[0xC];
        nw4r::math::VEC3* pPos = fn_802922EC(lbl_804BF868);
        pThis->mUnk54.x = pPos->x;
        pThis->mUnk54.y = pPos->y;
        pThis->mUnk54.z = pPos->z;
        fn_80296E30(sp1C, fn_80292294(lbl_804BF868), &pThis->mUnk54);
        fn_802A37C8(pThis->mUnk40, sp1C);
        pThis->mUnk3C = fn_802A3864(pThis->mUnk40);
        if (arg2 == 0) {
            bool ok = true;
            bool inRange = false;
            u32 state = pThis->mUnk6C;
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
                f32 t1 = pThis->mUnk3C + m;
                pThis->mUnk3C = t1;
                fn_802A3894(pThis->mUnk40, t1, t2, t3);
            }
        }
        f32 t = -pThis->mUnk40[1];
        pThis->mUnk40[3] = pThis->mUnk40[0];
        pThis->mUnk40[2] = t;
        fn_802A8E34(lbl_804BF900, t);
    }
    u8 sp8[8];
    fn_802A39E0(sp8, &pThis->mUnk54);
    fn_802A3DE4(lbl_804BF908, sp8, 0, 0, &pThis->mUnk6C, 0);
    RPGolSimulateManagerObj* p88 = pThis->mpUnk88;
    nw4r::math::VEC3* q = p88->mpUnk4C;
    q->x = pThis->mUnk54.x;
    q->y = pThis->mUnk54.y;
    q->z = pThis->mUnk54.z;
    RPGolSimulateManagerObj* p88b = pThis->mpUnk88;
    u16 s = pThis->mUnk6C;
    p88b->field_92 = s;
    p88b->field_90 = s;
    f32 c;
    f32 b;
    f32 a;
    a = pThis->mUnk54.x;
    b = pThis->mUnk54.y;
    c = pThis->mUnk54.z;
    u16 s2 = pThis->mUnk6C;
    pThis->mUnk60.x = a;
    pThis->mUnk60.y = b;
    pThis->mUnk60.z = c;
    pThis->mUnk6E = s2;
    u8 sp10[0xC];
    fn_8029FC08(pThis, sp10);
    fn_8029F788(pThis, (const nw4r::math::VEC3*)sp10, 1);
}

void fn_802A0B94(RPGolPlayer* pThis) {
    fn_802B1648(pThis->mpUnk28);
}

void fn_802A08A0(RPGolPlayer* pThis, s32 arg1) {
    u8 sp10[0xC];
    u8 sp8[8];
    void* pMgr = fn_801F9390(lbl_804BF740);
    pThis->mUnk78 = 0;
    pThis->mUnk24 = 0;
    pThis->mUnk37 = 0;

    pThis->mpUnk88 = &lbl_804BF890->objects[arg1];
    fn_802B4CB0(pThis->mpUnk8C);

    nw4r::math::VEC3* pPos = fn_802922EC(lbl_804BF868);
    pThis->mUnk54.x = pPos->x;
    pThis->mUnk54.y = pPos->y;
    pThis->mUnk54.z = pPos->z;

    if (fn_802922B4(lbl_804BF868) != 0) {
        pThis->mUnk6C = 0xF;
        pThis->mUnk54.y += 0.45f;
    } else {
        fn_802A39E0(sp8, &pThis->mUnk54);
        fn_802A3DE4(lbl_804BF908, sp8, 0, 0, &pThis->mUnk6C, 0);
    }

    void* pUnk = fn_802922C8(lbl_804BF868);
    u16 s0 = pThis->mUnk6C;
    s32 flag = 1;
    if (s0 != 6 && s0 != 9) {
        flag = 0;
    }

    if (pUnk != NULL) {
        fn_802A37C8(pThis->mUnk40, pUnk);
        f32 v = fn_802A3864(pThis->mUnk40);
        pThis->mUnk3C = v;
        f32 t = -pThis->mUnk40[1];
        pThis->mUnk40[3] = pThis->mUnk40[0];
        pThis->mUnk40[2] = t;
        fn_802A8E34(lbl_804BF900, v);
    } else {
        fn_80296E30(sp10, (void*)fn_80292294(lbl_804BF868), &pThis->mUnk54);
        fn_802A37C8(pThis->mUnk40, sp10);
        pThis->mUnk3C = fn_802A3864(pThis->mUnk40);
        if (flag == 0) {
            bool ok = true;
            bool inRange = false;
            u32 state = pThis->mUnk6C;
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
                f32 t1 = pThis->mUnk3C + m;
                pThis->mUnk3C = t1;
                fn_802A3894(pThis->mUnk40, t1, t2, t3);
            }
        }
        f32 t = -pThis->mUnk40[1];
        pThis->mUnk40[3] = pThis->mUnk40[0];
        pThis->mUnk40[2] = t;
        fn_802A8E34(lbl_804BF900, t);
    }

    pThis->unk36 = 0;
    f32 f = fn_801F8360(pMgr, 0);
    pThis->mUnk38 = f <= lbl_804C42B0;
    fn_802B08A0(pThis->mpUnk28, pThis->mUnk80);
    fn_802A0200(pThis, 0);

    pThis->mUnk60.x = pThis->mUnk54.x;
    pThis->mUnk60.y = pThis->mUnk54.y;
    pThis->mUnk60.z = pThis->mUnk54.z;
    pThis->mUnk6E = pThis->mUnk6C;
    pThis->mUnk7C = 1;
}


void fn_8029FBEC(float* pDst, float* pSrc) __attribute__((never_inline)) {
    float y = -pSrc[1];
    float x = -pSrc[0];
    pDst[1] = y;
    pDst[0] = x;
}

void fn_802A0128(RPGolPlayer* pThis, int idx) {
    if (pThis->mUnk04[idx] >= 1 || pThis->mUnk04[4] != 0 || pThis->mUnk04[5] != 0) {
        return;
    }
    pThis->mUnk04[idx] = 1;
}

void fn_802A0164(RPGolPlayer* pThis, int idx) {
    if (pThis->mUnk04[idx] >= 2 || pThis->mUnk04[4] != 0 || pThis->mUnk04[5] != 0) {
        return;
    }
    pThis->mUnk04[idx] = 2;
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

float fn_802A0F30(RPGolPlayerSoundActor* pThis) {
    return pThis->getVolume().getValue();
}

void fn_802A0F38(RPGolPlayerSoundActor* pThis, u32 time, float value) {
    pThis->getVolume().moveValue(value, time);
}

void fn_802A21FC() {
    lbl_804BF8C8 = lbl_804C42B4;
}

float fn_802A2208(u8* pThis) {
    float (*pfn)(RPGolPlayerSoundActor*) = fn_802A0F30;
    return pfn((RPGolPlayerSoundActor*)((u8*)pThis - 0x3C));
}

void* fn_802A0CA8(RPGolPlayer* pThis) {
    return EGG::CoreControllerMgr::instance()->getNthController(pThis->mUnk84);
}

void fn_8029F73C(RPGolPlayer* pThis, s32 arg) __attribute__((never_inline)) {
    u8 sp8[0x10];
    fn_8029FC08(pThis, sp8);
    fn_8029F788(pThis, (const nw4r::math::VEC3*)sp8, arg);
}

void fn_802A01A0(RPGolPlayer* pThis, int idx) {
    if (pThis->mUnk04[idx] >= 3 || pThis->mUnk04[4] != 0 || pThis->mUnk04[5] != 0) {
        return;
    }
    fn_802A0040(pThis, idx);
    pThis->mUnk04[idx] = 3;
}

void fn_8029FF70(RPGolPlayer* pThis) {
    for (s32 i = 0; i < 8; i++) {
        if (pThis->mUnk04[i] == 1) {
            fn_802A0040(pThis, i);
        }
    }
}

void fn_8029FFD8(RPGolPlayer* pThis) {
    for (s32 i = 0; i < 8; i++) {
        if (pThis->mUnk04[i] == 2) {
            fn_802A0040(pThis, i);
        }
    }
}

void fn_802A0F40(RPGolPlayerSoundActor* pThis, s32 arg) {
    for (s32 i = 0; i < pThis->mHandleCount; i++) {
        if (pThis->mSoundHandles[i].IsAttachedSound()) {
            pThis->mSoundHandles[i].Stop(arg);
        }
    }
}

void fn_802A1078(RPGolPlayerSoundActor* pThis, u32 id, s32 arg) {
    for (s32 i = 0; i < pThis->mHandleCount; i++) {
        if (pThis->mSoundHandles[i].IsAttachedSound() &&
            pThis->mSoundHandles[i].GetId() == id) {
            pThis->mSoundHandles[i].Stop(arg);
        }
    }
}

void fn_802A1108(RPGolPlayerSoundActor* pThis, u32 id, s32 arg) {
    for (s32 i = 0; i < pThis->mHandleCount; i++) {
        if (pThis->mSoundHandles[i].IsAttachedSound() &&
            pThis->mSoundHandles[i].GetId() == id) {
            pThis->mSoundHandles[i].Stop(arg);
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
void* fn_802A1D30(RPGolPlayerSoundActor* pThis, u32 id, s32 arg) {
    RPGolPlayerSoundActor* pObj = pThis;

    if (pObj->isSilenced() != 0) {
        return NULL;
    }
    void** pHandle = GolFindFreeEntry((GolSoundHolder*)pObj);
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound((nw4r::snd::SoundHandle*)pHandle, id);
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->getHandles().getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                ((nw4r::snd::SoundHandle*)pHandle)->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->getHandles().getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                ((nw4r::snd::SoundHandle*)pHandle)->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend((nw4r::snd::SoundHandle*)pHandle, arg, fA, fC, fB);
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
void* fn_802A1F10(RPGolPlayerSoundActor* pThis, u32 id) {
    RPGolPlayerSoundActor* pObj = pThis;

    if (pObj->isSilenced() != 0) {
        return NULL;
    }
    void** pHandle = GolFindFreeEntry((GolSoundHolder*)pObj);
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound((nw4r::snd::SoundHandle*)pHandle, id);
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->getHandles().getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                ((nw4r::snd::SoundHandle*)pHandle)->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->getHandles().getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                ((nw4r::snd::SoundHandle*)pHandle)->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend((nw4r::snd::SoundHandle*)pHandle, pThis->mRemoteFlag, fA, fC, fB);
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
void* fn_802A13A0(RPGolPlayerSoundActor* pThis, u32 id) {
    RPGolPlayerSoundActor* pObj = pThis;

    if (pObj->isSilenced() != 0) {
        return NULL;
    }
    void** pHandle = GolFindFreeEntry((GolSoundHolder*)pObj);
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->PrepareSound((nw4r::snd::SoundHandle*)pHandle, id);
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->getHandles().getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                ((nw4r::snd::SoundHandle*)pHandle)->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->getHandles().getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                ((nw4r::snd::SoundHandle*)pHandle)->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend((nw4r::snd::SoundHandle*)pHandle, pThis->mRemoteFlag, fA, fC, fB);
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
void* fn_802A1198(RPGolPlayerSoundActor* pThis, u32 id, s32 index) {
    RPGolPlayerSoundActor* pObj = pThis;

    if (pObj->isSilenced() != 0) {
        return NULL;
    }
    nw4r::snd::SoundHandle* pHandle;
    if (index >= pObj->getHandleCount()) {
        system_halt((char*)lbl_803C7DC0, 0x9F, (char*)lbl_803C7DAC);
    }
    if (index < pObj->getHandleCount()) {
        pHandle = &pObj->mSoundHandles[index];
        if (pHandle->IsAttachedSound()) {
            pHandle->Stop(0);
        }
    } else {
        pHandle = NULL;
    }
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->PrepareSound(pHandle, id);
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->getHandles().getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->getHandles().getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C4234;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C4234;
            f32 fC = (f32)(param >> 24) / lbl_804C4234;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, pThis->mRemoteFlag, fA,
                fC, fB);
        }
        return pHandle;
    }
    return NULL;
}

void* fn_802A1B28(RPGolPlayerSoundActor* pThis, u32 id, s32 index) {
    RPGolPlayerSoundActor* pObj = pThis;

    if (pObj->isSilenced() != 0) {
        return NULL;
    }
    nw4r::snd::SoundHandle* pHandle;
    if (index >= pObj->getHandleCount()) {
        system_halt((char*)lbl_803C7DC0, 0x9F, (char*)lbl_803C7DAC);
    }
    if (index < pObj->getHandleCount()) {
        pHandle = &pObj->mSoundHandles[index];
        if (pHandle->IsAttachedSound()) {
            pHandle->Stop(0);
        }
    } else {
        pHandle = NULL;
    }
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound(pHandle, id);
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->getHandles().getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4230 * pObj->getHandles().getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C4234;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C4234;
            f32 fC = (f32)(param >> 24) / lbl_804C4234;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, pThis->mRemoteFlag, fA,
                fC, fB);
        }
        return pHandle;
    }
    return NULL;
}

s32 fn_8029EB80(RPGolPlayer* pThis, s32 dir) {
    if (dir != 0) {
        if (lbl_804C4228 == pThis->mUnk74) {
            fn_802B134C(pThis->mpUnk28);
        }
        float f = pThis->mUnk74 + lbl_804C4250;
        pThis->mUnk74 = (f > lbl_804C4230) ? lbl_804C4230 : f;
    } else {
        if (lbl_804C4230 == pThis->mUnk74) {
            fn_802B1290(pThis->mpUnk28);
        }
        float f = pThis->mUnk74 - lbl_804C4250;
        pThis->mUnk74 = (f < lbl_804C4228) ? lbl_804C4228 : f;
    }
    return 1;
}

void fn_802A0FC8(RPGolPlayerSoundActor* pThis, char* pLabel, s32 arg) {
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pLabel);
    if (id != 0xFFFFFFFF) {
        for (s32 i = 0; i < pThis->mHandleCount; i++) {
            if (pThis->mSoundHandles[i].IsAttachedSound() &&
                pThis->mSoundHandles[i].GetId() == id) {
                pThis->mSoundHandles[i].Stop(arg);
            }
        }
    }
}

void fn_802A0DB8(RPGolPlayerSoundActor* pThis) {
    if (pThis->getVolume().update()) {
        for (s32 i = 0; i < pThis->mHandleCount; i++) {
            if (pThis->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pThis->mSoundHandles[i]);
                float volume = pThis->getVolume().getValue();
                seqHandle.SetTrackVolume(0xFFFF, volume);
            }
        }
    }
}

void fn_802A0E68(RPGolPlayerSoundActor* pThis) {
    if (pThis->getVolume().update()) {
        for (s32 i = 0; i < pThis->mHandleCount; i++) {
            if (pThis->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pThis->mSoundHandles[i]);
                float volume = pThis->getVolume().getValue();
                seqHandle.SetTrackVolume(0xFFFF, volume);
            }
        }
    }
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

nw4r::snd::SoundHandle* fn_8029E8DC(RPGolPlayerSoundActor* pThis, u32 id) {
    nw4r::snd::SoundHandle* pSlot = (nw4r::snd::SoundHandle*)GolFindById((GolSoundHolder*)pThis, id);
    if (pSlot == NULL) {
        if (pThis->isSilenced()) {
            return NULL;
        }
        pSlot = (nw4r::snd::SoundHandle*)GolFindFreeEntry((GolSoundHolder*)pThis);
    }
    if (pSlot != NULL) {
        RPSndUtility::getPlayer()->HoldSound(pSlot, id);
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pSlot, pThis->mRemoteFlag,
                fA, fC, fB);
        }
        return pSlot;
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
extern "C" void* fn_8029EEE8(RPGolPlayerSoundActor* pThis, u32 id, u32 arg) {
    RPGolPlayerSoundActor* pObj = pThis;
    nw4r::snd::SoundHandle* pHandle = NULL;
    pHandle = (nw4r::snd::SoundHandle*)GolFindById((GolSoundHolder*)pObj, id);
    if (pHandle == NULL) {
        if (pObj->isSilenced()) {
            return NULL;
        }
        pHandle = (nw4r::snd::SoundHandle*)GolFindFreeEntry((GolSoundHolder*)pObj);
    }
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->HoldSound(pHandle, id);
        u32 param = RPSndAudioMgr::instance()->getUserParam(RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, arg, fA, fC, fB);
        }
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Updates the golfer's state from the ball and aim
 *
 * @param pThis Golfer
 * @param arg1 Whether to select the idle state
 * @param arg2 Whether to skip the ball state check
 */
// TODO(fork): 97.49% registers: the state-range branch and the final position
// update differ in register choice and order.
void fn_8029F0A0(RPGolPlayer* pThis, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        pThis->mUnk24 = 5;
        return;
    }

    pThis->mUnk24 = 1;
    if (arg2 == 0) {
        if (fn_80297124(pThis->mpUnk88) != 0) {
            pThis->mUnk24 = 2;
        }
        RPGolSimulateManagerObj* pSim = pThis->mpUnk88;
        if (pSim->field_90 == 4 || pSim->field_90 == 16 ||
            pSim->field_98 == 2 || pSim->field_98 == 3 ||
            fn_802973C0(pSim) != 0) {
            pThis->mUnk24 = 3;
            if ((u32)(lbl_804BF8C4->field_94 - 9) <= 3) {
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x39);
            }
        }
        if (pThis->mpUnk88->field_98 == 1) {
            pThis->mUnk24 = 4;
            if ((u32)(lbl_804BF8C4->field_94 - 9) <= 3) {
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x39);
            }
        }
    }

    bool ok = true;
    if (fn_8029D3AC() != 0) {
        nw4r::math::VEC3* pPos = fn_802922EC(lbl_804BF868);
        pThis->mUnk60.x = pPos->x;
        pThis->mUnk60.y = pPos->y;
        pThis->mUnk60.z = pPos->z;
        bool special = false;
        if (lbl_804BF8C4->field_94 == 5 || lbl_804BF8C4->field_94 == 8) {
            special = true;
        }
        if (special) {
            pThis->mUnk6E = 0xF;
            pThis->mUnk60.y += 0.45f;
        }
    } else {
        switch (pThis->mUnk24) {
        case 2:
            ok = false;
            break;
        case 3:
            ok = false;
            break;
        case 4:
            if (fn_802974B0((u8*)pThis->mpUnk88, &pThis->mUnk60,
                            &pThis->mUnk6E) == 0) {
                ok = false;
            }
            break;
        default: {
            nw4r::math::VEC3* pPos = pThis->mpUnk88->mpUnk4C;
            pThis->mUnk60.x = pPos->x;
            pThis->mUnk60.y = pPos->y;
            pThis->mUnk60.z = pPos->z;
            pThis->mUnk6E = pThis->mpUnk88->field_90;
            break;
        }
        }
    }

    if ((u32)(lbl_804BF8C4->field_94 - 9) <= 3 && arg2 == 0) {
        if (pThis->mUnk24 == 3 || pThis->mUnk24 == 4) {
            pThis->mUnk7C = pThis->mUnk78 + 2;
        } else {
            pThis->mUnk7C = pThis->mUnk78 + 1;
        }
    }

    if (ok) {
        bool special = false;
        if (lbl_804BF8C4->field_94 == 5 || lbl_804BF8C4->field_94 == 8) {
            special = true;
        }
        RPGolClub7E88* pCol = lbl_804BF908;
        if (!special) {
            u8 sp8[8];
            fn_802A39E0(sp8, &pThis->mUnk60);
            if (fn_802A3DE4(pCol, sp8, &pThis->mUnk60, 0,
                            &pThis->mUnk6E, 0) != 0) {
                pThis->mUnk60.y += fn_8029792C();
                pThis->mUnk6E = (u16)fn_802AA614(pCol,
                                                 &pThis->mUnk60, pThis->mUnk6E);
            }
        }
    }
}

/**
 * @brief Updates the golfer's aim, position and model orientation
 *
 * @param pThis Golfer
 * @param pIn Direction of the aim
 * @param arg Whether to snap the pose instead of blending
 */
// TODO(fork): 90.81% registers: the aim direction copy, the angle blend and
// the basis rotation differ in FPR allocation and load/store order.
void fn_8029F788(RPGolPlayer* pThis, const nw4r::math::VEC3* pIn, s32 arg) {
    RPGolClubItem* pItem = lbl_804BF900->mItems[lbl_804BF900->mIndex];
    f32 f30 = pItem->V10();
    f32 f31 = 0.017453292f * pItem->V11();
    f32 f29 = lbl_804BF900->mItems[lbl_804BF900->mIndex]->V10();

    nw4r::math::VEC3 basis[3];
    nw4r::math::VEC3 mtxE[3];
    nw4r::math::MTX34 rot;
    nw4r::math::VEC3 side[3];
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 normal;
    nw4r::math::VEC3 diff;
    Quaternion qA;
    Quaternion qB;
    nw4r::math::VEC3 axis;
    nw4r::math::VEC3 axis2;
    nw4r::math::VEC2 perp;
    nw4r::math::VEC2 perp2;
    nw4r::math::VEC2 neg;
    nw4r::math::VEC2 dir;
    f32 hitAngle;

    if (pThis->mUnk80 != 0) {
        dir.x = pThis->mUnk40[2];
        dir.y = pThis->mUnk40[3];
    } else {
        fn_8029FBEC(&neg.x, &pThis->mUnk40[2]);
        dir.x = neg.x;
        dir.y = neg.y;
    }

    s32 found = fn_802A53BC(lbl_804BF908, (const f32*)pIn,
                            (const f32*)&dir, lbl_804C4450, (f32*)&pos,
                            (f32*)&normal, NULL, &hitAngle, f29,
                            1.4835298f, -1.4835298f, 1.0f);
    if (found == 0) {
        pos.x = pIn->x;
        pos.y = pIn->y;
        pos.z = pIn->z;
        pos.x += dir.x * f29;
        pos.z += dir.y * f29;
    }

    if (found != 0) {
        fn_80296E30(&diff, pIn, &pos);
        fn_8029605C(&diff, &diff);
        fn_80295680((f32*)basis, &diff, &normal);

        f32 angle = fn_802A3B84((1.0f - fn_8029792C()) / f30);
        f32 limit = 1.5707964f - angle;

        perp.x = -basis[0].z;
        perp.y = basis[0].x;
        axis.x = perp.x;
        axis.y = 0.0f;
        axis.z = perp.y;
        f32 yaw = fn_80295D74(&basis[2], &axis, &basis[0]);
        f32 aim = fn_80295D74(&basis[2], &diff, &basis[0]);
        f32 delta = aim - limit;
        f32 range = lbl_804BF8C8;
        f32 clamped = f31 + (delta - yaw);
        if (clamped < -range) {
            clamped = -range;
        } else if (clamped > range) {
            clamped = range;
        }
        pThis->mUnkC0 = 57.29578f * clamped;
        f32 rest = f31 + (delta - clamped);

        perp2.x = basis[2].z;
        perp2.y = -basis[2].x;
        axis2.x = perp2.x;
        axis2.y = 0.0f;
        axis2.z = perp2.y;
        f32 pitch = fn_80295D74(&basis[0], &axis2, &basis[2]);
        f32 rotX = 40.743664f * rest;
        f32 rotZ = 40.743664f * (pitch + 0.5f * (0.0f - pitch));
        nw4r::math::MTX34RotXYZFIdx(&rot, rotX, 0.0f, rotZ);
        fn_80295388((f32*)basis, (const f32*)&rot);
        fn_802955D0(&side[0], &normal, &basis[2]);
        fn_802959D0((f32*)mtxE, (const f32*)&side[0], (const f32*)basis);
        pos.x += basis[1].x * -1.0f;
        pos.y += basis[1].y * -1.0f;
        pos.z += basis[1].z * -1.0f;
    } else {
        pos.y -= 1.0f - fn_8029792C();
        fn_80295994((f32*)basis, &pThis->mUnk40[2]);
        mtxE[0].x = 1.0f;
        mtxE[0].y = 0.0f;
        mtxE[0].z = 0.0f;
        mtxE[1].x = 0.0f;
        mtxE[1].y = 1.0f;
        mtxE[1].z = 0.0f;
        mtxE[2].x = 0.0f;
        mtxE[2].y = 0.0f;
        mtxE[2].z = 1.0f;
    }

    if (arg != 0 || pThis->mUnk74 != 0.0f) {
        pThis->mUnk94.x = pos.x;
        pThis->mUnk94.y = pos.y;
        pThis->mUnk94.z = pos.z;
    } else {
        pThis->mUnk94.x = pos.x;
        pThis->mUnk94.y += (pos.y - pThis->mUnk94.y) * 0.3f;
        pThis->mUnk94.z = pos.z;
    }

    if (arg != 0) {
        fn_80295304((const f32*)basis, &pThis->mUnkA0);
    } else {
        fn_80295304((const f32*)basis, &qA);
        C_QUATSlerp(&pThis->mUnkA0, &qA, &pThis->mUnkA0, 0.3f);
        PSQUATNormalize(&pThis->mUnkA0, &pThis->mUnkA0);
    }
    if (arg != 0) {
        fn_80295304((const f32*)mtxE, &pThis->mUnkB0);
    } else {
        fn_80295304((const f32*)mtxE, &qB);
        C_QUATSlerp(&pThis->mUnkB0, &qB, &pThis->mUnkB0, 0.3f);
        PSQUATNormalize(&pThis->mUnkB0, &pThis->mUnkB0);
    }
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
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        pHandle = GolFindById(pObj, id);
        if (pHandle == NULL) {
            if (pObj->flag) {
                return NULL;
            }
            pHandle = GolFindFreeEntry(pObj);
        }
        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->HoldSound((nw4r::snd::SoundHandle*)pHandle, id);
            id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pLabel);
            u32 param = 0;
            if (id != (u32)-1) {
                // TODO(fork): mangled getUserParam kept: every real-call spelling
                // (instance(), typed locals) swaps the r29/r30 allocation of id/pMgr
                // at the second ConvertLabel result (99.84%).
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
                RPSndSpeakerMgr::instance()->setRemoteSend(
                    (nw4r::snd::SoundHandle*)pHandle, arg, fA, fC, fB);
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
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        pHandle = GolFindById(pObj, id);
        if (pHandle == NULL) {
            if (pObj->flag) {
                return NULL;
            }
            pHandle = GolFindFreeEntry(pObj);
        }
        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->HoldSound((nw4r::snd::SoundHandle*)pHandle, id);
            id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pLabel);
            u32 param = 0;
            if (id != (u32)-1) {
                // TODO(fork): mangled getUserParam kept: every real-call spelling
                // swaps register allocation at the second ConvertLabel result.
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
                RPSndSpeakerMgr::instance()->setRemoteSend(
                    (nw4r::snd::SoundHandle*)pHandle,
                    ((RPGolPlayerSoundActor*)pThis)->mRemoteFlag, fA, fC, fB);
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
void* fn_802A1970(RPGolPlayerSoundActor* pThis, u32 id) {
    RPGolPlayerSoundActor* pObj = pThis;
    nw4r::snd::SoundHandle* pHandle = NULL;
    pHandle = (nw4r::snd::SoundHandle*)GolFindById((GolSoundHolder*)pObj, id);
    if (pHandle == NULL) {
        if (pObj->isSilenced()) {
            return NULL;
        }
        pHandle = (nw4r::snd::SoundHandle*)GolFindFreeEntry((GolSoundHolder*)pObj);
    }
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->HoldSound(pHandle, id);
        u32 param = RPSndAudioMgr::instance()->getUserParam(RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C4234;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C4234;
            f32 fC = (f32)(param >> 24) / lbl_804C4234;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, pThis->mRemoteFlag, fA, fC, fB);
        }
        return pHandle;
    }
    return NULL;
}


f32 fn_8029E6D8(RPGolPlayer* pThis) {
    nw4r::math::VEC2 v;
    nw4r::math::VEC3* pPos = fn_80292294(lbl_804BF868);
    v.y = pThis->mUnk54.z - pPos->z;
    v.x = pThis->mUnk54.x - pPos->x;
    f32 sq = v.x * v.x + v.y * v.y;
    return sq <= lbl_804C4228 ? lbl_804C4228 : sq * nw4r::math::FrSqrt(sq);
}

f32 fn_8029E760(RPGolPlayer* pThis) {
    nw4r::math::VEC3* pPos = fn_80292294(lbl_804BF868);
    f32 sq = nw4r::math::VEC3DistSq(&pThis->mUnk54, pPos);
    return sq <= lbl_804C4228 ? lbl_804C4228 : sq * nw4r::math::FrSqrt(sq);
}

void fn_8029F41C(RPGolPlayer* pThis) {
    fn_802B0F94(pThis->mpUnk28, fn_802A9898(0), pThis->mUnk80);
    if (fn_802A2710() == 0) {
        fn_802B23C8(pThis->mpUnk8C);
        fn_802B1F78(pThis->mpUnk8C);
        return;
    }
    fn_802B2350(pThis->mpUnk8C);
}

void fn_802A0040(RPGolPlayer* pThis, int idx) {
    if (idx != 4 && idx != 5) {
        if (pThis->mUnk04[4] != 0) {
            return;
        }
        if (pThis->mUnk04[5] != 0) {
            return;
        }
    } else {
        if (idx != 4 && pThis->mUnk04[5] != 0) {
            return;
        }
    }
    if (pThis->mUnk04[6] != 0 && idx != 3 && idx != 0 && idx != 5) {
        return;
    }
    switch (idx) {
    case 0:
        fn_802B7E8C(pThis->mpUnkC4, 0x59);
        break;
    case 1:
        fn_802B7E8C(pThis->mpUnkC4, 0x5A);
        break;
    case 2:
        fn_802B7E8C(pThis->mpUnkC4, 0x5B);
        break;
    case 3:
        fn_802B7E8C(pThis->mpUnkC4, 0x60);
        break;
    case 4:
        fn_802B7E8C(pThis->mpUnkC4, 0x5C);
        break;
    case 5:
        fn_802B7E8C(pThis->mpUnkC4, 0x5D);
        break;
    case 6:
        fn_802B7E8C(pThis->mpUnkC4, 0x5F);
        break;
    case 7:
        fn_802B7E8C(pThis->mpUnkC4, 0x5E);
        break;
    }
}

int fn_8029EC30(RPGolPlayer* pThis) {
    RPGolSimulateManagerObj* p5 = lbl_804BF890->pCurrent;
    RPGolPowerBar* pObj = pThis->mpUnk8C;
    if (pObj->field_0x40 != 0) {
        if (lbl_804BF900->mIndex == 3) {
            if (fn_802B1A0C(pObj)) {
                pThis->mUnk34 = 1;
                pThis->mUnk35 = 0;
            }
        } else {
            bool cond = p5->field_138 == 0 && p5->field_114 >= 0;
            if (cond) {
                if (p5->field_58 > p5->field_11C) {
                    pThis->mUnk34 = 1;
                    pThis->mUnk35 = 0;
                }
            }
        }
    }
    void* pCtrl = EGG::CoreControllerMgr::instance()->getNthController(pThis->mUnk84);
    if (fn_802B4794(pThis->mpUnk8C, pCtrl, &pThis->mUnk90)) {
        pThis->mUnk34 = 0;
        pThis->mUnk35 = 1;
        return 1;
    }
    return 0;
}

void fn_8029EACC(RPGolPlayer* pThis) {
    void* pObj = pThis->mpUnk28;
    s32 frames = 0x78;
    if (lbl_804BF900->mIndex == 3) {
        frames = 0x3C;
    }
    fn_802B0DD0(pObj, pThis->mUnk90 * (f32)frames);

    f32 x = lbl_804C4230 - pThis->mUnkC0 / lbl_804C4240;
    if (x > lbl_804C4230) {
        fn_802B0950(pThis->mpUnk28, x - lbl_804C4230, lbl_804C4244 - x, lbl_804C4228);
    } else {
        fn_802B0950(pThis->mpUnk28, lbl_804C4228, x, lbl_804C4230 - x);
    }
}

void fn_802A0320(RPGolPlayer* pThis, s32 arg1) {
    if (arg1 != 0) {
        fn_8029F0A0(pThis, 0, arg1);
        pThis->mUnk54 = pThis->mUnk60;
        u16 state = pThis->mUnk6E;
        pThis->mUnk6C = state;
        RPGolSimulateManagerObj* pSim = pThis->mpUnk88;
        pSim->field_92 = state;
        pSim->field_90 = state;
    } else {
        pThis->mUnk78 = pThis->mUnk7C;
        pThis->mUnk54 = pThis->mUnk60;
        pThis->mUnk6C = pThis->mUnk6E;
        nw4r::math::VEC3* pPos = pThis->mpUnk88->mpUnk4C;
        pPos->x = pThis->mUnk54.x;
        pPos->y = pThis->mUnk54.y;
        pPos->z = pThis->mUnk54.z;
        RPGolSimulateManagerObj* pSim = pThis->mpUnk88;
        u16 state = pThis->mUnk6C;
        pSim->field_92 = state;
        pSim->field_90 = state;
        switch (pThis->mUnk24) {
        case 0:
        case 5:
            break;
        default:
            if (fn_80297074(pThis->mpUnk88) != 0) {
                fn_802A37C8(pThis->mUnk40, fn_802922C8(lbl_804BF868));
                f32 v = fn_802A3864(pThis->mUnk40);
                pThis->mUnk3C = v;
                f32 t = -pThis->mUnk40[1];
                pThis->mUnk40[3] = pThis->mUnk40[0];
                pThis->mUnk40[2] = t;
                fn_802A8E34(lbl_804BF900, v);
            } else {
                u8 sp10[0xC];
                fn_80296E30(sp10, fn_80292294(lbl_804BF868),
                            &pThis->mUnk54);
                fn_802A37C8(pThis->mUnk40, sp10);
                pThis->mUnk3C = fn_802A3864(pThis->mUnk40);
                bool ok = true;
                bool inRange = false;
                u32 state = pThis->mUnk6C;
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
                    f32 t1 = pThis->mUnk3C + m;
                    pThis->mUnk3C = t1;
                    fn_802A3894(pThis->mUnk40, t1, t2, t3);
                }
                f32 t = -pThis->mUnk40[1];
                pThis->mUnk40[3] = pThis->mUnk40[0];
                pThis->mUnk40[2] = t;
                fn_802A8E34(lbl_804BF900, t);
            }
            break;
        }
        if (lbl_804BF900->mIndex == 3) {
            nw4r::math::VEC2 v;
            nw4r::math::VEC3* pPos = fn_80292294(lbl_804BF868);
            v.y = pThis->mUnk54.z - pPos->z;
            v.x = pThis->mUnk54.x - pPos->x;
            f32 sq = v.x * v.x + v.y * v.y;
            f32 norm = sq <= lbl_804C4228
                           ? lbl_804C4228
                           : sq * nw4r::math::FrSqrt(sq);
            f32 range = lbl_804C422C;
            range -= lbl_804C4228;
            f32 ratio = (lbl_804C4228 == range)
                            ? lbl_804C4228
                            : lbl_804C4228 + (lbl_804C4230 * (norm - lbl_804C4228)) / range;
            if (ratio < 0.0f) {
                ratio = 0.0f;
            } else if (ratio > 1.0f) {
                ratio = 1.0f;
            }
            pThis->mUnk30 = ratio;
        } else {
            pThis->mUnk30 = lbl_804C4230;
        }
        pThis->mUnk34 = 1;
        pThis->mUnk35 = 0;
    }
    fn_802A0200(pThis, arg1);
}

// TODO(fork): 96.52% registers: the callee-saved registers, the two FMADD
// operand FPRs and the final angle FPR differ from retail.
void fn_8029FC08(RPGolPlayer* pThis, void* pOut) {
    nw4r::math::VEC3 vA;
    nw4r::math::VEC3 vB;
    nw4r::math::VEC3 vC;
    nw4r::math::VEC3 diff;
    nw4r::math::VEC2 dir;
    nw4r::math::VEC2 neg1;
    nw4r::math::VEC2 negDir;
    nw4r::math::VEC2 neg2;
    nw4r::math::VEC2 dir2;
    nw4r::math::VEC2 neg3;
    nw4r::math::VEC2 dir3;
    RPGolClub7E88* pClub = lbl_804BF908;
    bool ok = true;
    bool found;
    nw4r::math::VEC2* pDir;

    if (pThis->mUnk80 != 0) {
        pDir = (nw4r::math::VEC2*)&pThis->mUnk40[2];
    } else {
        fn_8029FBEC(&neg1.x, &pThis->mUnk40[2]);
        pDir = &neg1;
    }
    dir.x = pDir->x;
    dir.y = pDir->y;
    s32 arg6 = lbl_804C4450;

    fn_802A53BC(pClub, (const f32*)&pThis->mUnk54, (const f32*)&dir,
                arg6, (f32*)&vA, NULL, NULL, NULL, 0.0f, 1.4835298f,
                -1.4835298f, fn_8029792C());

    f32 f31 = lbl_804BF900->mItems[lbl_804BF900->mIndex]->V10();

    if (pThis->mUnk80 != 0) {
        pDir = (nw4r::math::VEC2*)&pThis->mUnk40[2];
    } else {
        fn_8029FBEC(&neg2.x, &pThis->mUnk40[2]);
        pDir = &neg2;
    }
    dir2.x = pDir->x;
    dir2.y = pDir->y;

    if (fn_802A53BC(lbl_804BF908, (const f32*)&vA, (const f32*)&dir2, arg6,
                    (f32*)&vB, NULL, NULL, NULL, f31, 1.4835298f,
                    -1.4835298f, 1.0f) != 0) {
        found = true;
    } else {
        found = false;
        vB.y = vA.y;
        vB.x = dir2.x * f31 + vA.x;
        vB.z = dir2.y * f31 + vA.z;
    }
    if (!found) {
        ok = false;
    }

    fn_802A53BC(pClub, (const f32*)&pThis->mUnk54, (const f32*)&dir,
                arg6, (f32*)&vA, NULL, NULL, NULL, 3.0f, 1.4835298f,
                -1.4835298f, fn_8029792C());

    f31 = lbl_804BF900->mItems[lbl_804BF900->mIndex]->V10();

    if (pThis->mUnk80 != 0) {
        pDir = (nw4r::math::VEC2*)&pThis->mUnk40[2];
    } else {
        fn_8029FBEC(&neg3.x, &pThis->mUnk40[2]);
        pDir = &neg3;
    }
    dir3.x = pDir->x;
    dir3.y = pDir->y;

    if (fn_802A53BC(lbl_804BF908, (const f32*)&vA, (const f32*)&dir3, arg6,
                    (f32*)&vC, NULL, NULL, NULL, f31, 1.4835298f,
                    -1.4835298f, 1.0f) != 0) {
        found = true;
    } else {
        found = false;
        vC.y = vA.y;
        vC.x = dir3.x * f31 + vA.x;
        vC.z = dir3.y * f31 + vA.z;
    }
    if (!found) {
        ok = false;
    }

    f32 angle = 0.0f;
    if (ok) {
        fn_8029FBEC(&negDir.x, &dir.x);
        fn_80296E30(&diff, &vB, &vC);
        angle = -(57.29578f * fn_802A35A8(&negDir, &diff));
        if (angle < -85.0f) {
            angle = -85.0f;
        } else if (angle > 85.0f) {
            angle = 85.0f;
        }
    }
    f31 = 0.017453292f * angle;
    f32 f30 = pThis->mUnk74 * -3.0f + 3.0f;
    fn_802A53BC(pClub, (const f32*)&pThis->mUnk54, (const f32*)&dir, arg6,
                (f32*)pOut, NULL, NULL, NULL, f30, 1.4835298f, f31,
                fn_8029792C());
}

void fn_8029E7D0(RPGolPlayer* pThis) __attribute__((never_inline)) {
    switch (pThis->mUnk6C) {
    case 15:
        pThis->mpUnkC4->unk4C(0x62);
        break;
    case 6:
    case 9:
        pThis->mpUnkC4->unk4C(0x63);
        break;
    case 2:
        if (pThis->mUnk70 >= 3) {
            pThis->mpUnkC4->unk4C(0x61);
            break;
        }
        // fallthrough
    default:
        pThis->mpUnkC4->unk4C(0x64);
        break;
    }

    if (fn_8029D490()) {
        pThis->mpUnkC4->unk4C(0x65);
    }
    if (fn_8029D464()) {
        pThis->mpUnkC4->unk4C(0x66);
    }
}


}

/**
 * @brief Destroys the golfer, releasing its sound handles and list entry
 */
extern "C" RPGolPlayerSoundActor* fn_802A2148(RPGolPlayerSoundActor* pObj,
                                                 s32 deleteFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                if ((u8*)pObj + 0x3C != NULL) {
                    pObj->mHandleCount = 0;
                    pObj->unkC = 0;
                    __destroy_arr(&pObj->mSoundHandles[0],
                                  (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4,
                                  0xA);
                }

                if (pObj != NULL) {
                    *(void**)pObj = __vt__19RPSndAudioActorBase;
                    nw4r::ut::List_Remove(&RPSndAudioActorBase::getActorList(), pObj);
                    // TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1
                    // where retail passes 0, and `delete` passes 1.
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
 * @brief Constructor
 */
RPGolPlayer::RPGolPlayer() {
    mpUnk8C = new RPGolPowerBar();
    mpUnkC4 = new RPGolPlayerSoundActor();
    mUnkC8 = 0;
}

/**
 * @brief Creates the golfer's Mii model and icon
 *
 * @param pThis Golfer
 * @param playerNo Player slot
 */
extern "C" void fn_802A0B9C(RPGolPlayer* pThis, s32 playerNo) {
    void* pKokeshiMgr = fn_801F9390(lbl_804BF740);

    RPSysKokeshiGenInfo info;
    info.SetGenType(RPSysKokeshiManager::GenType_Player);
    info.SetPlayerNo(playerNo);
    info.SetBodyType(2);
    info.SetHandType(1);
    info.SetIconWidth(0x80);
    info.SetIconHeight(0x80);
    info.SetResolution((RFLResolution)0xE0);
    info.SetIconMipMap(true);
    info.SetIconBGType((RFLIconBGType)0);
    info.SetIconEdge(false);
    info.SetIconView(RPSysKokeshiManager::IconView_Front);
    info.SetExpressionFlag(0x21);

    RPGolPlayerModel* pModel = (RPGolPlayerModel*)::operator new(0x100);
    if (pModel != NULL) {
        pModel = (RPGolPlayerModel*)fn_802B18B4(pModel, &info);
    }
    pThis->mpUnk28 = pModel;

    RPSysKokeshiIcon* pIcon = new RPSysKokeshiIcon(&info);
    pThis->mpUnk2C = pIcon->GetResTIMG();

    pThis->mUnk80 = (u8)fn_801F8494(pKokeshiMgr);

    s32 idx = fn_801F93C4(lbl_804BF740, playerNo);
    pThis->mUnk84 = idx;
    RPGolPlayerSoundActor* pAction = pThis->mpUnkC4;
    pAction->mRemoteFlag = 1 << idx;
}

//! @brief Bit of this golfer's remote in the sound actor's send mask
static inline u32 GolRemoteMask() {
    return 1 << (*(RPGolPlayer**)((u8*)lbl_804BF8D0 + 0x334))->mUnk84;
}

// TODO(fork): 96.07% registers: retail converts v into f0 and keeps v in f2 for the
// 0x50 store; MWCC converts f2 in place and schedules the add before the store.
//! @brief Moves the gauge delta and updates the club swing
extern "C" void fn_8029ED2C(RPGolPlayer* pThis, s32 a, s32 b) {
    if (a != 0) {
        if (pThis->mUnk50 < lbl_804C4228) {
            pThis->mUnk50 = lbl_804C4228;
        }
        f64 v = pThis->mUnk50 + lbl_804C4254;
        v = v > lbl_804C4258 ? lbl_804C4258 : v;
        pThis->mUnk50 = v;
        pThis->mUnk3C += (f32)pThis->mUnk50;
        ((void (*)(void*, f32))fn_802A3894)(pThis->mUnk40, pThis->mUnk3C);
        pThis->mUnk40[2] = -pThis->mUnk40[1];
        pThis->mUnk40[3] = pThis->mUnk40[0];
        fn_802A8E34(lbl_804BF900, -pThis->mUnk40[1]);
    } else {
        if (pThis->mUnk50 > lbl_804C4228) {
            pThis->mUnk50 = lbl_804C4228;
        }
    }
    if (b != 0) {
        if (pThis->mUnk50 > lbl_804C4228) {
            pThis->mUnk50 = lbl_804C4228;
        }
        f64 v = pThis->mUnk50 - lbl_804C4254;
        v = v < lbl_804C425C ? lbl_804C425C : v;
        pThis->mUnk50 = v;
        pThis->mUnk3C += (f32)pThis->mUnk50;
        ((void (*)(void*, f32))fn_802A3894)(pThis->mUnk40, pThis->mUnk3C);
        pThis->mUnk40[2] = -pThis->mUnk40[1];
        pThis->mUnk40[3] = pThis->mUnk40[0];
        fn_802A8E34(lbl_804BF900, -pThis->mUnk40[1]);
    } else {
        if (pThis->mUnk50 < lbl_804C4228) {
            pThis->mUnk50 = lbl_804C4228;
        }
    }
    if (a != 0 || b != 0) {
        pThis->mpUnkC4->unk54(0xB5, GolRemoteMask());
        pThis->mpUnkC4->unk54(0xB6, GolRemoteMask());
    }
}

// Extern functions and data for fn_8029F484
extern "C" void fn_8029528C(f32* pOut, const Quaternion* pQuat);
extern "C" void fn_802B0F10(void* pObj, const nw4r::math::_MTX34* pSrc);
extern "C" void fn_802B1408(void* pThis, const f32 (*pMtx)[3], u8 flag);
extern "C" float lbl_804C422C;

//! @brief Updates the golfer's swing gauge and model transform each frame
extern "C" void fn_8029F484(RPGolPlayer* pThis) {
    f32 f3 = 1.0f;
    if (lbl_804BF900->mIndex == 3) {
        f32 dist;
        if (pThis->mpUnk8C->field_0x40 != 0) {
            nw4r::math::VEC2 v;
            nw4r::math::VEC3* pPos = lbl_804BF890->pCurrent->mpUnk4C;
            v.y = pPos->z - pThis->mUnk54.z;
            v.x = pPos->x - pThis->mUnk54.x;
            dist = nw4r::math::VEC2Len(&v);
        } else {
            nw4r::math::VEC2 v;
            nw4r::math::VEC3* pPos = fn_80292294(lbl_804BF868);
            v.y = pThis->mUnk54.z - pPos->z;
            v.x = pThis->mUnk54.x - pPos->x;
            dist = nw4r::math::VEC2Len(&v);
        }
        f32 range = lbl_804C422C;
        range -= lbl_804C4228;
        f3 = (lbl_804C4228 == range)
                 ? lbl_804C4228
                 : lbl_804C4228 + (lbl_804C4230 * (dist - lbl_804C4228)) / range;
        if (f3 < 0.0f) {
            f3 = 0.0f;
        } else if (f3 > 1.0f) {
            f3 = 1.0f;
        }
    }
    if (pThis->mUnk34 != 0) {
        pThis->mUnk30 += 0.03f * (f3 - pThis->mUnk30);
    } else if (pThis->mUnk35 != 0) {
        pThis->mUnk30 *= (lbl_804BF900->mIndex == 3) ? 0.9f : 0.64f;
    } else {
        pThis->mUnk30 *= 0.9f;
    }
    pThis->mpUnk28->mUnkCC = pThis->mUnk30;
    fn_8029F73C(pThis, 0);

    f32 mtx[4][3];
    fn_8029528C(&mtx[0][0], &pThis->mUnkB0);
    nw4r::math::MTX34 tmp(mtx[0][0], mtx[1][0], mtx[2][0], mtx[3][0],
                          mtx[0][1], mtx[1][1], mtx[2][1], mtx[3][1],
                          mtx[0][2], mtx[1][2], mtx[2][2], mtx[3][2]);
    fn_802B0F10(pThis->mpUnk28, &tmp);

    mtx[3][0] = pThis->mUnk94.x;
    mtx[3][1] = pThis->mUnk94.y;
    mtx[3][2] = pThis->mUnk94.z;
    fn_8029528C(&mtx[0][0], &pThis->mUnkA0);

    bool b = pThis->mUnk6C == 6 || pThis->mUnk6C == 10 ||
              pThis->mUnk6C == 11;
    fn_802B1408(pThis->mpUnk28, mtx, b);
    fn_8029E7D0(pThis);
}
