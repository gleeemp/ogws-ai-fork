#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_801FAC10(void* pObj);
extern "C" void fn_801FAC60(void* pObj);

/**
 * @brief Object operated on by this unit
 */
struct Unk801EE354 {
    u8 pad_00[0x44]; // at 0x0
    s32 unk44;       // at 0x44
    u8 pad_48[0x10]; // at 0x48
    s32 unk58;       // at 0x58
    u8 pad_5C[0x38]; // at 0x5C
    void* unk94;     // at 0x94
};

/**
 * @brief Stores the value unless the object is in state 1
 *
 * @param pObj Object to update
 * @param value Value to store
 */
extern "C" void fn_801EE518(Unk801EE354* pObj, s32 value) {
    if (pObj->unk44 == 1) {
        return;
    }

    pObj->unk58 = value;
}

/**
 * @brief Forwards the object at 0x94 to another function
 *
 * @param pObj Object to forward
 */
extern "C" void fn_801EE838(Unk801EE354* pObj) {
    fn_801FAC10(pObj->unk94);
}

/**
 * @brief Forwards the object at 0x94 to another function
 *
 * @param pObj Object to forward
 */
extern "C" void fn_801EE840(Unk801EE354* pObj) {
    fn_801FAC60(pObj->unk94);
}

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <nw4r/snd/snd_SoundHandle.h>

/**
 * @brief View of the audio manager up to the stream handle
 */
struct UnkAudioMgrView {
    u8 pad_00[0x924];              // at 0x0
    nw4r::snd::SoundHandle mHandleStream; // at 0x924
};

/**
 * @brief Stops the stream once it has played long enough
 */
extern "C" s32 fn_801EE354() {
    if (!((UnkAudioMgrView*)RPSndAudioMgr::instance())->mHandleStream.IsAttachedSound()) {
        return 0;
    }
    if (RPSndAudioMgr::instance()->getStreamPlaySecond() >= 0x258) {
        if (((UnkAudioMgrView*)RPSndAudioMgr::instance())->mHandleStream.IsAttachedSound()) {
            ((UnkAudioMgrView*)RPSndAudioMgr::instance())->mHandleStream.Stop(0x258);
        }
        return 1;
    }
    return 0;
}
