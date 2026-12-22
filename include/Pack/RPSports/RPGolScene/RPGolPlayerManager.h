#ifndef RP_SPORTS_GOL_PLAYER_MANAGER_H
#define RP_SPORTS_GOL_PLAYER_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolArrayEntry12.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>

#include <nw4r/math.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Manager of the four golfers of a Golf round
 *
 * fabricated: the class is unnamed in the binary, so it is named after its
 * unit. Every member sits at the offset its unit reads.
 */
class RPGolPlayerManager : public RPGolStubHead {
public:
    RPGolPlayerManager();
    virtual ~RPGolPlayerManager() {} // at 0x8

    RPGolPlayer mPlayers[4];       // at 0x4 (the round's four golfers)
    RPGolPlayer* mpCurrentPlayer;  // at 0x334 (entry the update and draw use)
    s32 mPlayerCount;              // at 0x338
    u8 mUnk33C;                    // at 0x33C (current player is being played)
    u8 mUnk33D;                    // at 0x33D (current player is being watched)
    char unk33E[0x340 - 0x33E];
    s32 mUnk340;                   // at 0x340 (frames the current player held)
    u8 mUnk344;                    // at 0x344
    char unk345[0x348 - 0x345];
    s32 mUnk348;                   // at 0x348
    s32 mRank[4];                  // at 0x34C (player index of each rank slot)
    RPGolArrayEntry12 mTrail[0x21]; // at 0x35C (trail of the current player)
    RPGolMapObjBase* mTrailObjs;   // at 0x4E8 (three trail objects)
    RPGolMapObjBase* mpBallObj;    // at 0x4EC (the ball's object)
    u8 mUnk4F0;                    // at 0x4F0
    char unk4F1[0x4F4 - 0x4F1];
    s32 mUnk4F4;                   // at 0x4F4 (timer, set by fn_802A2210)
};

//! @}

#endif
