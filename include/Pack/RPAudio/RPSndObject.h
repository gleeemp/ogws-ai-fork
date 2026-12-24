#ifndef RP_AUDIO_SND_OBJECT_H
#define RP_AUDIO_SND_OBJECT_H
#include <Pack/types_pack.h>

#include <Pack/RPAssert.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndMoveParam.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <Pack/RPAudio/RPSndUtility.h>

#include <egg/audio.h>
#include <egg/core.h>

#include <nw4r/snd.h>
#include <nw4r/ut.h>

//! @addtogroup rp_audio
//! @{

/******************************************************************************
 *
 * RPSndAudioActorBase
 *
 ******************************************************************************/

/**
 * @brief Base class for managed audio actors
 */
class RPSndAudioActorBase : public EGG::Disposer {
    friend class RPSndObjMgr;

public:
    RPSndAudioActorBase(UNKWORD arg0) {
        mIsSilenced = false;
        WORD_0x14 = arg0;
        nw4r::ut::List_Append(&sActorList, this);
    }

    virtual ~RPSndAudioActorBase() { // at 0x8
        nw4r::ut::List_Remove(&sActorList, this);
    }

    virtual void stopSound(u32 id, int frames) = 0;            // at 0xC
    virtual void stopSound(unsigned int id, int frames) = 0;   // at 0x10
    virtual void stopSound(const char* pName, int frames) = 0; // at 0x14
    virtual void stopAllSound(int frames) = 0;                 // at 0x18

    virtual void setActorVolume(f32 volume, int frames) = 0; // at 0x1C
    virtual void update() = 0;                               // at 0x20

    static void initList() {
        NW4R_UT_LIST_INIT(sActorList, RPSndAudioActorBase);
    }

    static nw4r::ut::List& getActorList() {
        return sActorList;
    }

public:
    bool mIsSilenced;  // at 0x10
    UNKWORD WORD_0x14; // at 0x14

    NW4R_UT_LIST_LINK_DECL(); // at 0x18

    RPSndMoveValueF32 mVolume; // at 0x20

private:
    static nw4r::ut::List sActorList;
};

/******************************************************************************
 *
 * TRPSndAudioHandles
 *
 ******************************************************************************/

template <int N> class TRPSndAudioHandles {
public:
    TRPSndAudioHandles() {
        mHandleCount = N;
        unkC = N;
    }

    ~TRPSndAudioHandles() {
        mHandleCount = 0;
        unkC = 0;
    }

    virtual f32 getOuterVolume() {
        return 1.0f;
    } // at 0x8

    virtual f32 getOuterPitch() {
        return 1.0f;
    } // at 0xC

    /**
     * @brief Stops the sound on a handle, so that another one can play there
     *
     * @param index Handle index
     * @return The handle
     */
    nw4r::snd::SoundHandle* stopHandle(s32 index) {
#line 159
        RP_ASSERT(index<mHandleCount);

        if (index < mHandleCount) {
            if (mSoundHandles[index].IsAttachedSound()) {
                mSoundHandles[index].Stop(0);
            }
            return &mSoundHandles[index];
        }

        return NULL;
    }

    /**
     * @brief Gets a handle, whatever it plays
     *
     * @param index Handle index
     * @return The handle
     */
    nw4r::snd::SoundHandle* getHandle(s32 index) {
#line 172
        RP_ASSERT(index<mHandleCount);

        if (index < mHandleCount) {
            return &mSoundHandles[index];
        }

        return NULL;
    }

    /**
     * @brief Finds the first handle that plays nothing
     *
     * @return The handle, or NULL
     */
    nw4r::snd::SoundHandle* findFreeHandle() {
        for (s32 i = 0; i < mHandleCount; i++) {
            if (!mSoundHandles[i].IsAttachedSound()) {
                return &mSoundHandles[i];
            }
        }
        return NULL;
    }

    /**
     * @brief Finds the handle that plays a sound
     *
     * @param id Sound id
     * @return The handle, or NULL
     */
    nw4r::snd::SoundHandle* findSoundHandle(u32 id) {
        for (s32 i = 0; i < mHandleCount; i++) {
            if (mSoundHandles[i].IsAttachedSound() &&
                mSoundHandles[i].GetId() == id) {
                return &mSoundHandles[i];
            }
        }
        return NULL;
    }

    /**
     * @brief Finds the handle whose sound matters least
     *
     * @param id Sound id
     * @return The handle, or NULL if the sound matters no more than any other
     */
    nw4r::snd::SoundHandle* findLowPriorityHandle(u32 id) {
        nw4r::snd::SoundArchive::SoundInfo info;
        s32 minPriority;
        s32 minIndex;
        s32 i;
        const nw4r::snd::SoundArchive* pArchive;
        pArchive = &RPSndUtility::getPlayer()->GetSoundArchive();
        pArchive->ReadSoundInfo(mSoundHandles[0].GetId(), &info);
        minPriority = info.playerPriority;
        minIndex = 0;
        for (i = 1; i < mHandleCount; i++) {
            pArchive->ReadSoundInfo(mSoundHandles[i].GetId(), &info);
            if (minPriority > info.playerPriority) {
                minPriority = info.playerPriority;
                minIndex = i;
            }
        }
        pArchive->ReadSoundInfo(id, &info);
        if (minPriority > info.playerPriority) {
            return &mSoundHandles[minIndex];
        }
        return NULL;
    }

    /**
     * @brief Sets the volume of the sound on a handle
     *
     * @param pHandle Handle
     * @param volume Volume, scaled by the one of the actor
     */
    void setHandleVolume(nw4r::snd::SoundHandle* pHandle, f32 volume) {
        if (pHandle != NULL) {
            f32 value = volume * getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
    }

    /**
     * @brief Sets the pitch of the sound on a handle
     *
     * @param pHandle Handle
     * @param pitch Pitch, scaled by the one of the actor
     */
    void setHandlePitch(nw4r::snd::SoundHandle* pHandle, f32 pitch) {
        if (pHandle != NULL) {
            f32 value = pitch * getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }
    }

public:
    s32 mHandleCount; // at 0x4
    s32 unkC;         // at 0x8
    nw4r::snd::SoundHandle mSoundHandles[N]; // at 0xC
};

/******************************************************************************
 *
 * TRPSndAudioActorBaseWithHandles
 *
 ******************************************************************************/

template <int N1, int N2>
class TRPSndAudioActorBaseWithHandles : public RPSndAudioActorBase,
                                        public TRPSndAudioHandles<N1 + N2> {
public:
    TRPSndAudioActorBaseWithHandles(UNKWORD arg0) : RPSndAudioActorBase(arg0) {}

    virtual ~TRPSndAudioActorBaseWithHandles() {} // at 0x8

    virtual const nw4r::math::VEC3* get3DPosition(int /* idx */) { // at 0x10
        return NULL;
    }
};

/******************************************************************************
 *
 * TRPSndActor
 *
 ******************************************************************************/

/**
 * @brief Sound actor that plays every sound on handles of its own
 *
 * The baseball, bowling, golf and boxing scenes derive theirs from it.
 *
 * TODO(fork): placeholder name; no symbol names the class.
 */
template <int N1, int N2>
class TRPSndActor : public TRPSndAudioActorBaseWithHandles<N1, N2> {
public:
    TRPSndActor(UNKWORD arg0) : TRPSndAudioActorBaseWithHandles<N1, N2>(arg0) {}

    virtual ~TRPSndActor() {} // at 0x8

    /**
     * @brief Moves the volume and hands it to every handle
     */
    virtual void updateVolume(); // at 0x38

    /**
     * @brief Moves the volume and hands it to every handle
     */
    virtual void update(); // at 0x20

    /**
     * @brief Starts a sound in the first free handle
     */
    virtual nw4r::snd::SoundHandle* startSound(u32 id) { // at 0x3C
        RPSndAudioMgr* pMgr;

        if (this->mIsSilenced) {
            return NULL;
        }

        nw4r::snd::SoundHandle* pHandle = this->findFreeHandle();
        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->StartSound(pHandle, id);

            this->setHandleVolume(pHandle, 1.0f);
            this->setHandlePitch(pHandle, 1.0f);

            pMgr = RPSndAudioMgr::instance();
            u32 param = pMgr->getUserParam(
                RPSndUtility::getPlayer()->GetSoundArchive(), id);

            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 fC = (f32)(param >> 24) / 127.0f;
                RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, this->mRemoteFlag,
                                                           fA, fC, fB);
            }

            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Starts a sound in the first free handle, for the given remotes
     */
    virtual nw4r::snd::SoundHandle* startSound(u32 id, u32 playerFlag) { // at 0x40
        RPSndAudioMgr* pMgr;

        if (this->mIsSilenced) {
            return NULL;
        }

        nw4r::snd::SoundHandle* pHandle = this->findFreeHandle();
        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->StartSound(pHandle, id);

            this->setHandleVolume(pHandle, 1.0f);
            this->setHandlePitch(pHandle, 1.0f);

            pMgr = RPSndAudioMgr::instance();
            u32 param = pMgr->getUserParam(
                RPSndUtility::getPlayer()->GetSoundArchive(), id);

            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 fC = (f32)(param >> 24) / 127.0f;
                RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, playerFlag, fA,
                                                           fC, fB);
            }

            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Stops the sound at an index and starts a new one there
     */
    virtual nw4r::snd::SoundHandle* startSound(u32 id, s32 index) { // at 0x44
        RPSndAudioMgr* pMgr;

        if (this->mIsSilenced) {
            return NULL;
        }

        nw4r::snd::SoundHandle* pHandle = this->stopHandle(index);

        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->StartSound(pHandle, id);

            this->setHandleVolume(pHandle, 1.0f);
            this->setHandlePitch(pHandle, 1.0f);

            pMgr = RPSndAudioMgr::instance();
            u32 param = pMgr->getUserParam(
                RPSndUtility::getPlayer()->GetSoundArchive(), id);

            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 fC = (f32)(param >> 24) / 127.0f;
                RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, this->mRemoteFlag,
                                                           fA, fC, fB);
            }

            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Holds a sound in the handle that plays it
     */
    virtual nw4r::snd::SoundHandle* holdSound(u32 id) { // at 0x48
        RPSndAudioMgr* pMgr;

        nw4r::snd::SoundHandle* pHandle = findHandle(id);

        if (pHandle == NULL) {
            if (this->mIsSilenced) {
                return NULL;
            }
            pHandle = this->findFreeHandle();
        }

        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->HoldSound(pHandle, id);

            pMgr = RPSndAudioMgr::instance();
            u32 param = pMgr->getUserParam(
                RPSndUtility::getPlayer()->GetSoundArchive(), id);

            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 fC = (f32)(param >> 24) / 127.0f;
                RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, this->mRemoteFlag,
                                                           fA, fC, fB);
            }

            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Holds a sound in the handle that plays it
     */
    virtual nw4r::snd::SoundHandle* holdSound(unsigned int id) { // at 0x4C
        RPSndAudioMgr* pMgr;

        nw4r::snd::SoundHandle* pHandle = findHandle(id);

        if (pHandle == NULL) {
            if (this->mIsSilenced) {
                return NULL;
            }
            pHandle = this->findFreeHandle();
        }

        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->HoldSound(pHandle, id);

            pMgr = RPSndAudioMgr::instance();
            u32 param = pMgr->getUserParam(
                RPSndUtility::getPlayer()->GetSoundArchive(), id);

            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 fC = (f32)(param >> 24) / 127.0f;
                RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, this->mRemoteFlag,
                                                           fA, fC, fB);
            }

            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Holds a sound by label
     */
    virtual nw4r::snd::SoundHandle* holdSound(const char* pLabel) { // at 0x50
        nw4r::snd::SoundHandle* pHandle;
        u32 id = RPSndUtility::getPlayer()
                     ->GetSoundArchive()
                     .ConvertLabelStringToSoundId(pLabel);
        if (id != (u32)-1) {
            pHandle = findHandle(id);
            if (pHandle == NULL) {
                if (this->mIsSilenced) {
                    return NULL;
                }
                pHandle = this->findFreeHandle();
            }

            if (pHandle != NULL) {
                RPSndUtility::getPlayer()->HoldSound(pHandle, id);

                u32 param = getUserParam(pLabel);

                if ((param & 0xFFFF0000) != 0) {
                    f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                    f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                    f32 fC = (f32)(param >> 24) / 127.0f;
                    RPSndSpeakerMgr::instance()->setRemoteSend(
                        pHandle, this->mRemoteFlag, fA, fC, fB);
                }

                return pHandle;
            }
        }
        return NULL;
    }

    /**
     * @brief Holds a sound, for the given remotes
     */
    virtual nw4r::snd::SoundHandle* holdSound(u32 id, u32 playerFlag) { // at 0x54
        nw4r::snd::SoundHandle* pHandle = NULL;
        pHandle = findHandle(id);
        if (pHandle == NULL) {
            if (this->mIsSilenced) {
                return NULL;
            }
            pHandle = this->findFreeHandle();
        }
        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->HoldSound(pHandle, id);
            u32 param = RPSndAudioMgr::instance()->getUserParam(
                RPSndUtility::getPlayer()->GetSoundArchive(), id);
            if ((param & 0xFFFF0000) != 0) {
                f32 mainOut = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 muteOut = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 remoteOut = (f32)(param >> 24) / 127.0f;
                RPSndSpeakerMgr::instance()->setRemoteSend(
                    pHandle, playerFlag, mainOut, remoteOut, muteOut);
            }
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Holds a sound by label, for the given remotes
     */
    virtual nw4r::snd::SoundHandle* holdSound(const char* pLabel, u32 playerFlag) { // at 0x58
        nw4r::snd::SoundHandle* pHandle;
        u32 id = RPSndUtility::getPlayer()
                     ->GetSoundArchive()
                     .ConvertLabelStringToSoundId(pLabel);
        if (id != (u32)-1) {
            pHandle = findHandle(id);
            if (pHandle == NULL) {
                if (this->mIsSilenced) {
                    return NULL;
                }
                pHandle = this->findFreeHandle();
            }

            if (pHandle != NULL) {
                RPSndUtility::getPlayer()->HoldSound(pHandle, id);

                u32 param = getUserParam(pLabel);

                if ((param & 0xFFFF0000) != 0) {
                    f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                    f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                    f32 fC = (f32)(param >> 24) / 127.0f;
                    RPSndSpeakerMgr::instance()->setRemoteSend(
                        pHandle, playerFlag, fA, fC, fB);
                }

                return pHandle;
            }
        }
        return NULL;
    }

    /**
     * @brief Prepares a sound in the first free handle
     */
    virtual nw4r::snd::SoundHandle* prepareSound(u32 id) { // at 0x5C
        RPSndAudioMgr* pMgr;

        if (this->mIsSilenced) {
            return NULL;
        }

        nw4r::snd::SoundHandle* pHandle = this->findFreeHandle();
        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->PrepareSound(pHandle, id);

            this->setHandleVolume(pHandle, 1.0f);
            this->setHandlePitch(pHandle, 1.0f);

            pMgr = RPSndAudioMgr::instance();
            u32 param = pMgr->getUserParam(
                RPSndUtility::getPlayer()->GetSoundArchive(), id);

            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 fC = (f32)(param >> 24) / 127.0f;
                RPSndSpeakerMgr::instance()->setRemoteSend(
                    pHandle, this->mRemoteFlag, fA, fC, fB);
            }

            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Stops the sound at an index and prepares a new one there
     */
    virtual nw4r::snd::SoundHandle* prepareSound(u32 id, s32 index) { // at 0x60
        RPSndAudioMgr* pMgr;

        if (this->mIsSilenced) {
            return NULL;
        }

        nw4r::snd::SoundHandle* pHandle = this->stopHandle(index);

        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->PrepareSound(pHandle, id);

            this->setHandleVolume(pHandle, 1.0f);
            this->setHandlePitch(pHandle, 1.0f);

            pMgr = RPSndAudioMgr::instance();
            u32 param = pMgr->getUserParam(
                RPSndUtility::getPlayer()->GetSoundArchive(), id);

            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
                f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
                f32 fC = (f32)(param >> 24) / 127.0f;
                RPSndSpeakerMgr::instance()->setRemoteSend(
                    pHandle, this->mRemoteFlag, fA, fC, fB);
            }

            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Stops every handle that plays a sound
     */
    virtual void stopSound(u32 id, int frames) { // at 0xC
        for (s32 i = 0; i < this->mHandleCount; i++) {
            nw4r::snd::detail::BasicSound* pSound =
                this->mSoundHandles[i].detail_GetAttachedSound();
            if (pSound != NULL && (pSound ? pSound->GetId() : (u32)-1) == id) {
                if (pSound != NULL) {
                    pSound->Stop(frames);
                }
            }
        }
    }

    /**
     * @brief Stops every handle that plays a sound
     */
    virtual void stopSound(unsigned int id, int frames) { // at 0x10
        for (s32 i = 0; i < this->mHandleCount; i++) {
            nw4r::snd::detail::BasicSound* pSound =
                this->mSoundHandles[i].detail_GetAttachedSound();
            if (pSound != NULL && (pSound ? pSound->GetId() : (u32)-1) == id) {
                if (pSound != NULL) {
                    pSound->Stop(frames);
                }
            }
        }
    }

    /**
     * @brief Stops every handle that plays a sound, by label
     */
    virtual void stopSound(const char* pLabel, int frames) { // at 0x14
        u32 id = RPSndUtility::getPlayer()
                     ->GetSoundArchive()
                     .ConvertLabelStringToSoundId(pLabel);
        if (id == (u32)-1) {
            return;
        }
        for (s32 i = 0; i < this->mHandleCount; i++) {
            nw4r::snd::detail::BasicSound* pSound =
                this->mSoundHandles[i].detail_GetAttachedSound();
            if (pSound != NULL && (pSound ? pSound->GetId() : (u32)-1) == id) {
                if (pSound != NULL) {
                    pSound->Stop(frames);
                }
            }
        }
    }

    /**
     * @brief Stops every handle
     */
    virtual void stopAllSound(int frames) { // at 0x18
        for (s32 i = 0; i < this->mHandleCount; i++) {
            nw4r::snd::detail::BasicSound* pSound =
                this->mSoundHandles[i].detail_GetAttachedSound();
            if (pSound != NULL) {
                if (pSound != NULL) {
                    pSound->Stop(frames);
                }
            }
        }
    }

    /**
     * @brief Moves the volume of the actor
     */
    virtual void setActorVolume(f32 volume, int frames) { // at 0x1C
        this->mVolume.moveValue(volume, frames);
    }

    /**
     * @brief Gets the volume of the actor
     */
    virtual f32 getOuterVolume() { // at 0x64
        return this->mVolume.getValue();
    }

public:
    u32 mRemoteFlag; // after the handles

private:
    /**
     * @brief Finds the handle that plays a sound
     *
     * @param id Sound id
     * @return The handle, or NULL
     */
    nw4r::snd::SoundHandle* findHandle(u32 id) {
        for (s32 i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].detail_GetAttachedSound() != NULL &&
                (this->mSoundHandles[i].detail_GetAttachedSound()
                     ? this->mSoundHandles[i].detail_GetAttachedSound()->GetId()
                     : (u32)-1) == id) {
                return &this->mSoundHandles[i];
            }
        }
        return NULL;
    }

    /**
     * @brief Reads the user parameter of the sound with the given label
     */
    static u32 getUserParam(const char* pLabel) {
        u32 id = RPSndUtility::getPlayer()
                     ->GetSoundArchive()
                     .ConvertLabelStringToSoundId(pLabel);
        u32 param = 0;
        if (id != (u32)-1) {
            param = RPSndAudioMgr::instance()->getUserParam(
                RPSndUtility::getPlayer()->GetSoundArchive(), id);
        }
        return param;
    }
};

template <int N1, int N2> void TRPSndActor<N1, N2>::update() {
    if (this->mVolume.update()) {
        for (s32 i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(
                    &this->mSoundHandles[i]);

                seqHandle.SetTrackVolume(0xFFFF, this->mVolume.getValue());
            }
        }
    }
}

template <int N1, int N2> void TRPSndActor<N1, N2>::updateVolume() {
    if (this->mVolume.update()) {
        for (s32 i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(
                    &this->mSoundHandles[i]);

                seqHandle.SetTrackVolume(0xFFFF, this->mVolume.getValue());
            }
        }
    }
}

/******************************************************************************
 *
 * TRPSndAudio3DActor
 *
 ******************************************************************************/

template <int N>
class TRPSndAudio3DActor : public EGG::AudioSoundActorBaseWithCamera<N> {
public:
    TRPSndAudio3DActor(nw4r::snd::SoundArchivePlayer& rPlayer) {
        for (int i = 0; i < N; i++) {
#line 375
            RP_ASSERT(smCommon3DManager[i]);

            mSound3DActors[i] =
                new nw4r::snd::Sound3DActor(rPlayer, *smCommon3DManager[i]);
        }
    }

public:
    nw4r::snd::Sound3DActor* mSound3DActors[N]; // at 0x0
};

/******************************************************************************
 *
 * TRPSndObject
 *
 ******************************************************************************/

/**
 * @brief Sound object with a 3D actor for each camera
 *
 * @tparam N1 Number of 3D actors
 * @tparam N2 Number of handles on top of these
 */
template <int N1, int N2 = N1>
class TRPSndObject : public TRPSndAudio3DActor<N1>,
                     public TRPSndAudioActorBaseWithHandles<N1, N2> {
public:
    enum RemoteFlag {
        FLAG_REMOTE_1 = 1 << 0,
        FLAG_REMOTE_2 = 1 << 1,
        FLAG_REMOTE_3 = 1 << 2,
        FLAG_REMOTE_4 = 1 << 3,

        FLAG_REMOTE_ALL =
            FLAG_REMOTE_1 | FLAG_REMOTE_2 | FLAG_REMOTE_3 | FLAG_REMOTE_4
    };

public:
    TRPSndObject(nw4r::snd::SoundArchivePlayer& rPlayer,
                 nw4r::snd::Sound3DManager& /* rManager */,
                 u32 remoteFlag = FLAG_REMOTE_ALL)
        : TRPSndAudio3DActor<N1>(rPlayer),
          TRPSndAudioActorBaseWithHandles<N1, N2>(0),
          BOOL_0x7C(false),
          mRemoteFlag(remoteFlag) {}

    virtual ~TRPSndObject() {} // at 0x40

    virtual const nw4r::math::VEC3* get3DPosition(int idx) { // at 0x44
        return &this->mSound3DActors[idx]->GetPosition();
    }

    virtual void set3DPosition(const nw4r::math::VEC3& rPos) { // at 0x48
        for (int i = 0; i < N1; i++) {
            this->mSound3DActors[i]->SetPosition(rPos);
        }
    }

    /**
     * @brief Moves the volume and hands it to every handle
     */
    virtual void update() { // at 0x4C
        if (this->mVolume.update()) {
            for (s32 i = 0; i < this->mHandleCount; i++) {
                if (this->mSoundHandles[i].IsAttachedSound()) {
                    nw4r::snd::SeqSoundHandle seqHandle(
                        &this->mSoundHandles[i]);

                    seqHandle.SetTrackVolume(0xFFFF, this->mVolume.getValue());
                }
            }
        }
    }

    /**
     * @brief Starts a sound on the best handle, for the given remotes
     */
    virtual nw4r::snd::SoundHandle* startSoundWithRemotePlayer(u32 id, u32 remoteFlag, s32 player) { // at 0x50
        if (this->mIsSilenced) {
            return NULL;
        }
        RPSndAudioMgr::instance()->getPlayer().IsAvailable();
        nw4r::snd::SoundHandle* pHandle = NULL;
        if (!BOOL_0x7C) {
            pHandle = this->findSoundHandle(id);
        }
        if (pHandle == NULL) {
            pHandle = this->findFreeHandle();
        }
        if (pHandle == NULL) {
            pHandle = this->findLowPriorityHandle(id);
        }
        if (pHandle != NULL) {
            startSoundWithRemotePlayer(pHandle, id, remoteFlag, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Starts a sound on the best handle, for the given remotes
     */
    virtual nw4r::snd::SoundHandle* startSoundWithRemotePlayer(unsigned int id, u32 remoteFlag,
        s32 player) { // at 0x54
        if (this->mIsSilenced) {
            return NULL;
        }
        RPSndAudioMgr::instance()->getPlayer().IsAvailable();
        nw4r::snd::SoundHandle* pHandle = NULL;
        if (!BOOL_0x7C) {
            pHandle = this->findSoundHandle(id);
        }
        if (pHandle == NULL) {
            pHandle = this->findFreeHandle();
        }
        if (pHandle == NULL) {
            pHandle = this->findLowPriorityHandle(id);
        }
        if (pHandle != NULL) {
            startSoundWithRemotePlayer(pHandle, id, remoteFlag, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Starts a sound on the best handle, for the given remotes
     */
    virtual nw4r::snd::SoundHandle* startSoundWithRemotePlayer(const char* pName, u32 remoteFlag,
        s32 player) { // at 0x58
        if (this->mIsSilenced) {
            return NULL;
        }
        RPSndAudioMgr::instance()->getPlayer().IsAvailable();
        nw4r::snd::SoundHandle* pHandle;
        u32 id = RPSndUtility::getSoundId(pName);
        if (id != (u32)-1) {
            pHandle = NULL;
            if (!BOOL_0x7C) {
                pHandle = this->findSoundHandle(id);
            }
            if (pHandle == NULL) {
                pHandle = this->findFreeHandle();
            }
            if (pHandle == NULL) {
                pHandle = this->findLowPriorityHandle(id);
            }
            if (pHandle != NULL) {
                startSoundWithRemotePlayer(pHandle, id, remoteFlag, player);
                return pHandle;
            }
        }
        return NULL;
    }

    /**
     * @brief Starts a sound on the best handle
     */
    virtual nw4r::snd::SoundHandle* startSound(u32 id, s32 player = 0) { // at 0x5C
        if (this->mIsSilenced) {
            return NULL;
        }
        RPSndAudioMgr::instance()->getPlayer().IsAvailable();
        nw4r::snd::SoundHandle* pHandle = NULL;
        if (!BOOL_0x7C) {
            pHandle = this->findSoundHandle(id);
        }
        if (pHandle == NULL) {
            pHandle = this->findFreeHandle();
        }
        if (pHandle == NULL) {
            pHandle = this->findLowPriorityHandle(id);
        }
        if (pHandle != NULL) {
            startSoundWithRemotePlayer(pHandle, id, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Starts a sound on the best handle
     */
    virtual nw4r::snd::SoundHandle* startSound(unsigned int id, s32 player = 0) { // at 0x60
        if (this->mIsSilenced) {
            return NULL;
        }
        RPSndAudioMgr::instance()->getPlayer().IsAvailable();
        nw4r::snd::SoundHandle* pHandle = NULL;
        if (!BOOL_0x7C) {
            pHandle = this->findSoundHandle(id);
        }
        if (pHandle == NULL) {
            pHandle = this->findFreeHandle();
        }
        if (pHandle == NULL) {
            pHandle = this->findLowPriorityHandle(id);
        }
        if (pHandle != NULL) {
            startSoundWithRemotePlayer(pHandle, id, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Stops the sound at an index and starts a new one there
     */
    virtual nw4r::snd::SoundHandle* startSound(u32 id, s32 index, s32 player) { // at 0x64
        if (this->mIsSilenced) {
            return NULL;
        }
        RPSndAudioMgr::instance()->getPlayer().IsAvailable();
        nw4r::snd::SoundHandle* pHandle = this->stopHandle(index);
        if (pHandle != NULL) {
            startSoundWithRemotePlayer(pHandle, id, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Starts a sound on the best handle
     */
    virtual nw4r::snd::SoundHandle* startSound(const char* pName, s32 player) { // at 0x68
        if (this->mIsSilenced) {
            return NULL;
        }
        RPSndAudioMgr::instance()->getPlayer().IsAvailable();
        nw4r::snd::SoundHandle* pHandle;
        u32 id = RPSndUtility::getSoundId(pName);
        if (id != (u32)-1) {
            pHandle = NULL;
            if (!BOOL_0x7C) {
                pHandle = this->findSoundHandle(id);
            }
            if (pHandle == NULL) {
                pHandle = this->findFreeHandle();
            }
            if (pHandle == NULL) {
                pHandle = this->findLowPriorityHandle(id);
            }
            if (pHandle != NULL) {
                startSoundWithRemotePlayer(pHandle, id, player);
                return pHandle;
            }
        }
        return NULL;
    }

    /**
     * @brief Stops the sound at an index and starts a new one there
     */
    virtual nw4r::snd::SoundHandle* startSound(const char* pName, s32 index, s32 player) { // at 0x6C
        if (this->mIsSilenced) {
            return NULL;
        }
        RPSndAudioMgr::instance()->getPlayer().IsAvailable();
        nw4r::snd::SoundHandle* pHandle;
        u32 id = RPSndUtility::getSoundId(pName);
        if (id != (u32)-1) {
            pHandle = this->stopHandle(index);
            if (pHandle != NULL) {
                startSoundWithRemotePlayer(pHandle, id, player);
                return pHandle;
            }
        }
        return NULL;
    }

    /**
     * @brief Holds a sound in the handle that plays it, for the given remotes
     */
    virtual nw4r::snd::SoundHandle* holdSoundWithRemotePlayer(u32 id, u32 remoteFlag, s32 player) { // at 0x70
        nw4r::snd::SoundHandle* pHandle = this->findSoundHandle(id);
        if (pHandle == NULL) {
            if (this->mIsSilenced) {
                return NULL;
            }
            pHandle = this->findFreeHandle();
        }
        if (pHandle != NULL) {
            holdSoundWithRemotePlayer(pHandle, id, remoteFlag, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Holds a sound in the handle that plays it, for the given remotes
     */
    virtual nw4r::snd::SoundHandle* holdSoundWithRemotePlayer(unsigned int id, u32 remoteFlag,
        s32 player) { // at 0x74
        nw4r::snd::SoundHandle* pHandle = this->findSoundHandle(id);
        if (pHandle == NULL) {
            if (this->mIsSilenced) {
                return NULL;
            }
            pHandle = this->findFreeHandle();
        }
        if (pHandle != NULL) {
            holdSoundWithRemotePlayer(pHandle, id, remoteFlag, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Holds a sound in the handle that plays it, for the given remotes
     */
    virtual nw4r::snd::SoundHandle* holdSoundWithRemotePlayer(const char* pName, u32 remoteFlag,
        s32 player) { // at 0x78
        nw4r::snd::SoundHandle* pHandle;
        u32 id = RPSndUtility::getSoundId(pName);
        if (id != (u32)-1) {
            pHandle = this->findSoundHandle(id);
            if (pHandle == NULL) {
                if (this->mIsSilenced) {
                    return NULL;
                }
                pHandle = this->findFreeHandle();
            }
            if (pHandle != NULL) {
                holdSoundWithRemotePlayer(pHandle, id, remoteFlag, player);
                return pHandle;
            }
        }
        return NULL;
    }

    /**
     * @brief Holds a sound in the handle that plays it
     */
    virtual nw4r::snd::SoundHandle* holdSound(u32 id, s32 player) { // at 0x7C
        nw4r::snd::SoundHandle* pHandle = this->findSoundHandle(id);
        if (pHandle == NULL) {
            if (this->mIsSilenced) {
                return NULL;
            }
            pHandle = this->findFreeHandle();
        }
        if (pHandle != NULL) {
            holdSoundWithRemotePlayer(pHandle, id, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Holds a sound in the handle that plays it
     */
    virtual nw4r::snd::SoundHandle* holdSound(unsigned int id, s32 player) { // at 0x80
        nw4r::snd::SoundHandle* pHandle = this->findSoundHandle(id);
        if (pHandle == NULL) {
            if (this->mIsSilenced) {
                return NULL;
            }
            pHandle = this->findFreeHandle();
        }
        if (pHandle != NULL) {
            holdSoundWithRemotePlayer(pHandle, id, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Holds a sound in the handle at an index
     */
    virtual nw4r::snd::SoundHandle* holdSound(u32 id, s32 index, s32 player) { // at 0x84
        nw4r::snd::SoundHandle* pHandle = this->getHandle(index);
        if (pHandle != NULL) {
            holdSoundWithRemotePlayer(pHandle, id, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Holds a sound in the handle that plays it
     */
    virtual nw4r::snd::SoundHandle* holdSound(const char* pName, s32 player) { // at 0x88
        nw4r::snd::SoundHandle* pHandle;
        u32 id = RPSndUtility::getSoundId(pName);
        if (id != (u32)-1) {
            pHandle = this->findSoundHandle(id);
            if (pHandle == NULL) {
                if (this->mIsSilenced) {
                    return NULL;
                }
                pHandle = this->findFreeHandle();
            }
            if (pHandle != NULL) {
                holdSoundWithRemotePlayer(pHandle, id, player);
                return pHandle;
            }
        }
        return NULL;
    }

    /**
     * @brief Holds a sound in the handle at an index
     */
    virtual nw4r::snd::SoundHandle* holdSound(const char* pName, s32 index, s32 player) { // at 0x8C
        nw4r::snd::SoundHandle* pHandle;
        u32 id = RPSndUtility::getSoundId(pName);
        if (id != (u32)-1) {
            pHandle = this->getHandle(index);
            if (pHandle != NULL) {
                holdSoundWithRemotePlayer(pHandle, id, player);
                return pHandle;
            }
        }
        return NULL;
    }

    /**
     * @brief Prepares a sound on the best handle
     */
    virtual nw4r::snd::SoundHandle* prepareSound(u32 id, s32 player) { // at 0x90
        if (this->mIsSilenced) {
            return NULL;
        }
        nw4r::snd::SoundHandle* pHandle = NULL;
        if (!BOOL_0x7C) {
            pHandle = this->findSoundHandle(id);
        }
        if (pHandle == NULL) {
            pHandle = this->findFreeHandle();
        }
        if (pHandle == NULL) {
            pHandle = this->findLowPriorityHandle(id);
        }
        if (pHandle != NULL) {
            prepareSoundWithRemotePlayer(pHandle, id, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Prepares a sound on the best handle
     */
    virtual nw4r::snd::SoundHandle* prepareSound(unsigned int id, s32 player) { // at 0x94
        if (this->mIsSilenced) {
            return NULL;
        }
        nw4r::snd::SoundHandle* pHandle = NULL;
        if (!BOOL_0x7C) {
            pHandle = this->findSoundHandle(id);
        }
        if (pHandle == NULL) {
            pHandle = this->findFreeHandle();
        }
        if (pHandle == NULL) {
            pHandle = this->findLowPriorityHandle(id);
        }
        if (pHandle != NULL) {
            prepareSoundWithRemotePlayer(pHandle, id, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Stops the sound at an index and prepares a new one there
     */
    virtual nw4r::snd::SoundHandle* prepareSound(u32 id, s32 index, s32 player) { // at 0x98
        if (this->mIsSilenced) {
            return NULL;
        }
        nw4r::snd::SoundHandle* pHandle = this->stopHandle(index);
        if (pHandle != NULL) {
            prepareSoundWithRemotePlayer(pHandle, id, player);
            return pHandle;
        }
        return NULL;
    }

    /**
     * @brief Prepares a sound on the best handle
     */
    virtual nw4r::snd::SoundHandle* prepareSound(const char* pName, s32 player) { // at 0x9C
        if (this->mIsSilenced) {
            return NULL;
        }
        nw4r::snd::SoundHandle* pHandle;
        u32 id = RPSndUtility::getSoundId(pName);
        if (id != (u32)-1) {
            pHandle = NULL;
            if (!BOOL_0x7C) {
                pHandle = this->findSoundHandle(id);
            }
            if (pHandle == NULL) {
                pHandle = this->findFreeHandle();
            }
            if (pHandle == NULL) {
                pHandle = this->findLowPriorityHandle(id);
            }
            if (pHandle != NULL) {
                prepareSoundWithRemotePlayer(pHandle, id, player);
                return pHandle;
            }
        }
        return NULL;
    }

    /**
     * @brief Stops the sound at an index and prepares a new one there
     */
    virtual nw4r::snd::SoundHandle* prepareSound(const char* pName, s32 index, s32 player) { // at 0xA0
        if (this->mIsSilenced) {
            return NULL;
        }
        nw4r::snd::SoundHandle* pHandle;
        u32 id = RPSndUtility::getSoundId(pName);
        if (id != (u32)-1) {
            pHandle = this->stopHandle(index);
            if (pHandle != NULL) {
                prepareSoundWithRemotePlayer(pHandle, id, player);
                return pHandle;
            }
        }
        return NULL;
    }

    /**
     * @brief Stops every handle that plays a sound
     */
    virtual void stopSound(u32 id, int frames) { // at 0xA4
        for (s32 i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound() &&
                this->mSoundHandles[i].GetId() == id) {
                this->mSoundHandles[i].Stop(frames);
            }
        }
    }

    /**
     * @brief Stops every handle that plays a sound
     */
    virtual void stopSound(unsigned int id, int frames) { // at 0xA8
        for (s32 i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound() &&
                this->mSoundHandles[i].GetId() == id) {
                this->mSoundHandles[i].Stop(frames);
            }
        }
    }

    /**
     * @brief Stops every handle that plays a sound
     */
    virtual void stopSound(const char* pName, int frames) { // at 0xAC
        u32 id = RPSndUtility::getSoundId(pName);
        if (id == (u32)-1) {
            return;
        }
        for (s32 i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound() &&
                this->mSoundHandles[i].GetId() == id) {
                this->mSoundHandles[i].Stop(frames);
            }
        }
    }

    /**
     * @brief Stops every handle
     */
    virtual void stopAllSound(int frames) { // at 0xB0
        for (s32 i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound()) {
                this->mSoundHandles[i].Stop(frames);
            }
        }
    }

    virtual void setActorVolume(f32 volume, int frames) { // at 0xB4
        this->mVolume.moveValue(volume, frames);
    }

    virtual f32 getOuterVolume() { // at 0xB8
        return this->mVolume.getValue();
    }

    /**
     * @brief Starts a sound on a handle
     */
    virtual void startSoundWithRemotePlayer(nw4r::snd::SoundHandle* pHandle,
        u32 id, s32 player) { // at 0xBC
        if (pHandle->IsAttachedSound()) {
            pHandle->Stop(0);
        }
        this->mSound3DActors[player]->StartSound(pHandle, id);

        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, mRemoteFlag, fA, fC,
                                                       fB);
        }
    }

    /**
     * @brief Holds a sound on a handle
     */
    virtual void holdSoundWithRemotePlayer(nw4r::snd::SoundHandle* pHandle,
        u32 id, s32 player) { // at 0xC0
        this->mSound3DActors[player]->HoldSound(pHandle, id);

        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, mRemoteFlag, fA, fC,
                                                       fB);
        }
    }

    /**
     * @brief Prepares a sound on a handle
     */
    virtual void prepareSoundWithRemotePlayer(nw4r::snd::SoundHandle* pHandle,
        u32 id, s32 player) { // at 0xC4
        if (pHandle->IsAttachedSound()) {
            pHandle->Stop(0);
        }
        this->mSound3DActors[player]->PrepareSound(pHandle, id);

        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, mRemoteFlag, fA, fC,
                                                       fB);
        }
    }

    /**
     * @brief Starts a sound on a handle, for the given remotes
     */
    virtual void startSoundWithRemotePlayer(nw4r::snd::SoundHandle* pHandle,
        u32 id, u32 remoteFlag, s32 player) { // at 0xC8
        if (pHandle->IsAttachedSound()) {
            pHandle->Stop(0);
        }
        this->mSound3DActors[player]->StartSound(pHandle, id);

        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, remoteFlag, fA, fC,
                                                       fB);
        }
    }

    /**
     * @brief Holds a sound on a handle, for the given remotes
     */
    virtual void holdSoundWithRemotePlayer(nw4r::snd::SoundHandle* pHandle,
        u32 id, u32 remoteFlag, s32 player) { // at 0xCC
        this->mSound3DActors[player]->HoldSound(pHandle, id);

        u32 param = RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, remoteFlag, fA, fC,
                                                       fB);
        }
    }

public:
    bool BOOL_0x7C;  // after the handles
    u32 mRemoteFlag; // after the flag above
};

//! Shorthand for default specialization
typedef TRPSndObject<RP_MAX_CONTROLLERS, RP_MAX_CONTROLLERS> RPSndObject;

/******************************************************************************
 *
 * RPSndObjMgr
 *
 ******************************************************************************/

/**
 * @brief Sound object/actor manager
 */
class RPSndObjMgr {
public:
    /**
     * @brief Fades out all active sounds in the specified number of frames
     *
     * @param frames Fade out time
     */
    static void stopAllActorSound(int frames);

    /**
     * @brief Updates the state of all active sounds
     */
    static void update() {
        RP_NW4R_LIST_FOREACH(RPSndAudioActorBase, it, RPSndAudioActorBase::sActorList) {
            if (it->mVolume.getFrame() > 0) {
                it->update();
            }
        }
    }
};

//! @}

#endif
