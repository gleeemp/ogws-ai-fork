#ifndef RP_AUDIO_SND_FX_SETUP_H
#define RP_AUDIO_SND_FX_SETUP_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <egg/core.h>

//! @addtogroup rp_audio
//! @{

/**
 * @brief Object that sets a sport's 3D sound range and its auxiliary effects
 *
 * Tennis (fn_80214E40), baseball (fn_8024E7DC) and bowling (fn_803153C0) each have the
 * same function with their own distances; all three read the audio manager at 0x14.
 *
 * TODO(fork): placeholder name, no string or symbol carries it.
 */
class Unk80214E40Obj : public EGG::Disposer {
public:
    virtual void setFx(s32 arg); // at 0xC

public:
    s32 mUnk10;                // at 0x10
    RPSndAudioMgr* mpAudioMgr; // at 0x14
};

//! @}

#endif
