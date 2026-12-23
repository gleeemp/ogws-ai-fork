#include <Pack/RPAudio.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802E0DD4SndActor.h>

#include <nw4r/snd/snd_SoundHandle.h>

// Extern Data
extern u32 lbl_804BF960;
extern u32 lbl_804BF968;
extern const f32 lbl_804C4FAC;

// Extern Data
extern const f32 lbl_804C4FC0;
extern const f32 lbl_804C4FC8;


// Extern Data
extern const f32 lbl_804C4FA4;
extern const f32 lbl_804C4FA8;


// Extern Data
extern const f32 lbl_804C4FA4;
extern const f32 lbl_804C4FCC;


// Extern Data
extern const f32 lbl_804C4F74;
extern const f32 lbl_804C4F78;
extern const f32 lbl_804C4F84;

#include <nw4r/math.h>
#include <nw4r/snd/snd_SeqSound.h>

// Extern Data
extern const f32 lbl_804C4F70;
extern const f32 lbl_804C4F7C;
extern const f32 lbl_804C4F80;
extern const f32 lbl_804C4F88;

// Extern Data
extern const f32 lbl_804C4FA0;
extern const f32 lbl_804C4FC4;

// Extern Data
extern const f32 lbl_804C4F98;

// Extern Data
extern u32 lbl_804BE900;
extern u32 lbl_804BE908;

/**
 * @brief Boxing sound actor with a random selection state
 * @details The twelve-handle actor (0x94 bytes) plus three counters at
 * 0x94..0x9C, as read by fn_802E15AC.
 */
struct Unk802E15ACObj : Unk802E0DD4Obj {
    s32 field_94; // at 0x94
    s32 field_98; // at 0x98
    s32 field_9C; // at 0x9C
};

/**
 * @brief Finds the handle slot holding a sound id
 *
 * @param pObj Object holding the handles
 * @param id Sound id
 * @return The matching handle slot, or NULL
 */
static inline nw4r::snd::SoundHandle*
Unk802E0F20FindById(Unk802E0DD4Obj* pObj, u32 id) {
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
 * @param pObj Object holding the handles
 * @return The free handle slot, or NULL
 */
static inline nw4r::snd::SoundHandle*
Unk802E0F20FindFree(Unk802E0DD4Obj* pObj) {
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
static inline nw4r::snd::SoundHandle* Unk802E0DD4FindLowestPriority(
    Unk802E0DD4Obj* pObj, u32 id) {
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

/**
 * @brief Finds the first free handle slot
 *
 * @param pObj Object holding the handles
 * @return The free handle slot, or NULL
 */
static inline nw4r::snd::SoundHandle*
Unk802E1C08FindFree(Unk802E0DD4Obj16* pObj) {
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
 * @param pObj Object holding the handles
 * @param id Sound id
 * @return The found handle slot, or NULL
 */
static inline nw4r::snd::SoundHandle*
Unk802E1C08FindById(Unk802E0DD4Obj16* pObj, u32 id) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() &&
            pObj->mHandles.mSoundHandles[i].GetId() == id) {
            return &pObj->mHandles.mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Reads one column of a matrix
 *
 * @param rMtx Matrix
 * @param pColumn Output column
 * @param column Column index
 */
static inline void GetColumn(const nw4r::math::MTX34& rMtx,
                             nw4r::math::VEC3* pColumn, int column) {
    if (pColumn != NULL) {
        pColumn->x = rMtx.m[0][column];
        pColumn->y = rMtx.m[1][column];
        pColumn->z = rMtx.m[2][column];
    }
}

/**
 * @brief Writes one column of a matrix
 *
 * @param pMtx Matrix
 * @param pColumn Input column
 * @param column Column index
 */
static inline void SetColumn(nw4r::math::MTX34* pMtx,
                             const nw4r::math::VEC3* pColumn, int column) {
    if (pColumn != NULL) {
        pMtx->m[0][column] = pColumn->x;
        pMtx->m[1][column] = pColumn->y;
        pMtx->m[2][column] = pColumn->z;
    }
}

/**
 * @brief Negates a vector
 *
 * @param pVec Vector
 */
static inline void NegateVector(nw4r::math::VEC3* pVec) {
    pVec->x *= -1.0f;
    pVec->y *= -1.0f;
    pVec->z *= -1.0f;
}

/**
 * @brief Builds a boxing matrix with a canonical axis orientation
 *
 * @param kind Orientation case
 * @param pMtx Output matrix
 * @param pSrc Source matrix
 * @param flip Whether to mirror the orientation
 */
extern "C" void fn_802E2A84(u32 kind, nw4r::math::MTX34* pMtx,
                            const nw4r::math::MTX34* pSrc, u32 flip) {
    nw4r::math::VEC3 axisX;
    nw4r::math::VEC3 axisY;
    nw4r::math::VEC3 axisZ;

    GetColumn(*pSrc, &axisX, 0);
    GetColumn(*pSrc, &axisY, 1);
    GetColumn(*pSrc, &axisZ, 2);

    switch (kind) {
    case 0:
        if (flip != 0) {
            NegateVector(&axisX);
            SetColumn(pMtx, &axisZ, 0);
            SetColumn(pMtx, &axisY, 1);
            SetColumn(pMtx, &axisX, 2);
        } else {
            NegateVector(&axisZ);
            SetColumn(pMtx, &axisZ, 0);
            SetColumn(pMtx, &axisY, 1);
            SetColumn(pMtx, &axisX, 2);
        }
        break;
    case 1:
        if (flip != 0) {
            SetColumn(pMtx, &axisZ, 0);
            SetColumn(pMtx, &axisX, 1);
            SetColumn(pMtx, &axisY, 2);
        } else {
            SetColumn(pMtx, &axisY, 0);
            SetColumn(pMtx, &axisZ, 1);
            SetColumn(pMtx, &axisX, 2);
        }
        break;
    case 2:
    case 3:
        if (flip != 0) {
            NegateVector(&axisZ);
            SetColumn(pMtx, &axisZ, 0);
            SetColumn(pMtx, &axisY, 1);
            SetColumn(pMtx, &axisX, 2);
        } else {
            NegateVector(&axisX);
            SetColumn(pMtx, &axisZ, 0);
            SetColumn(pMtx, &axisY, 1);
            SetColumn(pMtx, &axisX, 2);
        }
        break;
    case 4:
        if (flip != 0) {
            NegateVector(&axisZ);
            NegateVector(&axisX);
            SetColumn(pMtx, &axisZ, 0);
            SetColumn(pMtx, &axisX, 1);
            SetColumn(pMtx, &axisY, 2);
        } else {
            NegateVector(&axisX);
            NegateVector(&axisY);
            SetColumn(pMtx, &axisY, 0);
            SetColumn(pMtx, &axisZ, 1);
            SetColumn(pMtx, &axisX, 2);
        }
        break;
    case 5:
        if (flip != 0) {
            NegateVector(&axisZ);
            SetColumn(pMtx, &axisZ, 0);
            SetColumn(pMtx, &axisY, 1);
            SetColumn(pMtx, &axisX, 2);
        } else {
            NegateVector(&axisX);
            SetColumn(pMtx, &axisZ, 0);
            SetColumn(pMtx, &axisY, 1);
            SetColumn(pMtx, &axisX, 2);
        }
        break;
    case 6:
        if (flip != 0) {
            NegateVector(&axisX);
            SetColumn(pMtx, &axisX, 0);
            SetColumn(pMtx, &axisZ, 1);
            SetColumn(pMtx, &axisY, 2);
        } else {
            NegateVector(&axisZ);
            SetColumn(pMtx, &axisX, 0);
            SetColumn(pMtx, &axisZ, 1);
            SetColumn(pMtx, &axisY, 2);
        }
        break;
    case 7:
        if (flip != 0) {
            NegateVector(&axisZ);
            SetColumn(pMtx, &axisZ, 0);
            SetColumn(pMtx, &axisY, 1);
            SetColumn(pMtx, &axisX, 2);
        } else {
            NegateVector(&axisX);
            SetColumn(pMtx, &axisX, 0);
            SetColumn(pMtx, &axisZ, 1);
            SetColumn(pMtx, &axisY, 2);
        }
        break;
    }

    pMtx->m[0][3] = pSrc->m[0][3];
    pMtx->m[1][3] = pSrc->m[1][3];
    pMtx->m[2][3] = pSrc->m[2][3];
}

/**
 * @brief Updates the boxing scene effects
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802E29AC(Unk802E0DD4Obj16* pObj, u32 id) {
    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4Obj16Vt*)pObj)->startSoundInFreeHandle(id);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(1.0f);
        pHandle->SetVolume(0.75f, 0);
    } else {
        pHandle->SetPitch(0.2f);
        pHandle->SetVolume(1.0f, 0);
    }
}

/**
 * @brief Stops the sound of every audio actor in the list
 *
 * @param id Sound ID
 */
extern "C" void fn_802E2928(void*, u32 id) {
    for (RPSndAudioActorBase* pActor = (RPSndAudioActorBase*)
             nw4r::ut::List_GetNext(&RPSndAudioActorBase::getActorList(), NULL);
         pActor != NULL;
         pActor = (RPSndAudioActorBase*)nw4r::ut::List_GetNext(
             &RPSndAudioActorBase::getActorList(), pActor)) {
        pActor->stopSound((unsigned int)id, 0x3C);
    }
}

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param value Scale value
 */
extern "C" void fn_802E2810(Unk802E0DD4Obj16* pObj, u32 id, f32 value) {
    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4Obj16Vt*)pObj)->holdSoundById(id);

    if (pHandle == NULL) {
        return;
    }

    value = lbl_804C4FCC * value + lbl_804C4FCC;
    if (value < lbl_804C4FA4) {
        value = lbl_804C4FA4;
    }
    if (value > lbl_804C4FAC) {
        value = lbl_804C4FAC;
    }

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(lbl_804C4FAC);
        pHandle->SetVolume(value, 0);
    } else {
        pHandle->SetPitch(lbl_804C4FC8);
        f32 scaled = lbl_804C4FCC * value;
        pHandle->SetVolume(scaled, 0);
    }
}

/**
 * @brief Updates the boxing scene effects
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802E2738(Unk802E0DD4Obj16* pObj, u32 id) {
    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4Obj16Vt*)pObj)->holdSoundById(id);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(1.0f);
        pHandle->SetVolume(0.75f, 0);
    } else {
        pHandle->SetPitch(0.2f);
        pHandle->SetVolume(1.0f, 0);
    }
}

/**
 * @brief Updates the boxing scene effect volume
 *
 * @param pObj Unknown object
 * @param mode Volume mode
 */
extern "C" void fn_802E25C8(Unk802E0DD4Obj16* pObj, u32 id, s32 mode) {
    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4Obj16Vt*)pObj)->startSoundInFreeHandle(id);

    if (pHandle == NULL) {
        return;
    }

    switch (mode) {
    case 0:
        pHandle->SetPan(lbl_804C4FA4);
        break;
    case 1:
        pHandle->SetPan(lbl_804C4FA8);
        break;
    case 2:
        pHandle->SetPan(lbl_804C4FAC);
        break;
    }

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(lbl_804C4FAC);
        pHandle->SetVolume(lbl_804C4FC0, 0);
    } else {
        pHandle->SetPitch(lbl_804C4FC8);
        pHandle->SetVolume(lbl_804C4FAC, 0);
    }
}

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param value Scale value
 * @param mode Scale mode
 */
extern "C" void fn_802E240C(Unk802E0DD4Obj16* pObj, f32 value, u32 id, s32 mode) {
    if (value < lbl_804C4FA0) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4Obj16Vt*)pObj)->holdSoundById(id);

    if (pHandle == NULL) {
        return;
    }

    switch (mode) {
    case 0:
        pHandle->SetPan(lbl_804C4FA4);
        break;
    case 1:
        pHandle->SetPan(lbl_804C4FA8);
        break;
    case 2:
        pHandle->SetPan(lbl_804C4FAC);
        break;
    }

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(lbl_804C4FC4 * value +
                                                      lbl_804C4FC0);
        pHandle->SetVolume(lbl_804C4FC0 * (lbl_804C4FC0 * value + lbl_804C4FC4), 0);
    } else {
        pHandle->SetPitch(lbl_804C4FC8 * (lbl_804C4FC4 * value + lbl_804C4FC0));
        pHandle->SetVolume(lbl_804C4FC0 * value + lbl_804C4FC4, 0);
    }
}

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param value Scale value
 * @param mode Scale mode
 */
extern "C" void fn_802E2250(Unk802E0DD4Obj16* pObj, f32 value, u32 id, s32 mode) {
    if (value < lbl_804C4FA0) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4Obj16Vt*)pObj)->startSoundInFreeHandle(id);

    if (pHandle == NULL) {
        return;
    }

    switch (mode) {
    case 0:
        pHandle->SetPan(lbl_804C4FA4);
        break;
    case 1:
        pHandle->SetPan(lbl_804C4FA8);
        break;
    case 2:
        pHandle->SetPan(lbl_804C4FAC);
        break;
    }

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(lbl_804C4FC4 * value +
                                                      lbl_804C4FC0);
        pHandle->SetVolume(lbl_804C4FC0 * (lbl_804C4FC0 * value + lbl_804C4FC4), 0);
    } else {
        pHandle->SetPitch(lbl_804C4FC8 * (lbl_804C4FC4 * value + lbl_804C4FC0));
        pHandle->SetVolume(lbl_804C4FC0 * value + lbl_804C4FC4, 0);
    }
}

// TODO(fork): 95.12% scheduling: the LCG multiplier/value and the counter
// compare are ordered differently from retail inside the random-selection
// block; every instruction after it matches.
/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param value Scale value
 * @param panMode Pan mode
 * @param soundKind Which sound group to start
 */
extern "C" void fn_802E1FAC(Unk802E0DD4Obj16* pObj, f32 value, s32 panMode,
                            s32 soundKind) {
    nw4r::snd::SoundHandle* pHandle = NULL;

    if (value < lbl_804C4FA0) {
        return;
    }

    u32 rnd = lbl_804BE908 * 0x19660D + 0x3C6EF35F;
    lbl_804BE908 = rnd;
    s32 r = (s32)(rnd >> 16) >> 14;
    s32 sel;

    if ((pObj->mCounter & 1) == 1) {
        if ((u16)r == 3 && pObj->mState90 == 0 && pObj->mState94 == 0) {
            sel = 0;
            pObj->mState90 = 1;
        } else {
            sel = 1;
            pObj->mState90 = 0;
        }
    } else {
        if ((u16)r == 3 && pObj->mState90 == 0 && pObj->mState94 == 0) {
            sel = 2;
            pObj->mState94 = 1;
        } else {
            sel = 3;
            pObj->mState94 = 0;
        }
    }
    pObj->mCounter++;

    switch (soundKind) {
    case 0:
        pHandle = ((Unk802E0DD4Obj16Vt*)pObj)->startSoundInFreeHandle(sel + 0x44);
        break;
    case 1:
        pHandle = ((Unk802E0DD4Obj16Vt*)pObj)->startSoundInFreeHandle(sel + 0x48);
        break;
    }

    if (pHandle == NULL) {
        return;
    }

    switch (panMode) {
    case 0:
        pHandle->SetPan(lbl_804C4FA4);
        break;
    case 1:
        pHandle->SetPan(lbl_804C4FA8);
        break;
    case 2:
        pHandle->SetPan(lbl_804C4FAC);
        break;
    }

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(lbl_804C4FAC);
        pHandle->SetVolume(lbl_804C4FC0 * (lbl_804C4FC0 * value + lbl_804C4FC4), 0);
    } else {
        pHandle->SetPitch(lbl_804C4FC8);
        pHandle->SetVolume(lbl_804C4FC0 * value + lbl_804C4FC4, 0);
    }
}

/**
 * @brief Returns the scene scale
 */
extern "C" f32 fn_802E1FA4() {
    return lbl_804C4FAC;
}

/**
 * @brief Returns the scene scale
 */
extern "C" f32 fn_802E1F9C() {
    return lbl_804C4FAC;
}

/**
 * @brief Starts a sound in the first free handle
 *
 * @param pObj Object holding the handles
 * @param id Sound id
 * @return Handle slot, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_802E1DC0(Unk802E0DD4Obj16* pObj, u32 id) {
    if (pObj->mIsSilenced != 0) {
        return NULL;
    }
    nw4r::snd::SoundHandle* pHandle = Unk802E1C08FindFree(pObj);
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound(pHandle, id);
        if (pHandle != NULL) {
            f32 value = lbl_804C4FAC * pObj->mHandles.getOuterVolume();
            if (pHandle->IsAttachedSound()) {
                pHandle->detail_GetAttachedSound()->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4FAC * pObj->mHandles.getOuterPitch();
            if (pHandle->IsAttachedSound()) {
                pHandle->detail_GetAttachedSound()->SetPitch(value);
            }
        }
        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle,
                                                       pObj->mRemoteFlag, fA,
                                                       fC, fB);
        }
        return pHandle;
    }
    return NULL;
}

/**
 * @brief Holds a sound by id in a matching or free handle
 *
 * @param pObj Object holding the handles
 * @param id Sound id
 * @return The found handle slot, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_802E1C08(Unk802E0DD4Obj16* pObj, u32 id) {
    nw4r::snd::SoundHandle* pHandle = Unk802E1C08FindById(pObj, id);

    if (pHandle == NULL) {
        if (pObj->mIsSilenced != 0) {
            return NULL;
        }
        pHandle = Unk802E1C08FindFree(pObj);
    }

    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->HoldSound(pHandle, id);

        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle,
                                                       pObj->mRemoteFlag, fA,
                                                       fC, fB);
        }

        return pHandle;
    }
    return NULL;
}

/**
 * @brief Sets the volume of the boxing scene effect
 *
 * @param pObj Unknown object
 * @param value Volume scale
 * @param unk Unknown
 * @param mode Volume mode
 */
extern "C" void fn_802E1B30(Unk802E0DD4Obj16* pObj, f32 value, u32 id, s32 mode) {
    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4Obj16Vt*)pObj)->holdSoundById(id);
    if (pHandle == NULL) {
        return;
    }

    switch (mode) {
    case 0:
        pHandle->SetPan(0.0f);
        break;
    case 1:
        pHandle->SetPan(-1.0f);
        break;
    case 2:
        pHandle->SetPan(1.0f);
        break;
    }
}

/**
 * @brief Sets the second boxing scene flag
 */
extern "C" void fn_802E1B24() {
    lbl_804BF968 = 1;
}

/**
 * @brief Clears the second boxing scene flag
 */
extern "C" void fn_802E1B18() {
    lbl_804BF968 = 0;
}

/**
 * @brief Updates the boxing scene effect
 *
 * @param pObj Unknown object
 * @param arg Unknown argument
 */
extern "C" void fn_802E1A3C(Unk802E0DD4Obj* pObj, int arg) {
    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4ObjVt*)pObj)->startSoundById(arg, 0);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(lbl_804C4F74);
        pHandle->SetVolume(lbl_804C4F78, 0);
    } else {
        pHandle->SetPitch(lbl_804C4F84);
        pHandle->SetVolume(lbl_804C4F74, 0);
    }
}

/**
 * @brief Updates the boxing scene effect
 *
 * @param pObj Unknown object
 * @param value Effect scale
 * @param arg Unknown argument
 */
extern "C" void fn_802E18F0(Unk802E0DD4Obj* pObj, f32 value, int arg) {
    if (value < lbl_804C4F70) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4ObjVt*)pObj)->holdSoundById(arg, 0);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(lbl_804C4F7C * value +
                                                      lbl_804C4F80);
        pHandle->SetVolume(lbl_804C4F78 * (lbl_804C4F80 * value + lbl_804C4F7C), 0);
    } else {
        pHandle->SetPitch(lbl_804C4F84 * (lbl_804C4F7C * value + lbl_804C4F80));
        pHandle->SetVolume(lbl_804C4F80 * value + lbl_804C4F7C, 0);
    }

    nw4r::snd::detail::SeqSound::WriteGlobalVariable(
        1, (s16)(lbl_804C4F88 * value));
}

/**
 * @brief Updates the boxing scene effect
 *
 * @param rHolder Holder object
 * @param arg Unknown argument
 * @param value Effect scale
 */
extern "C" void fn_802E17C4(Unk802E0DD4Obj& rHolder, int arg, f32 value) {
    if (value < lbl_804C4F70) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4ObjVt*)&rHolder)->startSoundById(arg, 0);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(lbl_804C4F7C * value +
                                                      lbl_804C4F80);
        pHandle->SetVolume(lbl_804C4F78 *
                       (lbl_804C4F7C * value + lbl_804C4F80), 0);
    } else {
        pHandle->SetPitch(lbl_804C4F84 * (lbl_804C4F7C * value + lbl_804C4F80));
        pHandle->SetVolume(lbl_804C4F7C * value + lbl_804C4F80, 0);
    }
}

// TODO(fork): 93.84% scheduling: the LCG multiplier/value and the counter
// compare are ordered differently from retail inside the random-selection
// block; every instruction after it matches.
/**
 * @brief Updates the boxing scene sound effect scale
 *
 * @param pObj Unknown object
 * @param arg Unknown argument
 * @param value Scale value
 */
extern "C" void fn_802E15AC(Unk802E15ACObj* pObj, s32 arg, f32 value) {
    nw4r::snd::SoundHandle* pHandle = NULL;

    if (value < lbl_804C4F70) {
        return;
    }

    u32 rnd = lbl_804BE900 * 0x19660D + 0x3C6EF35F;
    lbl_804BE900 = rnd;
    s32 r = (s32)(rnd >> 16) >> 14;
    s32 sel;

    if ((pObj->field_94 & 1) == 1) {
        if ((u16)r == 3 && pObj->field_98 == 0 && pObj->field_9C == 0) {
            sel = 0;
            pObj->field_98 = 1;
        } else {
            sel = 1;
            pObj->field_98 = 0;
        }
    } else {
        if ((u16)r == 3 && pObj->field_98 == 0 && pObj->field_9C == 0) {
            sel = 2;
            pObj->field_9C = 1;
        } else {
            sel = 3;
            pObj->field_9C = 0;
        }
    }
    pObj->field_94++;

    switch (arg) {
    case 0:
        pHandle = ((Unk802E0DD4ObjVt*)pObj)->startSoundById(sel + 0x44, 0);
        break;
    case 1:
        pHandle = ((Unk802E0DD4ObjVt*)pObj)->startSoundById(sel + 0x48, 0);
        break;
    }

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(lbl_804C4F74);
        pHandle->SetVolume(lbl_804C4F78 * (lbl_804C4F80 * value + lbl_804C4F7C), 0);
    } else {
        pHandle->SetPitch(lbl_804C4F84);
        pHandle->SetVolume(lbl_804C4F80 * value + lbl_804C4F7C, 0);
    }
}

/**
 * @brief Starts a sound through a 3D actor and sends it to the remotes
 *
 * @param pObj Object holding the sound 3D actors
 * @param pHandle Sound handle to fill
 * @param id Sound id
 * @param index Index of the sound 3D actor
 */
extern "C" void fn_802E1490(Unk802E0DD4Obj* pObj,
                            nw4r::snd::SoundHandle* pHandle, u32 id,
                            s32 index) {
    if (pHandle->IsAttachedSound()) {
        pHandle->Stop(0);
    }

    pObj->mSound3DActors[index]->StartSound(pHandle, id);

    u32 param = RPSndAudioMgr::instance()->getUserParam(
        RPSndUtility::getPlayer()->GetSoundArchive(), id);

    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, pObj->mRemoteFlag,
                                                   fA, fC, fB);
    }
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
extern "C" void* fn_802E1290(Unk802E0DD4Obj* pObj, u32 id, s32 playerIndex) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();
    nw4r::snd::SoundHandle* ppHandle = NULL;
    if (pObj->mUnk8C == 0) {
        ppHandle = Unk802E0F20FindById(pObj, id);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802E0F20FindFree(pObj);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802E0DD4FindLowestPriority(pObj, id);
    }
    if (ppHandle != NULL) {
        ((Unk802E0DD4ObjVt*)pObj)->startSoundAtIndex(ppHandle, id, playerIndex);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param arg Unknown argument
 * @param value Scale value
 */
extern "C" void fn_802E1118(Unk802E0DD4Obj* pObj, u32 arg, f32 value) {
    if (value < lbl_804C4F70) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4ObjVt*)pObj)->startSoundById(arg, 0);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(lbl_804C4F74);
        if (arg == 0x4C) {
            pHandle->SetVolume(lbl_804C4F78 * (lbl_804C4F98 * value + lbl_804C4F98), 0);
        }
        pHandle->SetVolume(lbl_804C4F78 * (lbl_804C4F80 * value + lbl_804C4F7C), 0);
    } else {
        pHandle->SetPitch(lbl_804C4F84);
        pHandle->SetVolume(lbl_804C4F80 * value + lbl_804C4F7C, 0);
    }

    nw4r::snd::detail::SeqSound::WriteGlobalVariable(
        1, (s16)(lbl_804C4F88 * value));
}

/**
 * @brief Holds a sound through a 3D actor and sends it to the remotes
 *
 * @param pObj Object holding the sound 3D actors
 * @param pHandle Sound handle to fill
 * @param id Sound id
 * @param index Index of the sound 3D actor
 */
extern "C" void fn_802E1030(Unk802E0DD4Obj* pObj,
                            nw4r::snd::SoundHandle* pHandle, u32 id,
                            s32 index) {
    pObj->mSound3DActors[index]->HoldSound(pHandle, id);

    u32 param = RPSndAudioMgr::instance()->getUserParam(
        RPSndUtility::getPlayer()->GetSoundArchive(), id);

    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, pObj->mRemoteFlag,
                                                   fA, fC, fB);
    }
}

/**
 * @brief Holds a sound by id in a matching or free handle
 *
 * @param pObj Object holding the handles
 * @param id Sound id
 * @param index Index of the sound 3D actor to hold through
 * @return The found handle slot, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_802E0F20(Unk802E0DD4Obj* pObj, u32 id,
                                               int index) {
    nw4r::snd::SoundHandle* pHandle = Unk802E0F20FindById(pObj, id);
    if (pHandle == NULL) {
        if (pObj->mIsSilenced != 0) {
            return NULL;
        }
        pHandle = Unk802E0F20FindFree(pObj);
    }
    if (pHandle != NULL) {
        ((Unk802E0DD4ObjVt*)pObj)->holdSoundAtIndex(pHandle, id, index);
        return pHandle;
    }
    return NULL;
}

/**
 * @brief Updates the boxing scene sound effect
 *
 * @param pObj Unknown object
 * @param value Effect scale
 * @param arg Unknown argument
 */
extern "C" void fn_802E0DEC(Unk802E0DD4Obj* pObj, f32 value, int arg) {
    if (value < lbl_804C4F70) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        ((Unk802E0DD4ObjVt*)pObj)->holdSoundById(arg, 0);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(lbl_804C4F74);
        pHandle->SetVolume(lbl_804C4F78 * (lbl_804C4F80 * value + lbl_804C4F7C), 0);
    } else {
        pHandle->SetPitch(lbl_804C4F84);
        pHandle->SetVolume(lbl_804C4F80 * value + lbl_804C4F7C, 0);
    }

    nw4r::snd::detail::SeqSound::WriteGlobalVariable(
        1, (s16)(lbl_804C4F88 * value));
}

/**
 * @brief Sets the boxing scene flag
 */
extern "C" void fn_802E0DE0() {
    lbl_804BF960 = 1;
}

/**
 * @brief Clears the boxing scene flag
 */
extern "C" void fn_802E0DD4() {
    lbl_804BF960 = 0;
}
