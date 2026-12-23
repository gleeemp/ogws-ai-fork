#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPUtility/RPUtlRandom.h>

// Declarations of data defined in other units
extern u32 lbl_804BE960;
extern f32 lbl_804C5B00;
extern f32 lbl_804C5B04;
extern f32 lbl_804C5B0C;
extern f32 lbl_804C5B10;
extern f32 lbl_804C5B08;
extern f32 lbl_804C5B14;
extern f32 lbl_804C5B28;
extern f32 lbl_804C5B2C;
extern f32 lbl_804C5B30;
extern f32 lbl_804C5B34;
extern f32 lbl_804C5B38;
extern f32 lbl_804C5B3C;
extern f32 lbl_804C5B40;

/**
 * @brief Unused stub
 */
extern "C" void fn_80316418() {}

/**
 * @brief Writes a volume and a pitch into one of two sounds of the lane
 *
 * @param pObj Sound object of the lane
 * @param mode Chooses the sound, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_8031630C(TRPSndObject<4>* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle;

    if (mode == 0) {
        pHandle = pObj->startSound(0x15UL, 0);
    } else {
        pHandle = pObj->startSound(0x16UL, 0);
    }

    if (pHandle == NULL) {
        return;
    }

    f32 alpha = lbl_804C5B0C * value + lbl_804C5B0C;

    if (alpha > lbl_804C5B10) {
        alpha = lbl_804C5B10;
    }

    if (alpha < lbl_804C5B00) {
        alpha = lbl_804C5B00;
    }

    pHandle->SetVolume(alpha, 0);

    nw4r::snd::detail::BasicSound* pSound =
        pHandle->detail_GetAttachedSound();
    if (pSound != NULL) {
        pSound->SetPitch(lbl_804C5B3C * value + lbl_804C5B38);
    }
}

/**
 * @brief Writes a volume and a pitch from a remembered value into the sound
 *
 * @param pObj Sound object of the lane
 * @param mode Chooses the sound, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_8031617C(TRPSndObject<4>* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    f32 blend;

    if (lbl_804C5B10 == value && lbl_804C5B10 == lbl_804BF9A0) {
        f32 rnd = RPUtlRandom::getF32();
        rnd = lbl_804C5B40 * rnd;
        blend = value - rnd;
    } else {
        blend = value;
    }

    lbl_804BF9A0 = value;

    nw4r::snd::SoundHandle* pHandle;

    if (mode == 0) {
        pHandle = pObj->startSound(0x19UL, 0);
    } else {
        pHandle = pObj->startSound(0x1aUL, 0);
    }

    if (pHandle == NULL) {
        return;
    }

    f32 alpha = lbl_804C5B0C * blend + lbl_804C5B0C;

    if (alpha > lbl_804C5B10) {
        alpha = lbl_804C5B10;
    }

    if (alpha < lbl_804C5B00) {
        alpha = lbl_804C5B00;
    }

    pHandle->SetVolume(alpha, 0);

    nw4r::snd::detail::BasicSound* pSound =
        pHandle->detail_GetAttachedSound();
    if (pSound != NULL) {
        pSound->SetPitch(lbl_804C5B3C * blend + lbl_804C5B38);
    }
}

/**
 * @brief Writes a volume and a pitch into one of two sounds of the lane
 *
 * @param pObj Sound object of the lane
 * @param mode Chooses the sound, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_80316070(TRPSndObject<4>* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle;

    if (mode == 0) {
        pHandle = pObj->startSound(0x1bUL, 0);
    } else {
        pHandle = pObj->startSound(0x1cUL, 0);
    }

    if (pHandle == NULL) {
        return;
    }

    f32 alpha = lbl_804C5B0C * value + lbl_804C5B0C;

    if (alpha > lbl_804C5B10) {
        alpha = lbl_804C5B10;
    }

    if (alpha < lbl_804C5B00) {
        alpha = lbl_804C5B00;
    }

    pHandle->SetVolume(alpha, 0);

    nw4r::snd::detail::BasicSound* pSound =
        pHandle->detail_GetAttachedSound();
    if (pSound != NULL) {
        pSound->SetPitch(lbl_804C5B3C * value + lbl_804C5B38);
    }
}

/**
 * @brief Writes a volume and a pitch into one of four sounds of the lane
 *
 * @param pObj Sound object of the lane
 * @param mode Chooses the sound within the pair, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_80315F14(TRPSndObject<4>* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle;

    if (value > lbl_804C5B2C) {
        if (mode == 0) {
            pHandle = pObj->startSound(0x1eUL, 0);
        } else {
            pHandle = pObj->startSound(0x1fUL, 0);
        }
    } else {
        if (mode == 0) {
            pHandle = pObj->startSound(0x20UL, 0);
        } else {
            pHandle = pObj->startSound(0x21UL, 0);
        }
    }

    if (pHandle == NULL) {
        return;
    }

    f32 alpha = lbl_804C5B0C * value + lbl_804C5B0C;

    if (alpha > lbl_804C5B10) {
        alpha = lbl_804C5B10;
    }

    if (alpha < lbl_804C5B00) {
        alpha = lbl_804C5B00;
    }

    pHandle->SetVolume(alpha, 0);

    nw4r::snd::detail::BasicSound* pSound =
        pHandle->detail_GetAttachedSound();
    if (pSound != NULL) {
        pSound->SetPitch(lbl_804C5B3C * value + lbl_804C5B38);
    }
}

// TODO(fork): 99.78% registers: the LCG multiplier temp and the counter
// load land in swapped registers (retail r4/r0, ours r0/r6); every other
// instruction matches.
/**
 * @brief Writes a volume into the sound the random selector picks
 *
 * @param pObj Sound object of the ball
 * @param value Volume
 */
extern "C" void fn_80315DB0(RPBowBallSndObject* pObj, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    s32 index;
    u32 rnd = lbl_804BE960 * 0x19660D + 0x3C6EF35F;
    s32 isOdd = pObj->field_0x84 % 2;
    lbl_804BE960 = rnd;
    s32 r = (s32)(rnd >> 16) >> 14;

    if (isOdd == 1) {
        if ((u16)r == 3 && pObj->field_0x88 == 0 && pObj->field_0x8C == 0) {
            pObj->field_0x88 = 1;
            index = 0;
        } else {
            pObj->field_0x88 = 0;
            index = 1;
        }
    } else {
        if ((u16)r == 3 && pObj->field_0x88 == 0 && pObj->field_0x8C == 0) {
            pObj->field_0x8C = 1;
            index = 2;
        } else {
            pObj->field_0x8C = 0;
            index = 3;
        }
    }

    pObj->field_0x84++;

    nw4r::snd::SoundHandle* pHandle =
        pObj->startSoundWithRemotePlayer(index + 0x23, 0);

    if (pHandle == NULL) {
        return;
    }

    if (value > lbl_804C5B10) {
        value = lbl_804C5B10;
    }

    if (value < lbl_804C5B00) {
        value = lbl_804C5B00;
    }

    pHandle->SetVolume(value, 0);
}

/**
 * @brief Writes a scaled volume into the sound of the given ID pair
 *
 * @param pObj Sound object of the lane
 * @param soundId Selects the sound pair, 0x11 or 0x13
 * @param variant Chooses within the pair
 * @param value Blend input
 */
extern "C" void fn_80315C58(TRPSndObject<4>* pObj, u32 soundId, int variant,
                            f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle = NULL;

    if (value < lbl_804C5B04) {
        return;
    }

    if (soundId == 0x11) {
        if (variant == 0) {
            pHandle = pObj->VF_0x80(0x11UL, 0);
        } else {
            pHandle = pObj->VF_0x80(0x12UL, 0);
        }
    }

    if (soundId == 0x13) {
        if (variant == 0) {
            pHandle = pObj->VF_0x80(0x13UL, 0);
        } else {
            pHandle = pObj->VF_0x80(0x14UL, 0);
        }
    }

    if (pHandle == NULL) {
        return;
    }

    f32 alpha = lbl_804C5B34 * value;

    if (alpha > lbl_804C5B10) {
        alpha = lbl_804C5B10;
    }

    if (alpha < lbl_804C5B00) {
        alpha = lbl_804C5B00;
    }

    pHandle->SetVolume(alpha, 0);
}

/**
 * @brief Writes a scaled volume into the sound of the given ID and mode
 *
 * @param pObj Sound object of the lane
 * @param id Sound ID, passed on to the sound object
 * @param mode Chooses the upper clamp bound, 0 for the lower one
 * @param value Blend input
 */
extern "C" void fn_80315A88(TRPSndObject<4>* pObj, u32 id, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->startSoundWithRemotePlayer(id, 0);

    if (pHandle == NULL) {
        return;
    }

    if (mode == 0) {
        if (id == 2) {
            f32 alpha = lbl_804C5B2C * value + lbl_804C5B28;

            if (alpha > lbl_804C5B10) {
                alpha = lbl_804C5B10;
            }

            if (alpha < lbl_804C5B00) {
                alpha = lbl_804C5B00;
            }

            pHandle->SetVolume(alpha, 0);
        } else {
            f32 alpha = lbl_804C5B2C * value + lbl_804C5B28;

            if (alpha > lbl_804C5B10) {
                alpha = lbl_804C5B10;
            }

            if (alpha < lbl_804C5B00) {
                alpha = lbl_804C5B00;
            }

            pHandle->SetVolume(alpha, 0);
        }
    } else {
        if (id == 2) {
            f32 alpha = lbl_804C5B2C * value + lbl_804C5B28;

            if (alpha > lbl_804C5B10) {
                alpha = lbl_804C5B10;
            }

            if (alpha < lbl_804C5B00) {
                alpha = lbl_804C5B00;
            }

            pHandle->SetVolume(alpha, 0);
        } else {
            f32 alpha = lbl_804C5B2C * value + lbl_804C5B28;

            if (alpha > lbl_804C5B30) {
                alpha = lbl_804C5B30;
            }

            if (alpha < lbl_804C5B00) {
                alpha = lbl_804C5B00;
            }

            pHandle->SetVolume(alpha, 0);
        }
    }
}

/**
 * @brief Writes a scaled volume into the sound the given ID play on
 *
 * @param pObj Sound object of the lane
 * @param id Sound ID, passed on to the sound object
 * @param count Number of items, clamped to 20
 * @param value Blend input
 */
extern "C" void fn_80315998(TRPSndObject<4>* pObj, u32 id, int count,
                            f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->startSoundWithRemotePlayer(id, 0);

    if (pHandle == NULL) {
        return;
    }

    if (count > 0x14) {
        count = 0x14;
    }

    f32 alpha = lbl_804C5B0C * value + lbl_804C5B0C;
    f32 scale = lbl_804C5B14 * (f32)count + lbl_804C5B10;
    f32 result = alpha * scale + lbl_804C5B08;

    if (result > lbl_804C5B10) {
        result = lbl_804C5B10;
    }

    if (result < lbl_804C5B00) {
        result = lbl_804C5B00;
    }

    pHandle->SetVolume(result, 0);
}
