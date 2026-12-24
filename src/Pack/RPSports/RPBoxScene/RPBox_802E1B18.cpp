#include <Pack/RPAudio.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSoundActor.h>

#include <nw4r/snd/snd_SoundHandle.h>

#include <nw4r/math.h>
#include <nw4r/snd/snd_SeqSound.h>

/**
 * @brief Selects the alternate voice settings; set while the scene flag is on
 *
 * Declared in RPBoxSoundActor.h, the counterpart of lbl_804BF960 of the other
 * boxing sound unit. fn_802E1B24 sets it, fn_802E1B18 clears it.
 */
u32 lbl_804BF968;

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
extern "C" void fn_802E29AC(RPBoxSoundActor16* pObj, u32 id) {
    nw4r::snd::SoundHandle* pHandle = pObj->startSound(id);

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
extern "C" void fn_802E2810(RPBoxSoundActor16* pObj, u32 id, f32 value) {
    nw4r::snd::SoundHandle* pHandle = pObj->holdSound(id);

    if (pHandle == NULL) {
        return;
    }

    value = 0.5f * value + 0.5f;
    if (value < 0.0f) {
        value = 0.0f;
    }
    if (value > 1.0f) {
        value = 1.0f;
    }

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(1.0f);
        pHandle->SetVolume(value, 0);
    } else {
        pHandle->SetPitch(0.2f);
        f32 scaled = 0.5f * value;
        pHandle->SetVolume(scaled, 0);
    }
}

/**
 * @brief Updates the boxing scene effects
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802E2738(RPBoxSoundActor16* pObj, u32 id) {
    nw4r::snd::SoundHandle* pHandle = pObj->holdSound(id);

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
extern "C" void fn_802E25C8(RPBoxSoundActor16* pObj, u32 id, s32 mode) {
    nw4r::snd::SoundHandle* pHandle = pObj->startSound(id);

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

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(1.0f);
        pHandle->SetVolume(0.75f, 0);
    } else {
        pHandle->SetPitch(0.2f);
        pHandle->SetVolume(1.0f, 0);
    }
}

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param value Scale value
 * @param mode Scale mode
 */
extern "C" void fn_802E240C(RPBoxSoundActor16* pObj, f32 value, u32 id, s32 mode) {
    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->holdSound(id);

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

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(0.25f * value +
                                                      0.75f);
        pHandle->SetVolume(0.75f * (0.75f * value + 0.25f), 0);
    } else {
        pHandle->SetPitch(0.2f * (0.25f * value + 0.75f));
        pHandle->SetVolume(0.75f * value + 0.25f, 0);
    }
}

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param value Scale value
 * @param mode Scale mode
 */
extern "C" void fn_802E2250(RPBoxSoundActor16* pObj, f32 value, u32 id, s32 mode) {
    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->startSound(id);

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

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(0.25f * value +
                                                      0.75f);
        pHandle->SetVolume(0.75f * (0.75f * value + 0.25f), 0);
    } else {
        pHandle->SetPitch(0.2f * (0.25f * value + 0.75f));
        pHandle->SetVolume(0.75f * value + 0.25f, 0);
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
extern "C" void fn_802E1FAC(RPBoxSoundActor16* pObj, f32 value, s32 panMode,
                            s32 soundKind) {
    static u32 lbl_804BE908 = 0x12345678;

    nw4r::snd::SoundHandle* pHandle = NULL;

    if (value < 0.002f) {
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
        pHandle = pObj->startSound((u32)sel + 0x44);
        break;
    case 1:
        pHandle = pObj->startSound((u32)sel + 0x48);
        break;
    }

    if (pHandle == NULL) {
        return;
    }

    switch (panMode) {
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

    if (lbl_804BF968 == 0) {
        pHandle->SetPitch(1.0f);
        pHandle->SetVolume(0.75f * (0.75f * value + 0.25f), 0);
    } else {
        pHandle->SetPitch(0.2f);
        pHandle->SetVolume(0.75f * value + 0.25f, 0);
    }
}

/**
 * @brief Sets the volume of the boxing scene effect
 *
 * @param pObj Unknown object
 * @param value Volume scale
 * @param unk Unknown
 * @param mode Volume mode
 */
extern "C" void fn_802E1B30(RPBoxSoundActor16* pObj, f32 value, u32 id, s32 mode) {
    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->holdSound(id);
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
