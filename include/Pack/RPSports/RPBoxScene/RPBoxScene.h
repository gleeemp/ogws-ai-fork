#ifndef RP_SPORTS_BOX_SCENE_H
#define RP_SPORTS_BOX_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802F5A68.h>
#include <Pack/RPSports/RPBoxScene/RPBoxMainGame.h>

#include <egg/gfxe/eggScreen.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Sandbag state owned by the scene at 0xB0
 *
 * Declared here because both RPBoxSandbagA.cpp (which drives it) and
 * RPBoxMainGame.cpp (which reads the shake step and the state) use it.
 */
struct Unk802F6CD8 {
    // total size: 0x3C
    u16 mFlags;       // at 0x0
    s16 mHitCount;    // at 0x2
    f32 mHitTimer;    // at 0x4
    f32 mShakeTimer;  // at 0x8
    f32 mShakeStep;   // at 0xC
    u16 mShakeFrames; // at 0x10
    u8 unk12[0x2];    // at 0x12
    f32 mShakeOffset; // at 0x14
    s32 mKind;        // at 0x18
    s32 mState;       // at 0x1C
    s32 mRequest;     // at 0x20
    s32 mPrevRequest; // at 0x24
    s32 mPrevState;   // at 0x28
    f32 mTimer;       // at 0x2C
    f32 mGoalTimer;   // at 0x30
    s32 mCounter;     // at 0x34
    void** ppDelete;  // at 0x38
};

/**
 * @brief Sports Pack Boxing scene
 */
class RPBoxScene : public RPSportsBaseScene {
public:
    //! Destructor
    virtual ~RPBoxScene();

    //! Owned sub-objects and per-frame state, driven by RPBoxMainGame.cpp
    //! Entries owner created by fn_802CB7F4 (0x43C bytes, table at 0x414)
    RPBoxMainGameObj9C* mp9C; // at 0x9C
    RPBoxMainGameObjA0* mpA0; // at 0xA0
    void* mpA4;              // at 0xA4
    //! Message value created by fn_802F5A68
    Unk802F5A68Msg* mpA8;    // at 0xA8
    RPBoxMainGameObjAC* mpAC; // at 0xAC
    Unk802F6CD8* mpB0;       // at 0xB0
    void* mpB4;              // at 0xB4
    RPGrpView* mpViews[8];   // at 0xB8
    EGG::Screen* mpScreens[8]; // at 0xD8
    s32 mF8;                 // at 0xF8
    s32 mFC;                 // at 0xFC
    u16 m100;                // at 0x100
    u8 unk102[0x2];          // at 0x102
    u32 m104;                // at 0x104
    u32 m108;                // at 0x108
};

//! @}

#endif
