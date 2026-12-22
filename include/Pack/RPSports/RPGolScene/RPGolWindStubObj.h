#ifndef RP_SPORTS_GOL_WIND_STUB_OBJ_H
#define RP_SPORTS_GOL_WIND_STUB_OBJ_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

// Forward declarations
class RPGolPlayerSoundActor;
class RPSysEffect;

//! @addtogroup rp_gol_scene
//! @{

//! Wind arrow object the field manager keeps at +0x68: two map objects, an
//! effect and a sound actor.
//! fabricated: name, the class itself is unnamed in the binary.
class RPGolWindStubObj : public RPGolStubHead {
public:
    RPGolWindStubObj();
    virtual ~RPGolWindStubObj() {} // at 0x8

    f32 mUnk04;              // at 0x4
    f32 mUnk08;              // at 0x8 (heading fn_802A3894 turns into a vector)
    f32 mUnk0C;              // at 0xC
    s32 mUnk10;              // at 0x10 (fn_802B8D98 sets it, fn_80290FA0 reads it back)
    RPGolMapObjBase m14; // at 0x14
    RPGolMapObjBase m64; // at 0x64
    RPSysEffect* mpEffect;   // at 0xB4
    RPGolPlayerSoundActor* mpAction; // at 0xB8
};

//! @}

#endif
