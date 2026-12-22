// Behaviour-equivalent tier: the fallback sound start by label with a remote
// flag and index, written from the disassembly; certified by equiv_test, not
// by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSndUtility.h>

#include <nw4r/snd.h>

extern "C" nw4r::snd::SoundHandle* fn_80220034(TRPSndObject<4>* pObj,
                                               const char* pLabel, u32 a,
                                               u32 b) {
    if (pObj->mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::instance()->getPlayer().IsAvailable();

    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id != nw4r::snd::SoundArchive::INVALID_ID) {
        nw4r::snd::SoundHandle* pHandle = NULL;
        if (!pObj->BOOL_0x7C) {
            for (s32 i = 0; i < pObj->mHandleCount; i++) {
                if (pObj->mSoundHandles[i].IsAttachedSound() &&
                    pObj->mSoundHandles[i].GetId() == id) {
                    pHandle = &pObj->mSoundHandles[i];
                    break;
                }
            }
        }
        if (pHandle == NULL) {
            for (s32 i = 0; i < pObj->mHandleCount; i++) {
                if (!pObj->mSoundHandles[i].IsAttachedSound()) {
                    pHandle = &pObj->mSoundHandles[i];
                    break;
                }
            }
        }
        if (pHandle == NULL) {
            nw4r::snd::SoundArchive::SoundInfo info;
            const nw4r::snd::SoundArchive* pArchive =
                &RPSndUtility::getPlayer()->GetSoundArchive();
            u32 soundId = pObj->mSoundHandles[0].GetId();
            pArchive->ReadSoundInfo(soundId, &info);
            s32 minPriority = info.playerPriority;
            s32 minIndex = 0;
            for (s32 i = 1; i < pObj->mHandleCount; i++) {
                soundId = pObj->mSoundHandles[i].GetId();
                pArchive->ReadSoundInfo(soundId, &info);
                if (minPriority > info.playerPriority) {
                    minPriority = info.playerPriority;
                    minIndex = i;
                }
            }
            pArchive->ReadSoundInfo(id, &info);
            if (minPriority > info.playerPriority) {
                pHandle = &pObj->mSoundHandles[minIndex];
            }
        }
        if (pHandle != NULL) {
            pObj->startSoundWithRemotePlayer(pHandle, id, a, b);
            return pHandle;
        }
    }
    return NULL;
}
