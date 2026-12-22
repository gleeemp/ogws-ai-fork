#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>

#include <nw4r/snd.h>

// Declarations of functions defined in other units
extern "C" void fn_80216B20();

/**
 * @brief Turns every attached sound of the actor down to its own volume
 *
 * @param pObj Sound actor
 */
extern "C" void fn_80215104(Unk80215054SndActor* pObj) {
    if (pObj->mVolume.update()) {
        s32 i;

        for (i = 0; i < pObj->mHandleCount; i++) {
            if (pObj->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pObj->mSoundHandles[i]);

                seqHandle.SetTrackVolume(0xFFFF, pObj->mVolume.getValue());
            }
        }
    }
}

/**
 * @brief Turns every attached sound of the actor down to its own volume
 *
 * @param pObj Sound actor
 */
extern "C" void fn_80215054(Unk80215054SndActor* pObj) {
    if (pObj->mVolume.update()) {
        s32 i;

        for (i = 0; i < pObj->mHandleCount; i++) {
            if (pObj->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pObj->mSoundHandles[i]);

                seqHandle.SetTrackVolume(0xFFFF, pObj->mVolume.getValue());
            }
        }
    }
}

/**
 * @brief Creates the context object of the tennis scene
 */
extern "C" void fn_80215000() {
    lbl_804BF768 = new Unk803C3870();
}

/**
 * @brief Destroys the context object of the tennis scene
 */
extern "C" void fn_80214FBC() {
    delete lbl_804BF768;
    lbl_804BF768 = NULL;
}

/**
 * @brief Deletes the context object of the tennis scene
 *
 * RPSndAudioMgr tears the scene's archive down before the game resources go, and
 * fn_80216B20 releases the object the scene manages; RP_DEBUG_STUB_2's destructor
 * runs last, as the base class's.
 */
Unk803C3870::~Unk803C3870() {
    RPSndAudioMgr::instance()->changeScene();
    RPUtlGameResourceMgr::destroy();
    fn_80216B20();
}
