#ifndef RP_AUDIO_SPORTS_SND_OBJECT_H
#define RP_AUDIO_SPORTS_SND_OBJECT_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSndUtility.h>

//! @addtogroup rp_audio
//! @{

/**
 * @brief Sound object the sports derive theirs from
 *
 * Its three slots pick a sound by an offset from a base sound.
 *
 * TODO(fork): placeholder name; no symbol names the class.
 */
template <int N1, int N2 = N1>
class TRPSportsSndObject : public TRPSndObject<N1, N2> {
public:
    TRPSportsSndObject(nw4r::snd::SoundArchivePlayer& rPlayer,
                       nw4r::snd::Sound3DManager& rManager, u32 remoteFlag)
        : TRPSndObject<N1, N2>(rPlayer, rManager, remoteFlag) {}

    virtual ~TRPSportsSndObject() { // at 0x40
        for (u32 i = 0; i < RPSndUtility::getPlayer()->GetSoundPlayerCount();
             i++) {
            RPSndUtility::getPlayer()->GetSoundPlayer(i).StopAllSound(0);
        }
    }

    virtual u32 getOffsetId(u32 id, u32 offset) { // at 0xD0
        return id + offset;
    }

    virtual const char* getOffsetLabel(const char* pName,
                                       u32 offset) { // at 0xD4
        u32 id = RPSndUtility::getPlayer()
                     ->GetSoundArchive()
                     .ConvertLabelStringToSoundId(pName);
        if (id == (u32)-1) {
            return NULL;
        }
        return RPSndUtility::getPlayer()
            ->GetSoundArchive()
            .GetSoundLabelString(id + offset);
    }

    virtual u32 getOffsetId(unsigned int id, u32 offset) { // at 0xD8
        return getOffsetId((u32)id, offset);
    }
};

//! Sound object of tennis, baseball, golf and bowling
typedef TRPSportsSndObject<4> RPSportsSndObject;

//! @}

#endif
