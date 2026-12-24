#ifndef RP_BOX_802F1CEC_H
#define RP_BOX_802F1CEC_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <Pack/RPUtility/RPUtlDebugStub1Obj.h>
#include <Pack/RPUtility/RPUtlState.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Base of the cameras of the avatar
 *
 * TODO(fork): placeholder names.
 */
class Unk802F25F4Cam : public Unk802E9604Cam {
public:
    Unk802F25F4Cam() : mUnk220(0) {
        mUnk23E = 0;
    }

    virtual void Reset();                    // at 0x10
    virtual void Update();                   // at 0x14
    virtual void v18();                      // at 0x18
    virtual void v1C(u32 shot, f32 time) = 0; // at 0x1C
    virtual int v20() = 0;                   // at 0x20

    u8 mUnk220;                  // at 0x220
    u8 unk221[0x224 - 0x221];    // at 0x221
    RPUtlState<u16> mShotState;  // at 0x224
    u16 mUnk23C;                 // at 0x23C
    u16 mUnk23E;                 // at 0x23E
};

//! Camera of the fixed shots
class Unk803C97B8Cam : public Unk802F25F4Cam {
public:
    virtual void Reset();                 // at 0x10
    virtual void v18();                   // at 0x18
    virtual void v1C(u32 shot, f32 time); // at 0x1C
    virtual int v20() {                   // at 0x20
        return 2;
    }
};

//! Camera around the sandbag
class Unk803C9794Cam : public Unk802F25F4Cam {
public:
    virtual void Reset();                 // at 0x10
    virtual void v18();                   // at 0x18
    virtual void v1C(u32 shot, f32 time); // at 0x1C
    virtual int v20() {                   // at 0x20
        return 1;
    }

    f32 mUnk240; // at 0x240
    f32 mUnk244; // at 0x244
    f32 mUnk248; // at 0x248
    f32 mUnk24C; // at 0x24C
    f32 mUnk250; // at 0x250
    f32 mUnk254; // at 0x254
    f32 mUnk258; // at 0x258
    f32 mUnk25C; // at 0x25C
    f32 mUnk260; // at 0x260
    nw4r::math::VEC3 mUnk264; // at 0x264
};

//! Camera of one boxer
class Unk803C9770Cam : public Unk802F25F4Cam {
public:
    virtual void Reset();                 // at 0x10
    virtual void v18();                   // at 0x18
    virtual void v1C(u32 shot, f32 time); // at 0x1C
    virtual int v20() {                   // at 0x20
        return 3;
    }
};

//! Camera that follows the fight
class Unk803C9740Cam : public Unk802F25F4Cam {
public:
    virtual void Reset();                 // at 0x10
    virtual void v18();                   // at 0x18
    virtual void v1C(u32 shot, f32 time); // at 0x1C
    virtual int v20() {                   // at 0x20
        return 0;
    }

    //! Shot number; mUnk18 is the direction the camera turns in
    RPUtlState<s32> mShot; // at 0x240
};

/**
 * @brief Owner of the five cameras (0x24 bytes)
 *
 * TODO(fork): placeholder name, from the vtable address.
 */
class Unk803C9718 : public Unk803C18A0 {
public:
    Unk803C9718();

    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    Unk802F25F4Cam* mpShotCam;       // at 0x10
    Unk802F25F4Cam* mpShakeCam;      // at 0x14
    Unk802F25F4Cam* mpFollowCam;     // at 0x18
    Unk802F25F4Cam* mpPlayerCams[2]; // at 0x1C
};

//! @}

#endif
