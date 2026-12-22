#include <types.h>

#include <egg/gfxe.h>
#include <nw4r/math.h>
#include <nw4r/snd.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelRecord.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelScene.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80222B40.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>

//! @addtogroup rp_audio
//! @{

class UnkVirt {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
};

class UnkVirtArg {
public:
    virtual void v0(void* p);
    virtual void v1(void* p);
    virtual void v2(void* p);
    virtual void v3(void* p);
    virtual void v4(void* p);
    virtual void v5(void* p);
    virtual void v6(void* p);
    virtual void v7(void* p);
    virtual void v8(void* p);
    virtual void v9(void* p);
    virtual void v10(void* p);
    virtual void v11(void* p);
    virtual void v12(void* p);
    virtual void v13(void* p);
    virtual void v14(void* p);
    virtual void v15(void* p);
};


struct UnkVtblBase {
    u8 pad[0x78];
};

class UnkVtbl : public UnkVtblBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45(u8*, u32, u32); // at 0xBC
    virtual void v46(u8*, u32, u32); // at 0xC0
    virtual void v47(u8*, u32, u32); // at 0xC4
    virtual void v48();             // at 0xC8
    virtual void v49();             // at 0xCC
    virtual void v50();             // at 0xD0
};

// Extern Data
extern u8* lbl_804BF768;
extern const f32 lbl_804C2544;
f32 lbl_804A6018[3];
f32 lbl_804A6024[3];
extern const f32 lbl_804C2560;
extern const f32 lbl_804C2564;
extern const f32 lbl_804C2568;
/**
 * @brief Trivial 3D vector for the shadow quad
 * @details nw4r::math::VEC3 has a user-defined default constructor, which the
 * retail build does not call here
 */
struct ShadowVEC3 {
    f32 vec[3]; // at 0x0
};

extern GXColor lbl_804C2540;
extern nw4r::math::MTX33 lbl_804A47AC;
extern "C" void fn_801BE004(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::MTX33& rRot,
                            const nw4r::math::VEC3& rScale);
extern const f32 lbl_804C2598;
extern const f32 lbl_804C259C;
extern const f32 lbl_804C25A0;

// Extern Functions
extern "C" void fn_80249740(void* p);
extern "C" void fn_8021E6C0(u8* p, f32 value, u32 frames);
extern "C" f32 fn_8021E6B8(u8* p);
extern "C" void* spSoundArchivePlayer__12RPSndUtility;
extern "C" void*
GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(void* p);
extern "C" s32 ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
    void* p, const char* pName);
extern "C" const char*
GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(void* p, u32 id);
extern "C" void* fn_8021DFE4(void* p, int flag);
extern "C" void fn_8022066C(void* p);
extern "C" void fn_8021E6C8(u8* p, int x);
extern "C" void fn_8021E890(u8* p, u32 id, u32 arg);
extern "C" void fn_8021E800(u8* p, u32 id, u32 arg);
extern "C" void fn_8021E750(u8* p, const char* pLabel, u32 arg);
extern "C" void* fn_802207F0(void* p, int x);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* p, int flag);
extern "C" void
SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(void* p,
                                                         const void* pPos);
extern "C" void fn_802228D4(void* p);
extern "C" void fn_8022281C(void* p);
extern "C" void fn_802224DC(void* p);
extern "C" void fn_80220BB0(void* p, u32 index, u32 count);
extern "C" void fn_8021BB1C(u8* p, f32 volume);
extern "C" s32 fn_80216D98(void* p, u32 index);
extern u8 lbl_803C4038[];
extern u8 lbl_803C404C[];
extern u8 lbl_803C405C[];
extern u8 lbl_803C4070[];
extern "C" bool IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(void* p);
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void* spInstance__15RPSndSpeakerMgr;
extern "C" void
detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pHandle, void* pArg, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);
extern "C" void
detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pHandle, void* pArg, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);
extern "C" void
detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pHandle, void* pArg, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);
extern "C" u32 getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
    void* pMgr, void* pArchive, u32 id);
extern "C" void setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
    void* pMgr, void* pHandle, u32 id, f32 a, f32 b, f32 c);
extern "C" u8* fn_80221D74(void* p);
extern "C" void moveValue__17RPSndMoveValueF32FfUl(RPSndMoveValueF32* pValue,
                                                   f32 value, u32 frames);

extern u32 lbl_804BF678;
extern u32 lbl_804BF67C;
extern const f32 lbl_804C2550;
extern const f32 lbl_804C2584;
extern const f32 lbl_804C2588;
extern "C" s32 fn_80216BF4(void* p);
extern u8 lbl_803C3E14[];
extern "C" void* GetSoundPlayer__Q34nw4r3snd18SoundArchivePlayerFUl(void* p,
                                                                   u32 i);
extern "C" void StopAllSound__Q34nw4r3snd11SoundPlayerFi(void* p, int f);
extern "C" void __destroy_arr(void* p, void* pfn, int count, int size);
// TODO(fork): mangled ctor/dtor kept as a function pointer: __construct_array is what MWCC
// emits for an array member of a class, not for a hand-written call.
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* p, int flag);
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside
// the class's own constructor.
extern u8 __vt__19RPSndAudioActorBase[];
extern u8 sActorList__19RPSndAudioActorBase[];
extern "C" void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList,
                                                           void* p);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__Q23EGG8DisposerFv(void* p, int flag);
extern "C" void
ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
    void* p, u32 id, void* pInfo);

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_80220954(void* p, f32 value, u32 frames) {
    fn_8021E6C0((u8*)p - 0x10, value, frames);
}

/**
 * @brief Destructor adjustor thunk of the handle base subobject
 */
extern "C" void fn_8022093C(void* p) {
    ((TRPSndObject<4>*)((u8*)p - 0x10))
        ->TRPSndObject<4>::~TRPSndObject<4>();
}

/**
 * @brief Adjustor thunk
 */
extern "C" f32 fn_8022097C(void* p) {
    return fn_8021E6B8((u8*)p - 0x4c);
}

/**
 * @brief Adds two values
 */
extern "C" u32 fn_802207A8(u32 /* unused */, u32 a, u32 b) {
    return a + b;
}

/**
 * @brief Returns a pointer to a handle array entry
 */
extern "C" u8* fn_8022071C(u8* p, int index) {
    return ((u8**)p)[index] + 0xb8;
}

/**
 * @brief Returns the sound handle at offset 0x8
 */
extern "C" u8* fn_8021CB48(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return (u8*)&pObj->mpUnk0C->mVecs[1];
}

/**
 * @brief Returns the sound handle at offset 0x14
 */
extern "C" u8* fn_8021CB54(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return (u8*)&pObj->mpUnk0C->mVecs[0];
}

/**
 * @brief Returns a float member
 */
extern "C" f32 fn_8021E6B8(u8* p) {
    TRPSndObject<4>* pObj = (TRPSndObject<4>*)p;
    return pObj->mVolume.getValue();
}

/**
 * @brief Forwards a fade to the volume helper
 */
extern "C" void fn_8021E6C0(u8* p, f32 value, u32 frames) {
    TRPSndObject<4>* pObj = (TRPSndObject<4>*)p;
    pObj->mVolume.moveValue(value, frames);
}

/**
 * @brief Updates an object through its manager
 */
extern "C" void fn_8021DB78(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    fn_80249740(pObj->mpUnk1C);
}

/**
 * @brief Calls a function pointer stored on a member object
 */
extern "C" void fn_8022072C(u8* p) {
    // TODO(fork): R13 kept, the virtual at 0xD0 of this object's vtable (the
    // +0x78 vptr) is not declared in RPSndObject.h yet.
    ((UnkVtbl*)p)->v50();
}
/**
 * @brief Calls a virtual function unless a flag is set
 */
extern "C" void fn_8021CBF4(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    if ((pObj->mFlagsC0 & 0x8) == 0) {
        // TODO(fork): R13 kept, the class at +0x8 is not identified yet
        ((UnkVirt*)pObj->mpUnk08)->v5();
    }
}

/**
 * @brief Returns an entry of a global table
 */
extern "C" u32 fn_8021CA74(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return ((RPTnsSndMgr*)lbl_804BF768)->mpTable[(pObj->mUnk40 ^ 3) + 1];
}

/**
 * @brief Returns an entry of a global table
 */
extern "C" u32 fn_8021CA94(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return ((RPTnsSndMgr*)lbl_804BF768)->mpTable[(pObj->mUnk40 ^ 1) + 1];
}

/**
 * @brief Returns an entry of a global table
 */
extern "C" u32 fn_8021CAB4(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return ((RPTnsSndMgr*)lbl_804BF768)->mpTable[(pObj->mUnk40 ^ 2) + 1];
}


/**
 * @brief Returns a masked entry of a global table
 */
extern "C" u32 fn_8021CAD4(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return ((RPTnsSndMgr*)lbl_804BF768)->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] & 2;
}

/**
 * @brief Returns a masked entry of a global table
 */
extern "C" u32 fn_8021CAF8(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return ((RPTnsSndMgr*)lbl_804BF768)->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] & 1;
}

/**
 * @brief Returns the XOR of a table entry and a global flag
 */
extern "C" u32 fn_8021CB1C(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    RPTnsSndInfoArray* pInfo = ((RPTnsSndMgr*)lbl_804BF768)->mpInfoHolder->mpInfo;
    return pInfo->mUnk14 ^ (pInfo->mFlags[pObj->mUnk40] & 1);
}

/**
 * @brief Frees an object when a flag is set
 */
extern "C" void* fn_802207B0(void* p, int flag) {
    if (p != NULL && flag > 0) {
        ::operator delete(p);
    }
    return p;
}


/**
 * @brief Initializes sound parameters
 */
extern "C" void fn_80220900() {
    lbl_804A6018[0] = lbl_804C2598;
    lbl_804A6018[1] = lbl_804C259C;
    lbl_804A6018[2] = lbl_804C25A0;
    lbl_804A6024[0] = lbl_804C2568;
    lbl_804A6024[1] = lbl_804C2568;
    lbl_804A6024[2] = lbl_804C2568;
}


/**
 * @brief Resolves a sound label and offset to a label string
 */
extern "C" const char* fn_8022073C(u8* /* unused */, const char* pLabel,
                                   u32 offset) {
    s32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(
        pLabel);
    if ((u32)(id + 0x10000) == 0xFFFF) {
        return NULL;
    }
    return RPSndUtility::getPlayer()->GetSoundArchive().GetSoundLabelString(
        id + offset);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_80220944(void* p, int flag) {
    fn_8021DFE4((char*)p - 0x10, flag);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8022094C(void* p) {
    fn_8022066C((char*)p - 0x10);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_80220964(void* p, void* a, void* b) {
    fn_8021E890((u8*)p - 0x10, (u32)a, (u32)b);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8022096C(void* p, void* a, void* b) {
    fn_8021E800((u8*)p - 0x10, (u32)a, (u32)b);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_80220974(void* p, void* a, void* b) {
    fn_8021E750((u8*)p - 0x10, (const char*)a, (u32)b);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_80220984(void* p, int x) {
    fn_802207F0((char*)p - 0x10, x);
}

/**
 * @brief Adjustor thunk
 */
extern "C" u8* fn_8022098C(void* p, int index) {
    return fn_8022071C((u8*)p - 0x10, index);
}


/**
 * @brief Destroys a debug stub object
 */
extern "C" void* fn_8021E24C(void* p, int flag) {
    if (p != NULL) {
        // TODO(fork): R13 kept, p->~RP_DEBUG_STUB_2() passes freeFlag -1; only the
        // class's own body reproduces retail's flag 0.
        __dt__15RP_DEBUG_STUB_2Fv(p, 0);
        if (flag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}

/**
 * @brief Sets the position of every 3D sound actor
 */
extern "C" void fn_8021D138(u8* p, const void* pPos) {
    TRPSndObject<4>* pObj = (TRPSndObject<4>*)p;
    for (int i = 0; i < 4; i++) {
        pObj->mSound3DActors[i]->SetPosition(
            *(const nw4r::math::VEC3*)pPos);
    }
}

/**
 * @brief Copies or mirrors a position vector
 */
extern "C" void fn_8021D26C(u8* p, f32* pOut, const f32* pIn) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    if (((RPTnsSndMgr*)lbl_804BF768)->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] & 1) {
        pOut[0] = -pIn[0];
        pOut[1] = pIn[1];
        pOut[2] = -pIn[2];
    } else {
        pOut[0] = pIn[0];
        pOut[1] = pIn[1];
        pOut[2] = pIn[2];
    }
}

/**
 * @brief Fake class used to type a virtual call
 */
/**
 * @brief Updates the sound actors
 */
extern "C" void fn_8021D200(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    // TODO(fork): R13 kept, the classes at +0x8/+0xC/+0x10 are not identified yet.
    ((UnkVirt*)pObj->mpUnk10)->v3();
    fn_802228D4(pObj->mpUnk14);
    ((UnkVirt*)pObj->mpUnk0C)->v2();
    ((UnkVirt*)pObj->mpUnk08)->v2();
}

/**
 * @brief Stops the sound actors
 */
extern "C" void fn_8021D194(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    // TODO(fork): R13 kept, see fn_8021D200.
    ((UnkVirt*)pObj->mpUnk10)->v4();
    ((UnkVirt*)pObj->mpUnk0C)->v3();
    fn_8022281C(pObj->mpUnk14);
    ((UnkVirt*)pObj->mpUnk08)->v3();
}


// Template member specializations
template <> f32 TRPSndAudioHandles<8>::getOuterVolume() {
    return 1.0f;
}

template <> f32 TRPSndAudioHandles<8>::getOuterPitch() {
    return 1.0f;
}

template <>
const nw4r::math::VEC3* TRPSndAudioActorBaseWithHandles<4, 4>::get3DPosition(
    int) {
    return NULL;
}

// Force emission of the virtual specializations above
f32 (TRPSndAudioHandles<8>::*spGetOuterVolume)() =
    &TRPSndAudioHandles<8>::getOuterVolume;
f32 (TRPSndAudioHandles<8>::*spGetOuterPitch)() =
    &TRPSndAudioHandles<8>::getOuterPitch;
const nw4r::math::VEC3* (TRPSndAudioActorBaseWithHandles<4, 4>::*spGet3DPosition)(
    int) = &TRPSndAudioActorBaseWithHandles<4, 4>::get3DPosition;


/**
 * @brief Stops every held sound
 */
extern "C" void fn_8021E6C8(u8* p, int x) {
    for (int i = 0; i < ((TRPSndObject<4>*)p)->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound =
            ((TRPSndObject<4>*)p)->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL) {
            if (pSound != NULL) {
                pSound->Stop(x);
            }
        }
    }
}


/**
 * @brief Updates one sound actor
 */
extern "C" void fn_8021C9D4(u8* p, void* arg) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    fn_802224DC(pObj->mpUnk14);
    // TODO(fork): R13 kept, see fn_8021D200.
    ((UnkVirt*)pObj->mpUnk0C)->v11();
    RPTnsSndUnkObj* pObj2 = (RPTnsSndUnkObj*)fn_80221D74(pObj->mpUnk14);
    if (pObj2 != NULL) {
        ((UnkVirtArg*)pObj->mpUnk10)->v8(pObj2);
        pObj2->mpUnk1EC = arg;
    }
    ((UnkVirtArg*)pObj->mpUnk08)->v7(arg);
}


/**
 * @brief Mirrors a position vector when the manager flag for this object is set
 */
static inline void MirrorVec(RPTnsSndObject* pObj, nw4r::math::VEC3& rDst,
                             const nw4r::math::VEC3& rSrc) {
    if (((RPTnsSndMgr*)lbl_804BF768)->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] &
        1) {
        rDst.x = -rSrc.x;
        rDst.y = rSrc.y;
        rDst.z = -rSrc.z;
    } else {
        rDst.x = rSrc.x;
        rDst.y = rSrc.y;
        rDst.z = rSrc.z;
    }
}

/**
 * @brief Mirrors the sound actor positions
 */
extern "C" void fn_8021D44C(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    fn_80220BB0(((RPTnsSndMgr*)lbl_804BF768)->mpTable, pObj->mUnk40, 5);
    // TODO(fork): R13 kept, see fn_8021D200.
    ((UnkVirt*)pObj->mpUnk0C)->v5();
    MirrorVec(pObj, pObj->mVecs[0], pObj->mpUnk0C->mVecs[0]);
    MirrorVec(pObj, pObj->mVecs[1], pObj->mpUnk0C->mVecs[2]);
    MirrorVec(pObj, pObj->mVecs[2], pObj->mpUnk0C->mVecs[3]);
    MirrorVec(pObj, pObj->mVecs[3], pObj->mpUnk0C->mVecs[4]);
    pObj->mUnkBC = 0;
}



/**
 * @brief Resets and mirrors the sound actor positions
 */
extern "C" void fn_8021D8AC(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    pObj->mUnk80 = 2;
    pObj->mUnk3C = 1;
    pObj->mUnkBC = 0;
    RPTnsSndEntryList* q = pObj->mpUnkC4;
    q->mpHead = q->mpBase;
    RPTnsSndEntry** v = q->mpBase;
    q->mpTail = v;
    q->mpFree = v;
    pObj->mpEntryC8 = NULL;
    pObj->mpEntryCC = NULL;
    // TODO(fork): R13 kept, see fn_8021D200.
    ((UnkVirt*)pObj->mpUnk0C)->v5();
    MirrorVec(pObj, pObj->mVecs[0], pObj->mpUnk0C->mVecs[0]);
    MirrorVec(pObj, pObj->mVecs[1], pObj->mpUnk0C->mVecs[2]);
    MirrorVec(pObj, pObj->mVecs[2], pObj->mpUnk0C->mVecs[3]);
    MirrorVec(pObj, pObj->mVecs[3], pObj->mpUnk0C->mVecs[4]);
    pObj->mFlagsC0 = 1;
    fn_8021BB1C(p, lbl_804C2544);
}



/**
 * @brief Starts a sound with remote parameters
 */
extern "C" void fn_8021C8B8(u8* p, u32* pFlag, u32 soundId, u32 index) {
    nw4r::snd::detail::BasicSound* pSound =
        ((nw4r::snd::SoundHandle*)pFlag)->detail_GetAttachedSound();
    if (pSound != NULL) {
        if (pSound != NULL) {
            pSound->Stop(0);
        }
    }
    ((TRPSndObject<4>*)p)
        ->mSound3DActors[index]
        ->detail_StartSound((nw4r::snd::SoundHandle*)pFlag, soundId, NULL, NULL,
                            NULL);
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    u32 param = pMgr->getUserParam(
        RPSndUtility::getPlayer()->GetSoundArchive(), soundId);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        RPSndSpeakerMgr::instance()->setRemoteSend(
            (nw4r::snd::SoundHandle*)pFlag, ((TRPSndObject<4>*)p)->mRemoteFlag,
            fA, fC, fB);
    }
}


/**
 * @brief Prepares a sound with remote parameters
 */
extern "C" void fn_8021E4B4(u8* p, u32* pFlag, u32 soundId, u32 index) {
    nw4r::snd::detail::BasicSound* pSound =
        ((nw4r::snd::SoundHandle*)pFlag)->detail_GetAttachedSound();
    if (pSound != NULL) {
        if (pSound != NULL) {
            pSound->Stop(0);
        }
    }
    ((TRPSndObject<4>*)p)
        ->mSound3DActors[index]
        ->detail_PrepareSound((nw4r::snd::SoundHandle*)pFlag, soundId, NULL, NULL,
                              NULL);
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    u32 param = pMgr->getUserParam(
        RPSndUtility::getPlayer()->GetSoundArchive(), soundId);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        RPSndSpeakerMgr::instance()->setRemoteSend(
            (nw4r::snd::SoundHandle*)pFlag, ((TRPSndObject<4>*)p)->mRemoteFlag,
            fA, fC, fB);
    }
}

/**
 * @brief Starts a sound with remote parameters
 */
extern "C" void fn_8021E3A4(u8* p, void* pFlag, u32 a, u32 b, u32 index) {
    nw4r::snd::detail::BasicSound* pSound =
        ((nw4r::snd::SoundHandle*)pFlag)->detail_GetAttachedSound();
    if (pSound != NULL) {
        if (pSound != NULL) {
            pSound->Stop(0);
        }
    }
    ((TRPSndObject<4>*)p)
        ->mSound3DActors[index]
        ->detail_StartSound((nw4r::snd::SoundHandle*)pFlag, a, NULL, NULL, NULL);
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    u32 param = pMgr->getUserParam(
        RPSndUtility::getPlayer()->GetSoundArchive(), a);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        RPSndSpeakerMgr::instance()->setRemoteSend(
            (nw4r::snd::SoundHandle*)pFlag, b, fA, fC, fB);
    }
}

/**
 * @brief Holds a sound with remote parameters
 */
extern "C" void fn_8021E2BC(u8* p, void* pFlag, u32 a, u32 b, u32 index) {
    ((TRPSndObject<4>*)p)
        ->mSound3DActors[index]
        ->detail_HoldSound((nw4r::snd::SoundHandle*)pFlag, a, NULL, NULL, NULL);
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    u32 param = pMgr->getUserParam(
        RPSndUtility::getPlayer()->GetSoundArchive(), a);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        RPSndSpeakerMgr::instance()->setRemoteSend(
            (nw4r::snd::SoundHandle*)pFlag, b, fA, fC, fB);
    }
}

/**
 * @brief Holds a sound with remote parameters
 */
extern "C" void fn_8021E5D0(u8* p, void* pFlag, u32 a, u32 index) {
    ((TRPSndObject<4>*)p)
        ->mSound3DActors[index]
        ->detail_HoldSound((nw4r::snd::SoundHandle*)pFlag, a, NULL, NULL, NULL);
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    u32 param = pMgr->getUserParam(
        RPSndUtility::getPlayer()->GetSoundArchive(), a);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        RPSndSpeakerMgr::instance()->setRemoteSend(
            (nw4r::snd::SoundHandle*)pFlag, ((TRPSndObject<4>*)p)->mRemoteFlag,
            fA, fC, fB);
    }
}


class VtblF224 {
public:
    u8 pad[0xC0];
    void (*pfn)(u8*, u8*, u32, u32);
};

/**
 * @brief Returns the sound handle for an index and calls the start hook
 */
extern "C" u8* fn_8021F224(u8* p, u32 a, s32 index, u32 b) {
    if (index >= (s32)((TRPSndObject<4>*)p)->mHandleCount) {
        system_halt((char*)lbl_803C4070, 0xAC, (char*)lbl_803C405C);
    }
    u8* pHandle;
    if (index < (s32)((TRPSndObject<4>*)p)->mHandleCount) {
        pHandle = (u8*)&((TRPSndObject<4>*)p)->mSoundHandles[index];
    } else {
        pHandle = NULL;
    }
    if (pHandle != NULL) {
        ((TRPSndObject<4>*)p)->holdSoundWithRemotePlayer(
            (nw4r::snd::SoundHandle*)pHandle, a, b);
        return pHandle;
    }
    return NULL;
}


class VtblF13C {
public:
    u8 pad[0xC0];
    void (*pfn)(u8*, u8*, u32, u32);
};

/**
 * @brief Starts a sound by label and index
 */
extern "C" u8* fn_8021F13C(u8* p, const char* pLabel, s32 index, u32 b) {
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(
        pLabel);
    u8* pHandle;
    if ((u32)(id + 0x10000) != 0xFFFF) {
        if (index >= (s32)((TRPSndObject<4>*)p)->mHandleCount) {
            system_halt((char*)lbl_803C4070, 0xAC, (char*)lbl_803C405C);
        }
        if (index < (s32)((TRPSndObject<4>*)p)->mHandleCount) {
            pHandle = (u8*)&((TRPSndObject<4>*)p)->mSoundHandles[index];
        } else {
            pHandle = NULL;
        }
        if (pHandle != NULL) {
            ((TRPSndObject<4>*)p)->holdSoundWithRemotePlayer(
                (nw4r::snd::SoundHandle*)pHandle, id, b);
            return pHandle;
        }
    }
    return NULL;
}

class VtblFB08 {
public:
    u8 pad[0xBC];
    void (*pfn)(u8*, u8*, u32, u32);
};

/**
 * @brief Starts a sound by index if the player is available
 */
extern "C" u8* fn_8021FB08(u8* p, u32 a, s32 index, u32 b) {
    if (((TRPSndObject<4>*)p)->mIsSilenced != 0) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    if (index >= (s32)((TRPSndObject<4>*)p)->mHandleCount) {
        system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
    }
    u8* pHandle;
    if (index < (s32)((TRPSndObject<4>*)p)->mHandleCount) {
        pHandle = (u8*)&((TRPSndObject<4>*)p)->mSoundHandles[index];
        nw4r::snd::detail::BasicSound* pSound =
            ((nw4r::snd::SoundHandle*)pHandle)->detail_GetAttachedSound();
        if (pSound != NULL) {
            if (pSound != NULL) {
                pSound->Stop(0);
            }
        }
    } else {
        pHandle = NULL;
    }
    if (pHandle != NULL) {
        ((TRPSndObject<4>*)p)->startSoundWithRemotePlayer(
            (nw4r::snd::SoundHandle*)pHandle, a, b);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Stops every held sound with a matching id
 */
extern "C" void fn_8021E750(u8* p, const char* pLabel, u32 arg) {
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(
        pLabel);
    if ((u32)(id + 0x10000) == 0xFFFF) {
        return;
    }
    TRPSndObject<4>* pObj = (TRPSndObject<4>*)p;
    for (int i = 0; i < pObj->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound =
            pObj->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL) {
            if (id == (pSound != NULL ? pSound->GetId() : -1)) {
                if (pSound != NULL) {
                    pSound->Stop(arg);
                }
            }
        }
    }
}


/**
 * @brief Finds the handle slot holding a sound id
 */
static inline nw4r::snd::SoundHandle*
fn_8021ED54FindById(TRPSndObject<4>* pObj, u32 id) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        if (pObj->mSoundHandles[i].IsAttachedSound() &&
            pObj->mSoundHandles[i].GetId() == id) {
            return &pObj->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the first free handle slot
 */
static inline nw4r::snd::SoundHandle* fn_8021ED54FindFree(
    TRPSndObject<4>* pObj) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        if (!pObj->mSoundHandles[i].IsAttachedSound()) {
            return &pObj->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds a sound handle by id, or an empty slot
 */
extern "C" u8* fn_8021F434(u8* p, u32 id, u32 a) {
    TRPSndObject<4>* pObj = (TRPSndObject<4>*)p;
    nw4r::snd::SoundHandle* pHandle = fn_8021ED54FindById(pObj, id);
    if (pHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        pHandle = fn_8021ED54FindFree(pObj);
    }
    if (pHandle != NULL) {
        pObj->holdSoundWithRemotePlayer(pHandle, id, a);
        return (u8*)pHandle;
    }
    return NULL;
}



/**
 * @brief Updates the sound actor state
 */
extern "C" void fn_8021D634(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    RPTnsSndEntryList* q = pObj->mpUnkC4;
    q->mpHead = q->mpBase;
    RPTnsSndEntry** v = q->mpBase;
    q->mpTail = v;
    q->mpFree = v;
    pObj->mpEntryC8 = NULL;
    pObj->mpEntryCC = NULL;
    // TODO(fork): R13 kept, see fn_8021D200.
    ((UnkVirt*)pObj->mpUnk0C)->v5();
    MirrorVec(pObj, pObj->mVecs[0], pObj->mpUnk0C->mVecs[0]);
    MirrorVec(pObj, pObj->mVecs[1], pObj->mpUnk0C->mVecs[2]);
    MirrorVec(pObj, pObj->mVecs[2], pObj->mpUnk0C->mVecs[3]);
    MirrorVec(pObj, pObj->mVecs[3], pObj->mpUnk0C->mVecs[4]);
    ((UnkVirt*)pObj->mpUnk10)->v2();
    if (fn_80216D98(((RPTnsSndMgr*)lbl_804BF768)->mpInfoHolder->mpInfo,
                    pObj->mUnk40) != 0) {
        pObj->mUnkBC = 1;
    } else {
        pObj->mUnkBC = 2;
    }
    int i = 5;
    void** pPair = (void**)&pObj->mpRecord2;
    for (; i >= 0; i--) {
        ((UnkVirt*)pPair[52])->v4();
        ((UnkVirt*)pPair[53])->v4();
        pPair -= 2;
    }
}



class VtblE920 {
public:
    u8 pad[0xC4];
    void (*pfn)(u8*, u8*, u32, u32);
};

/**
 * @brief Stops the sound at an index and starts another
 */
extern "C" u8* fn_8021E920(u8* p, u32 a, s32 index, u32 b) {
    if (((TRPSndObject<4>*)p)->mIsSilenced != 0) {
        return NULL;
    }
    if (index >= (s32)((TRPSndObject<4>*)p)->mHandleCount) {
        system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
    }
    u8* pHandle;
    if (index < (s32)((TRPSndObject<4>*)p)->mHandleCount) {
        pHandle = (u8*)&((TRPSndObject<4>*)p)->mSoundHandles[index];
        nw4r::snd::detail::BasicSound* pSound =
            ((nw4r::snd::SoundHandle*)pHandle)->detail_GetAttachedSound();
        if (pSound != NULL) {
            if (pSound != NULL) {
                pSound->Stop(0);
            }
        }
    } else {
        pHandle = NULL;
    }
    if (pHandle != NULL) {
        ((TRPSndObject<4>*)p)->prepareSoundWithRemotePlayer(
            (nw4r::snd::SoundHandle*)pHandle, a, b);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Stops every held sound with a matching id
 */
extern "C" void fn_8021E800(u8* p, u32 id, u32 arg) {
    for (int i = 0; i < ((TRPSndObject<4>*)p)->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound =
            ((TRPSndObject<4>*)p)->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL) {
            if (id == (pSound != NULL ? pSound->GetId() : 0xFFFFFFFF)) {
                if (pSound != NULL) {
                    pSound->Stop(arg);
                }
            }
        }
    }
}

/**
 * @brief Stops every held sound with a matching id
 */
extern "C" void fn_8021E890(u8* p, u32 id, u32 arg) {
    for (int i = 0; i < ((TRPSndObject<4>*)p)->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound =
            ((TRPSndObject<4>*)p)->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL) {
            if (id == (pSound != NULL ? pSound->GetId() : 0xFFFFFFFF)) {
                if (pSound != NULL) {
                    pSound->Stop(arg);
                }
            }
        }
    }
}


/**
 * @brief Creates the model records
 */
extern "C" void fn_8021DAC4(u8* p, u16 frames, RPGrpModel* pModel1,
                            RPGrpModel* pModel2) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    RPGrpModelRecord* pRec = new RPGrpModelRecord(frames, pModel1);
    pObj->mpRecord1 = pRec;
    pRec->Clear();
    pRec = new RPGrpModelRecord(frames, pModel2);
    pObj->mpRecord2 = pRec;
    pRec->Clear();
    ((RPTnsSndModelHolder*)pObj->mpUnk1C)->mpModel->CreateRecord(frames);
    ((RPTnsSndModelHolder*)pObj->mpUnk1C)->mpModel->mpRecord->Clear();
}


/**
 * @brief Starts a sound by label and index
 */
extern "C" u8* fn_8021EA20(u8* p, const char* pLabel, s32 index, u32 b) {
    if (((TRPSndObject<4>*)p)->mIsSilenced != 0) {
        return NULL;
    }
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(
        pLabel);
    u8* pHandle;
    if ((u32)(id + 0x10000) != 0xFFFF) {
        if (index >= (s32)((TRPSndObject<4>*)p)->mHandleCount) {
            system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
        }
        if (index < (s32)((TRPSndObject<4>*)p)->mHandleCount) {
            pHandle = (u8*)&((TRPSndObject<4>*)p)->mSoundHandles[index];
            nw4r::snd::detail::BasicSound* pSound =
                ((nw4r::snd::SoundHandle*)pHandle)->detail_GetAttachedSound();
            if (pSound != NULL) {
                if (pSound != NULL) {
                    pSound->Stop(0);
                }
            }
        } else {
            pHandle = NULL;
        }
        if (pHandle != NULL) {
            ((TRPSndObject<4>*)p)->prepareSoundWithRemotePlayer(
                (nw4r::snd::SoundHandle*)pHandle, id, b);
            return pHandle;
        }
    }
    return NULL;
}


//! @}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8022095C(void* p, void* arg) {
    fn_8021E6C8((u8*)p - 0x10, (int)arg);
}

struct Unk2066CList {
    u8 pad_00[0x44];
    f32 mVolume;    // at 0x44
    u8 pad_48[0x8];
    s32 mCount;     // at 0x50
    u8 pad_54[0x4];
    u8* mpItems[1]; // at 0x58
};

class Unk2066CStartable {
public:
    virtual int mUnk08();
};

extern "C" void
__ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle(void* pHandle,
                                                           void* pSoundHandle);
extern "C" void SetTrackVolume__Q44nw4r3snd6detail8SeqSoundFUlf(void* pSound,
                                                                u32 arg,
                                                                float volume);
extern "C" void DetachSound__Q34nw4r3snd14SeqSoundHandleFv(void* pHandle);

/**
 * @brief Updates the volume of every held seq sound
 */
extern "C" void fn_8022066C(void* pObj) {
    if (((TRPSndObject<4>*)pObj)->mVolume.update() != 0) {
        TRPSndObject<4>* pT = (TRPSndObject<4>*)pObj;
        for (s32 i = 0; i < pT->mHandleCount; i++) {
            if (pT->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pT->mSoundHandles[i]);
                f32 volume = pT->mVolume.getValue();
                seqHandle.SetTrackVolume(0xFFFF, volume);
            }
        }
    }
}

/**
 * @brief Starts a sound by label and index
 */
extern "C" u8* fn_8021F9DC(u8* p, const char* pLabel, s32 index, u32 b) {
    if (((TRPSndObject<4>*)p)->mIsSilenced != 0) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(
        pLabel);
    u8* pHandle;
    if ((u32)(id + 0x10000) != 0xFFFF) {
        if (index >= (s32)((TRPSndObject<4>*)p)->mHandleCount) {
            system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
        }
        if (index < (s32)((TRPSndObject<4>*)p)->mHandleCount) {
            pHandle = (u8*)&((TRPSndObject<4>*)p)->mSoundHandles[index];
            nw4r::snd::detail::BasicSound* pSound =
                ((nw4r::snd::SoundHandle*)pHandle)->detail_GetAttachedSound();
            if (pSound != NULL) {
                if (pSound != NULL) {
                    pSound->Stop(0);
                }
            }
        } else {
            pHandle = NULL;
        }
        if (pHandle != NULL) {
            ((TRPSndObject<4>*)p)->startSoundWithRemotePlayer(
                (nw4r::snd::SoundHandle*)pHandle, id, b);
            return pHandle;
        }
    }
    return NULL;
}

/**
 * @brief Destructor
 */
template <>
TRPSndAudioActorBaseWithHandles<4, 4>::~TRPSndAudioActorBaseWithHandles() {}

/**
 * @brief Destructor
 */
template <> TRPSndObject<4>::~TRPSndObject() {}

/**
 * @brief Draws the shadow quad of this object
 *
 * @param p Object to draw
 */
extern "C" void fn_8021CB60(u8* p) {
    if ((*(u32*)(p + 0xC0) & 8) != 0) {
        return;
    }

    f32 mtx[12];
    ShadowVEC3 scale;
    ShadowVEC3 pos;

    scale.vec[0] = lbl_804C2560;
    scale.vec[1] = lbl_804C2544;
    scale.vec[2] = lbl_804C2560;

    u32* pSrc = (u32*)(*(u8**)(p + 0x8) + 0x3C);
    pos = *(ShadowVEC3*)pSrc;
    pos.vec[1] = lbl_804C2564;

    fn_801BE004((nw4r::math::MTX34*)mtx, *(nw4r::math::VEC3*)&pos, lbl_804A47AC,
                *(nw4r::math::VEC3*)&scale);
    ((EGG::ShadowTexture*)*(void**)(p + 0x18))
        ->DrawQuad(*(nw4r::math::MTX34*)mtx, lbl_804C2540);
}


/**
 * @brief Updates the shadow/volume value of this sound object
 */
extern "C" void fn_8021D2D0(u8* p) {
    if (*(s32*)(p + 0x30) == 1) {
        fn_8021BB1C(p, lbl_804C2544);
        return;
    }
    u8* pMgr = lbl_804BF768;
    if (*(s32*)(*(u8**)(pMgr + 0x14) + 0x20) != 0) {
        fn_8021BB1C(p, lbl_804C2544);
        return;
    }
    u32 index = *(u32*)(p + 0x40);
    int found = 1;
    s32 i = 3;
    while (i >= 0) {
        if (i != (s32)index) {
            u8* pObj = *(u8**)(*(u8**)(pMgr + 0x18) + i * 4 + 4);
            if (*(s32*)(pObj + 0x30) == 1) {
                found = 0;
                break;
            }
        }
        i--;
    }
    if (found != 0) {
        u32 seed = lbl_804BF678;
        u32 x = lbl_804BF67C;
        seed = seed * 0x41C64E6D + 0x3039;
        lbl_804BF678 = seed;
        if ((x & 1) != 0) {
            x ^= 0x11020;
        }
        u32 y = x >> 1;
        u32 r = seed ^ y;
        lbl_804BF67C = y;
        s32 v = (s32)((r >> 16) & 0x7FFF);
        f32 t = (f32)(v - 0x4000) / lbl_804C2584;
        fn_8021BB1C(p, lbl_804C2588 * t + lbl_804C2544);
    } else {
        s32 k = fn_80216BF4(*(u8**)(*(u8**)(pMgr + 0x24) + 0x1A0));
        u8* pObj = *(u8**)(*(u8**)(lbl_804BF768 + 0x18) + k * 4 + 4);
        if (*(s32*)(pObj + 0x30) == 1) {
            u8* pInfo = *(u8**)(pObj + 0x38);
            fn_8021BB1C(p, *(f32*)(pInfo + 0x1C) * lbl_804C2550);
        } else {
            fn_8021BB1C(p, lbl_804C2544);
        }
    }
}


/**
 * @brief Starts a sound by label with the least-played slot fallback
 */
// TODO(fork): 99.5489% registers: pHandle is r28 here and r24 in retail (all other instructions match).
extern "C" u8* fn_8021EB40(u8* p, const char* pLabel, u32 a) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    u32 id = (u32)ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if ((u32)(id + 0x10000) != 0xFFFF) {
        u8* pHandle = NULL;
        if (*(u8*)(p + 0x7C) == 0) {
            s32 count = *(s32*)(p + 0x50);
            s32 i;
            u8* q = p;
            for (i = 0; i < count; i++) {
                u8* pSound = *(u8**)(q + 0x58);
                if (pSound != NULL &&
                    id == (pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF)) {
                    pHandle = p + 0x58 + i * 4;
                    goto found;
                }
                q += 4;
            }
            pHandle = NULL;
        }
        found:
        if (pHandle == NULL) {
            s32 count2 = *(s32*)(p + 0x50);
            s32 j;
            u8* q2 = p;
            for (j = 0; j < count2; j++) {
                if (*(void**)(q2 + 0x58) == NULL) {
                    pHandle = p + 0x58 + j * 4;
                    goto found2;
                }
                q2 += 4;
            }
            pHandle = NULL;
        }
        found2:
        if (pHandle == NULL) {
            nw4r::snd::SoundArchive::SoundInfo info;
            void* pArchive =
                GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                    spSoundArchivePlayer__12RPSndUtility);
            u8* pSound = *(u8**)(p + 0x58);
            u32 soundId =
                pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, soundId, &info);
            s32 k;
            s32 bestIndex;
            s32 best;
            u8* q;
            best = info.playerPriority;
            q = p + 4;
            bestIndex = 0;
            for (k = 1; k < *(s32*)(p + 0x50); k++) {
                pSound = *(u8**)(q + 0x58);
                soundId =
                    pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
                ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                    pArchive, soundId, &info);
                s32 v = info.playerPriority;
                if (best > v) {
                    best = v;
                    bestIndex = k;
                }
                q += 4;
            }
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, id, &info);
            if (best > info.playerPriority) {
                pHandle = p + 0x58 + bestIndex * 4;
            } else {
                pHandle = NULL;
            }
        }
        if (pHandle != NULL) {
            ((UnkVtbl*)p)->v47(pHandle, id, a);
            return pHandle;
        }
    }
    return NULL;
}


/**
 * @brief Finds the handle with the lowest player priority
 */
static inline nw4r::snd::SoundHandle*
fn_8021ED54FindLowestPriority(TRPSndObject<4>* pObj, u32 id) {
    nw4r::snd::SoundArchive::SoundInfo info;
    s32 minPriority;
    s32 minIndex;
    s32 i;
    const nw4r::snd::SoundArchive* pArchive =
        &RPSndUtility::getPlayer()->GetSoundArchive();
    u32 soundId = pObj->mSoundHandles[0].GetId();
    pArchive->ReadSoundInfo(soundId, &info);
    minPriority = info.playerPriority;
    minIndex = 0;
    for (i = 1; i < pObj->mHandleCount; i++) {
        soundId = pObj->mSoundHandles[i].GetId();
        pArchive->ReadSoundInfo(soundId, &info);
        if (minPriority > info.playerPriority) {
            minPriority = info.playerPriority;
            minIndex = i;
        }
    }
    pArchive->ReadSoundInfo(id, &info);
    if (minPriority > info.playerPriority) {
        return &pObj->mSoundHandles[minIndex];
    }
    return NULL;
}

/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" nw4r::snd::SoundHandle* fn_8021ED54(TRPSndObject<4>* pObj,
                                               u32 id, u32 a) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    nw4r::snd::SoundHandle* pHandle = NULL;
    if (!pObj->BOOL_0x7C) {
        pHandle = fn_8021ED54FindById(pObj, id);
    }
    if (pHandle == NULL) {
        pHandle = fn_8021ED54FindFree(pObj);
    }
    if (pHandle == NULL) {
        pHandle = fn_8021ED54FindLowestPriority(pObj, id);
    }
    if (pHandle != NULL) {
        pObj->prepareSoundWithRemotePlayer(pHandle, id, a);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Finds the handle slot holding a sound id
 */
static inline nw4r::snd::SoundHandle*
fn_8021EF48FindById(TRPSndObject<4>* pObj, u32 id) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        if (pObj->mSoundHandles[i].IsAttachedSound() &&
            pObj->mSoundHandles[i].GetId() == id) {
            return &pObj->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the first free handle slot
 */
static inline nw4r::snd::SoundHandle* fn_8021EF48FindFree(
    TRPSndObject<4>* pObj) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        if (!pObj->mSoundHandles[i].IsAttachedSound()) {
            return &pObj->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the handle with the lowest player priority
 */
static inline nw4r::snd::SoundHandle*
fn_8021EF48FindLowestPriority(TRPSndObject<4>* pObj, u32 id) {
    nw4r::snd::SoundArchive::SoundInfo info;
    s32 minPriority;
    s32 minIndex;
    s32 i;
    const nw4r::snd::SoundArchive* pArchive =
        &RPSndUtility::getPlayer()->GetSoundArchive();
    u32 soundId = pObj->mSoundHandles[0].GetId();
    pArchive->ReadSoundInfo(soundId, &info);
    minPriority = info.playerPriority;
    minIndex = 0;
    for (i = 1; i < pObj->mHandleCount; i++) {
        soundId = pObj->mSoundHandles[i].GetId();
        pArchive->ReadSoundInfo(soundId, &info);
        if (minPriority > info.playerPriority) {
            minPriority = info.playerPriority;
            minIndex = i;
        }
    }
    pArchive->ReadSoundInfo(id, &info);
    if (minPriority > info.playerPriority) {
        return &pObj->mSoundHandles[minIndex];
    }
    return NULL;
}

/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" nw4r::snd::SoundHandle* fn_8021EF48(TRPSndObject<4>* pObj,
                                               u32 id, u32 a) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    nw4r::snd::SoundHandle* pHandle = NULL;
    if (!pObj->BOOL_0x7C) {
        pHandle = fn_8021EF48FindById(pObj, id);
    }
    if (pHandle == NULL) {
        pHandle = fn_8021EF48FindFree(pObj);
    }
    if (pHandle == NULL) {
        pHandle = fn_8021EF48FindLowestPriority(pObj, id);
    }
    if (pHandle != NULL) {
        pObj->prepareSoundWithRemotePlayer(pHandle, id, a);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by label with the least-played slot fallback
 */
extern "C" u8* fn_8021F2EC(u8* p, const char* pLabel, u32 a) {
    TRPSndObject<4>* pObj = (TRPSndObject<4>*)p;
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(
        pLabel);
    if ((u32)(id + 0x10000) != 0xFFFF) {
        nw4r::snd::SoundHandle* pHandle = fn_8021ED54FindById(pObj, id);
        if (pHandle == NULL) {
            if (pObj->mIsSilenced) {
                return NULL;
            }
            pHandle = fn_8021ED54FindFree(pObj);
        }
        if (pHandle != NULL) {
            pObj->holdSoundWithRemotePlayer(pHandle, id, a);
            return (u8*)pHandle;
        }
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_8021F544(u8* p, u32 id, u32 a) {
    TRPSndObject<4>* pObj = (TRPSndObject<4>*)p;
    nw4r::snd::SoundHandle* pHandle = fn_8021ED54FindById(pObj, id);
    if (pHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        pHandle = fn_8021ED54FindFree(pObj);
    }
    if (pHandle != NULL) {
        pObj->holdSoundWithRemotePlayer(pHandle, id, a);
        return (u8*)pHandle;
    }
    return NULL;
}

/**
 * @brief Starts a sound by label with the least-played slot fallback
 */
extern "C" u8* fn_8021F654(u8* p, const char* pLabel, u32 a, u32 b) {
    TRPSndObject<4>* pObj = (TRPSndObject<4>*)p;
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(
        pLabel);
    if ((u32)(id + 0x10000) != 0xFFFF) {
        nw4r::snd::SoundHandle* pHandle = fn_8021ED54FindById(pObj, id);
        if (pHandle == NULL) {
            if (pObj->mIsSilenced) {
                return NULL;
            }
            pHandle = fn_8021ED54FindFree(pObj);
        }
        if (pHandle != NULL) {
            pObj->holdSoundWithRemotePlayer(pHandle, id, a, b);
            return (u8*)pHandle;
        }
    }
    return NULL;
}

/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_8021F7AC(u8* p, u32 id, u32 a, u32 b) {
    TRPSndObject<4>* pObj = (TRPSndObject<4>*)p;
    nw4r::snd::SoundHandle* pHandle = fn_8021ED54FindById(pObj, id);
    if (pHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        pHandle = fn_8021ED54FindFree(pObj);
    }
    if (pHandle != NULL) {
        pObj->holdSoundWithRemotePlayer(pHandle, id, a, b);
        return (u8*)pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_8021F8C4(u8* p, u32 id, u32 a, u32 b) {
    TRPSndObject<4>* pObj = (TRPSndObject<4>*)p;
    nw4r::snd::SoundHandle* pHandle = fn_8021ED54FindById(pObj, id);
    if (pHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        pHandle = fn_8021ED54FindFree(pObj);
    }
    if (pHandle != NULL) {
        pObj->holdSoundWithRemotePlayer(pHandle, id, a, b);
        return (u8*)pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by label with the least-played slot fallback
 */
// TODO(fork): 99.5588% registers: pHandle is r28 here and r24 in retail (all other instructions match).
extern "C" u8* fn_8021FC14(u8* p, const char* pLabel, u32 a) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)((u8*)spInstance__13RPSndAudioMgr + 0x69C));
    u32 id = (u32)ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if ((u32)(id + 0x10000) != 0xFFFF) {
        u8* pHandle = NULL;
        if (*(u8*)(p + 0x7C) == 0) {
            s32 count = *(s32*)(p + 0x50);
            s32 i;
            u8* q = p;
            for (i = 0; i < count; i++) {
                u8* pSound = *(u8**)(q + 0x58);
                if (pSound != NULL &&
                    id == (pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF)) {
                    pHandle = p + 0x58 + i * 4;
                    goto found;
                }
                q += 4;
            }
            pHandle = NULL;
        }
        found:
        if (pHandle == NULL) {
            s32 count2 = *(s32*)(p + 0x50);
            s32 j;
            u8* q2 = p;
            for (j = 0; j < count2; j++) {
                if (*(void**)(q2 + 0x58) == NULL) {
                    pHandle = p + 0x58 + j * 4;
                    goto found2;
                }
                q2 += 4;
            }
            pHandle = NULL;
        }
        found2:
        if (pHandle == NULL) {
            nw4r::snd::SoundArchive::SoundInfo info;
            void* pArchive =
                GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                    spSoundArchivePlayer__12RPSndUtility);
            u8* pSound = *(u8**)(p + 0x58);
            u32 soundId =
                pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, soundId, &info);
            s32 k;
            s32 bestIndex;
            s32 best;
            u8* q;
            best = info.playerPriority;
            q = p + 4;
            bestIndex = 0;
            for (k = 1; k < *(s32*)(p + 0x50); k++) {
                pSound = *(u8**)(q + 0x58);
                soundId =
                    pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
                ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                    pArchive, soundId, &info);
                s32 v = info.playerPriority;
                if (best > v) {
                    best = v;
                    bestIndex = k;
                }
                q += 4;
            }
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, id, &info);
            if (best > info.playerPriority) {
                pHandle = p + 0x58 + bestIndex * 4;
            } else {
                pHandle = NULL;
            }
        }
        if (pHandle != NULL) {
            ((UnkVtbl*)p)->v45(pHandle, id, a);
            return pHandle;
        }
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" nw4r::snd::SoundHandle* fn_8021C6B8(TRPSndObject<4>* pObj,
                                               u32 id, u32 a) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    nw4r::snd::SoundHandle* pHandle = NULL;
    if (!pObj->BOOL_0x7C) {
        pHandle = fn_8021ED54FindById(pObj, id);
    }
    if (pHandle == NULL) {
        pHandle = fn_8021ED54FindFree(pObj);
    }
    if (pHandle == NULL) {
        pHandle = fn_8021ED54FindLowestPriority(pObj, id);
    }
    if (pHandle != NULL) {
        pObj->startSoundWithRemotePlayer(pHandle, id, a);
        return pHandle;
    }
    return NULL;
}



/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" nw4r::snd::SoundHandle* fn_8021FE34(TRPSndObject<4>* pObj,
                                               u32 id, u32 a) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    nw4r::snd::SoundHandle* pHandle = NULL;
    if (!pObj->BOOL_0x7C) {
        pHandle = fn_8021ED54FindById(pObj, id);
    }
    if (pHandle == NULL) {
        pHandle = fn_8021ED54FindFree(pObj);
    }
    if (pHandle == NULL) {
        pHandle = fn_8021ED54FindLowestPriority(pObj, id);
    }
    if (pHandle != NULL) {
        pObj->startSoundWithRemotePlayer(pHandle, id, a);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
// TODO(fork): 99.24% registers: p/a/b/id land in r28/r29/r30/r31 where retail has
// r29/r30/r31/r28.
extern "C" u8* fn_80220034(TRPSndObject<4>* pObj, const char* pLabel, u32 a, u32 b) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(
        pLabel);
    if ((u32)(id + 0x10000) != 0xFFFF) {
        nw4r::snd::SoundHandle* pHandle = NULL;
        if (!pObj->BOOL_0x7C) {
            pHandle = fn_8021ED54FindById(pObj, id);
        }
        if (pHandle == NULL) {
            pHandle = fn_8021ED54FindFree(pObj);
        }
        if (pHandle == NULL) {
            pHandle = fn_8021ED54FindLowestPriority(pObj, id);
        }
        if (pHandle != NULL) {
            pObj->startSoundWithRemotePlayer(pHandle, id, a, b);
            return (u8*)pHandle;
        }
    }
    return NULL;
}
/**
 * @brief Finds the handle slot holding a sound id
 */
static inline nw4r::snd::SoundHandle*
fn_8022025CFindById(TRPSndObject<4>* pObj, u32 id) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        if (pObj->mSoundHandles[i].IsAttachedSound() &&
            pObj->mSoundHandles[i].GetId() == id) {
            return &pObj->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the first free handle slot
 */
static inline nw4r::snd::SoundHandle* fn_8022025CFindFree(
    TRPSndObject<4>* pObj) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        if (!pObj->mSoundHandles[i].IsAttachedSound()) {
            return &pObj->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the handle with the lowest player priority
 */
static inline nw4r::snd::SoundHandle*
fn_8022025CFindLowestPriority(TRPSndObject<4>* pObj, u32 id) {
    nw4r::snd::SoundArchive::SoundInfo info;
    s32 minPriority;
    s32 minIndex;
    s32 i;
    const nw4r::snd::SoundArchive* pArchive =
        &RPSndUtility::getPlayer()->GetSoundArchive();
    u32 soundId = pObj->mSoundHandles[0].GetId();
    pArchive->ReadSoundInfo(soundId, &info);
    minPriority = info.playerPriority;
    minIndex = 0;
    for (i = 1; i < pObj->mHandleCount; i++) {
        soundId = pObj->mSoundHandles[i].GetId();
        pArchive->ReadSoundInfo(soundId, &info);
        if (minPriority > info.playerPriority) {
            minPriority = info.playerPriority;
            minIndex = i;
        }
    }
    pArchive->ReadSoundInfo(id, &info);
    if (minPriority > info.playerPriority) {
        return &pObj->mSoundHandles[minIndex];
    }
    return NULL;
}

/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" nw4r::snd::SoundHandle* fn_8022025C(TRPSndObject<4>* pObj,
                                               u32 id, u32 a, u32 b) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    nw4r::snd::SoundHandle* pHandle = NULL;
    if (!pObj->BOOL_0x7C) {
        pHandle = fn_8022025CFindById(pObj, id);
    }
    if (pHandle == NULL) {
        pHandle = fn_8022025CFindFree(pObj);
    }
    if (pHandle == NULL) {
        pHandle = fn_8022025CFindLowestPriority(pObj, id);
    }
    if (pHandle != NULL) {
        pObj->startSoundWithRemotePlayer(pHandle, id, a, b);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Finds the handle slot holding a sound id
 */
static inline nw4r::snd::SoundHandle*
fn_80220464FindById(TRPSndObject<4>* pObj, u32 id) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        if (pObj->mSoundHandles[i].IsAttachedSound() &&
            pObj->mSoundHandles[i].GetId() == id) {
            return &pObj->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the first free handle slot
 */
static inline nw4r::snd::SoundHandle* fn_80220464FindFree(
    TRPSndObject<4>* pObj) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        if (!pObj->mSoundHandles[i].IsAttachedSound()) {
            return &pObj->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the handle with the lowest player priority
 */
static inline nw4r::snd::SoundHandle*
fn_80220464FindLowestPriority(TRPSndObject<4>* pObj, u32 id) {
    nw4r::snd::SoundArchive::SoundInfo info;
    s32 minPriority;
    s32 minIndex;
    s32 i;
    const nw4r::snd::SoundArchive* pArchive =
        &RPSndUtility::getPlayer()->GetSoundArchive();
    u32 soundId = pObj->mSoundHandles[0].GetId();
    pArchive->ReadSoundInfo(soundId, &info);
    minPriority = info.playerPriority;
    minIndex = 0;
    for (i = 1; i < pObj->mHandleCount; i++) {
        soundId = pObj->mSoundHandles[i].GetId();
        pArchive->ReadSoundInfo(soundId, &info);
        if (minPriority > info.playerPriority) {
            minPriority = info.playerPriority;
            minIndex = i;
        }
    }
    pArchive->ReadSoundInfo(id, &info);
    if (minPriority > info.playerPriority) {
        return &pObj->mSoundHandles[minIndex];
    }
    return NULL;
}

/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" nw4r::snd::SoundHandle* fn_80220464(TRPSndObject<4>* pObj,
                                               u32 id, u32 a, u32 b) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    nw4r::snd::SoundHandle* pHandle = NULL;
    if (!pObj->BOOL_0x7C) {
        pHandle = fn_80220464FindById(pObj, id);
    }
    if (pHandle == NULL) {
        pHandle = fn_80220464FindFree(pObj);
    }
    if (pHandle == NULL) {
        pHandle = fn_80220464FindLowestPriority(pObj, id);
    }
    if (pHandle != NULL) {
        pObj->startSoundWithRemotePlayer(pHandle, id, a, b);
        return pHandle;
    }
    return NULL;
}

/**
 * @brief Destructor of the handle base subobject
 */
extern "C" void* fn_8021DFE4(void* p, int flag) {
    if (p != NULL) {
        *(u8**)((u8*)p + 0x78) = lbl_803C3E14;
        *(u8**)((u8*)p + 0x10) = lbl_803C3E14 + 0x8;
        *(u8**)((u8*)p + 0x4C) = lbl_803C3E14 + 0x2C;
        for (u32 i = 0;
             i < *(u32*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0x30);
             i++) {
            StopAllSound__Q34nw4r3snd11SoundPlayerFi(
                GetSoundPlayer__Q34nw4r3snd18SoundArchivePlayerFUl(
                    spSoundArchivePlayer__12RPSndUtility, i),
                0);
        }
        if (p != NULL) {
            if ((u8*)p + 0x4C != NULL) {
                *(u32*)((u8*)p + 0x50) = 0;
                *(u32*)((u8*)p + 0x54) = 0;
                __destroy_arr((u8*)p + 0x58,
                              (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 8);
            }
            if ((u8*)p + 0x10 != NULL) {
                *(u8**)((u8*)p + 0x10) = __vt__19RPSndAudioActorBase;
                List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                    sActorList__19RPSndAudioActorBase, (u8*)p + 0x10);
                __dt__Q23EGG8DisposerFv((u8*)p + 0x10, 0);
            }
        }
        if (flag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}

/**
 * @brief Destructor of the sound object
 */
extern "C" void* fn_802207F0(void* p, int flag) {
    if (p != NULL) {
        if (p != NULL) {
        *(u8**)((u8*)p + 0x78) = lbl_803C3E14;
        *(u8**)((u8*)p + 0x10) = lbl_803C3E14 + 0x8;
        *(u8**)((u8*)p + 0x4C) = lbl_803C3E14 + 0x2C;
        for (u32 i = 0;
             i < *(u32*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0x30);
             i++) {
            StopAllSound__Q34nw4r3snd11SoundPlayerFi(
                GetSoundPlayer__Q34nw4r3snd18SoundArchivePlayerFUl(
                    spSoundArchivePlayer__12RPSndUtility, i),
                0);
        }
        if (p != NULL) {
            if ((u8*)p + 0x4C != NULL) {
                *(u32*)((u8*)p + 0x50) = 0;
                *(u32*)((u8*)p + 0x54) = 0;
                __destroy_arr((u8*)p + 0x58,
                              (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 8);
            }
            if ((u8*)p + 0x10 != NULL) {
                *(u8**)((u8*)p + 0x10) = __vt__19RPSndAudioActorBase;
                List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                    sActorList__19RPSndAudioActorBase, (u8*)p + 0x10);
                __dt__Q23EGG8DisposerFv((u8*)p + 0x10, 0);
            }
        }
        if (flag > 0) {
            ::operator delete(p);
        }
        }
    }
    return p;
}


struct RPTnsSndCurveVals {
    f32 v[14];
};

struct RPTnsSndVecView {
    char unk0[0xC];
    nw4r::math::VEC3 mVecs[4];
};

struct RPTnsSndVec3Words {
    u32 w[3];
};

extern f32 lbl_804A4770[3];
extern u8 lbl_803C4008[];
extern RPTnsSndCurveVals lbl_8038B228[3];
extern "C" void fn_80222764(void* p);
extern "C" void fn_801BE098(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::MTX33* pRot);
extern "C" void* fn_80249908(void* p);
extern "C" void* fn_801FFE98(void* p);

// TODO(fork): 77.69% scheduling: base construction adds a null check and the curve-field stores interleave differently.
/**
 * @brief Constructs a tennis scene sound object
 */
extern "C" RPTnsSndObject* fn_8021DB80(RPTnsSndObject* pObj, s32 index) {
    new (pObj) RP_DEBUG_STUB_2();
    *(void**)pObj = lbl_803C4008;
    pObj->mUnk2C = 0;
    pObj->mUnk30 = 0;
    pObj->mUnk34 = 0;

    pObj->mpSndObject = new Unk803C3D38();

    pObj->mpUnk08 = NULL;
    pObj->mpUnk0C = NULL;
    pObj->mpUnk10 = NULL;
    pObj->mpUnk14 = NULL;
    pObj->mpUnk38 = NULL;
    pObj->mUnk40 = index;

    pObj->mUnk84 = lbl_8038B228[1].v[0];
    pObj->mUnk88 = lbl_8038B228[1].v[1];
    pObj->mUnk8C = lbl_8038B228[1].v[2];
    pObj->mUnk90 = lbl_8038B228[1].v[3];
    pObj->mUnk94 = lbl_8038B228[1].v[4];
    pObj->mUnk98 = lbl_8038B228[1].v[5];
    pObj->mUnk9C = lbl_8038B228[1].v[6];
    pObj->mUnkA0 = lbl_8038B228[1].v[7];
    pObj->mUnkA4 = lbl_8038B228[1].v[8];
    pObj->mUnkA8 = lbl_8038B228[1].v[9];
    pObj->mUnkAC = lbl_8038B228[1].v[10];
    pObj->mUnkB0 = lbl_8038B228[1].v[11];
    pObj->mUnkB4 = lbl_8038B228[1].v[12];
    pObj->mUnkB8 = lbl_8038B228[1].v[13];

    pObj->mVecs[0].x = lbl_804A4770[0];
    pObj->mVecs[0].y = lbl_804A4770[1];
    pObj->mVecs[0].z = lbl_804A4770[2];
    *(UnkRow*)&pObj->mVecs[1] = *(UnkRow*)&lbl_804A47AC.m[0][0];
    *(UnkRow*)&pObj->mVecs[2] = *(UnkRow*)&lbl_804A47AC.m[1][0];
    *(UnkRow*)&pObj->mVecs[3] = *(UnkRow*)&lbl_804A47AC.m[2][0];

    pObj->mpUnkC4 = new RPTnsSndEntryList();

    pObj->mpShadowTexture = new RPGrpShadowTexture(0x80, 1, 0x80);
    pObj->mpShadowTexture->InitList();
    pObj->mpShadowTexture->SHORT_0x70 |= 2;
    pObj->mpShadowTexture->VEC_0x78.x = lbl_804A6018[0];
    pObj->mpShadowTexture->VEC_0x78.y = lbl_804A6018[1];
    pObj->mpShadowTexture->VEC_0x78.z = lbl_804A6018[2];
    RPGrpModelManager::GetCurrent()
        ->GetModelScene(0)
        ->mpDrawPathManager->GetDrawPathShadowTexture()
        ->SetTexture((u8)index, pObj->mpShadowTexture);

    pObj->mUnk2C = 0;
    pObj->mUnk30 = 0;
    pObj->mUnk34 = 0;
    pObj->mpRecord1 = NULL;
    pObj->mpRecord2 = NULL;

    void* p1 = ::operator new(0x5C);
    if (p1 != NULL) {
        p1 = fn_80249908(p1);
    }
    pObj->mpUnk1C = p1;

    void* p2 = ::operator new(0x14);
    if (p2 != NULL) {
        p2 = fn_801FFE98(p2);
    }
    pObj->mpUnk20 = p2;

    const char* pNames[6] = {
        "Tns_ply_good_blue",
        "Tns_ply_good_red",
        "Tns_ply_good_green",
        "Tns_ply_good_yellow",
        "Tns_ply_good_cpu",
        "Tns_ply_miss01",
    };
    for (s32 i = 5; i >= 0; i--) {
        pObj->mppEffects[i * 2] = new RPSysEffect(pNames[i], 1, 0);
        pObj->mppEffects[i * 2 + 1] = new RPSysEffect(pNames[i], 2, 0);
    }

    return pObj;
}

// TODO(fork): 96.14% registers: stack frame is 0x120 vs 0x110 and the local/register colouring differs.
/**
 * @brief Updates the tennis sound object and its effects
 */
extern "C" void fn_8021CC18(RPTnsSndObject* pObj) {
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX33 rot;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 scaleVec;

    ((UnkVirt*)pObj->mpUnk10)->v3();
    fn_80222764(pObj->mpUnk14);
    ((UnkVirt*)pObj->mpUnk0C)->v2();

    MirrorVec(pObj, pObj->mVecs[0], pObj->mpUnk0C->mVecs[0]);
    MirrorVec(pObj, pObj->mVecs[1], pObj->mpUnk0C->mVecs[2]);
    MirrorVec(pObj, pObj->mVecs[2], pObj->mpUnk0C->mVecs[3]);
    MirrorVec(pObj, pObj->mVecs[3], pObj->mpUnk0C->mVecs[4]);

    pObj->mVec74.x = pObj->mVecs[0].x - 5.0f * pObj->mVecs[2].x;
    pObj->mVec74.y =
        (pObj->mVecs[0].y + 5.0f) - 5.0f * pObj->mVecs[2].y;
    pObj->mVec74.z = pObj->mVecs[0].z - 5.0f * pObj->mVecs[2].z;

    RPTnsSndVecView* pView = (RPTnsSndVecView*)pObj->mpUnk08;
    pView->mVecs[0].x = pObj->mVec74.x;
    pView->mVecs[0].y = pObj->mVec74.y;
    pView->mVecs[0].z = pObj->mVec74.z;
    *(RPTnsSndVec3Words*)&pView->mVecs[1] =
        *(const RPTnsSndVec3Words*)&pObj->mVecs[1];
    *(RPTnsSndVec3Words*)&pView->mVecs[2] =
        *(const RPTnsSndVec3Words*)&pObj->mVecs[2];
    *(RPTnsSndVec3Words*)&pView->mVecs[3] =
        *(const RPTnsSndVec3Words*)&pObj->mVecs[3];
    ((UnkVirt*)pObj->mpUnk08)->v2();

    pObj->mpSndObject->set3DPosition(pObj->mVecs[0]);

    for (s32 j = 1; j >= 0; j--) {
        Unk803C4658* pNode = ((RPTnsSndMgr*)lbl_804BF768)->mpUnk14;
        Unk803C42D0** ppCamera = &pNode->mpUnk18;
        Unk803C42A8* pActor = ppCamera[j]->mpCurrent;

        rot = lbl_804A47AC;
        if (pActor->mRot.m[0][0] < 0.0f) {
            rot.m[0][0] = -1.0f;
            rot.m[2][2] = -1.0f;
        }

        nw4r::math::VEC3Add(&pos, &pObj->mVecs[0],
                            (const nw4r::math::VEC3*)lbl_804A6024);
        fn_801BE098(&mtx, &pos, &rot);

        nw4r::math::VEC3Sub(&diff, &pActor->mPos, &pObj->mVecs[0]);
        f32 dist = diff.x * pActor->mRot.m[2][0] +
                   diff.y * pActor->mRot.m[2][1] +
                   diff.z * pActor->mRot.m[2][2];

        u32 mirror = 0;
        if (((RPTnsSndMgr*)lbl_804BF768)
                ->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] &
            1) {
            mirror = 1;
        }
        if (pActor->mRot.m[0][0] < 0.0f) {
            mirror ^= 1;
        }
        f32 factor = mirror != 0 ? 0.03f : 0.04f;

        f32 angle = (f32)tan(0.024543693f *
                             (0.7111111f * (0.5f * pActor->mUnk38)));
        f32 scale = dist * factor * angle;

        scaleVec.x = scale;
        scaleVec.y = scale;
        scaleVec.z = scale;

        for (s32 i = 5; i >= 0; i--) {
            pObj->mppEffects[i * 2 + j]->setLocalScale(scaleVec);
            pObj->mppEffects[i * 2 + j]->setMtx(mtx);
            pObj->mppEffects[i * 2 + j]->update();
        }
    }
}
