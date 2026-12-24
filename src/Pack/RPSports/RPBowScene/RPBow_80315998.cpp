#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPUtility/RPUtlRandom.h>

/**
 * @brief Writes a volume and a pitch into one of two sounds of the lane
 *
 * @param pObj Sound object of the lane
 * @param mode Chooses the sound, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_8031630C(TRPSndObject<4, 4>* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle;

    if (mode == 0) {
        pHandle = pObj->startSound(0x15u, 0);
    } else {
        pHandle = pObj->startSound(0x16u, 0);
    }

    if (pHandle == NULL) {
        return;
    }

    f32 alpha = 0.5f * value + 0.5f;

    if (alpha > 1.0f) {
        alpha = 1.0f;
    }

    if (alpha < 0.0f) {
        alpha = 0.0f;
    }

    pHandle->SetVolume(alpha, 0);

    nw4r::snd::detail::BasicSound* pSound =
        pHandle->detail_GetAttachedSound();
    if (pSound != NULL) {
        pSound->SetPitch(0.2f * value + 0.9f);
    }
}

/**
 * @brief Writes a volume and a pitch from a remembered value into the sound
 *
 * @param pObj Sound object of the lane
 * @param mode Chooses the sound, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_8031617C(TRPSndObject<4, 4>* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < 0.002f) {
        return;
    }

    f32 blend;

    if (1.0f == value && 1.0f == lbl_804BF9A0) {
        f32 rnd = RPUtlRandom::getF32();
        rnd = 0.15f * rnd;
        blend = value - rnd;
    } else {
        blend = value;
    }

    lbl_804BF9A0 = value;

    nw4r::snd::SoundHandle* pHandle;

    if (mode == 0) {
        pHandle = pObj->startSound(0x19u, 0);
    } else {
        pHandle = pObj->startSound(0x1au, 0);
    }

    if (pHandle == NULL) {
        return;
    }

    f32 alpha = 0.5f * blend + 0.5f;

    if (alpha > 1.0f) {
        alpha = 1.0f;
    }

    if (alpha < 0.0f) {
        alpha = 0.0f;
    }

    pHandle->SetVolume(alpha, 0);

    nw4r::snd::detail::BasicSound* pSound =
        pHandle->detail_GetAttachedSound();
    if (pSound != NULL) {
        pSound->SetPitch(0.2f * blend + 0.9f);
    }
}

/**
 * @brief Writes a volume and a pitch into one of two sounds of the lane
 *
 * @param pObj Sound object of the lane
 * @param mode Chooses the sound, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_80316070(TRPSndObject<4, 4>* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle;

    if (mode == 0) {
        pHandle = pObj->startSound(0x1bu, 0);
    } else {
        pHandle = pObj->startSound(0x1cu, 0);
    }

    if (pHandle == NULL) {
        return;
    }

    f32 alpha = 0.5f * value + 0.5f;

    if (alpha > 1.0f) {
        alpha = 1.0f;
    }

    if (alpha < 0.0f) {
        alpha = 0.0f;
    }

    pHandle->SetVolume(alpha, 0);

    nw4r::snd::detail::BasicSound* pSound =
        pHandle->detail_GetAttachedSound();
    if (pSound != NULL) {
        pSound->SetPitch(0.2f * value + 0.9f);
    }
}

/**
 * @brief Writes a volume and a pitch into one of four sounds of the lane
 *
 * @param pObj Sound object of the lane
 * @param mode Chooses the sound within the pair, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_80315F14(TRPSndObject<4, 4>* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle;

    if (value > 0.7f) {
        if (mode == 0) {
            pHandle = pObj->startSound(0x1eu, 0);
        } else {
            pHandle = pObj->startSound(0x1fu, 0);
        }
    } else {
        if (mode == 0) {
            pHandle = pObj->startSound(0x20u, 0);
        } else {
            pHandle = pObj->startSound(0x21u, 0);
        }
    }

    if (pHandle == NULL) {
        return;
    }

    f32 alpha = 0.5f * value + 0.5f;

    if (alpha > 1.0f) {
        alpha = 1.0f;
    }

    if (alpha < 0.0f) {
        alpha = 0.0f;
    }

    pHandle->SetVolume(alpha, 0);

    nw4r::snd::detail::BasicSound* pSound =
        pHandle->detail_GetAttachedSound();
    if (pSound != NULL) {
        pSound->SetPitch(0.2f * value + 0.9f);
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
    static u32 lbl_804BE960 = 0x12345678;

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
        pObj->startSound((u32)(index + 0x23), 0);

    if (pHandle == NULL) {
        return;
    }

    if (value > 1.0f) {
        value = 1.0f;
    }

    if (value < 0.0f) {
        value = 0.0f;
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
extern "C" void fn_80315C58(TRPSndObject<4, 4>* pObj, u32 soundId, int variant,
                            f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle = NULL;

    if (value < 0.002f) {
        return;
    }

    if (soundId == 0x11) {
        if (variant == 0) {
            pHandle = pObj->holdSound(0x11u, 0);
        } else {
            pHandle = pObj->holdSound(0x12u, 0);
        }
    }

    if (soundId == 0x13) {
        if (variant == 0) {
            pHandle = pObj->holdSound(0x13u, 0);
        } else {
            pHandle = pObj->holdSound(0x14u, 0);
        }
    }

    if (pHandle == NULL) {
        return;
    }

    f32 alpha = 2.0f * value;

    if (alpha > 1.0f) {
        alpha = 1.0f;
    }

    if (alpha < 0.0f) {
        alpha = 0.0f;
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
extern "C" void fn_80315A88(TRPSndObject<4, 4>* pObj, u32 id, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->startSound(id, 0);

    if (pHandle == NULL) {
        return;
    }

    if (mode == 0) {
        if (id == 2) {
            f32 alpha = 0.7f * value + 0.3f;

            if (alpha > 1.0f) {
                alpha = 1.0f;
            }

            if (alpha < 0.0f) {
                alpha = 0.0f;
            }

            pHandle->SetVolume(alpha, 0);
        } else {
            f32 alpha = 0.7f * value + 0.3f;

            if (alpha > 1.0f) {
                alpha = 1.0f;
            }

            if (alpha < 0.0f) {
                alpha = 0.0f;
            }

            pHandle->SetVolume(alpha, 0);
        }
    } else {
        if (id == 2) {
            f32 alpha = 0.7f * value + 0.3f;

            if (alpha > 1.0f) {
                alpha = 1.0f;
            }

            if (alpha < 0.0f) {
                alpha = 0.0f;
            }

            pHandle->SetVolume(alpha, 0);
        } else {
            f32 alpha = 0.7f * value + 0.3f;

            if (alpha > 0.8f) {
                alpha = 0.8f;
            }

            if (alpha < 0.0f) {
                alpha = 0.0f;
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
extern "C" void fn_80315998(TRPSndObject<4, 4>* pObj, u32 id, int count,
                            f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->startSound(id, 0);

    if (pHandle == NULL) {
        return;
    }

    if (count > 0x14) {
        count = 0x14;
    }

    f32 alpha = 0.5f * value + 0.5f;
    f32 scale = (-0.05f) * (f32)count + 1.0f;
    f32 result = alpha * scale + 0.1f;

    if (result > 1.0f) {
        result = 1.0f;
    }

    if (result < 0.0f) {
        result = 0.0f;
    }

    pHandle->SetVolume(result, 0);
}
