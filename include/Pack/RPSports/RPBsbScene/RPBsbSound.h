#ifndef RP_SPORTS_BSB_SOUND_H
#define RP_SPORTS_BSB_SOUND_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndObject.h>

#include <nw4r/snd.h>

//! @addtogroup rp_bsb
//! @{

/******************************************************************************
 *
 * RPBsbSoundActor
 *
 ******************************************************************************/

/**
 * @brief Baseball sound actor with eight sound handles
 *
 * The retail class is TRPSndAudioActorBaseWithHandles<4, 4>: the
 * RPSndAudioActorBase part carries the silenced flag at 0x10 and the volume
 * interpolator at 0x20, the TRPSndAudioHandles<8> base puts its vtable, handle
 * count and eight nw4r::snd::SoundHandle values at 0x3C, and the remote-send
 * flag follows them at 0x68. The destructor in RPBsbField.cpp (RPBsbFieldSoundActorObj)
 * destroys the eight handles and then runs the RPSndAudioActorBase part, and
 * the start/hold helpers pass mRemoteFlag to RPSndSpeakerMgr::setRemoteSend.
 *
 * The members are public and the silenced flag has an accessor, as the fn_
 * functions that drive the actor are not members of the class.
 *
 * TODO(fork): placeholder name; RPBsbField.h declares the same object as
 * RPBsbFieldSoundActor for the actor at RPBsbField+0x88.
 */
class RPBsbSoundActor : public RPSndAudioActorBase,
                        public TRPSndAudioHandles<8> {
public:
    /**
     * @brief Tests whether the sounds of this actor are muted
     *
     * @return Whether the actor is silenced
     */
    bool isSilenced() const {
        return mIsSilenced;
    }

    u32 mRemoteFlag; // at 0x68
};

//! @}

#endif
