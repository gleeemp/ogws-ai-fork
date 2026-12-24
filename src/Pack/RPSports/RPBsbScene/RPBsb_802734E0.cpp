#include <Pack/RPSports/RPBsbScene/RPBsbField.h>

#include <nw4r/snd.h>

/**
 * @brief Scales, clamps and sets the volume of the sound of an index
 */
extern "C" void fn_802736DC(RPBsbSoundObject* pObj, s32 arg, f32 farg) {
    nw4r::snd::SoundHandle* pHandle = NULL;

    switch (arg) {
    case 0:
        pHandle = pObj->unk60(0x14, 0);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        pHandle = pObj->unk60(0x14, 0);
        break;
    case 5:
    case 8:
    case 9:
        pHandle = pObj->unk60(0x12, 0);
        break;
    case 6:
    case 7:
        pHandle = pObj->unk60(0x13, 0);
        break;
    case 0xA:
    case 0xB:
    case 0xC:
        pHandle = pObj->unk60(0x15, 0);
        break;
    }

    if (pHandle != NULL) {
        f32 value = 0.3f * farg + 0.7f;

        if (value < 0.0f) {
            value = 0.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        pHandle->SetVolume(value, 0);
    }
}

/**
 * @brief Scales, clamps and sets the volume of a held sound
 */
extern "C" void fn_80273638(RPBsbSoundObject* pObj, s32 arg4, f32 farg) {
    nw4r::snd::SoundHandle* pHandle;
    f32 value = 0.0f;

    if (!(farg < 0.25f)) {
        pHandle = pObj->unk7C(arg4, 0);
        if (pHandle != NULL) {
            value = 0.6f * farg + 0.4f;
            if (value < 0.0f) {
                value = 0.0f;
            }
            if (value > 1.0f) {
                value = 1.0f;
            }
            pHandle->SetVolume(value, 0);
        }
    }
}

/**
 * @brief Clamps and sets the volume of a sound, scaled for most sounds
 */
extern "C" void fn_8027357C(RPBsbSoundObject* pObj, u32 arg4, s32 arg5, f32 farg) {
    nw4r::snd::SoundHandle* pHandle;
    f32 value = 0.0f;

    pObj->mUnk80 = arg5;
    pHandle = pObj->unk5C(arg4, 0);
    if (pHandle != NULL) {
        if (arg4 == 0x11) {
            value = farg;
        }
        if (arg4 == 0x10) {
            value = farg;
        } else {
            value = 0.6f * farg + 0.4f;
        }
        if (value < 0.0f) {
            value = 0.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        pHandle->SetVolume(value, 0);
    }
}

/**
 * @brief Scales, clamps and sets the volume of a sound
 */
extern "C" void fn_802734E0(RPBsbSoundObject* pObj, s32 arg4, s32 arg5, f32 farg) {
    nw4r::snd::SoundHandle* pHandle;
    f32 value = 0.0f;

    pObj->mUnk80 = arg5;
    pHandle = pObj->unk5C(arg4, 0);
    if (pHandle != NULL) {
        value = 0.7f * farg + 0.3f;
        if (value < 0.0f) {
            value = 0.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        pHandle->SetVolume(value, 0);
    }
}
