#include <Pack/RPAudio.h>
#include <types.h>

/**
 * @brief Object whose member at 0x30 is a move value
 */
struct Unk802EE8BCObj {
    u8 pad_00[0x30];          // at 0x0
    RPSndMoveValueF32 mMove;   // at 0x30
};

/**
 * @brief Sound handle with a virtual table
 */
class Unk802EE8C4Sound {
public:
    virtual void mUnk08(); // at 0x8
    virtual void mUnk0C(); // at 0xC
    virtual void mUnk10(); // at 0x10
    virtual void mUnk14(); // at 0x14
    virtual void mUnk18(void* pArg); // at 0x18
};

/**
 * @brief Object holding an array of sound handles
 */
struct Unk802EE8C4Obj {
    u8 pad_00[0x50];              // at 0x0
    s32 mCount;                   // at 0x50
    u8 pad_54[0x4];               // at 0x54
    Unk802EE8C4Sound* mpItems[1];  // at 0x58
};

/**
 * @brief Sound handle with an id field
 */
struct Unk802EE8C4SoundView {
    u8 pad_00[0x78]; // at 0x0
    u32 mId;         // at 0x78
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

// Declarations of data defined in other units
extern const f32 lbl_804C51E0;
extern u8* spSoundArchivePlayer__12RPSndUtility;
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void* spInstance__15RPSndSpeakerMgr;

// Declarations of functions defined in other units
extern "C" void*
GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(void* pPlayer);
extern "C" void
detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pSound, void* pHandle, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);
extern "C" void
detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pSound, void* pHandle, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);
extern "C" void
detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pSound, void* pHandle, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);
extern "C" u32 getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
    void* pMgr, void* pArchive, u32 id);
extern "C" void setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
    void* pMgr, void* pHandle, u32 playerFlag, f32 a, f32 b, f32 c);

/**
 * @brief Holds a sound with remote parameters
 *
 * @param p Handles
 * @param pHandle Sound handle
 * @param id Sound id
 * @param playerFlag Player flag
 * @param index Handle index
 */
extern "C" void fn_802EE5A0(u8* p, void* pHandle, u32 id, u32 playerFlag,
                            u32 index) {
    detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        *(void**)(p + index * 4), pHandle, id, NULL, NULL, NULL);
    void* pMgr = spInstance__13RPSndAudioMgr;
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        pMgr,
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        id);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pHandle, playerFlag, fA, fC, fB);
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
extern "C" void fn_802EE688(u8* p, u32* pHandle, u32 id, u32 playerFlag,
                            u32 index) {
    u32 sound = *pHandle;
    if (sound != 0) {
        if (sound != 0) {
            ((Unk802EE8C4Sound*)(void*)sound)->mUnk18(NULL);
        }
    }
    detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        *(void**)(p + index * 4), pHandle, id, NULL, NULL, NULL);
    void* pMgr = spInstance__13RPSndAudioMgr;
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        pMgr,
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        id);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pHandle, playerFlag, fA, fC, fB);
    }
}

/**
 * @brief Prepares a sound with remote parameters
 *
 * @param p Handles
 * @param pHandle Sound handle
 * @param id Sound id
 * @param index Handle index
 */
extern "C" void fn_802EE798(u8* p, u32* pHandle, u32 id, u32 index) {
    u32 sound = *pHandle;
    if (sound != 0) {
        if (sound != 0) {
            ((Unk802EE8C4Sound*)(void*)sound)->mUnk18(NULL);
        }
    }
    detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        *(void**)(p + index * 4), pHandle, id, NULL, NULL, NULL);
    void* pMgr = spInstance__13RPSndAudioMgr;
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        pMgr,
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        id);
    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pHandle, *(u32*)(p + 0x90), fA, fC,
            fB);
    }
}

extern "C" u32 ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
    void* pArchive, const char* pLabel);

/**
 * @brief Calls a virtual function of the handles matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param pArg Argument
 */
extern "C" void fn_802EE94C(Unk802EE8C4Obj* pObj, const char* pLabel,
                           void* pArg) {
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id == (u32)-1) {
        return;
    }
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk802EE8C4Sound* pSound = pObj->mpItems[i];
        if (pSound != NULL &&
            (pSound != NULL ? ((Unk802EE8C4SoundView*)pSound)->mId : (u32)-1) ==
                id &&
            pSound != NULL) {
            pSound->mUnk18(pArg);
        }
    }
}

/**
 * @brief Returns the unit's default volume
 */
extern "C" f32 fn_802EE580() {
    return lbl_804C51E0;
}

/**
 * @brief Returns the unit's default volume
 */
extern "C" f32 fn_802EE588() {
    return lbl_804C51E0;
}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_802EE590() {
    return 0;
}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_802EE598() {
    return 0;
}

/**
 * @brief Returns the value at 0x44
 */
extern "C" f32 fn_802EE8B4(Unk802EE8B4Obj* pObj) {
    return pObj->mUnk44;
}

/**
 * @brief Forwards to the move value at 0x30
 */
extern "C" void fn_802EE8BC(Unk802EE8BCObj* pObj, f32 value, u32 frame) {
    pObj->mMove.moveValue(value, frame);
}

/**
 * @brief Calls a virtual on every sound handle
 */
extern "C" void fn_802EE8C4(Unk802EE8C4Obj* pObj, void* pArg) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk802EE8C4Sound* pSound = pObj->mpItems[i];

        if (pSound != NULL && pSound != NULL) {
            pSound->mUnk18(pArg);
        }
    }
}

/**
 * @brief Calls a virtual on every sound handle matching an id
 */
extern "C" void fn_802EE9FC(Unk802EE8C4Obj* pObj, u32 id, void* pArg) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk802EE8C4Sound* pSound = pObj->mpItems[i];
        if (pSound != NULL &&
            (pSound != NULL ? ((Unk802EE8C4SoundView*)pSound)->mId : (u32)-1) == id &&
            pSound != NULL) {
            pSound->mUnk18(pArg);
        }
    }
}

/**
 * @brief Calls a virtual on every sound handle matching an id
 */
extern "C" void fn_802EEA8C(Unk802EE8C4Obj* pObj, u32 id, void* pArg) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk802EE8C4Sound* pSound = pObj->mpItems[i];
        if (pSound != NULL &&
            (pSound != NULL ? ((Unk802EE8C4SoundView*)pSound)->mId : (u32)-1) == id &&
            pSound != NULL) {
            pSound->mUnk18(pArg);
        }
    }
}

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
 * @brief Configures the reverb of the boxing sound effects
 *
 * @param pObj Object
 * @param arg1 Whether the reverb is already configured
 */
extern "C" void fn_802EE324(u8* pObj, s32 arg1) {
    switch (arg1) {
    case 0: {
        u8* pAudio = *(u8**)(pObj + 0x14);

        *(s32*)(pAudio + 0x6C8) = 0x20;
        *(f32*)(pAudio + 0x788) = lbl_804C51E4;
        *(f32*)(pAudio + 0x78C) = lbl_804C51E8;
        *(f32*)(pAudio + 0x790) = lbl_804C51EC;
        *(s32*)(pAudio + 0x6F0) = 0x20;
        *(f32*)(pAudio + 0x7C4) = lbl_804C51E4;
        *(f32*)(pAudio + 0x7C8) = lbl_804C51E8;
        *(f32*)(pAudio + 0x7CC) = lbl_804C51EC;
        *(s32*)(pAudio + 0x718) = 0x20;
        *(f32*)(pAudio + 0x800) = lbl_804C51E4;
        *(f32*)(pAudio + 0x804) = lbl_804C51E8;
        *(f32*)(pAudio + 0x808) = lbl_804C51EC;
        *(s32*)(pAudio + 0x740) = 0x20;
        *(f32*)(pAudio + 0x83C) = lbl_804C51E4;
        *(f32*)(pAudio + 0x840) = lbl_804C51E8;
        *(f32*)(pAudio + 0x844) = lbl_804C51EC;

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
