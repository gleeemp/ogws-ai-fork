#include <Pack/RPAudio.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSndActor.h>
#include <types.h>

/**
 * @brief Object whose member at 0x30 is a move value
 */
struct Unk802EE8BCObj {
    u8 pad_00[0x30];          // at 0x0
    RPSndMoveValueF32 mMove;   // at 0x30
};

/**
 * @brief Object read by fn_802EE8B4
 */
struct Unk802EE8B4Obj {
    u8 pad_00[0x44]; // at 0x0
    f32 mUnk44;      // at 0x44
};

/**
 * @brief Sound set interface
 */
class IRPSoundSet {
public:
    virtual BOOL isSoundReady(); // at 0x8
};

/**
 * @brief Object holding an array of sound handles
 */
struct Unk802EE420Obj {
    u8 pad_00[0x20];                  // at 0x0
    IRPSoundSet mSoundSet;            // at 0x20
    u8 pad_24[0x10];                  // at 0x24
    f32 mVolume;                      // at 0x34
    u8 pad_38[0x8];                   // at 0x38
    s32 mCount;                       // at 0x40
    u8 pad_44[0x4];                   // at 0x44
    nw4r::snd::SoundHandle handles[]; // at 0x48
};

// Declarations of data defined in other units
extern const f32 lbl_804C51E0;

// Declarations of data defined in other units
extern const f32 lbl_804C51E4;
extern const f32 lbl_804C51E8;
extern const f32 lbl_804C51EC;
extern const f32 lbl_804C51F0;
extern const f32 lbl_804C51F4;
extern const f32 lbl_804C51F8;
extern const f32 lbl_804C51FC;
extern const f32 lbl_804C5200;
extern const f32 lbl_804C5204;

/**
 * @brief Reverb configuration arguments
 */
struct Unk802EE324Args {
    s32 m00;                                      // at 0x0
    f32 m04;                                      // at 0x4
    f32 m08;                                      // at 0x8
    f32 m0C;                                      // at 0xC
    nw4r::snd::FxReverbHi::ReverbHiParam mParam;   // at 0x10
};

/**
 * @brief Sound effect object with a virtual configuration entry
 * @details Object at vtable lbl_803C93E8, created by fn_802EE1DC: an
 * EGG::Disposer holding the audio manager at 0x14.
 */
class Unk802EE324Obj : public EGG::Disposer {
public:
    virtual void setFx(s32 arg); // at 0xC

public:
    s32 mUnk10;               // at 0x10
    RPSndAudioMgr* mpAudioMgr; // at 0x14
};

/**
 * @brief Calls a virtual on every sound handle matching an id
 */
extern "C" void fn_802EEA8C(Unk802EEB1CObj* pObj, u32 id, int frames) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() &&
            pObj->mHandles.mSoundHandles[i].GetId() == id) {
            pObj->mHandles.mSoundHandles[i].Stop(frames);
        }
    }
}

/**
 * @brief Calls a virtual on every sound handle matching an id
 */
extern "C" void fn_802EE9FC(Unk802EEB1CObj* pObj, u32 id, int frames) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() &&
            pObj->mHandles.mSoundHandles[i].GetId() == id) {
            pObj->mHandles.mSoundHandles[i].Stop(frames);
        }
    }
}

/**
 * @brief Stops the handles matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param frames Fade out time
 */
extern "C" void fn_802EE94C(Unk802EEB1CObj* pObj, const char* pLabel,
                           int frames) {
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id == (u32)-1) {
        return;
    }
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound() &&
            pObj->mHandles.mSoundHandles[i].GetId() == id) {
            pObj->mHandles.mSoundHandles[i].Stop(frames);
        }
    }
}

/**
 * @brief Stops every attached sound handle
 */
extern "C" void fn_802EE8C4(Unk802EEB1CObj* pObj, int frames) {
    for (s32 i = 0; i < pObj->mHandles.mHandleCount; i++) {
        if (pObj->mHandles.mSoundHandles[i].IsAttachedSound()) {
            pObj->mHandles.mSoundHandles[i].Stop(frames);
        }
    }
}

/**
 * @brief Forwards to the move value at 0x30
 */
extern "C" void fn_802EE8BC(Unk802EE8BCObj* pObj, f32 value, u32 frame) {
    pObj->mMove.moveValue(value, frame);
}

/**
 * @brief Returns the value at 0x44
 */
extern "C" f32 fn_802EE8B4(Unk802EE8B4Obj* pObj) {
    return pObj->mUnk44;
}

/**
 * @brief Prepares a sound with remote parameters
 *
 * @param p Handles
 * @param pHandle Sound handle
 * @param id Sound id
 * @param index Handle index
 */
extern "C" void fn_802EE798(Unk802EEB1CObj* pObj,
                            nw4r::snd::SoundHandle* pHandle, u32 id,
                            s32 index) {
    if (pHandle->IsAttachedSound()) {
        pHandle->Stop(0);
    }
    pObj->mSound3DActors[index]->PrepareSound(pHandle, id);

    u32 param = RPSndAudioMgr::instance()->getUserParam(
        RPSndUtility::getPlayer()->GetSoundArchive(), id);

    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        RPSndSpeakerMgr::instance()->setRemoteSend(
            pHandle, pObj->mRemoteFlag, fA, fC, fB);
    }
}

/**
 * @brief Starts a sound with remote parameters
 *
 * @param p Handles
 * @param pHandle Sound handle
 * @param id Sound id
 * @param playerFlag Player flag
 * @param index Handle index
 */
extern "C" void fn_802EE688(Unk802EEB1CObj* pObj,
                            nw4r::snd::SoundHandle* pHandle, u32 id,
                            u32 playerFlag, s32 index) {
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
        RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, playerFlag, fA, fC,
                                                   fB);
    }
}

/**
 * @brief Holds a sound with remote parameters
 *
 * @param p Handles
 * @param pHandle Sound handle
 * @param id Sound id
 * @param playerFlag Player flag
 * @param index Handle index
 */
extern "C" void fn_802EE5A0(Unk802EEB1CObj* pObj,
                            nw4r::snd::SoundHandle* pHandle, u32 id,
                            u32 playerFlag, s32 index) {
    pObj->mSound3DActors[index]->HoldSound(pHandle, id);

    u32 param = RPSndAudioMgr::instance()->getUserParam(
        RPSndUtility::getPlayer()->GetSoundArchive(), id);

    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, playerFlag, fA, fC,
                                                   fB);
    }
}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_802EE598() {
    return 0;
}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_802EE590() {
    return 0;
}

/**
 * @brief Returns the unit's default volume
 */
extern "C" f32 fn_802EE588() {
    return lbl_804C51E0;
}

/**
 * @brief Returns the unit's default volume
 */
extern "C" f32 fn_802EE580() {
    return lbl_804C51E0;
}

/**
 * @brief Applies the object volume to all of its sound handles
 *
 * @param pObj Object
 */
extern "C" void fn_802EE4D0(Unk802EE420Obj* pObj) {
    if (pObj->mSoundSet.isSoundReady()) {
        for (s32 i = 0; i < pObj->mCount; i++) {
            if (pObj->handles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pObj->handles[i]);

                seqHandle.SetTrackVolume(0xFFFF, pObj->mVolume);
            }
        }
    }
}

/**
 * @brief Applies the object volume to all of its sound handles
 *
 * @param pObj Object
 */
extern "C" void fn_802EE420(Unk802EE420Obj* pObj) {
    if (pObj->mSoundSet.isSoundReady()) {
        for (s32 i = 0; i < pObj->mCount; i++) {
            if (pObj->handles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pObj->handles[i]);

                seqHandle.SetTrackVolume(0xFFFF, pObj->mVolume);
            }
        }
    }
}

/**
 * @brief Configures the reverb of the boxing sound effects
 *
 * @param pObj Object
 * @param arg1 Whether the reverb is already configured
 */
extern "C" void fn_802EE324(Unk802EE324Obj* pObj, s32 arg1) {
    switch (arg1) {
    case 0: {
        RPSndAudioMgr* pAudio = pObj->mpAudioMgr;

        pAudio->getSound3DManager(0).SetMaxPriorityReduction(0x20);
        pAudio->getSound3DListener(0).SetInteriorSize(lbl_804C51E4);
        pAudio->getSound3DListener(0).SetMaxVolumeDistance(lbl_804C51E8);
        pAudio->getSound3DListener(0).SetUnitDistance(lbl_804C51EC);
        pAudio->getSound3DManager(1).SetMaxPriorityReduction(0x20);
        pAudio->getSound3DListener(1).SetInteriorSize(lbl_804C51E4);
        pAudio->getSound3DListener(1).SetMaxVolumeDistance(lbl_804C51E8);
        pAudio->getSound3DListener(1).SetUnitDistance(lbl_804C51EC);
        pAudio->getSound3DManager(2).SetMaxPriorityReduction(0x20);
        pAudio->getSound3DListener(2).SetInteriorSize(lbl_804C51E4);
        pAudio->getSound3DListener(2).SetMaxVolumeDistance(lbl_804C51E8);
        pAudio->getSound3DListener(2).SetUnitDistance(lbl_804C51EC);
        pAudio->getSound3DManager(3).SetMaxPriorityReduction(0x20);
        pAudio->getSound3DListener(3).SetInteriorSize(lbl_804C51E4);
        pAudio->getSound3DListener(3).SetMaxVolumeDistance(lbl_804C51E8);
        pAudio->getSound3DListener(3).SetUnitDistance(lbl_804C51EC);

        Unk802EE324Args args;

        args.m00 = 0x20;
        args.m04 = lbl_804C51E4;
        args.m08 = lbl_804C51E8;
        args.m0C = lbl_804C51EC;
        args.mParam.preDelayTime = lbl_804C51F0;
        args.mParam.fusedTime = lbl_804C51F4;
        args.mParam.coloration = lbl_804C51F8;
        args.mParam.damping = lbl_804C51FC;
        args.mParam.crossTalk = lbl_804C5200;
        args.mParam.outGain = lbl_804C5204;

        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

        if (nw4r::snd::detail::AxManager::GetInstance().GetOutputMode() ==
            nw4r::snd::OUTPUT_MODE_DPL2) {
            pMgr->setFxReverbHiDpl2(
                nw4r::snd::AUX_A,
                (const nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*)&args.mParam);
        } else {
            pMgr->setFxReverbHi(nw4r::snd::AUX_A, &args.mParam);
        }
        break;
    }
    default:
        return;
    }
}
