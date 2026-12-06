#include <types.h>

#include <egg/gfxe.h>
#include <nw4r/math.h>

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelRecord.h>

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
extern f32 lbl_804A6018[3];
extern f32 lbl_804A6024[3];
extern const f32 lbl_804C2560;
extern const f32 lbl_804C2564;
extern const f32 lbl_804C2568;
/**
 * @brief Trivial 3D vector for the shadow quad
 * @details nw4r::math::VEC3 has a user-defined default constructor, which the
 * retail build does not call here
 */
struct ShadowVEC3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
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
    return *(u8**)(p + 0xC) + 0x14;
}

/**
 * @brief Returns the sound handle at offset 0x14
 */
extern "C" u8* fn_8021CB54(u8* p) {
    return *(u8**)(p + 0xC) + 0x8;
}

/**
 * @brief Returns a float member
 */
extern "C" f32 fn_8021E6B8(u8* p) {
    return *(f32*)(p + 0x44);
}

/**
 * @brief Forwards a fade to the volume helper
 */
extern "C" void fn_8021E6C0(u8* p, f32 value, u32 frames) {
    moveValue__17RPSndMoveValueF32FfUl((RPSndMoveValueF32*)(p + 0x30), value,
                                       frames);
}

/**
 * @brief Updates an object through its manager
 */
extern "C" void fn_8021DB78(u8* p) {
    fn_80249740(*(void**)(p + 0x1C));
}

/**
 * @brief Calls a function pointer stored on a member object
 */
extern "C" void fn_8022072C(u8* p) {
    ((UnkVtbl*)p)->v50();
}
/**
 * @brief Calls a virtual function unless a flag is set
 */
extern "C" void fn_8021CBF4(u8* p) {
    if ((*(u32*)(p + 0xC0) & 0x8) == 0) {
        ((UnkVirt*)*(void**)(p + 0x8))->v5();
    }
}

/**
 * @brief Returns an entry of a global table
 */
extern "C" u32 fn_8021CA74(u8* p) {
    u32 index = *(u32*)(p + 0x40);
    u8* pTable = *(u8**)(lbl_804BF768 + 0x18);
    return *(u32*)(pTable + ((index ^ 3) << 2) + 4);
}

/**
 * @brief Returns an entry of a global table
 */
extern "C" u32 fn_8021CA94(u8* p) {
    u32 index = *(u32*)(p + 0x40);
    u8* pTable = *(u8**)(lbl_804BF768 + 0x18);
    return *(u32*)(pTable + ((index ^ 1) << 2) + 4);
}

/**
 * @brief Returns an entry of a global table
 */
extern "C" u32 fn_8021CAB4(u8* p) {
    u32 index = *(u32*)(p + 0x40);
    u8* pTable = *(u8**)(lbl_804BF768 + 0x18);
    return *(u32*)(pTable + ((index ^ 2) << 2) + 4);
}


/**
 * @brief Returns a masked entry of a global table
 */
extern "C" u32 fn_8021CAD4(u8* p) {
    u32 index = *(u32*)(p + 0x40);
    u8* pEntry = *(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x1A0) + index * 4;
    return *(u32*)(pEntry + 0x18) & 2;
}

/**
 * @brief Returns a masked entry of a global table
 */
extern "C" u32 fn_8021CAF8(u8* p) {
    u32 index = *(u32*)(p + 0x40);
    u8* pEntry = *(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x1A0) + index * 4;
    return *(u32*)(pEntry + 0x18) & 1;
}

/**
 * @brief Returns the XOR of a table entry and a global flag
 */
extern "C" u32 fn_8021CB1C(u8* p) {
    u32 index = *(u32*)(p + 0x40);
    u8* pBase = *(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x1A0);
    return *(u32*)(pBase + 0x14) ^ (*(u32*)(pBase + index * 4 + 0x18) & 1);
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
    s32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if ((u32)(id + 0x10000) == 0xFFFF) {
        return NULL;
    }
    return GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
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
    for (int i = 0; i < 4; i++) {
        SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(
            *(void**)(p + i * 4), pPos);
    }
}

/**
 * @brief Copies or mirrors a position vector
 */
extern "C" void fn_8021D26C(u8* p, f32* pOut, const f32* pIn) {
    u32 index = *(u32*)(p + 0x40);
    u8* pEntry =
        *(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x1A0) + index * 4;
    if (*(u32*)(pEntry + 0x18) & 1) {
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
    ((UnkVirt*)*(void**)(p + 0x10))->v3();
    fn_802228D4(*(void**)(p + 0x14));
    ((UnkVirt*)*(void**)(p + 0xC))->v2();
    ((UnkVirt*)*(void**)(p + 0x8))->v2();
}

/**
 * @brief Stops the sound actors
 */
extern "C" void fn_8021D194(u8* p) {
    ((UnkVirt*)*(void**)(p + 0x10))->v4();
    ((UnkVirt*)*(void**)(p + 0xC))->v3();
    fn_8022281C(*(void**)(p + 0x14));
    ((UnkVirt*)*(void**)(p + 0x8))->v3();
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
    u8* pHandle = p;
    for (int i = 0; i < *(int*)(p + 0x50); i++) {
        u8* pSound = *(u8**)(pHandle + 0x58);
        if (pSound != NULL) {
            if (pSound != NULL) {
                ((UnkVirtArg*)pSound)->v4((void*)x);
            }
        }
        pHandle += 4;
    }
}


/**
 * @brief Updates one sound actor
 */
extern "C" void fn_8021C9D4(u8* p, void* arg) {
    fn_802224DC(*(void**)(p + 0x14));
    ((UnkVirt*)*(void**)(p + 0xC))->v11();
    u8* pObj = fn_80221D74(*(void**)(p + 0x14));
    if (pObj != NULL) {
        ((UnkVirtArg*)*(void**)(p + 0x10))->v8(pObj);
        *(u32*)(pObj + 0x1EC) = (u32)arg;
    }
    ((UnkVirtArg*)*(void**)(p + 0x8))->v7(arg);
}


/**
 * @brief Mirrors the sound actor positions
 */
extern "C" void fn_8021D44C(u8* p) {
    fn_80220BB0(*(void**)(lbl_804BF768 + 0x18), *(u32*)(p + 0x40), 5);
    ((UnkVirt*)*(void**)(p + 0xC))->v5();

#define MIRROR_VEC(dst, off)                                                  \
    do {                                                                      \
        u8* pEntry = *(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x1A0) +          \
                     *(u32*)(p + 0x40) * 4;                                    \
        u8* pSrc = *(u8**)(p + 0xC);                                           \
        if (*(u32*)(pEntry + 0x18) & 1) {                                      \
            *(f32*)(p + dst) = -*(f32*)(pSrc + off);                           \
            *(f32*)(p + dst + 4) = *(f32*)(pSrc + off + 4);                    \
            *(f32*)(p + dst + 8) = -*(f32*)(pSrc + off + 8);                   \
        } else {                                                              \
            *(f32*)(p + dst) = *(f32*)(pSrc + off);                            \
            *(f32*)(p + dst + 4) = *(f32*)(pSrc + off + 4);                    \
            *(f32*)(p + dst + 8) = *(f32*)(pSrc + off + 8);                    \
        }                                                                     \
    } while (0)

    MIRROR_VEC(0x44, 0x8);
    MIRROR_VEC(0x50, 0x20);
    MIRROR_VEC(0x5C, 0x2C);
    MIRROR_VEC(0x68, 0x38);

#undef MIRROR_VEC

    *(u32*)(p + 0xBC) = 0;
}


#define MIRROR_VEC2(dst, off)                                                 \
    do {                                                                      \
        u8* pEntry = *(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x1A0) +          \
                     *(u32*)(p + 0x40) * 4;                                    \
        u8* pSrc = *(u8**)(p + 0xC);                                           \
        if (*(u32*)(pEntry + 0x18) & 1) {                                      \
            *(f32*)(p + dst) = -*(f32*)(pSrc + off);                           \
            *(f32*)(p + dst + 4) = *(f32*)(pSrc + off + 4);                    \
            *(f32*)(p + dst + 8) = -*(f32*)(pSrc + off + 8);                   \
        } else {                                                              \
            *(f32*)(p + dst) = *(f32*)(pSrc + off);                            \
            *(f32*)(p + dst + 4) = *(f32*)(pSrc + off + 4);                    \
            *(f32*)(p + dst + 8) = *(f32*)(pSrc + off + 8);                    \
        }                                                                     \
    } while (0)

/**
 * @brief Resets and mirrors the sound actor positions
 */
extern "C" void fn_8021D8AC(u8* p) {
    *(u32*)(p + 0x80) = 2;
    *(u32*)(p + 0x3C) = 1;
    *(u32*)(p + 0xBC) = 0;
    u8* q = *(u8**)(p + 0xC4);
    *(u32*)(q + 0x8) = *(u32*)q;
    u32 v = *(u32*)q;
    *(u32*)(q + 0xC) = v;
    *(u32*)(q + 0x10) = v;
    *(u32*)(p + 0xC8) = 0;
    *(u32*)(p + 0xCC) = 0;
    ((UnkVirt*)*(void**)(p + 0xC))->v5();
    MIRROR_VEC2(0x44, 0x8);
    MIRROR_VEC2(0x50, 0x20);
    MIRROR_VEC2(0x5C, 0x2C);
    MIRROR_VEC2(0x68, 0x38);
    *(u32*)(p + 0xC0) = 1;
    fn_8021BB1C(p, lbl_804C2544);
}

#undef MIRROR_VEC2


/**
 * @brief Starts a sound with remote parameters
 */
extern "C" void fn_8021C8B8(u8* p, u32* pFlag, u32 soundId, u32 index) {
    u32 flag = *pFlag;
    if (flag != 0) {
        if (flag != 0) {
            ((UnkVirtArg*)(void*)flag)->v4(NULL);
        }
    }
    detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        *(void**)(p + index * 4), pFlag, soundId, NULL, NULL, NULL);
    void* pMgr = spInstance__13RPSndAudioMgr;
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        pMgr,
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        soundId);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pFlag, *(u32*)(p + 0x80), fA, fC, fB);
    }
}


/**
 * @brief Prepares a sound with remote parameters
 */
extern "C" void fn_8021E4B4(u8* p, u32* pFlag, u32 soundId, u32 index) {
    u32 flag = *pFlag;
    if (flag != 0) {
        if (flag != 0) {
            ((UnkVirtArg*)(void*)flag)->v4(NULL);
        }
    }
    detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        *(void**)(p + index * 4), pFlag, soundId, NULL, NULL, NULL);
    void* pMgr = spInstance__13RPSndAudioMgr;
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        pMgr,
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        soundId);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pFlag, *(u32*)(p + 0x80), fA, fC, fB);
    }
}

/**
 * @brief Starts a sound with remote parameters
 */
extern "C" void fn_8021E3A4(u8* p, void* pFlag, u32 a, u32 b, u32 index) {
    u32 flag = *(u32*)pFlag;
    if (flag != 0) {
        if (flag != 0) {
            ((UnkVirtArg*)(void*)flag)->v4(NULL);
        }
    }
    detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        *(void**)(p + index * 4), pFlag, a, NULL, NULL, NULL);
    void* pMgr = spInstance__13RPSndAudioMgr;
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        pMgr,
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        a);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pFlag, b, fA, fC, fB);
    }
}

/**
 * @brief Holds a sound with remote parameters
 */
extern "C" void fn_8021E2BC(u8* p, void* pFlag, u32 a, u32 b, u32 index) {
    detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        *(void**)(p + index * 4), pFlag, a, NULL, NULL, NULL);
    void* pMgr = spInstance__13RPSndAudioMgr;
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        pMgr,
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        a);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pFlag, b, fA, fC, fB);
    }
}

/**
 * @brief Holds a sound with remote parameters
 */
extern "C" void fn_8021E5D0(u8* p, void* pFlag, u32 a, u32 index) {
    detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        *(void**)(p + index * 4), pFlag, a, NULL, NULL, NULL);
    void* pMgr = spInstance__13RPSndAudioMgr;
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        pMgr,
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        a);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pFlag, *(u32*)(p + 0x80), fA, fC, fB);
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
    if (index >= (s32) * (u32*)(p + 0x50)) {
        system_halt((char*)lbl_803C4070, 0xAC, (char*)lbl_803C405C);
    }
    u8* pHandle;
    if (index < (s32) * (u32*)(p + 0x50)) {
        pHandle = p + 0x58 + index * 4;
    } else {
        pHandle = NULL;
    }
    if (pHandle != NULL) {
        ((UnkVtbl*)p)->v46(pHandle, a, b);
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
    u32 id = (u32)ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    u8* pHandle;
    do {
        if ((u32)(id + 0x10000) == 0xFFFF) {
            break;
        }
        if (index >= (s32) * (u32*)(p + 0x50)) {
            system_halt((char*)lbl_803C4070, 0xAC, (char*)lbl_803C405C);
        }
        if (index < (s32) * (u32*)(p + 0x50)) {
            pHandle = p + 0x58 + index * 4;
        } else {
            pHandle = NULL;
        }
        if (pHandle != NULL) {
            ((UnkVtbl*)p)->v46(pHandle, id, b);
            return pHandle;
        }
    } while (0);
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
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)((u8*)spInstance__13RPSndAudioMgr + 0x69C));
    if (index >= (s32) * (u32*)(p + 0x50)) {
        system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
    }
    u8* pHandle;
    if (index < (s32) * (u32*)(p + 0x50)) {
        pHandle = p + 0x58 + index * 4;
        if (*(void**)(p + 0x58 + index * 4) != NULL) {
            if (*(void**)(p + 0x58 + index * 4) != NULL) {
                ((UnkVirtArg*)*(void**)(p + 0x58 + index * 4))->v4(NULL);
            }
        }
    } else {
        pHandle = NULL;
    }
    if (pHandle != NULL) {
        ((UnkVtbl*)p)->v45(pHandle, a, b);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Stops every held sound with a matching id
 */
extern "C" void fn_8021E750(u8* p, const char* pLabel, u32 arg) {
    u32 id = (u32)ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if ((u32)(id + 0x10000) == 0xFFFF) {
        return;
    }
    u8* pHandle = p;
    for (int i = 0; i < *(int*)(p + 0x50); i++) {
        u8* pSound = *(u8**)(pHandle + 0x58);
        if (pSound != NULL) {
            if (id == (pSound != NULL ? *(s32*)(pSound + 0x78) : -1)) {
                if (pSound != NULL) {
                    ((UnkVirtArg*)pSound)->v4((void*)arg);
                }
            }
        }
        pHandle += 4;
    }
}


/**
 * @brief Finds a sound handle by id, or an empty slot
 */
extern "C" u8* fn_8021F434(u8* p, u32 id, u32 a) {
    u8* pHandle = NULL;
    u32 a2 = a;
    u32 id2 = id;
    u8* q = p;
    u32 count = *(u32*)(p + 0x50);
    for (u32 i = 0; i < count; i++) {
        u8* pSound = *(u8**)(q + 0x58);
        if (pSound != NULL &&
            id2 == (pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF)) {
            pHandle = p + 0x58 + i * 4;
            break;
        }
        q += 4;
    }
    if (pHandle == NULL) {
        if (*(u8*)(p + 0x20) != 0) {
            return NULL;
        }
        u8* q2 = p;
        for (int j = 0; j < *(int*)(p + 0x50); j++) {
            if (*(void**)(q2 + 0x58) == NULL) {
                pHandle = p + 0x58 + j * 4;
                break;
            }
            q2 += 4;
        }
    }
    if (pHandle != NULL) {
        (*(void (**)(u8*, u8*, u32))((u8*)*(void**)(p + 0x78) + 0xC0))(
            p, pHandle, a2);
        return pHandle;
    }
    return NULL;
}


#define MIRROR_VEC3(dst, off)                                                 \
    do {                                                                      \
        u8* pEntry = *(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x1A0) +          \
                     *(u32*)(p + 0x40) * 4;                                    \
        u8* pSrc = *(u8**)(p + 0xC);                                           \
        if (*(u32*)(pEntry + 0x18) & 1) {                                      \
            *(f32*)(p + dst) = -*(f32*)(pSrc + off);                           \
            *(f32*)(p + dst + 4) = *(f32*)(pSrc + off + 4);                    \
            *(f32*)(p + dst + 8) = -*(f32*)(pSrc + off + 8);                   \
        } else {                                                              \
            *(f32*)(p + dst) = *(f32*)(pSrc + off);                            \
            *(f32*)(p + dst + 4) = *(f32*)(pSrc + off + 4);                    \
            *(f32*)(p + dst + 8) = *(f32*)(pSrc + off + 8);                    \
        }                                                                     \
    } while (0)

/**
 * @brief Updates the sound actor state
 */
extern "C" void fn_8021D634(u8* p) {
    u8* q = *(u8**)(p + 0xC4);
    *(u32*)(q + 0x8) = *(u32*)q;
    u32 v = *(u32*)q;
    *(u32*)(q + 0xC) = v;
    *(u32*)(q + 0x10) = v;
    *(u32*)(p + 0xC8) = 0;
    *(u32*)(p + 0xCC) = 0;
    ((UnkVirt*)*(void**)(p + 0xC))->v5();
    MIRROR_VEC3(0x44, 0x8);
    MIRROR_VEC3(0x50, 0x20);
    MIRROR_VEC3(0x5C, 0x2C);
    MIRROR_VEC3(0x68, 0x38);
    ((UnkVirt*)*(void**)(p + 0x10))->v2();
    if (fn_80216D98(
            *(void**)(*(u8**)(lbl_804BF768 + 0x24) + 0x1A0),
            *(u32*)(p + 0x40)) != 0) {
        *(u32*)(p + 0xBC) = 1;
    } else {
        *(u32*)(p + 0xBC) = 2;
    }
    int i = 5;
    u8* q2 = p + 0x28;
    for (; i >= 0; i--) {
        ((UnkVirt*)*(void**)(q2 + 0xD0))->v4();
        ((UnkVirt*)*(void**)(q2 + 0xD4))->v4();
        q2 -= 8;
    }
}

#undef MIRROR_VEC3


class VtblE920 {
public:
    u8 pad[0xC4];
    void (*pfn)(u8*, u8*, u32, u32);
};

/**
 * @brief Stops the sound at an index and starts another
 */
extern "C" u8* fn_8021E920(u8* p, u32 a, s32 index, u32 b) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    if (index >= (s32) * (u32*)(p + 0x50)) {
        system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
    }
    u8* pHandle;
    if (index < (s32) * (u32*)(p + 0x50)) {
        pHandle = p + 0x58 + index * 4;
        if (*(void**)(p + 0x58 + index * 4) != NULL) {
            if (*(void**)(p + 0x58 + index * 4) != NULL) {
                ((UnkVirtArg*)*(void**)(p + 0x58 + index * 4))->v4(NULL);
            }
        }
    } else {
        pHandle = NULL;
    }
    if (pHandle != NULL) {
        ((UnkVtbl*)p)->v47(pHandle, a, b);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Stops every held sound with a matching id
 */
extern "C" void fn_8021E800(u8* p, u32 id, u32 arg) {
    u8* q = p;
    for (int i = 0; i < *(int*)(p + 0x50); i++) {
        u8* pSound = *(u8**)(q + 0x58);
        if (pSound != NULL) {
            if (id == (pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF)) {
                if (pSound != NULL) {
                    ((UnkVirtArg*)pSound)->v4((void*)arg);
                }
            }
        }
        q += 4;
    }
}

/**
 * @brief Stops every held sound with a matching id
 */
extern "C" void fn_8021E890(u8* p, u32 id, u32 arg) {
    u8* q = p;
    for (int i = 0; i < *(int*)(p + 0x50); i++) {
        u8* pSound = *(u8**)(q + 0x58);
        if (pSound != NULL) {
            if (id == (pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF)) {
                if (pSound != NULL) {
                    ((UnkVirtArg*)pSound)->v4((void*)arg);
                }
            }
        }
        q += 4;
    }
}


/**
 * @brief Creates the model records
 */
extern "C" void fn_8021DAC4(u8* p, u16 frames, RPGrpModel* pModel1,
                            RPGrpModel* pModel2) {
    RPGrpModelRecord* pRec = new RPGrpModelRecord(frames, pModel1);
    *(RPGrpModelRecord**)(p + 0x24) = pRec;
    pRec->Clear();
    pRec = new RPGrpModelRecord(frames, pModel2);
    *(RPGrpModelRecord**)(p + 0x28) = pRec;
    pRec->Clear();
    (*(RPGrpModel**)(*(u8**)(p + 0x1C) + 0x4))->CreateRecord(frames);
    (*(RPGrpModelRecord**)((u8*)(*(RPGrpModel**)(*(u8**)(p + 0x1C) + 0x4)) +
                           0x38))
        ->Clear();
}


/**
 * @brief Starts a sound by label and index
 */
extern "C" u8* fn_8021EA20(u8* p, const char* pLabel, s32 index, u32 b) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    u32 id = (u32)ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    u8* pHandle;
    do {
        if ((u32)(id + 0x10000) == 0xFFFF) {
            break;
        }
        if (index >= (s32) * (u32*)(p + 0x50)) {
            system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
        }
        if (index < (s32) * (u32*)(p + 0x50)) {
            pHandle = p + 0x58 + index * 4;
            if (*(void**)(p + 0x58 + index * 4) != NULL) {
                if (*(void**)(p + 0x58 + index * 4) != NULL) {
                    ((UnkVirtArg*)*(void**)(p + 0x58 + index * 4))->v4(NULL);
                }
            }
        } else {
            pHandle = NULL;
        }
        if (pHandle != NULL) {
            ((UnkVtbl*)p)->v47(pHandle, id, b);
            return pHandle;
        }
    } while (0);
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
    if (((Unk2066CStartable*)((u8*)pObj + 0x30))->mUnk08() != 0) {
        Unk2066CList* pList = (Unk2066CList*)pObj;
        for (s32 i = 0; i < pList->mCount; i++) {
            if (pList->mpItems[i] != NULL) {
                u8 handle[8];
                __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle(
                    handle, &pList->mpItems[i]);
                f32 volume = pList->mVolume;
                if (*(void**)handle != NULL) {
                    SetTrackVolume__Q44nw4r3snd6detail8SeqSoundFUlf(
                        *(void**)handle, 0xFFFF, volume);
                }
                DetachSound__Q34nw4r3snd14SeqSoundHandleFv(handle);
            }
        }
    }
}

/**
 * @brief Starts a sound by label and index
 */
extern "C" u8* fn_8021F9DC(u8* p, const char* pLabel, s32 index, u32 b) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)((u8*)spInstance__13RPSndAudioMgr + 0x69C));
    u32 id = (u32)ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    u8* pHandle;
    do {
        if ((u32)(id + 0x10000) == 0xFFFF) {
            break;
        }
        if (index >= (s32) * (u32*)(p + 0x50)) {
            system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
        }
        if (index < (s32) * (u32*)(p + 0x50)) {
            pHandle = p + 0x58 + index * 4;
            if (*(void**)(p + 0x58 + index * 4) != NULL) {
                if (*(void**)(p + 0x58 + index * 4) != NULL) {
                    ((UnkVirtArg*)*(void**)(p + 0x58 + index * 4))->v4(NULL);
                }
            }
        } else {
            pHandle = NULL;
        }
        if (pHandle != NULL) {
            ((UnkVtbl*)p)->v45(pHandle, id, b);
            return pHandle;
        }
    } while (0);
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

    scale.x = lbl_804C2560;
    scale.y = lbl_804C2544;
    scale.z = lbl_804C2560;

    u32* pSrc = (u32*)(*(u8**)(p + 0x8) + 0x3C);
    ((u32*)&pos)[0] = pSrc[0];
    ((u32*)&pos)[1] = pSrc[1];
    ((u32*)&pos)[2] = pSrc[2];
    pos.y = lbl_804C2564;

    fn_801BE004((nw4r::math::MTX34*)mtx, *(nw4r::math::VEC3*)&pos, lbl_804A47AC,
                *(nw4r::math::VEC3*)&scale);
    ((EGG::ShadowTexture*)*(void**)(p + 0x18))
        ->DrawQuad(*(nw4r::math::MTX34*)mtx, lbl_804C2540);
}


/**
 * @brief Updates the shadow/volume value of this sound object
 */
extern "C" void fn_8021D2D0(u8* p) {
    if (*(u32*)(p + 0x30) == 1) {
        fn_8021BB1C(p, lbl_804C2544);
        return;
    }
    u8* pMgr = lbl_804BF768;
    if (*(u32*)(*(u8**)(pMgr + 0x14) + 0x20) != 0) {
        fn_8021BB1C(p, lbl_804C2544);
        return;
    }
    u32 index = *(u32*)(p + 0x40);
    int found = 1;
    for (int i = 3; i >= 0; i--) {
        if (i != (int)index) {
            u8* pObj = *(u8**)(*(u8**)(pMgr + 0x18) + i * 4 + 4);
            if (*(u32*)(pObj + 0x30) == 1) {
                found = 0;
                break;
            }
        }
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
        u32 v = (r >> 16) & 0x7FFF;
        f32 t = (f32)(u32)(v - 0x4000) / lbl_804C2584;
        fn_8021BB1C(p, lbl_804C2588 * t + lbl_804C2544);
    } else {
        s32 k = fn_80216BF4(*(u8**)(*(u8**)(pMgr + 0x24) + 0x1A0));
        u8* pObj = *(u8**)(*(u8**)(lbl_804BF768 + 0x18) + k * 4 + 4);
        if (*(u32*)(pObj + 0x30) == 1) {
            u8* pInfo = *(u8**)(pObj + 0x38);
            fn_8021BB1C(p, lbl_804C2550 * *(f32*)(pInfo + 0x1C));
        } else {
            fn_8021BB1C(p, lbl_804C2544);
        }
    }
}


/**
 * @brief Starts a sound by label with the least-played slot fallback
 */
extern "C" u8* fn_8021EB40(u8* p, const char* pLabel, u32 a) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    u32 id = (u32)ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if ((u32)(id + 0x10000) == 0xFFFF) {
        return NULL;
    }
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
        u8 info[0x28];
        void* pArchive =
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility);
        u8* pSound = *(u8**)(p + 0x58);
        u32 soundId =
            pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, soundId, info);
        s32 k;
        s32 bestIndex;
        s32 best;
        u8* q;
        best = *(s32*)(info + 8);
        q = p + 4;
        bestIndex = 0;
        for (k = 1; k < *(s32*)(p + 0x50); k++) {
            pSound = *(u8**)(q + 0x58);
            soundId =
                pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, soundId, info);
            s32 v = *(s32*)(info + 8);
            if (best > v) {
                best = v;
                bestIndex = k;
            }
            q += 4;
        }
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, id, info);
        if (best > *(s32*)(info + 8)) {
            pHandle = p + 0x58 + bestIndex * 4;
        } else {
            pHandle = NULL;
        }
    }
    if (pHandle != NULL) {
        ((UnkVtbl*)p)->v47(pHandle, id, a);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_8021ED54(u8* p, u32 id, u32 a) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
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
        u8 info[0x28];
        void* pArchive =
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility);
        u8* pSound = *(u8**)(p + 0x58);
        u32 soundId =
            pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, soundId, info);
        s32 k;
        s32 bestIndex;
        s32 best;
        u8* q;
        best = *(s32*)(info + 8);
        q = p + 4;
        bestIndex = 0;
        for (k = 1; k < *(s32*)(p + 0x50); k++) {
            pSound = *(u8**)(q + 0x58);
            soundId =
                pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, soundId, info);
            s32 v = *(s32*)(info + 8);
            if (best > v) {
                best = v;
                bestIndex = k;
            }
            q += 4;
        }
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, id, info);
        if (best > *(s32*)(info + 8)) {
            pHandle = p + 0x58 + bestIndex * 4;
        } else {
            pHandle = NULL;
        }
    }
    if (pHandle != NULL) {
        ((UnkVtbl*)p)->v47(pHandle, id, a);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_8021EF48(u8* p, u32 id, u32 a) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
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
        u8 info[0x28];
        void* pArchive =
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility);
        u8* pSound = *(u8**)(p + 0x58);
        u32 soundId =
            pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, soundId, info);
        s32 k;
        s32 bestIndex;
        s32 best;
        u8* q;
        best = *(s32*)(info + 8);
        q = p + 4;
        bestIndex = 0;
        for (k = 1; k < *(s32*)(p + 0x50); k++) {
            pSound = *(u8**)(q + 0x58);
            soundId =
                pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, soundId, info);
            s32 v = *(s32*)(info + 8);
            if (best > v) {
                best = v;
                bestIndex = k;
            }
            q += 4;
        }
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, id, info);
        if (best > *(s32*)(info + 8)) {
            pHandle = p + 0x58 + bestIndex * 4;
        } else {
            pHandle = NULL;
        }
    }
    if (pHandle != NULL) {
        ((UnkVtbl*)p)->v47(pHandle, id, a);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by label with the least-played slot fallback
 */
extern "C" u8* fn_8021F2EC(u8* p, const char* pLabel, u32 a) {
    u32 id = (u32)ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if ((u32)(id + 0x10000) == 0xFFFF) {
        return NULL;
    }
    u8* pHandle;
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
found:
    if (pHandle == NULL) {
        if (*(u8*)(p + 0x20) != 0) {
            return NULL;
        }
        u8* q2 = p;
        for (s32 j = 0; j < count; j++) {
            if (*(void**)(q2 + 0x58) == NULL) {
                pHandle = p + 0x58 + j * 4;
                goto found2;
            }
            q2 += 4;
        }
        pHandle = NULL;
    found2:;
    }
    if (pHandle != NULL) {
        ((UnkVtbl*)p)->v46(pHandle, id, a);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_8021F544(u8* p, u32 id, u32 a) {
    u8* pHandle;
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
found:
    if (pHandle == NULL) {
        if (*(u8*)(p + 0x20) != 0) {
            return NULL;
        }
        u8* q2 = p;
        for (s32 j = 0; j < count; j++) {
            if (*(void**)(q2 + 0x58) == NULL) {
                pHandle = p + 0x58 + j * 4;
                goto found2;
            }
            q2 += 4;
        }
        pHandle = NULL;
    found2:;
    }
    if (pHandle != NULL) {
        (*(void (**)(u8*, u8*, u32))((u8*)*(void**)(p + 0x78) + 0xC0))(
            p, pHandle, a);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by label with the least-played slot fallback
 */
extern "C" u8* fn_8021F654(u8* p, const char* pLabel, u32 a, u32 b) {
    u32 id = (u32)ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if ((u32)(id + 0x10000) == 0xFFFF) {
        return NULL;
    }
    u8* pHandle;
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
found:
    if (pHandle == NULL) {
        if (*(u8*)(p + 0x20) != 0) {
            return NULL;
        }
        u8* q2 = p;
        for (s32 j = 0; j < count; j++) {
            if (*(void**)(q2 + 0x58) == NULL) {
                pHandle = p + 0x58 + j * 4;
                goto found2;
            }
            q2 += 4;
        }
        pHandle = NULL;
    found2:;
    }
    if (pHandle != NULL) {
        (*(void (**)(u8*, u8*, u32, u32, u32))((u8*)*(void**)(p + 0x78) +
                                                0xCC))(p, pHandle, id, a, b);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_8021F7AC(u8* p, u32 id, u32 a, u32 b) {
    u8* pHandle;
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
found:
    if (pHandle == NULL) {
        if (*(u8*)(p + 0x20) != 0) {
            return NULL;
        }
        u8* q2 = p;
        for (s32 j = 0; j < count; j++) {
            if (*(void**)(q2 + 0x58) == NULL) {
                pHandle = p + 0x58 + j * 4;
                goto found2;
            }
            q2 += 4;
        }
        pHandle = NULL;
    found2:;
    }
    if (pHandle != NULL) {
        (*(void (**)(u8*, u8*, u32, u32, u32))((u8*)*(void**)(p + 0x78) +
                                                0xCC))(p, pHandle, id, a, b);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_8021F8C4(u8* p, u32 id, u32 a, u32 b) {
    u8* pHandle;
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
found:
    if (pHandle == NULL) {
        if (*(u8*)(p + 0x20) != 0) {
            return NULL;
        }
        u8* q2 = p;
        for (s32 j = 0; j < count; j++) {
            if (*(void**)(q2 + 0x58) == NULL) {
                pHandle = p + 0x58 + j * 4;
                goto found2;
            }
            q2 += 4;
        }
        pHandle = NULL;
    found2:;
    }
    if (pHandle != NULL) {
        (*(void (**)(u8*, u8*, u32, u32, u32))((u8*)*(void**)(p + 0x78) +
                                                0xCC))(p, pHandle, id, a, b);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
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
    if ((u32)(id + 0x10000) == 0xFFFF) {
        return NULL;
    }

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
        u8 info[0x28];
        void* pArchive =
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility);
        u8* pSound = *(u8**)(p + 0x58);
        u32 soundId =
            pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, soundId, info);
        s32 k;
        s32 bestIndex;
        s32 best;
        u8* q;
        best = *(s32*)(info + 8);
        q = p + 4;
        bestIndex = 0;
        for (k = 1; k < *(s32*)(p + 0x50); k++) {
            pSound = *(u8**)(q + 0x58);
            soundId =
                pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, soundId, info);
            s32 v = *(s32*)(info + 8);
            if (best > v) {
                best = v;
                bestIndex = k;
            }
            q += 4;
        }
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, id, info);
        if (best > *(s32*)(info + 8)) {
            pHandle = p + 0x58 + bestIndex * 4;
        } else {
            pHandle = NULL;
        }
    }
    if (pHandle != NULL) {
        ((UnkVtbl*)p)->v45(pHandle, id, a);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_8021FE34(u8* p, u32 id, u32 a) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)((u8*)spInstance__13RPSndAudioMgr + 0x69C));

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
        u8 info[0x28];
        void* pArchive =
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility);
        u8* pSound = *(u8**)(p + 0x58);
        u32 soundId =
            pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, soundId, info);
        s32 k;
        s32 bestIndex;
        s32 best;
        u8* q;
        best = *(s32*)(info + 8);
        q = p + 4;
        bestIndex = 0;
        for (k = 1; k < *(s32*)(p + 0x50); k++) {
            pSound = *(u8**)(q + 0x58);
            soundId =
                pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, soundId, info);
            s32 v = *(s32*)(info + 8);
            if (best > v) {
                best = v;
                bestIndex = k;
            }
            q += 4;
        }
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, id, info);
        if (best > *(s32*)(info + 8)) {
            pHandle = p + 0x58 + bestIndex * 4;
        } else {
            pHandle = NULL;
        }
    }
    if (pHandle != NULL) {
        ((UnkVtbl*)p)->v45(pHandle, id, a);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_80220034(u8* p, const char* pLabel, u32 a, u32 b) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)((u8*)spInstance__13RPSndAudioMgr + 0x69C));
    u32 id = (u32)ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if ((u32)(id + 0x10000) == 0xFFFF) {
        return NULL;
    }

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
        u8 info[0x28];
        void* pArchive =
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility);
        u8* pSound = *(u8**)(p + 0x58);
        u32 soundId =
            pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, soundId, info);
        s32 k;
        s32 bestIndex;
        s32 best;
        u8* q;
        best = *(s32*)(info + 8);
        q = p + 4;
        bestIndex = 0;
        for (k = 1; k < *(s32*)(p + 0x50); k++) {
            pSound = *(u8**)(q + 0x58);
            soundId =
                pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, soundId, info);
            s32 v = *(s32*)(info + 8);
            if (best > v) {
                best = v;
                bestIndex = k;
            }
            q += 4;
        }
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, id, info);
        if (best > *(s32*)(info + 8)) {
            pHandle = p + 0x58 + bestIndex * 4;
        } else {
            pHandle = NULL;
        }
    }
    if (pHandle != NULL) {
        (*(void (**)(u8*, u8*, u32, u32, u32))((u8*)*(void**)(p + 0x78) +
                                                0xC8))(p, pHandle, id, a, b);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_8022025C(u8* p, u32 id, u32 a, u32 b) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)((u8*)spInstance__13RPSndAudioMgr + 0x69C));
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
        u8 info[0x28];
        void* pArchive =
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility);
        u8* pSound = *(u8**)(p + 0x58);
        u32 soundId =
            pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, soundId, info);
        s32 k;
        s32 bestIndex;
        s32 best;
        u8* q;
        best = *(s32*)(info + 8);
        q = p + 4;
        bestIndex = 0;
        for (k = 1; k < *(s32*)(p + 0x50); k++) {
            pSound = *(u8**)(q + 0x58);
            soundId =
                pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, soundId, info);
            s32 v = *(s32*)(info + 8);
            if (best > v) {
                best = v;
                bestIndex = k;
            }
            q += 4;
        }
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, id, info);
        if (best > *(s32*)(info + 8)) {
            pHandle = p + 0x58 + bestIndex * 4;
        } else {
            pHandle = NULL;
        }
    }
    if (pHandle != NULL) {
        (*(void (**)(u8*, u8*, u32, u32, u32))((u8*)*(void**)(p + 0x78) +
                                                0xC8))(p, pHandle, id, a, b);
        return pHandle;
    }
    return NULL;
}


/**
 * @brief Starts a sound by id with the least-played slot fallback
 */
extern "C" u8* fn_80220464(u8* p, u32 id, u32 a, u32 b) {
    if (*(u8*)(p + 0x20) != 0) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)((u8*)spInstance__13RPSndAudioMgr + 0x69C));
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
        u8 info[0x28];
        void* pArchive =
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility);
        u8* pSound = *(u8**)(p + 0x58);
        u32 soundId =
            pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, soundId, info);
        s32 k;
        s32 bestIndex;
        s32 best;
        u8* q;
        best = *(s32*)(info + 8);
        q = p + 4;
        bestIndex = 0;
        for (k = 1; k < *(s32*)(p + 0x50); k++) {
            pSound = *(u8**)(q + 0x58);
            soundId =
                pSound != NULL ? *(u32*)(pSound + 0x78) : 0xFFFFFFFF;
            ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
                pArchive, soundId, info);
            s32 v = *(s32*)(info + 8);
            if (best > v) {
                best = v;
                bestIndex = k;
            }
            q += 4;
        }
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            pArchive, id, info);
        if (best > *(s32*)(info + 8)) {
            pHandle = p + 0x58 + bestIndex * 4;
        } else {
            pHandle = NULL;
        }
    }
    if (pHandle != NULL) {
        (*(void (**)(u8*, u8*, u32, u32, u32))((u8*)*(void**)(p + 0x78) +
                                                0xC8))(p, pHandle, id, a, b);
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
