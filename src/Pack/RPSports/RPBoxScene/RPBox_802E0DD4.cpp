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
 * Declared in RPBoxSoundActor.h. fn_802E0DE0 sets it, fn_802E0DD4 clears it, and
 * every sound started here reads it to pick between the normal and the slow set.
 */
u32 lbl_804BF960;

/**
 * @brief Updates the boxing scene effect
 *
 * @param pObj Unknown object
 * @param arg Unknown argument
 */
extern "C" void fn_802E1A3C(RPBoxSoundActor* pObj, int arg) {
    nw4r::snd::SoundHandle* pHandle =
        pObj->startSound((u32)arg, 0);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(1.0f);
        pHandle->SetVolume(0.85f, 0);
    } else {
        pHandle->SetPitch(0.2f);
        pHandle->SetVolume(1.0f, 0);
    }
}

/**
 * @brief Updates the boxing scene effect
 *
 * @param pObj Unknown object
 * @param value Effect scale
 * @param arg Unknown argument
 */
extern "C" void fn_802E18F0(RPBoxSoundActor* pObj, f32 value, int arg) {
    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        pObj->holdSound((u32)arg, 0);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(0.25f * value +
                                                      0.75f);
        pHandle->SetVolume(0.85f * (0.75f * value + 0.25f), 0);
    } else {
        pHandle->SetPitch(0.2f * (0.25f * value + 0.75f));
        pHandle->SetVolume(0.75f * value + 0.25f, 0);
    }

    nw4r::snd::detail::SeqSound::WriteGlobalVariable(
        1, (s16)(10.0f * value));
}

/**
 * @brief Updates the boxing scene effect
 *
 * @param rHolder Holder object
 * @param arg Unknown argument
 * @param value Effect scale
 */
extern "C" void fn_802E17C4(RPBoxSoundActor& rHolder, int arg, f32 value) {
    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        rHolder.startSound((u32)arg, 0);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(0.25f * value +
                                                      0.75f);
        pHandle->SetVolume(0.85f *
                       (0.25f * value + 0.75f), 0);
    } else {
        pHandle->SetPitch(0.2f * (0.25f * value + 0.75f));
        pHandle->SetVolume(0.25f * value + 0.75f, 0);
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
extern "C" void fn_802E15AC(RPBoxSoundActor* pObj, s32 arg, f32 value) {
    static u32 lbl_804BE900 = 0x12345678;

    nw4r::snd::SoundHandle* pHandle = NULL;

    if (value < 0.002f) {
        return;
    }

    u32 rnd = lbl_804BE900 * 0x19660D + 0x3C6EF35F;
    lbl_804BE900 = rnd;
    s32 r = (s32)(rnd >> 16) >> 14;
    s32 sel;

    if ((pObj->mUnk94 & 1) == 1) {
        if ((u16)r == 3 && pObj->mUnk98 == 0 && pObj->mUnk9C == 0) {
            sel = 0;
            pObj->mUnk98 = 1;
        } else {
            sel = 1;
            pObj->mUnk98 = 0;
        }
    } else {
        if ((u16)r == 3 && pObj->mUnk98 == 0 && pObj->mUnk9C == 0) {
            sel = 2;
            pObj->mUnk9C = 1;
        } else {
            sel = 3;
            pObj->mUnk9C = 0;
        }
    }
    pObj->mUnk94++;

    switch (arg) {
    case 0:
        pHandle = pObj->startSound((u32)(sel + 0x44), 0);
        break;
    case 1:
        pHandle = pObj->startSound((u32)(sel + 0x48), 0);
        break;
    }

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(1.0f);
        pHandle->SetVolume(0.85f * (0.75f * value + 0.25f), 0);
    } else {
        pHandle->SetPitch(0.2f);
        pHandle->SetVolume(0.75f * value + 0.25f, 0);
    }
}

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param arg Unknown argument
 * @param value Scale value
 */
extern "C" void fn_802E1118(RPBoxSoundActor* pObj, u32 arg, f32 value) {
    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        pObj->startSound((u32)arg, 0);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(1.0f);
        if (arg == 0x4C) {
            pHandle->SetVolume(0.85f * (0.5f * value + 0.5f), 0);
        }
        pHandle->SetVolume(0.85f * (0.75f * value + 0.25f), 0);
    } else {
        pHandle->SetPitch(0.2f);
        pHandle->SetVolume(0.75f * value + 0.25f, 0);
    }

    nw4r::snd::detail::SeqSound::WriteGlobalVariable(
        1, (s16)(10.0f * value));
}

/**
 * @brief Updates the boxing scene sound effect
 *
 * @param pObj Unknown object
 * @param value Effect scale
 * @param arg Unknown argument
 */
extern "C" void fn_802E0DEC(RPBoxSoundActor* pObj, f32 value, int arg) {
    if (value < 0.002f) {
        return;
    }

    nw4r::snd::SoundHandle* pHandle =
        pObj->holdSound((u32)arg, 0);

    if (pHandle == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        pHandle->SetPitch(1.0f);
        pHandle->SetVolume(0.85f * (0.75f * value + 0.25f), 0);
    } else {
        pHandle->SetPitch(0.2f);
        pHandle->SetVolume(0.75f * value + 0.25f, 0);
    }

    nw4r::snd::detail::SeqSound::WriteGlobalVariable(
        1, (s16)(10.0f * value));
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
