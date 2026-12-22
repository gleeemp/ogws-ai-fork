#ifndef RP_AUDIO_SPORTS_SND_OBJECT_H
#define RP_AUDIO_SPORTS_SND_OBJECT_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndObject.h>

//! @addtogroup rp_audio
//! @{

/**
 * @brief Sound object the sports derive theirs from (fabricated name)
 *
 * @details Its table is the sound object's plus three slots, which pick a sound by an offset
 * from a base sound. Tennis, baseball, golf and bowling all destroy one.
 */
class RPSportsSndObject : public TRPSndObject<4> {
public:
    RPSportsSndObject(nw4r::snd::SoundArchivePlayer& rPlayer,
                      nw4r::snd::Sound3DManager& rManager, u32 remoteFlag)
        : TRPSndObject<4>(rPlayer, rManager, remoteFlag) {}

    virtual ~RPSportsSndObject();

    virtual u32 getOffsetId(u32 id, u32 offset);                       // at 0xD0
    virtual const char* getOffsetLabel(const char* pName, u32 offset); // at 0xD4
    virtual u32 getOffsetId(unsigned int id, u32 offset);              // at 0xD8
};

//! @}

#endif
