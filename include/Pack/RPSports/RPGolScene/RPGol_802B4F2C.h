#ifndef RP_SPORTS_GOL_802B4F2C_H
#define RP_SPORTS_GOL_802B4F2C_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

// Forward declarations
class RPGolPlayerSoundActor;

//! @addtogroup rp_gol_scene
//! @{

/**
 * @brief Camera of the RPGol_802B4F2C unit whose vtable is
 * __vt__16RPGolCameraB4F2C
 * @details The object the camera manager keeps at +0x30 of itself: the manager's constructor
 * allocates 0x60 bytes and __ct__16RPGolCameraB4F2CFv constructs them. It is RPGolCamera plus
 * the six words below, and its constructor builds the 0x74-byte sound actor at
 * +0x5C. Its vtable holds this class's deleting destructor at 0x8 and its
 * override of unk1C at 0x1C (unk1C__16RPGolCameraB4F2CFv, the unit's namesake), and the base's
 * implementations elsewhere.
 *
 * fabricated: the class is unnamed in the binary. It is named after its unit
 * and the address of its first function, like RPGolCameraC445C.
 */
class RPGolCameraB4F2C : public RPGolCamera {
public:
    /**
     * @brief Constructor
     */
    RPGolCameraB4F2C();

    /**
     * @brief Destructor
     */
    virtual ~RPGolCameraB4F2C(); // at 0x8 (the deleting destructor fn_802B55D8)

    //! at 0x1C: the unit's own update (a draft, TODO in the source)
    virtual void unk1C();

    u8 mUnk48;   // at 0x48 (flag fn_802B4F2C tests and fn_802B51D0 sets)
    char unk49[0x4C - 0x49]; // at 0x49
    s32 mUnk4C;  // at 0x4C (counter fn_802B5194 tests against 0x28)
    f32 mUnk50;  // at 0x50 (timer fn_802B4F2C advances by a step)
    f32 mUnk54;  // at 0x54 (ratio fn_80294620 returns, stored by fn_802B51D0)
    f32 mUnk58;  // at 0x58 (second ratio, stored by fn_802B51D0)
    //! at 0x5C: the sound actor the constructor builds (0x74 bytes,
    //! TRPSndAudioActorBaseWithHandles<5, 5> layout); fn_802B4F2C calls its
    //! slot 0x54, which RPSndAudioActorBase does not declare
    RPGolPlayerSoundActor* mpSoundActor;
};

//! @}

#endif
