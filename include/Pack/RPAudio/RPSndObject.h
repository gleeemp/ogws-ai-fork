#ifndef RP_AUDIO_SND_OBJECT_H
#define RP_AUDIO_SND_OBJECT_H
#include <Pack/types_pack.h>

#include <Pack/RPAssert.h>
#include <Pack/RPAudio/RPSndMoveParam.h>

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

    virtual ~TRPSndAudioActorBaseWithHandles();

    virtual const nw4r::math::VEC3* get3DPosition(int /* idx */) { // at 0x10
        return NULL;
    }
};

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

template <int N>
class TRPSndObject : public TRPSndAudio3DActor<N>,
                     public TRPSndAudioActorBaseWithHandles<N, N> {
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
        : TRPSndAudio3DActor<N>(rPlayer),
          TRPSndAudioActorBaseWithHandles<N, N>(0),
          BOOL_0x7C(false),
          mRemoteFlag(remoteFlag) {}

    virtual ~TRPSndObject();

    virtual const nw4r::math::VEC3* get3DPosition(int idx);   // at 0x10
    virtual void set3DPosition(const nw4r::math::VEC3& rPos); // at 0x14

    virtual void calc();
    virtual void update();

    virtual nw4r::snd::SoundHandle* startSoundWithRemotePlayer(u32, u32,
                                                               s32); // at 0x20
    virtual nw4r::snd::SoundHandle*
    startSoundWithRemotePlayer(unsigned int, u32, s32); // at 0x24

    // TODO(fork): no s32 here: fn_8021FE34, the slot under this one, reads only
    // r4 (a sound ID, compared with the ID of each attached sound) and r5.
    virtual nw4r::snd::SoundHandle* startSoundWithRemotePlayer(u32 id,
                                                               u32 remoteFlag);

    virtual nw4r::snd::SoundHandle* startSound(u32 id,
                                               u32 handle = 0); // at 0x20
    virtual nw4r::snd::SoundHandle* startSound(unsigned int id,
                                               u32 handle = 0); // at 0x24

    // startSound overloads, in retail vtable order; names/signatures from the
    // fn_ bodies in TRPSndObject4.cpp, exact u32/uint split unverified.
    virtual nw4r::snd::SoundHandle* startSound(u32 id, s32 index, u32 arg);
    virtual nw4r::snd::SoundHandle* startSound(const char* pName, u32 arg);
    virtual nw4r::snd::SoundHandle* startSound(const char* pName, s32 index,
                                               u32 arg);

    virtual nw4r::snd::SoundHandle* holdSound(u32 id, u32 arg, u32 arg2);
    virtual nw4r::snd::SoundHandle* holdSound(unsigned int id, u32 arg,
                                              u32 arg2);

    /**
     * @brief Returns the handle a sound ID plays on, starting it when it is idle
     *
     * TODO(fork): the two slots keep placeholder names; their bodies
     * (fn_8021F544 and fn_8021F434, the same pair in every scene's copy of the
     * table) pick a handle for the ID and then call the actor's slot at 0xC0.
     *
     * @param id Sound ID
     * @param remoteFlag Unknown flag, passed on to the actor
     */
    virtual nw4r::snd::SoundHandle* VF_0x7C(u32 id, u32 remoteFlag); // at 0x7C
    virtual nw4r::snd::SoundHandle* VF_0x80(u32 id, u32 remoteFlag); // at 0x80

    virtual nw4r::snd::SoundHandle* holdSound(unsigned int id, u32 arg);
    virtual nw4r::snd::SoundHandle* holdSound(u32 id, s32 index, u32 arg);
    virtual nw4r::snd::SoundHandle* holdSound(const char* pName, u32 arg);
    virtual nw4r::snd::SoundHandle* holdSound(const char* pName, s32 index,
                                              u32 arg);

    virtual nw4r::snd::SoundHandle* prepareSound(u32 id, u32 arg);
    virtual nw4r::snd::SoundHandle* prepareSound(unsigned int id, u32 arg);
    virtual nw4r::snd::SoundHandle* prepareSound(u32 id, s32 index, u32 arg);
    virtual nw4r::snd::SoundHandle* prepareSound(const char* pName, u32 arg);
    virtual nw4r::snd::SoundHandle* prepareSound(const char* pName, s32 index,
                                                 u32 arg);

    virtual void stopSound(u32 id, int frames);
    virtual void stopSound(unsigned int id, int frames);
    virtual void stopSound(const char* pName, int frames);
    virtual void stopAllSound(int frames);

    virtual void setActorVolume(f32 volume, int frames);

    virtual nw4r::snd::SoundHandle* startSoundWithRemotePlayer(
        nw4r::snd::SoundHandle* pHandle, u32 id, u32 index); // at 0xBC
    virtual nw4r::snd::SoundHandle* holdSoundWithRemotePlayer(
        nw4r::snd::SoundHandle* pHandle, u32 id, u32 index); // at 0xC0
    virtual nw4r::snd::SoundHandle* prepareSoundWithRemotePlayer(
        nw4r::snd::SoundHandle* pHandle, u32 id, u32 index); // at 0xC4
    virtual nw4r::snd::SoundHandle* startSoundWithRemotePlayer(
        nw4r::snd::SoundHandle* pHandle, u32 id, u32 flag, u32 index);
    virtual nw4r::snd::SoundHandle* holdSoundWithRemotePlayer(
        nw4r::snd::SoundHandle* pHandle, u32 id, u32 flag, u32 index);

public:
    bool BOOL_0x7C; // at 0x7C
    u32 mRemoteFlag; // at 0x80
};

//! Shorthand for default specialization
typedef TRPSndObject<RP_MAX_CONTROLLERS> RPSndObject;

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
