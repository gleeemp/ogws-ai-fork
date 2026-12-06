#include <types.h>

#include <egg/core.h>

#include <Pack/RPAudio/RPSndMoveParam.h>
#include <nw4r/snd.h>

#include <Pack/RPAudio/RPSndUtility.h>

// Data left in the retail binary, not yet reproduced from source
extern "C" f32 lbl_804C233C;

/**
 * @brief Object operated on by this unit
 */
struct Unk802151B4 {
    u8 pad_00[0x8];    // offset 0x0, size 0x8
    f32 field_0x8;     // offset 0x8, size 0x4
    f32 field_0xC;     // offset 0xC, size 0x4
    f32 field_0x10;    // offset 0x10, size 0x4
    u8 pad_14[0x4];    // offset 0x14, size 0x4
    u32 field_0x18[4]; // offset 0x18, size 0x10
    /**
     * @brief Slot table, overlapping the volume at 0x34
     */
    union {
        u32 words[4];
        struct {
            u8 pad[0xC];
            f32 volume;
        } f;
    } u28;            // offset 0x28, size 0x10
    u8 pad_38[0x4];   // offset 0x38, size 0x4
    u8 pad_3C[0x4];   // offset 0x3C, size 0x4
    s32 mHandleCount; // offset 0x40, size 0x4
    s32 unk_44;       // offset 0x44, size 0x4
    nw4r::snd::SoundHandle mSoundHandles[6]; // offset 0x48, size 0x18
    u32 field_0x60;   // offset 0x60, size 0x4
};

/**
 * @brief Returns the global volume scale
 */
extern "C" f32 fn_802151CC(Unk802151B4* pObj);

extern "C" f32 fn_802151B4() {
    return lbl_804C233C;
}

/**
 * @brief Returns the global volume scale
 */
extern "C" f32 fn_802151BC() {
    return lbl_804C233C;
}

/**
 * @brief Returns zero
 */
extern "C" int fn_802151C4() {
    return 0;
}

/**
 * @brief Tail-calls the volume accessor on the base sub-object
 */
extern "C" f32 fn_80216808(Unk802151B4* pObj) {
    f32 (*pfn)(Unk802151B4*) = fn_802151CC;
    return pfn((Unk802151B4*)((u8*)pObj - 0x3c));
}

/**
 * @brief Returns this object's volume
 */
extern "C" f32 fn_802151CC(Unk802151B4* pObj) {
    return pObj->u28.f.volume;
}

/**
 * @brief Moves the sub-object's animated value
 */
extern "C" void fn_802151D4(Unk802151B4* pObj, f32 target, u32 frame) {
    ((RPSndMoveValueF32*)((u8*)pObj + 0x20))->moveValue(target, frame);
}

/**
 * @brief Empty stub
 */
extern "C" void fn_80216D44() {}

/**
 * @brief Empty stub
 */
extern "C" void fn_80216D58() {}

/**
 * @brief Empty stub
 */
extern "C" void fn_80216DFC() {}

/**
 * @brief Empty stub
 */
extern "C" void fn_80216E10() {}

/**
 * @brief Empty stub
 */
extern "C" void fn_80216EA4() {}

/**
 * @brief Rebuilds the lookup table from the index table
 */
extern "C" void fn_80216D5C(Unk802151B4* pObj) {
    int i = 3;
    do {
        pObj->u28.words[pObj->field_0x18[i]] = i;
    } while (--i >= 0);
}

/**
 * @brief Looks up the current entry
 */
extern "C" u32 fn_80216D84(Unk802151B4* pObj) {
    return pObj->u28.words[((u32*)pObj)[2]];
}

/**
 * @brief Tests whether the current entry is the given value
 */
extern "C" bool fn_80216D98(Unk802151B4* pObj, u32 value) {
    return pObj->u28.words[((u32*)pObj)[2]] == value;
}

/**
 * @brief Looks up the entry paired with the given slot
 */
extern "C" u32 fn_80216BF4(Unk802151B4* pObj, u32 index) {
    return pObj->u28.words[pObj->field_0x18[index] ^ 1];
}


// Declarations of functions and data defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__Q23EGG8DisposerFv(EGG::Disposer* pObj, int freeFlag);
extern "C" void* fn_802168AC(void* pObj);
extern "C" u32 lbl_803C38D8[];
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
extern "C" void fn_80220D34(void* pObj);
extern "C" void fn_8022CD70(void* pObj);
extern "C" void* lbl_804BF768;
extern "C" void* lbl_804BF770;

/**
 * @brief Minimal polymorphic object
 */
class VObj {
public:
    virtual void v0(int arg);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

/**
 * @brief Tail-calls the virtual function at 0x18
 */
extern "C" void fn_80216D48(VObj* pObj) {
    pObj->v4();
}

/**
 * @brief Tail-calls the virtual function at 0x10
 */
extern "C" void fn_80216E00(VObj* pObj) {
    pObj->v2();
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_8021686C(void* pObj, int flags) {
    if (pObj != NULL && flags > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor of a disposer
 */
extern "C" void* fn_802166F8(void* pObj, int flags) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__Q23EGG8DisposerFv((EGG::Disposer*)pObj, 0);
        }
        if (flags > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Deleting destructor of a debug stub
 */
extern "C" void* fn_80216EE4(void* pObj, int flags) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flags > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Constructor of a debug stub
 */
extern "C" void* fn_80216EA8(void* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(void**)pObj = lbl_803C38D8;
    return pObj;
}

/**
 * @brief Releases the managed object
 */
extern "C" void fn_80216B20() {
    if (lbl_804BF770 != NULL) {
        ((VObj*)lbl_804BF770)->v0(1);
    }
    lbl_804BF770 = NULL;
}

/**
 * @brief Creates the managed object
 */
extern "C" void fn_80216B64() {
    void* pObj = ::operator new(0x2c);
    if (pObj != NULL) {
        pObj = fn_802168AC(pObj);
    }
    lbl_804BF770 = pObj;
}

/**
 * @brief Updates the dependent managers
 */
extern "C" void fn_80216DB8(VObj* pObj) {
    pObj->v3();
    fn_80220D34(*(void**)((u8*)lbl_804BF768 + 0x18));
    fn_8022CD70(*(void**)((u8*)lbl_804BF768 + 0x1C));
}

extern "C" void fn_801C7E80(void* pObj, int a, int b, int c);

extern "C" void* spInstance__13RPSndAudioMgr;

/**
 * @brief Audio manager as seen by this unit
 */
class UnkRPSndAudioMgr2 {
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
    virtual bool v43(nw4r::snd::SoundHandle* pHandle, u32 id);

    u8 pad_004[0x100 - 0x4];                         // offset 0x4
    nw4r::snd::SoundArchive* mpArchive;              // offset 0x100
    u8 pad_104[0x928 - 0x104];                       // offset 0x104
    nw4r::snd::SoundHandle mHandleSystemSe;          // offset 0x928
    u8 pad_92C[0x970 - 0x92C];                       // offset 0x92C
    bool mIsDisableFanfare;                          // offset 0x970
};

/**
 * @brief Starts a system sound effect, skipping BGM while fanfares are disabled
 */
extern "C" void fn_80216C14(void*, u32 id) {
    UnkRPSndAudioMgr2* pMgr = (UnkRPSndAudioMgr2*)spInstance__13RPSndAudioMgr;
    if (pMgr->mIsDisableFanfare) {
        const char* pName = pMgr->mpArchive->GetSoundLabelString(id);
        if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
            return;
        }
    }
    pMgr->v43(&pMgr->mHandleSystemSe, id);
}

/**
 * @brief Minimal polymorphic object with six virtuals
 */
class VObj6 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void* p1, int p2);
};

/**
 * @brief Configures a subsystem for the given mode, then forwards the call
 */
extern "C" void fn_80216C9C(VObj6* pObj, void* p1, int mode) {
    switch (mode) {
    case 7:
        fn_801C7E80(*(void**)((u8*)lbl_804BF768 + 0x2C), 0, 0, 0);
        break;
    case 8:
        fn_801C7E80(*(void**)((u8*)lbl_804BF768 + 0x2C), 0, 0, 0);
        break;
    }
    pObj->v5(p1, mode);
}

/**
 * @brief Advances the state machine
 */
extern "C" void fn_80216810(Unk802151B4* pObj) {
    switch (((u32*)pObj)[2]) {
    case 0:
        pObj->field_0x18[0] = 0;
        break;
    case 1:
        pObj->field_0x18[0] = 2;
        break;
    case 2:
        pObj->field_0x18[0] = 3;
        break;
    case 3:
        pObj->field_0x18[0] = 4;
        break;
    }
}

/**
 * @brief Stops every attached handle
 */
extern "C" void fn_802151DC(Unk802151B4* pObj, int frames) {
    for (int i = 0; i < pObj->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound = pObj->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL) {
            if (pSound != NULL) {
                pSound->Stop(frames);
            }
        }
    }
}

/**
 * @brief Stops every handle with the given sound id
 */
extern "C" void fn_80215314(Unk802151B4* pObj, u32 id, int frames) {
    for (int i = 0; i < pObj->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound = pObj->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL &&
            (pSound != NULL ? pSound->GetId() : (u32)-1) == id) {
            if (pSound != NULL) {
                pSound->Stop(frames);
            }
        }
    }
}

/**
 * @brief Stops every handle with the given sound id
 */
extern "C" void fn_802153A4(Unk802151B4* pObj, u32 id, int frames) {
    for (int i = 0; i < pObj->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound = pObj->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL &&
            (pSound != NULL ? pSound->GetId() : (u32)-1) == id) {
            if (pSound != NULL) {
                pSound->Stop(frames);
            }
        }
    }
}

/**
 * @brief Stops the handle with the given sound id
 */
extern "C" void fn_80215264(Unk802151B4* pObj, const char* pName, int frames) {
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pName);
    if (id != (u32)-1) {
        for (int i = 0; i < pObj->mHandleCount; i++) {
            nw4r::snd::detail::BasicSound* pSound = pObj->mSoundHandles[i].detail_GetAttachedSound();
            if (pSound != NULL &&
                (pSound != NULL ? pSound->GetId() : (u32)-1) == id && pSound != NULL) {
                pSound->Stop(frames);
            }
        }
    }
}

/**
 * @brief Table of handles of the object destroyed by fn_80216754
 */
struct Unk80216754Handles {
    u8 pad_00[0x4];                     // at 0x0, virtual table
    s32 mHandleCount;                   // at 0x4 relative to the owner
    s32 unkC;                           // at 0x8 relative to the owner
    nw4r::snd::SoundHandle mHandles[6]; // at 0xC relative to the owner

    ~Unk80216754Handles() {
        mHandleCount = 0;
        unkC = 0;
    }
};

/**
 * @brief Object destroyed by fn_80216754
 */
struct Unk80216754 {
    u8 pad_00[0x3C];             // at 0x0
    Unk80216754Handles mHandles; // at 0x3C
};

// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside
// the class's own constructor.
extern "C" void* __vt__19RPSndAudioActorBase[];
extern "C" nw4r::ut::List sActorList__19RPSndAudioActorBase;
extern "C" void
List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(nw4r::ut::List* pList, void* pItem);

/**
 * @brief Deleting destructor of the object above
 */
extern "C" void* fn_80216754(Unk80216754* pObj, int flags) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                pObj->mHandles.~Unk80216754Handles();
                if (pObj != NULL) {
                    *(void**)pObj = __vt__19RPSndAudioActorBase;
                    List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                        &sActorList__19RPSndAudioActorBase, pObj);
                    __dt__Q23EGG8DisposerFv((EGG::Disposer*)pObj, 0);
                }
            }
        }
        if (flags > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" u8* spSoundArchivePlayer__12RPSndUtility;
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void* spInstance__15RPSndSpeakerMgr;
extern "C" f32 lbl_804C233C;
extern "C" f32 lbl_804C234C;
extern "C" f64 lbl_804C2350;

extern "C" void*
GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(void* pPlayer);
extern "C" u32 getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
    void* pMgr, void* pArchive, u32 id);
extern "C" void
detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pArgInfo, void* pPlayer,
    void* pStartInfo);
extern "C" void
setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
    void* pMgr, void* pHandle, u32 arg, f32 a, f32 b, f32 c);

/**
 * @brief Parameter source whose virtual table starts at 0x3C
 */
class Unk8021633CStartable {
public:
    virtual f32 v00(); // at 0x8
    virtual f32 v01(); // at 0xC
};

/**
 * @brief Sound whose setters sit at vtable offsets 0x38 and 0x3C
 */
class Unk8021633CSound {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v38(u32 arg, f32 value);
    virtual void v3C(f32 value);
};

/**
 * @brief Sound object started by this unit
 */
struct Unk8021633CObj {
    u8 pad_00[0x10];                  // at 0x0
    u8 mFlag;                         // at 0x10
    u8 pad_11[0x2B];                  // at 0x11
    Unk8021633CStartable mStartable;  // at 0x3C
    s32 mCount;                       // at 0x40
    u8 pad_44[0x4];                   // at 0x44
    void* mpItems[1];                 // at 0x48
    u8 pad_4C[0x14];                  // at 0x4C
    u32 field_0x60;                   // at 0x60
};

/**
 * @brief Finds the first free handle slot
 */
static inline void** Unk8021633CFindFree(Unk8021633CObj* pObj) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mpItems[i] == NULL) {
            return &pObj->mpItems[i];
        }
    }
    return NULL;
}

/**
 * @brief Starts the given sound in the first free handle and sets its remotes
 */
extern "C" void* fn_8021633C(Unk8021633CObj* pObj, u32 id, u32 arg) {
    if (pObj->mFlag != 0) {
        return NULL;
    }
    void** ppHandle = Unk8021633CFindFree(pObj);
    if (ppHandle != NULL) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            spSoundArchivePlayer__12RPSndUtility + 0xC, ppHandle, id, NULL, NULL,
            NULL);
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mStartable.v00();
            if (*ppHandle != NULL) {
                ((Unk8021633CSound*)*ppHandle)->v38(0, value);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mStartable.v01();
            if (*ppHandle != NULL) {
                ((Unk8021633CSound*)*ppHandle)->v3C(value);
            }
        }
        void* pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 fC = (f32)(param >> 24) / lbl_804C234C;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, arg, fA, fC, fB);
        }
        return ppHandle;
    }
    return NULL;
}

extern "C" void
detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pArgInfo, void* pPlayer,
    void* pStartInfo);
extern "C" char lbl_803C3890[];
extern "C" char lbl_803C387C[];

/**
 * @brief Sound handle as seen by this unit
 */
class Unk80215434Handle {
public:
    virtual void v00();             // at 0x8
    virtual void v04();             // at 0xC
    virtual void v08();             // at 0x10
    virtual void v0C();             // at 0x14
    virtual void mUnk18(void* pArg); // at 0x18
};

/**
 * @brief Prepares the given sound in a handle by index and sets its remotes
 */
extern "C" void* fn_80215434(Unk8021633CObj* pObj, u32 id, s32 index) {
    void* pMgr;
    if (pObj->mFlag != 0) {
        return NULL;
    }
    if (index >= pObj->mCount) {
        system_halt(lbl_803C3890, 0x9F, lbl_803C387C);
    }
    void** ppHandle;
    if (index < pObj->mCount) {
        ppHandle = &pObj->mpItems[index];
        if (*ppHandle != NULL) {
            if (*ppHandle != NULL) {
                ((Unk80215434Handle*)*ppHandle)->mUnk18(NULL);
            }
        }
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            spSoundArchivePlayer__12RPSndUtility + 0xC, ppHandle, id, NULL, NULL,
            NULL);
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mStartable.v00();
            if (*ppHandle != NULL) {
                ((Unk8021633CSound*)*ppHandle)->v38(0, value);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mStartable.v01();
            if (*ppHandle != NULL) {
                ((Unk8021633CSound*)*ppHandle)->v3C(value);
            }
        }
        pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 fC = (f32)(param >> 24) / lbl_804C234C;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, pObj->field_0x60, fA, fC,
                fB);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Prepares the given sound in the first free handle and sets its remotes
 */
extern "C" void* fn_8021563C(Unk8021633CObj* pObj, u32 id) {
    if (pObj->mFlag != 0) {
        return NULL;
    }
    void** ppHandle = Unk8021633CFindFree(pObj);
    if (ppHandle != NULL) {
        detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            spSoundArchivePlayer__12RPSndUtility + 0xC, ppHandle, id, NULL, NULL,
            NULL);
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mStartable.v00();
            if (*ppHandle != NULL) {
                ((Unk8021633CSound*)*ppHandle)->v38(0, value);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mStartable.v01();
            if (*ppHandle != NULL) {
                ((Unk8021633CSound*)*ppHandle)->v3C(value);
            }
        }
        void* pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 fC = (f32)(param >> 24) / lbl_804C234C;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, pObj->field_0x60, fA, fC,
                fB);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Starts the given sound in the first free handle and sets its remotes
 */
extern "C" void* fn_8021651C(Unk8021633CObj* pObj, u32 id) {
    if (pObj->mFlag != 0) {
        return NULL;
    }
    void** ppHandle = Unk8021633CFindFree(pObj);
    if (ppHandle != NULL) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            spSoundArchivePlayer__12RPSndUtility + 0xC, ppHandle, id, NULL, NULL,
            NULL);
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mStartable.v00();
            if (*ppHandle != NULL) {
                ((Unk8021633CSound*)*ppHandle)->v38(0, value);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mStartable.v01();
            if (*ppHandle != NULL) {
                ((Unk8021633CSound*)*ppHandle)->v3C(value);
            }
        }
        void* pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 fC = (f32)(param >> 24) / lbl_804C234C;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, pObj->field_0x60, fA, fC,
                fB);
        }
        return ppHandle;
    }
    return NULL;
}
