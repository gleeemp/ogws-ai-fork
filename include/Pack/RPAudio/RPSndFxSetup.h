#ifndef RP_AUDIO_SND_FX_SETUP_H
#define RP_AUDIO_SND_FX_SETUP_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <egg/core.h>

//! @addtogroup rp_audio
//! @{

/**
 * @brief Object that sets a sport's 3D sound range and its auxiliary effects
 * @details Every sport derives one class from it. All five constructors store this
 * class's vtable (0x803C3860) before the audio manager, so the two members are its own.
 *
 * fabricated: unnamed in the binary, as are the five classes derived from it.
 */
class RPSndFxSetup : public EGG::Disposer {
public:
    RPSndFxSetup() {
        mpAudioMgr = RPSndAudioMgr::instance();
        mUnk10 = -1;
    }

    virtual ~RPSndFxSetup() {} // at 0x8

    /**
     * @brief Sets the 3D sound range and the effects
     *
     * @param type Effect set
     */
    virtual void setFx(s32 type) = 0; // at 0xC

public:
    s32 mUnk10;                // at 0x10
    RPSndAudioMgr* mpAudioMgr; // at 0x14
};

//! @}

#endif
