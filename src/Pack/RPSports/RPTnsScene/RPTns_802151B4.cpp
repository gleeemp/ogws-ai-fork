#include <types.h>

#include <egg/core.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndMoveParam.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <nw4r/snd.h>

#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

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
    return 1.0f;
}

/**
 * @brief Returns the global volume scale
 */
extern "C" f32 fn_802151BC() {
    return 1.0f;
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
extern "C" u32 fn_80216D84(Unk80216810Obj* pObj) DECOMP_DONT_INLINE {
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
extern "C" u32 lbl_803C38C8[];
s32 lbl_804A6000[6];
extern "C" s32 fn_801F9410(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
extern "C" void fn_80220D34(void* pObj);
extern "C" void fn_8022CD70(void* pObj);
extern "C" void* lbl_804BF770;
extern "C" void* lbl_804BF740;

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
 * @brief Object at lbl_804BF730, as this unit sees it
 */
struct Unk804BF730 {
    u8 pad_00[0x44];
    s32 mUnk44; // at 0x44
    s32 mUnk48; // at 0x48
};

extern "C" Unk804BF730* lbl_804BF730;

/**
 * @brief Constructs the tennis game state object
 */
extern "C" void* fn_802168AC(void* pObjArg) {
    Unk803C38C8* pObj = (Unk803C38C8*)pObjArg;
    pObj->mVtable = (u32)lbl_803C38C8;
    pObj->mUnk04 = 4;
    pObj->mUnk08 = 0;
    pObj->mUnk0C = 1;
    pObj->mUnk10 = 0;
    pObj->mUnk14 = 0;
    pObj->mUnk18 = 0;
    pObj->mUnk1C = 1;
    pObj->mNumPlayers = 4;
    pObj->mUnk28 = 0;

    if (lbl_804BF730->mUnk44 == 2) {
        pObj->mUnk08 = 0;
    } else {
        switch (lbl_804BF730->mUnk44) {
        case 0:
            pObj->mUnk1C = 0;
            break;
        case 1:
            pObj->mUnk1C = 1;
            break;
        }

        switch (lbl_804BF730->mUnk48) {
        case 0:
            pObj->mUnk08 = 1;
            break;
        case 1:
            pObj->mUnk08 = 2;
            break;
        case 2:
            pObj->mUnk08 = 3;
            break;
        }
    }

    switch (pObj->mUnk08) {
    case 1:
    case 2:
    case 3:
        pObj->mUnk20 = 1;
        break;
    case 0: {
        bool connected =
            EGG_GET_INSTANCE(EGG::CoreControllerMgr)
                ->getNthController(0)
                ->getCoreStatus()
                ->down(0x100) |
            EGG_GET_INSTANCE(EGG::CoreControllerMgr)
                ->getNthController(1)
                ->getCoreStatus()
                ->down(0x100) |
            EGG_GET_INSTANCE(EGG::CoreControllerMgr)
                ->getNthController(2)
                ->getCoreStatus()
                ->down(0x100) |
            EGG_GET_INSTANCE(EGG::CoreControllerMgr)
                ->getNthController(3)
                ->getCoreStatus()
                ->down(0x100);
        if (connected) {
            pObj->mUnk20 = 1;
        } else {
            pObj->mUnk20 = 0;
        }
        break;
    }
    }

    pObj->mNumPlayers = fn_801F9410(lbl_804BF740);

    if (((RPSysScene*)lbl_804BF730)->getCreatorSceneID() != 6) {
        lbl_804A6000[0] = 0;
        lbl_804A6000[1] = 0;
        lbl_804A6000[2] = 0;
        lbl_804A6000[3] = 0;
        lbl_804A6000[4] = 0;
        switch (pObj->mNumPlayers) {
        case 1:
            lbl_804A6000[0] = 1;
            lbl_804A6000[2] = 1;
            break;
        case 2:
            lbl_804A6000[0] = 1;
            lbl_804A6000[1] = 2;
            lbl_804A6000[2] = 1;
            lbl_804A6000[3] = 2;
            break;
        case 3:
            lbl_804A6000[0] = 1;
            lbl_804A6000[1] = 2;
            lbl_804A6000[2] = 1;
            lbl_804A6000[3] = 3;
            break;
        case 4:
            lbl_804A6000[0] = 1;
            lbl_804A6000[1] = 2;
            lbl_804A6000[2] = 4;
            lbl_804A6000[3] = 3;
            break;
        }
    }

    return pObj;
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
            f32 mainOut = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 remoteOut = (f32)(param >> 24) / 127.0f;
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
                f32 mainOut = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 muteOut = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 remoteOut = (f32)(param >> 24) / 127.0f;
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
            f32 mainOut = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 remoteOut = (f32)(param >> 24) / 127.0f;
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
                f32 mainOut = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 muteOut = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 remoteOut = (f32)(param >> 24) / 127.0f;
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
            f32 mainOut = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 muteOut = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 remoteOut = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                pHandle, pObj->mRemoteFlag, mainOut, remoteOut, muteOut);
        }
        return pHandle;
    }
    return NULL;
}

// Extern Functions
extern "C" s32 fn_8021C480(RPTnsSndObject* pObj);
extern "C" nw4r::math::VEC3* fn_8021BCDC(RPTnsSndObject* pObj);
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" void fn_8021D26C(RPTnsSndObject* pObj, nw4r::math::VEC3* pOut,
                            nw4r::math::VEC3* pIn);
extern "C" void fn_802233D8(RPTnsSndEntry* pEntry, s32 arg,
                            nw4r::math::VEC3* pVec, s32 arg2);

// Extern Data
extern "C" f32 lbl_804A4770[3];

/**
 * @brief Updates the trail motion of the tracked object
 *
 * @param pObj Object
 */
extern "C" void fn_80217328(Unk803C38F8* pObj) {
    pObj->mUnk44 = 0.0f;

    if (fn_8021C480(pObj->mpSound) == 0) {
        return;
    }
    if (pObj->mUnk30C > 0) {
        return;
    }
    if (pObj->mUnk304 != 0) {
        return;
    }
    pObj->mUnk304 = 1;

    switch (pObj->mpSound->mpUnk14->mUnk8) {
    case 2: {
        nw4r::math::VEC3 v;
        nw4r::math::VEC3 d;
        f32 t;

        fn_8021D26C(pObj->mpSound, &v, fn_8021BCDC(pObj->mpSound));
        d.x = v.x - pObj->mPos.x;
        d.y = v.y - pObj->mPos.y;
        d.z = v.z - pObj->mPos.z;
        if (d.y > 10.0f) {
            t = (d.y - 10.0f) / 20.0f;
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            pObj->mUnk2DC.x = 0.0f;
            pObj->mUnk2DC.y = 0.44f * t;
            pObj->mUnk2DC.z = 0.0f;
        }
        pObj->mUnk2F8 = 0x78;
        pObj->mUnk2EC.x = lbl_804A4770[0];
        pObj->mUnk2EC.y = lbl_804A4770[1];
        pObj->mUnk2EC.z = lbl_804A4770[2];
        break;
    }
    case 0:
    case 1: {
        nw4r::math::VEC3 v;
        nw4r::math::VEC3 d;
        f32 t;
        f32 s;
        f32 u;
        f32 len;
        f32 len2;
        f32 vv;
        f32 f5;
        f32 iv;
        RPTnsSndEntry* pEntry;
        s32 n;
        f32 dd;
        s32 ivInt;

        pEntry = fn_8021BD48(pObj->mpSound);
        if (pEntry == NULL) {
            break;
        }
        if (pEntry->mUnk1C4 == 1) {
            break;
        }
        n = pEntry->mUnk1D0;
        dd = pObj->mpTrail->w - (f32)n;
        if (dd > 150.0f) {
            break;
        }
        if (dd < (-150.0f)) {
            break;
        }
        fn_802233D8(pEntry, 0x14, &v, NULL);
        fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&v, (nw4r::math::VEC3*)&v);
        d.x = v.x - pObj->mPos.x;
        d.y = v.y - pObj->mPos.y;
        d.z = v.z - pObj->mPos.z;
        if (pObj->mpSound->mpUnk14->mUnk8 == 0) {
            if (d.x < (-0.5f)) {
                break;
            }
        } else {
            if (d.x > 0.5f) {
                break;
            }
        }
        len = nw4r::math::FSqrt(d.x * d.x + d.z * d.z);
        t = (len - 10.0f) / 20.0f;
        if (t > 0.0f) {
            if (t > 1.0f) {
                t = 1.0f;
            }
            s = 0.25f * t / len;

            pObj->mUnk2DC.x = d.x * s;
            pObj->mUnk2DC.y = 0.2f * t;
            pObj->mUnk2DC.z = d.z * s;
        }
        pObj->mUnk44 = t;
        u = (d.y - 10.0f) / 20.0f;
        if (u > 0.0f) {
            if (u > 1.0f) {
                u = 1.0f;
            }
            if (0.46f * u > pObj->mUnk2DC.y) {
                pObj->mUnk2DC.y = 0.46f * u;
            }
        }
        len2 = nw4r::math::FSqrt(d.x * d.x + d.z * d.z);
        if (0.0f < len2) {
            vv = (len2 - 7.5f) / 32.5f;
            if (vv < 0.0f) {
                vv = 0.0f;
            } else if (vv > 1.0f) {
                vv = 1.0f;
            }
            f5 = (0.0625f * vv + 0.0125f) / len2;
            iv = 112.0f * vv;
            if (iv < 90.0f) {
                iv = 90.0f;
            }
            ivInt = (s32)iv;
            pObj->mUnk2FC = (s32)(10.0f * vv);
            pObj->mUnk2EC.x = d.x * f5;
            pObj->mUnk2F8 = ivInt;
            pObj->mUnk2EC.y = 0.0f;
            pObj->mUnk2EC.z = d.z * f5;
        }
        pObj->mUnk30C = 0x1E;
        break;
    }
    }

    {
        f32 scale = 0.5f * pObj->mUnk48 + 0.5f;
        f32 vol = scale * pObj->mpSound->mUnk8C;
        pObj->mUnk2DC.x *= vol;
        pObj->mUnk2DC.z *= vol;
    }
}

extern "C" nw4r::math::VEC3* fn_8021CB54(RPTnsSndObject* pObj);

/**
 * @brief Moves the trail ring and refills it from the sound position
 *
 * @param pObj Object
 * @param mode Update mode (0 resets the trail height, 1 refills the ring)
 */
extern "C" void fn_80216F3C(Unk803C38F8* pObj, s32 mode) {
    switch (mode) {
    case 0:
        pObj->mUnk48 = 1.0f;
        break;
    case 1: {
        nw4r::math::VEC3* pPos = fn_8021CB54(pObj->mpSound);
        TrailEntry* pEntry = &pObj->mTrail[31];
        TrailEntry* pOld = pObj->mpTrail;
        nw4r::math::VEC3 v = *pPos;

        v.x = 0.3f * (pOld->x - v.x) + v.x;
        v.y = 0.0f;
        v.z = 0.3f * (pOld->z - v.z) + v.z;

        do {
            pEntry->x = v.x;
            pEntry->y = v.y;
            pEntry->z = v.z;
            pEntry->w = 0.0f;
            pEntry->state = 3;
            pEntry--;
        } while ((u32)pEntry >= (u32)pObj->mTrail);
        pObj->mpTrail = pObj->mTrail;
        break;
    }
    }
}

extern "C" Vec lbl_804A4788;
extern "C" Vec lbl_804A477C;
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);

/**
 * @brief Updates the trail orientation of the tracked object
 */
extern "C" void fn_8021701C(Unk803C38F8* pObj) {
    if (pObj->mUnk2F8 < pObj->mUnk2FC && pObj->mUnk304 == 0) {
        pObj->mRow2C.x = 0.1f * -pObj->mRow2C.x + pObj->mRow2C.x;
        pObj->mRow2C.y =
            (1.0f - pObj->mRow2C.y) * 0.1f + pObj->mRow2C.y;
        pObj->mRow2C.z = 0.1f * -pObj->mRow2C.z + pObj->mRow2C.z;
    } else {
        pObj->mRow2C.x += pObj->mUnk2EC.x;
        pObj->mRow2C.y += pObj->mUnk2EC.y;
        pObj->mRow2C.z += pObj->mUnk2EC.z;
    }

    if (fn_801BE1A8(&pObj->mRow2C, &pObj->mRow2C) == 0) {
        pObj->mRow2C.x = lbl_804A4788.x;
        pObj->mRow2C.y = lbl_804A4788.y;
        pObj->mRow2C.z = lbl_804A4788.z;
    }

    Vec d;
    Vec v;
    if (lbl_804BF768->mpInfoHolder->mpInfo->mUnk04 == 1) {
        RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpSound);
        if (pEntry != NULL) {
            v.x = pEntry->mVec08.x;
            v.y = pEntry->mVec08.y;
            v.z = pEntry->mVec08.z;
        } else {
            s32 index = fn_80216D84(
                (Unk80216810Obj*)lbl_804BF768->mpInfoHolder->mpInfo);
            RPTnsSndObject* pSnd = lbl_804BF768->mppSndObject[index + 1];
            v.x = pSnd->mVecs[0].x;
            v.y = pSnd->mVecs[0].y;
            v.z = pSnd->mVecs[0].z;
        }
        fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&v, (nw4r::math::VEC3*)&v);

        d.x = v.x - pObj->mPos.x;
        d.y = 0.0f;
        d.z = v.z - pObj->mPos.z;
        if (fn_801BE1A8(&d, &d) == 0) {
            d.y = 0.0f;
            d.x = 0.0f;
            d.z = -1.0f;
        }

        if (d.z > 1.0f) {
            d.z = 1.0f;
        } else if (d.z < (-1.0f)) {
            d.z = -1.0f;
        }
    } else {
        d.y = 0.0f;
        d.x = 0.0f;
        d.z = -1.0f;
    }

    f32 angle = 57.29578f * (f32)acos(-d.z);
    if (d.x < 0.0f) {
        angle = -angle;
    }
    if (angle > 30.0f) {
        angle = 30.0f;
    } else if (angle < (-30.0f)) {
        angle = -30.0f;
    }

    d.z = -nw4r::math::CosFIdx(0.7111111f * angle);
    d.x = nw4r::math::SinFIdx(0.7111111f * angle);

    pObj->mRow38.x += 0.05f * d.x;
    pObj->mRow38.z += 0.05f * d.z;

    PSVECNormalize((Vec*)&pObj->mRow38, (Vec*)&pObj->mRow38);
    PSVECCrossProduct((Vec*)&pObj->mRow2C, (Vec*)&pObj->mRow38,
                      (Vec*)&pObj->mRow20);
    if (fn_801BE1A8(&pObj->mRow20, &pObj->mRow20) == 0) {
        pObj->mRow20.x = lbl_804A477C.x;
        pObj->mRow20.y = lbl_804A477C.y;
        pObj->mRow20.z = lbl_804A477C.z;
    }
    PSVECCrossProduct((Vec*)&pObj->mRow20, (Vec*)&pObj->mRow2C,
                      (Vec*)&pObj->mRow38);
}

extern "C" s32 fn_8021CAD4(RPTnsSndObject* pObj);

/**
 * @brief Updates which trail point the tracked object follows
 *
 * @param pObj Object
 */
extern "C" void fn_80217748(Unk803C38F8* pObj) {
    TrailEntry* pEnd;
    s32 n;
    f32 d;
    nw4r::math::VEC3 v;
    f32 dlen;

    bool inactive = fn_8021CAD4(pObj->mpSound) == 0;
    if (inactive) {
        return;
    }

    if (pObj->mUnk300 == 0) {
        RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpSound);
        n = pEntry != NULL ? pEntry->mUnk1D0 : 0;

        pEnd = &pObj->mTrail[21];
        pObj->mpTrail = &pObj->mTrail[31];
        do {
            d = pObj->mpTrail->w - (f32)n;
            if (d <= 0.0f) {
                goto nextTrail;
            }
            v.x = pObj->mpTrail->x - pObj->mPos.x;
            v.z = pObj->mpTrail->z - pObj->mPos.z;
            dlen = nw4r::math::FSqrt(v.x * v.x + v.z * v.z);
            if (0.25f * d > dlen) {
                break;
            }
        nextTrail:
            pObj->mpTrail--;
        } while (pObj->mpTrail >= pEnd);

        if (pObj->mpTrail < pEnd) {
            pObj->mpTrail = pEnd;
        }
    } else {
        pObj->mpTrail = &pObj->mTrail[31];
    }
}

// Index table object: vtable at 0x0, four words cleared, then the index and table arrays
class Unk80216E14 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();

    u32 mUnk04[5];  // at 0x4
    u32 mIndex[4];  // at 0x18
    u32 mTable[4];  // at 0x28
};

/**
 * @brief Resets the index table and rebuilds its inverse mapping
 *
 * @param pObj Object
 * @return Object
 */
extern "C" Unk80216E14* fn_80216E14(Unk80216E14* pObj) {
    s32 i;
    u32* pIndex;
    pObj->mUnk04[0] = 0;
    pObj->mUnk04[1] = 0;
    pObj->mUnk04[2] = 0;
    pObj->mUnk04[3] = 0;
    pObj->mUnk04[4] = 0;
    pObj->mIndex[0] = 0;
    pObj->mIndex[1] = 1;
    pObj->mIndex[2] = 2;
    pObj->mIndex[3] = 3;
    pObj->v3();
    pIndex = &pObj->mIndex[3];
    i = 3;
    do {
        pObj->mTable[*pIndex] = i;
        pIndex--;
    } while (--i >= 0);
    return pObj;
}

// Argument block whose position is lowered by the context's height and passed on
struct Unk80216B98Arg {
    char unk00[0x8];           // at 0x0
    nw4r::math::VEC3 mVec;     // at 0x8
};

extern "C" void fn_80241FD4(void* pObj, nw4r::math::VEC3* pVec, s32 index,
                            u32 value);

/**
 * @brief Passes the argument position, lowered by the context's height, on
 *
 * @param pArg Argument block
 * @param index Index passed on
 * @param value Value passed on
 */
extern "C" void fn_80216B98(void*, Unk80216B98Arg* pArg, s32 index, s32 value) {
    nw4r::math::VEC3 v = pArg->mVec;
    v.y = v.y - lbl_804BF768->mpUnk1C->mUnkC;
    fn_80241FD4(lbl_804BF768->mpUnk30->mUnkC, &v, index, value);
}
