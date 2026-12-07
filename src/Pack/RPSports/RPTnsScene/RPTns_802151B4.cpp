#include <types.h>

#include <egg/core.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndMoveParam.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <nw4r/snd.h>

#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>

// Data left in the retail binary, not yet reproduced from source
extern "C" f32 lbl_804C233C;

/**
 * @brief State machine operated on by this unit
 *
 * TODO(fork): placeholder name; layout evidence: fn_80216810 switches on the
 * word at 0x8 and stores the new state at 0x18, fn_80216D5C fills the four
 * look-up words at 0x28 through the four index words at 0x18.
 */
struct Unk80216810Obj {
    char unk0[0x8];        // at 0x0
    u32 mState;            // at 0x8
    char unkC[0x18 - 0xC]; // at 0xC
    u32 mSlotIndex[4];     // at 0x18
    u32 mLut[4];           // at 0x28
};

/**
 * @brief Returns the global volume scale
 */
extern "C" f32 fn_802151CC(Unk8021633CObj* pObj);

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
extern "C" f32 fn_80216808(Unk8021633CObj* pObj) {
    f32 (*pfn)(Unk8021633CObj*) = fn_802151CC;
    return pfn((Unk8021633CObj*)((u8*)pObj - 0x3c));
}

/**
 * @brief Returns this object's volume
 */
extern "C" f32 fn_802151CC(Unk8021633CObj* pObj) {
    return pObj->mVolume.getValue();
}

/**
 * @brief Moves the sub-object's animated value
 */
extern "C" void fn_802151D4(Unk8021633CObj* pObj, f32 target, u32 frame) {
    pObj->mVolume.moveValue(target, frame);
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
extern "C" void fn_80216D5C(Unk80216810Obj* pObj) {
    int i = 3;
    do {
        pObj->mLut[pObj->mSlotIndex[i]] = i;
    } while (--i >= 0);
}

/**
 * @brief Looks up the current entry
 */
extern "C" u32 fn_80216D84(Unk80216810Obj* pObj) {
    return pObj->mLut[pObj->mState];
}

/**
 * @brief Tests whether the current entry is the given value
 */
extern "C" bool fn_80216D98(Unk80216810Obj* pObj, u32 value) {
    return pObj->mLut[pObj->mState] == value;
}

/**
 * @brief Looks up the entry paired with the given slot
 */
extern "C" u32 fn_80216BF4(Unk80216810Obj* pObj, u32 index) {
    return pObj->mLut[pObj->mSlotIndex[index] ^ 1];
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
// TODO(fork): R13 kept: the object fn_80216B64 allocates (vtable lbl_803C38D8, four empty virtuals) has no
// known class, so the delete still goes through a stand-in view of its vtable.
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
// TODO(fork): R4 kept: the scene object at lbl_804BF768 is declared in no header yet, so the pointers at 0x18
// and 0x1C still read by offset; the receiver of v3() has no known class either.
extern "C" void fn_80216DB8(VObj* pObj) {
    pObj->v3();
    fn_80220D34(*(void**)((u8*)lbl_804BF768 + 0x18));
    fn_8022CD70(*(void**)((u8*)lbl_804BF768 + 0x1C));
}

extern "C" void fn_801C7E80(void* pObj, int a, int b, int c);

/**
 * @brief Starts a system sound effect, skipping BGM while fanfares are disabled
 */
extern "C" void fn_80216C14(void*, u32 id) {
    RPSndAudioMgr::instance()->startSystemSe(id);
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
// TODO(fork): R4 kept: the scene object at lbl_804BF768 is declared in no header yet, so the pointer at 0x2C
// still reads by offset; the receiver of v5() has no known class either.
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
extern "C" void fn_80216810(Unk80216810Obj* pObj) {
    switch (pObj->mState) {
    case 0:
        pObj->mSlotIndex[0] = 0;
        break;
    case 1:
        pObj->mSlotIndex[0] = 2;
        break;
    case 2:
        pObj->mSlotIndex[0] = 3;
        break;
    case 3:
        pObj->mSlotIndex[0] = 4;
        break;
    }
}

/**
 * @brief Stops every attached handle
 */
extern "C" void fn_802151DC(Unk8021633CObj* pObj, int frames) {
    for (int i = 0; i < pObj->mHandles.mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound = pObj->mHandles.mSoundHandles[i].detail_GetAttachedSound();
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
extern "C" void fn_80215314(Unk8021633CObj* pObj, u32 id, int frames) {
    for (int i = 0; i < pObj->mHandles.mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound = pObj->mHandles.mSoundHandles[i].detail_GetAttachedSound();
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
extern "C" void fn_802153A4(Unk8021633CObj* pObj, u32 id, int frames) {
    for (int i = 0; i < pObj->mHandles.mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound = pObj->mHandles.mSoundHandles[i].detail_GetAttachedSound();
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
extern "C" void fn_80215264(Unk8021633CObj* pObj, const char* pName, int frames) {
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pName);
    if (id != (u32)-1) {
        for (int i = 0; i < pObj->mHandles.mHandleCount; i++) {
            nw4r::snd::detail::BasicSound* pSound = pObj->mHandles.mSoundHandles[i].detail_GetAttachedSound();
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
// the class's own constructor. fn_80216754 and fn_802166F8 are the destructors of the
// scene sound actor and of its base; writing them as the class's own destructors needs
// the class, which would rename the symbols its callers name.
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

extern "C" f32 lbl_804C233C;
extern "C" f32 lbl_804C234C;
extern "C" f64 lbl_804C2350;

/**
 * @brief Finds the first free handle slot
 */
static inline nw4r::snd::SoundHandle* Unk8021633CFindFree(Unk8021633CObj* pObj) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (!pObj->mHandles.mSoundHandles[i].IsAttachedSound()) {
            return &pObj->mHandles.mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the handle slot holding the given sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
static inline nw4r::snd::SoundHandle* Unk8021633CFindById(Unk8021633CObj* pObj,
                                                          u32 id) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() && pObj->mHandles.mSoundHandles[i].GetId() == id) {
            return &pObj->mHandles.mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Starts the given sound in the first free handle and sets its remotes
 */
extern "C" void* fn_8021633C(Unk8021633CObj* pObj, u32 id, u32 arg) {
    if (pObj->mIsSilenced != 0) {
        return NULL;
    }
    nw4r::snd::SoundHandle* ppHandle = Unk8021633CFindFree(pObj);
    if (ppHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound(ppHandle, id);
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mHandles.getOuterVolume();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetVolume(value, 0);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mHandles.getOuterPitch();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 mainOut = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 remoteOut = (f32)(param >> 24) / lbl_804C234C;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                ppHandle, arg, mainOut, remoteOut, muteOut);
        }
        return ppHandle;
    }
    return NULL;
}

extern "C" char lbl_803C3890[];
extern "C" char lbl_803C387C[];

/**
 * @brief Prepares the given sound in a handle by index and sets its remotes
 */
extern "C" void* fn_80215434(Unk8021633CObj* pObj, u32 id, s32 index) {
    if (pObj->mIsSilenced != 0) {
        return NULL;
    }
    if (index >= pObj->mHandles.mHandleCount) {
        system_halt(lbl_803C3890, 0x9F, lbl_803C387C);
    }
    nw4r::snd::SoundHandle* ppHandle;
    if (index < pObj->mHandles.mHandleCount) {
        ppHandle = &pObj->mHandles.mSoundHandles[index];
        if (ppHandle->IsAttachedSound()) {
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->Stop(0);
            }
        }
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        RPSndUtility::getPlayer()->PrepareSound(ppHandle, id);
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mHandles.getOuterVolume();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetVolume(value, 0);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mHandles.getOuterPitch();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 mainOut = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 remoteOut = (f32)(param >> 24) / lbl_804C234C;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                ppHandle, pObj->mRemoteFlag, mainOut, remoteOut, muteOut);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Holds the given sound in the matching or first free handle and sets
 * its remotes
 */
extern "C" nw4r::snd::SoundHandle* fn_80215F7C(Unk8021633CObj* pObj, u32 id) {
    nw4r::snd::SoundHandle* pHandle = Unk8021633CFindById(pObj, id);
    if (pHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        pHandle = Unk8021633CFindFree(pObj);
    }
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->HoldSound(pHandle, id);
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 mainOut = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 remoteOut = (f32)(param >> 24) / lbl_804C234C;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                pHandle, pObj->mRemoteFlag, mainOut, remoteOut, muteOut);
        }
        return pHandle;
    }
    return NULL;
}

/**
 * @brief Starts the given sound in a handle by index and sets its remotes
 */
extern "C" nw4r::snd::SoundHandle* fn_80216134(Unk8021633CObj* pObj, u32 id,
                                              s32 index) {
    if (pObj->mIsSilenced != 0) {
        return NULL;
    }
    if (index >= pObj->mHandles.mHandleCount) {
        system_halt(lbl_803C3890, 0x9F, lbl_803C387C);
    }
    nw4r::snd::SoundHandle* ppHandle;
    if (index < pObj->mHandles.mHandleCount) {
        ppHandle = &pObj->mHandles.mSoundHandles[index];
        if (ppHandle->IsAttachedSound()) {
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->Stop(0);
            }
        }
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound(ppHandle, id);
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C *
                        pObj->mHandles.getOuterVolume();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetVolume(value, 0);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C *
                        pObj->mHandles.getOuterPitch();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 mainOut = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 remoteOut = (f32)(param >> 24) / lbl_804C234C;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                ppHandle, pObj->mRemoteFlag, mainOut, remoteOut, muteOut);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Prepares the given sound in the first free handle and sets its remotes
 */
extern "C" void* fn_8021563C(Unk8021633CObj* pObj, u32 id) {
    if (pObj->mIsSilenced != 0) {
        return NULL;
    }
    nw4r::snd::SoundHandle* ppHandle = Unk8021633CFindFree(pObj);
    if (ppHandle != NULL) {
        RPSndUtility::getPlayer()->PrepareSound(ppHandle, id);
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mHandles.getOuterVolume();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetVolume(value, 0);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mHandles.getOuterPitch();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 mainOut = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 remoteOut = (f32)(param >> 24) / lbl_804C234C;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                ppHandle, pObj->mRemoteFlag, mainOut, remoteOut, muteOut);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Starts the given sound in the first free handle and sets its remotes
 */
extern "C" void* fn_8021651C(Unk8021633CObj* pObj, u32 id) {
    if (pObj->mIsSilenced != 0) {
        return NULL;
    }
    nw4r::snd::SoundHandle* ppHandle = Unk8021633CFindFree(pObj);
    if (ppHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound(ppHandle, id);
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mHandles.getOuterVolume();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetVolume(value, 0);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C233C * pObj->mHandles.getOuterPitch();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 mainOut = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 remoteOut = (f32)(param >> 24) / lbl_804C234C;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                ppHandle, pObj->mRemoteFlag, mainOut, remoteOut, muteOut);
        }
        return ppHandle;
    }
    return NULL;
}

// TODO(fork): 99.84% registers: the second label conversion's id lands in
// r29, retail reuses the label's r30 (for fn_80215BCC, the r31 the label
// holds); every other instruction matches. A top-declared manager local, a
// separate id variable, a cast parameter and an assign-in-condition were
// compiled and all leave the same mr.
/**
 * @brief Holds the sound with the given label and sends its remote parameters
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param playerFlag Player output line flags
 * @return Handle, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_80215818(Unk8021633CObj* pObj,
                                               const char* pLabel,
                                               u32 playerFlag) {
    nw4r::snd::SoundHandle* pHandle = NULL;
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        pHandle = Unk8021633CFindById(pObj, id);
        if (pHandle == NULL) {
            if (pObj->mIsSilenced) {
                return NULL;
            }
            pHandle = Unk8021633CFindFree(pObj);
        }
        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->HoldSound(pHandle, id);
            id = RPSndUtility::getPlayer()
                     ->GetSoundArchive()
                     .ConvertLabelStringToSoundId(pLabel);
            u32 param = 0;
            if (id != (u32)-1) {
                param = RPSndAudioMgr::instance()->getUserParam(
                    RPSndUtility::getPlayer()->GetSoundArchive(), id);
            }
            if ((param & 0xFFFF0000) != 0) {
                f32 mainOut = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
                f32 muteOut = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
                f32 remoteOut = (f32)(param >> 24) / lbl_804C234C;
                RPSndSpeakerMgr::instance()->setRemoteSend(
                    pHandle, playerFlag, mainOut, remoteOut, muteOut);
            }
            return pHandle;
        }
    }
    return NULL;
}

/**
 * @brief Holds the sound with the given id and sends its remote parameters
 *
 * @param pObj Object
 * @param id Sound id
 * @param playerFlag Player output line flags
 * @return Handle, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_80215A14(Unk8021633CObj* pObj, u32 id,
                                               u32 playerFlag) {
    nw4r::snd::SoundHandle* pHandle = Unk8021633CFindById(pObj, id);
    if (pHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        pHandle = Unk8021633CFindFree(pObj);
    }
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->HoldSound(pHandle, id);
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 mainOut = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 remoteOut = (f32)(param >> 24) / lbl_804C234C;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                pHandle, playerFlag, mainOut, remoteOut, muteOut);
        }
        return pHandle;
    }
    return NULL;
}

// TODO(fork): 99.84% registers: the second label conversion's id lands in
// r29, retail reuses the label's r30 (for fn_80215BCC, the r31 the label
// holds); every other instruction matches. A top-declared manager local, a
// separate id variable, a cast parameter and an assign-in-condition were
// compiled and all leave the same mr.
/**
 * @brief Holds the sound with the given label and sends its remote parameters
 *
 * @param pObj Object
 * @param pLabel Label string
 * @return Handle, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_80215BCC(Unk8021633CObj* pObj,
                                               const char* pLabel) {
    nw4r::snd::SoundHandle* pHandle = NULL;
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        pHandle = Unk8021633CFindById(pObj, id);
        if (pHandle == NULL) {
            if (pObj->mIsSilenced) {
                return NULL;
            }
            pHandle = Unk8021633CFindFree(pObj);
        }
        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->HoldSound(pHandle, id);
            id = RPSndUtility::getPlayer()
                     ->GetSoundArchive()
                     .ConvertLabelStringToSoundId(pLabel);
            u32 param = 0;
            if (id != (u32)-1) {
                param = RPSndAudioMgr::instance()->getUserParam(
                    RPSndUtility::getPlayer()->GetSoundArchive(), id);
            }
            if ((param & 0xFFFF0000) != 0) {
                f32 mainOut = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
                f32 muteOut = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
                f32 remoteOut = (f32)(param >> 24) / lbl_804C234C;
                RPSndSpeakerMgr::instance()->setRemoteSend(
                    pHandle, pObj->mRemoteFlag, mainOut, remoteOut, muteOut);
            }
            return pHandle;
        }
    }
    return NULL;
}

/**
 * @brief Holds the sound with the given id and sends its remote parameters
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_80215DC4(Unk8021633CObj* pObj, u32 id) {
    nw4r::snd::SoundHandle* pHandle = Unk8021633CFindById(pObj, id);
    if (pHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        pHandle = Unk8021633CFindFree(pObj);
    }
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->HoldSound(pHandle, id);
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 mainOut = (f32)((param >> 16) & 0x7F) / lbl_804C234C;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / lbl_804C234C;
            f32 remoteOut = (f32)(param >> 24) / lbl_804C234C;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                pHandle, pObj->mRemoteFlag, mainOut, remoteOut, muteOut);
        }
        return pHandle;
    }
    return NULL;
}
