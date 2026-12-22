#include <Pack/RPAudio.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSndActor.h>
#include <Pack/types_pack.h>

// Extern Data
extern "C" f32 lbl_804C51E0;
extern "C" f32 lbl_804C5208;

// Extern Data
extern "C" char lbl_803C967C[];
extern "C" char lbl_803C9690[];
extern "C" char lbl_803C96A0[];
extern "C" char lbl_803C96B4[];
extern "C" char lbl_803C96C4[];
extern "C" char lbl_803C96D8[];

/**
 * @brief Base of the sound object, up to its virtual table pointer
 */
struct Unk802F0818Base {
    u8 pad_00[0x88]; // at 0x0
};

/**
 * @brief Sound object whose start entry sits at vtable offset 0xD0
 */
struct Unk802F0818Obj : public Unk802F0818Base {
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
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50(s32 playerIndex);
};
// END fn_802F0348

/**
 * @brief Finds the handle slot holding a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
static inline nw4r::snd::SoundHandle*
Unk802EEB1CFindById(Unk802EEB1CObj* pObj, u32 id) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() &&
            pObj->mHandles.mSoundHandles[i].GetId() == id) {
            return &pObj->mHandles.mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the first free handle slot
 *
 * @param pObj Object
 * @return Handle slot, or NULL
 */
static inline nw4r::snd::SoundHandle*
Unk802EEB1CFindFree(Unk802EEB1CObj* pObj) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (!pObj->mHandles.mSoundHandles[i].IsAttachedSound()) {
            return &pObj->mHandles.mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the handle with the lowest player priority
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
static inline nw4r::snd::SoundHandle* Unk802EEB1CFindLowestPriority(
    Unk802EEB1CObj* pObj, u32 id) {
    nw4r::snd::SoundArchive::SoundInfo info;
    s32 minPriority;
    s32 minIndex;
    s32 i;
    const nw4r::snd::SoundArchive* pArchive;
    pArchive = &RPSndUtility::getPlayer()->GetSoundArchive();
    pArchive->ReadSoundInfo(pObj->mHandles.mSoundHandles[0].GetId(), &info);
    minPriority = info.playerPriority;
    minIndex = 0;
    for (i = 1; i < pObj->mHandles.mHandleCount; i++) {
        pArchive->ReadSoundInfo(pObj->mHandles.mSoundHandles[i].GetId(),
                                &info);
        if (minPriority > info.playerPriority) {
            minPriority = info.playerPriority;
            minIndex = i;
        }
    }
    pArchive->ReadSoundInfo(id, &info);
    if (minPriority > info.playerPriority) {
        return &pObj->mHandles.mSoundHandles[minIndex];
    }
    return NULL;
}
// END fn_802F0758


/**
 * @brief Finds the first free handle slot
 *
 * @param pObj Object
 * @return Handle slot, or NULL
 */
static inline nw4r::snd::SoundHandle* Unk802F0D0CFindFree(
    Unk802F0D0CObj* pObj) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (!pObj->mHandles.mSoundHandles[i].IsAttachedSound()) {
            return &pObj->mHandles.mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the handle slot holding a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
static inline nw4r::snd::SoundHandle* Unk802F0D0CFindById(
    Unk802F0D0CObj* pObj, u32 id) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() &&
            pObj->mHandles.mSoundHandles[i].GetId() == id) {
            return &pObj->mHandles.mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" void* fn_802F1A34(void* pObj, s32 deleteFlag) {
    if (pObj != NULL && deleteFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Starts the given sound in the first free handle and sets its remotes
 *
 * @param pObj Object
 * @param id Sound id
 * @param arg Remote send argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F1854(Unk802F0D0CObj* pObj, u32 id, u32 arg) {
    if (pObj->mIsSilenced != 0) {
        return NULL;
    }
    nw4r::snd::SoundHandle* pHandle = Unk802F0D0CFindFree(pObj);
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound(pHandle, id);
        if (pHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mHandles.getOuterVolume();
            if (pHandle->IsAttachedSound()) {
                pHandle->detail_GetAttachedSound()->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mHandles.getOuterPitch();
            if (pHandle->IsAttachedSound()) {
                pHandle->detail_GetAttachedSound()->SetPitch(value);
            }
        }
                u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
            f32 fC = (f32)(param >> 24) / lbl_804C5208;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, arg, fA, fC,
                                                       fB);
        }
        return pHandle;
    }
    return NULL;
}

/**
 * @brief Starts the given sound in a handle by index and sets its remotes
 *
 * @param pObj Object
 * @param id Sound id
 * @param index Handle index
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F164C(Unk802F0D0CObj* pObj, u32 id, s32 index) {
    if (pObj->mIsSilenced != 0) {
        return NULL;
    }
    if (index >= pObj->mHandles.mHandleCount) {
        system_halt(lbl_803C9690, 0x9F, lbl_803C967C);
    }
    nw4r::snd::SoundHandle* ppHandle;
    if (index < pObj->mHandles.mHandleCount) {
        ppHandle = &pObj->mHandles.mSoundHandles[index];
        if (ppHandle->IsAttachedSound()) {
            ppHandle->Stop(0);
        }
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound(ppHandle, id);
        if (ppHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mHandles.getOuterVolume();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetVolume(value, 0);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mHandles.getOuterPitch();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetPitch(value);
            }
        }
                u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
            f32 fC = (f32)(param >> 24) / lbl_804C5208;
            RPSndSpeakerMgr::instance()->setRemoteSend(ppHandle, pObj->mRemoteFlag, fA, fC,
                                                       fB);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Holds a sound by id and sends its remote parameters
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F1494(Unk802F0D0CObj* pObj, u32 id) {
    nw4r::snd::SoundHandle* ppHandle = NULL;
    ppHandle = Unk802F0D0CFindById(pObj, id);
    if (ppHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        ppHandle = Unk802F0D0CFindFree(pObj);
    }
    if (ppHandle != NULL) {
        RPSndUtility::getPlayer()->HoldSound(ppHandle, id);
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(ppHandle,
                                                       pObj->mRemoteFlag, fA,
                                                       fC, fB);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Holds a sound by label and sends its remote parameters
 *
 * @param pObj Object
 * @param pLabel Label string
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F129C(Unk802F0D0CObj* pObj, const char* pLabel) {
    void* pMgr;
    nw4r::snd::SoundHandle* ppHandle = NULL;
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        ppHandle = Unk802F0D0CFindById(pObj, id);
        if (ppHandle == NULL) {
            if (pObj->mIsSilenced) {
                return NULL;
            }
            ppHandle = Unk802F0D0CFindFree(pObj);
        }
        if (ppHandle != NULL) {
            RPSndUtility::getPlayer()->HoldSound(ppHandle, id);
            id = RPSndUtility::getPlayer()
                     ->GetSoundArchive()
                     .ConvertLabelStringToSoundId(pLabel);
            u32 param = 0;
            if (id != (u32)-1) {
                pMgr = RPSndAudioMgr::instance();
                void* pArchive =
                    (void*)&RPSndUtility::getPlayer()->GetSoundArchive();
                param = ((RPSndAudioMgr*)pMgr)->getUserParam(
                    *(nw4r::snd::SoundArchive*)pArchive, id);
            }
            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 fC = (f32)(param >> 24) / 127.0f;
                RPSndSpeakerMgr::instance()->setRemoteSend(ppHandle,
                                                           pObj->mRemoteFlag,
                                                           fA, fC, fB);
            }
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Holds a sound by id and sends its remote parameters
 *
 * @param pObj Object
 * @param id Sound id
 * @param arg Remote send argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F10E4(Unk802F0D0CObj* pObj, u32 id, u32 arg) {
    nw4r::snd::SoundHandle* ppHandle = NULL;
    ppHandle = Unk802F0D0CFindById(pObj, id);
    if (ppHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        ppHandle = Unk802F0D0CFindFree(pObj);
    }
    if (ppHandle != NULL) {
        RPSndUtility::getPlayer()->HoldSound(ppHandle, id);
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(ppHandle, arg, fA, fC,
                                                       fB);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Holds a sound by label and sends its remote parameters
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param arg Remote send argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F0EE8(void* pVoid, const char* pLabel, u32 arg) {
    Unk802F0D0CObj* pObj = (Unk802F0D0CObj*)pVoid;
    nw4r::snd::SoundHandle* ppHandle = NULL;
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        ppHandle = Unk802F0D0CFindById(pObj, id);
        if (ppHandle == NULL) {
            if (pObj->mIsSilenced) {
                return NULL;
            }
            ppHandle = Unk802F0D0CFindFree(pObj);
        }
        if (ppHandle != NULL) {
            RPSndUtility::getPlayer()->HoldSound(ppHandle, id);
            id = RPSndUtility::getPlayer()
                     ->GetSoundArchive()
                     .ConvertLabelStringToSoundId(pLabel);
            u32 param = 0;
            if (id != (u32)-1) {
                void* pMgr = RPSndAudioMgr::instance();
                void* pArchive =
                    (void*)&RPSndUtility::getPlayer()->GetSoundArchive();
                param = ((RPSndAudioMgr*)pMgr)->getUserParam(
                    *(nw4r::snd::SoundArchive*)pArchive, id);
            }
            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 fC = (f32)(param >> 24) / 127.0f;
                RPSndSpeakerMgr::instance()->setRemoteSend(ppHandle, arg, fA,
                                                           fC, fB);
            }
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Starts a sound in the first free handle
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F0D0C(Unk802F0D0CObj* pObj, u32 id) {
    if (pObj->mIsSilenced != 0) {
        return NULL;
    }
    nw4r::snd::SoundHandle* pHandle = Unk802F0D0CFindFree(pObj);
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->PrepareSound(pHandle, id);
        if (pHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mHandles.getOuterVolume();
            if (pHandle->IsAttachedSound()) {
                pHandle->detail_GetAttachedSound()->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mHandles.getOuterPitch();
            if (pHandle->IsAttachedSound()) {
                pHandle->detail_GetAttachedSound()->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
            f32 fC = (f32)(param >> 24) / lbl_804C5208;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle,
                                                       pObj->mRemoteFlag, fA,
                                                       fC, fB);
        }
        return pHandle;
    }
    return NULL;
}

extern "C" void* fn_802F0B04(Unk802F0D0CObj* pObj, u32 id, s32 index) {
    if (pObj->mIsSilenced != 0) {
        return NULL;
    }
    if (index >= pObj->mHandles.mHandleCount) {
        system_halt(lbl_803C9690, 0x9F, lbl_803C967C);
    }
    nw4r::snd::SoundHandle* ppHandle;
    if (index < pObj->mHandles.mHandleCount) {
        ppHandle = &pObj->mHandles.mSoundHandles[index];
        if (ppHandle->IsAttachedSound()) {
            ppHandle->Stop(0);
        }
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        RPSndUtility::getPlayer()->PrepareSound(ppHandle, id);
        if (ppHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mHandles.getOuterVolume();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetVolume(value, 0);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mHandles.getOuterPitch();
            if (ppHandle->IsAttachedSound()) {
                ppHandle->detail_GetAttachedSound()->SetPitch(value);
            }
        }
                u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
            f32 fC = (f32)(param >> 24) / lbl_804C5208;
            RPSndSpeakerMgr::instance()->setRemoteSend(ppHandle, pObj->mRemoteFlag, fA, fC,
                                                       fB);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Stops the handles matching a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param pArg Argument
 */
extern "C" void fn_802F0A74(Unk802F0D0CObj* pObj, u32 id, int frames) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() &&
            pObj->mHandles.mSoundHandles[i].GetId() == id) {
            pObj->mHandles.mSoundHandles[i].Stop(frames);
        }
    }
}

/**
 * @brief Stops the handles matching a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param pArg Argument
 */
extern "C" void fn_802F09E4(Unk802F0D0CObj* pObj, u32 id, int frames) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() &&
            pObj->mHandles.mSoundHandles[i].GetId() == id) {
            pObj->mHandles.mSoundHandles[i].Stop(frames);
        }
    }
}

/**
 * @brief Stops the handles matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param pArg Argument
 */
extern "C" void fn_802F0934(Unk802F0D0CObj* pObj, const char* pLabel,
                             int frames) {
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id == (u32)-1) {
        return;
    }
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() &&
            pObj->mHandles.mSoundHandles[i].GetId() == id) {
            pObj->mHandles.mSoundHandles[i].Stop(frames);
        }
    }
}

/**
 * @brief Forwards an argument to every handle
 *
 * @param pObj Object
 * @param pArg Argument
 */
extern "C" void fn_802F08AC(Unk802F0D0CObj* pObj, int frames) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound()) {
            pObj->mHandles.mSoundHandles[i].Stop(frames);
        }
    }
}

/**
 * @brief Sound object with a handle array
 */

/**
 * @brief Finds or allocates a handle for a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */

/**
 * @brief Finds or allocates a handle for a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */

/**
 * @brief Moves a sound value
 *
 * @param pObj Object
 * @param value Target value
 * @param frame Interpolation duration
 */
extern "C" void fn_802F08A4(Unk802F0D0CObj* pObj, f32 value, u32 frame) {
    pObj->mVolume.moveValue(value, frame);
}

/**
 * @brief Gets a float member of the object
 *
 * @param pObj Object
 * @return Member value
 */
extern "C" f32 fn_802F089C(Unk802F0D0CObj* pObj) {
    return pObj->mVolume.getValue();
}

// Extern Functions

/**
 * @brief Adds two values
 *
 * @param pObj Object
 * @param a First value
 * @param b Second value
 * @return Sum of both values
 */
extern "C" u32 fn_802F0894(void* /* pObj */, u32 a, u32 b) {
    return a + b;
}

/**
 * @brief Resolves a sound label with an offset
 *
 * @param pLabel Label string
 * @param offset Label offset
 * @return Sound label string, or NULL when the label is unknown
 */
extern "C" const char* fn_802F0828(void* /* pObj */, const char* pLabel,
                                  u32 offset) {
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id == (u32)-1) {
        return NULL;
    }
    return RPSndUtility::getPlayer()
        ->GetSoundArchive()
        .GetSoundLabelString(id + offset);
}

/**
 * @brief Forwards to a virtual function of a member
 *
 * @param pObj Object
 * @param arg Argument
 */
extern "C" void fn_802F0818(Unk802F0818Obj* pObj, s32 playerIndex) {
    pObj->v50(playerIndex);
}

/**
 * @brief Gets a pointer member of an array entry
 *
 * @param pArray Array
 * @param index Entry index
 * @return Entry pointer plus an offset
 */
extern "C" u8* fn_802F0808(void* pArray, s32 index) {
    return (u8*)((void**)pArray)[index] + 0xB8;
}

// BEGIN fn_802F0758
/**
 * @brief Applies the object volume to all of its seq sound handles
 *
 * @param pObj Object
 */
extern "C" void fn_802F0758(Unk802EEB1CObj* pObj) {
    if (pObj->mVolume.update()) {
        for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
            if (pObj->mHandles.mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(
                    &pObj->mHandles.mSoundHandles[i]);
                seqHandle.SetTrackVolume(0xFFFF, pObj->mVolume.getValue());
            }
        }
    }
}

// BEGIN fn_802F0550
/**
 * @brief Finds or allocates a handle for a sound id, preferring the
 * lowest-priority existing handle
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F0550(Unk802EEB1CObj* pObj, u32 id, u32 playerFlag,
                        s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    nw4r::snd::SoundHandle* ppHandle = NULL;
    if (pObj->mUnk8C == 0) {
        ppHandle = Unk802EEB1CFindById(pObj, id);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->startSoundWithFlagAtIndex(ppHandle, id, playerFlag, playerIndex);
        return ppHandle;
    }
    return NULL;
}

// BEGIN fn_802F0348
/**
 * @brief Finds or allocates a handle for a sound id, preferring the
 * lowest-priority existing handle
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F0348(Unk802EEB1CObj* pObj, u32 id, u32 playerFlag,
                        s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    nw4r::snd::SoundHandle* ppHandle = NULL;
    if (pObj->mUnk8C == 0) {
        ppHandle = Unk802EEB1CFindById(pObj, id);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->startSoundWithFlagAtIndex(ppHandle, id, playerFlag, playerIndex);
        return ppHandle;
    }
    return NULL;
}

// END fn_802F0550

/**
 * @brief Finds or allocates a handle for a sound label, starts it with a
 * player flag
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param playerFlag Player flag
 * @param playerIndex Player index
 * @return Handle slot, or NULL
 */
// TODO(fork): 99.24% registers: callee-saved colours only, retail has id in
// r28 and pObj in r29 while this compile gives pObj the lowest register.
extern "C" void* fn_802F0120(Unk802EEB1CObj* pObj, const char* pLabel,
                             u32 playerFlag, s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        nw4r::snd::SoundHandle* ppHandle = NULL;
        if (pObj->mUnk8C == 0) {
            ppHandle = Unk802EEB1CFindById(pObj, id);
        }
        if (ppHandle == NULL) {
            ppHandle = Unk802EEB1CFindFree(pObj);
        }
        if (ppHandle == NULL) {
            ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->startSoundWithFlagAtIndex(
                ppHandle, id, playerFlag, playerIndex);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Finds or allocates a handle for a sound id, preferring the
 * lowest-priority existing handle
 *
 * @param pObj Object
 * @param id Sound id
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EFF20(Unk802EEB1CObj* pObj, u32 id, s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    nw4r::snd::SoundHandle* ppHandle = NULL;
    if (pObj->mUnk8C == 0) {
        ppHandle = Unk802EEB1CFindById(pObj, id);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->startSoundAtIndex(ppHandle, id, playerIndex);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Finds or allocates a handle for a sound label and starts it
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param playerIndex Player index
 * @return Handle slot, or NULL
 */
// TODO(fork): 99.30% registers: callee-saved colours only, retail has id in
// r29 and pObj in r30 while this compile gives pObj the lowest register.
extern "C" void* fn_802EFD00(Unk802EEB1CObj* pObj, const char* pLabel,
                             s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        nw4r::snd::SoundHandle* ppHandle = NULL;
        if (pObj->mUnk8C == 0) {
            ppHandle = Unk802EEB1CFindById(pObj, id);
        }
        if (ppHandle == NULL) {
            ppHandle = Unk802EEB1CFindFree(pObj);
        }
        if (ppHandle == NULL) {
            ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->startSoundAtIndex(ppHandle, id,
                                                         playerIndex);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle at an index
 *
 * @param pObj Object
 * @param id Sound id
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EFBF4(Unk802EEB1CObj* pObj, u32 id, s32 index,
                            s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    if (index >= pObj->mHandles.mHandleCount) {
        system_halt(lbl_803C96B4, 0x9f, lbl_803C96A0);
    }
    nw4r::snd::SoundHandle* ppHandle;
    if (index < pObj->mHandles.mHandleCount) {
        ppHandle = &pObj->mHandles.mSoundHandles[index];
        if (ppHandle->IsAttachedSound()) {
            ppHandle->Stop(0);
        }
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->startSoundAtIndex(ppHandle, id, playerIndex);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle at an index
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EFAC8(Unk802EEB1CObj* pObj, const char* pLabel,
                            s32 index, s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        if (index >= pObj->mHandles.mHandleCount) {
            system_halt(lbl_803C96B4, 0x9f, lbl_803C96A0);
        }
        nw4r::snd::SoundHandle* ppHandle;
        if (index < pObj->mHandles.mHandleCount) {
            ppHandle = &pObj->mHandles.mSoundHandles[index];
            if (ppHandle->IsAttachedSound()) {
                ppHandle->Stop(0);
            }
        } else {
            ppHandle = NULL;
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->startSoundAtIndex(ppHandle, id, playerIndex);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Finds or allocates a handle for a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF9B0(Unk802EEB1CObj* pObj, u32 id, u32 a, u32 b) {
    nw4r::snd::SoundHandle* ppHandle = Unk802EEB1CFindById(pObj, id);
    if (ppHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->holdSoundWithFlagAtIndex(ppHandle, id, a,
                                                           b);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Finds or allocates a handle for a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF898(Unk802EEB1CObj* pObj, u32 id, u32 a, u32 b) {
    nw4r::snd::SoundHandle* ppHandle = Unk802EEB1CFindById(pObj, id);
    if (ppHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->holdSoundWithFlagAtIndex(ppHandle, id, a,
                                                           b);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF740(Unk802EEB1CObj* pObj, const char* pLabel, u32 a,
                            u32 b) {
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        nw4r::snd::SoundHandle* ppHandle = Unk802EEB1CFindById(pObj, id);
        if (ppHandle == NULL) {
            if (pObj->mIsSilenced) {
                return NULL;
            }
            ppHandle = Unk802EEB1CFindFree(pObj);
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->holdSoundWithFlagAtIndex(ppHandle, id, a, b);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle matching a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF630(Unk802EEB1CObj* pObj, u32 id, s32 playerIndex) {
    nw4r::snd::SoundHandle* ppHandle = Unk802EEB1CFindById(pObj, id);
    if (ppHandle == NULL) {
        if (pObj->mIsSilenced) {
            return NULL;
        }
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->holdSoundAtIndex(ppHandle, id, playerIndex);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF4E8(Unk802EEB1CObj* pObj, const char* pLabel,
                            s32 playerIndex) {
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        nw4r::snd::SoundHandle* ppHandle = Unk802EEB1CFindById(pObj, id);
        if (ppHandle == NULL) {
            if (pObj->mIsSilenced) {
                return NULL;
            }
            ppHandle = Unk802EEB1CFindFree(pObj);
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->holdSoundAtIndex(ppHandle, id, playerIndex);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle at an index
 *
 * @param pObj Object
 * @param id Sound id
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF420(Unk802EEB1CObj* pObj, u32 id, s32 index,
                            s32 playerIndex) {
    if (index >= pObj->mHandles.mHandleCount) {
        system_halt(lbl_803C96D8, 0xac, lbl_803C96C4);
    }
    nw4r::snd::SoundHandle* ppHandle;
    if (index < pObj->mHandles.mHandleCount) {
        ppHandle = &pObj->mHandles.mSoundHandles[index];
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->holdSoundAtIndex(ppHandle, id, playerIndex);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF338(Unk802EEB1CObj* pObj, const char* pLabel,
                            s32 index, s32 playerIndex) {
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        if (index >= pObj->mHandles.mHandleCount) {
            system_halt(lbl_803C96D8, 0xac, lbl_803C96C4);
        }
        nw4r::snd::SoundHandle* ppHandle;
        if (index < pObj->mHandles.mHandleCount) {
            ppHandle = &pObj->mHandles.mSoundHandles[index];
        } else {
            ppHandle = NULL;
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->holdSoundAtIndex(ppHandle, id, playerIndex);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Finds or allocates a handle for a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param playerIndex Player index
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF144(Unk802EEB1CObj* pObj, u32 id, s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    nw4r::snd::SoundHandle* ppHandle = NULL;
    if (pObj->mUnk8C == 0) {
        ppHandle = Unk802EEB1CFindById(pObj, id);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->prepareSoundAtIndex(ppHandle, id,
                                                       playerIndex);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Finds or allocates a handle for a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param playerIndex Player index
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EEF50(Unk802EEB1CObj* pObj, u32 id, s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    nw4r::snd::SoundHandle* ppHandle = NULL;
    if (pObj->mUnk8C == 0) {
        ppHandle = Unk802EEB1CFindById(pObj, id);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->prepareSoundAtIndex(ppHandle, id,
                                                       playerIndex);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Finds or allocates a handle for a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param playerIndex Player index
 * @return Handle slot, or NULL
 */
// TODO(fork): 99.29% registers: callee-saved colours only, retail has id in
// r29 and pObj in r30 while this compile gives pObj the lowest register.
extern "C" void* fn_802EED3C(Unk802EEB1CObj* pObj, const char* pLabel,
                             s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        nw4r::snd::SoundHandle* ppHandle = NULL;
        if (pObj->mUnk8C == 0) {
            ppHandle = Unk802EEB1CFindById(pObj, id);
        }
        if (ppHandle == NULL) {
            ppHandle = Unk802EEB1CFindFree(pObj);
        }
        if (ppHandle == NULL) {
            ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->prepareSoundAtIndex(ppHandle, id,
                                                           playerIndex);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EEC1C(Unk802EEB1CObj* pObj, const char* pLabel,
                            s32 index, s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(pLabel);
    if (id != (u32)-1) {
        if (index >= pObj->mHandles.mHandleCount) {
            system_halt(lbl_803C96B4, 0x9f, lbl_803C96A0);
        }
        nw4r::snd::SoundHandle* ppHandle;
        if (index < pObj->mHandles.mHandleCount) {
            ppHandle = &pObj->mHandles.mSoundHandles[index];
            if (ppHandle->IsAttachedSound()) {
                ppHandle->Stop(0);
            }
        } else {
            ppHandle = NULL;
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->prepareSoundAtIndex(ppHandle, id, playerIndex);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle at an index
 *
 * @param pObj Object
 * @param id Sound id
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EEB1C(Unk802EEB1CObj* pObj, u32 id, s32 index,
                            s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    if (index >= pObj->mHandles.mHandleCount) {
        system_halt(lbl_803C96B4, 0x9f, lbl_803C96A0);
    }
    nw4r::snd::SoundHandle* ppHandle;
    if (index < pObj->mHandles.mHandleCount) {
        ppHandle = &pObj->mHandles.mSoundHandles[index];
        if (ppHandle->IsAttachedSound()) {
            ppHandle->Stop(0);
        }
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->prepareSoundAtIndex(ppHandle, id, playerIndex);
        return ppHandle;
    }
    return NULL;
}
