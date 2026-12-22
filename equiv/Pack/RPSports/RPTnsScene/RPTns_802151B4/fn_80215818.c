// Behaviour-equivalent tier: holds the sound named by a label in the object's
// matching or first free handle and sends its remote parameters.
#include <types.h>

#include <egg/core.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndMoveParam.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <nw4r/snd.h>

#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>

extern "C" f32 lbl_804C234C;

//! Finds the handle slot holding the given sound id
static inline nw4r::snd::SoundHandle* Unk8021633CFindById(
    Unk8021633CObj* pObj, u32 id) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() &&
            pObj->mHandles.mSoundHandles[i].GetId() == id) {
            return &pObj->mHandles.mSoundHandles[i];
        }
    }
    return NULL;
}

//! Finds the first free handle slot
static inline nw4r::snd::SoundHandle* Unk8021633CFindFree(
    Unk8021633CObj* pObj) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (!pObj->mHandles.mSoundHandles[i].IsAttachedSound()) {
            return &pObj->mHandles.mSoundHandles[i];
        }
    }
    return NULL;
}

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
