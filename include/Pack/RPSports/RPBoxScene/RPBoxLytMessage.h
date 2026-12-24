#ifndef RP_SPORTS_BOX_SCENE_RPBOX_LYT_MESSAGE_H
#define RP_SPORTS_BOX_SCENE_RPBOX_LYT_MESSAGE_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlState.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief The HUD's box state flags, at Unk80305E5C 0x28
 *
 * One byte per box slot flag plus the word at 0x18 (reached as m40). The
 * constructor resets it with a value-initialized temporary.
 */
struct RPBoxFlags {
    u8 m00; // at 0x0
    u8 m01; // at 0x1
    u8 m02; // at 0x2
    u8 m03; // at 0x3
    u8 m04; // at 0x4
    u8 m05; // at 0x5
    u8 m06; // at 0x6
    u8 m07; // at 0x7
    u8 m08; // at 0x8
    u8 m09; // at 0x9
    u8 m0A; // at 0xA
    u8 m0B; // at 0xB
    u8 m0C; // at 0xC
    u8 m0D; // at 0xD
    u8 m0E; // at 0xE
    u8 m0F; // at 0xF
    u8 m10; // at 0x10
    u8 m11; // at 0x11
    u8 m12; // at 0x12
    u8 m13; // at 0x13
    u8 m14; // at 0x14
    u32 m18; // at 0x18
};

/**
 * @brief State of the message object, the index into its table of update methods
 */
enum EUnk80305E5CState {
    EUnk80305E5CState_None = -1,
    EUnk80305E5CState_0,
    EUnk80305E5CState_1,
    EUnk80305E5CState_2,
    EUnk80305E5CState_3,
    EUnk80305E5CState_4,
    EUnk80305E5CState_5,
    EUnk80305E5CState_6,
    EUnk80305E5CState_7,
    EUnk80305E5CState_8,
    EUnk80305E5CState_9,
};

/**
 * @brief Main message object, as seen by this unit
 */
class Unk80305E5C {
public:
    s32 m00;          // at 0x0
    RPUtlStateBase<EUnk80305E5CState> mState; // at 0x4

    Unk80305E5C();
    virtual ~Unk80305E5C() {} // at 0x8 (vtable at 0x20)

    f32 m24;          // at 0x24
    union {
        RPBoxFlags mFlags; // at 0x28
        struct {
            u8 m28;           // at 0x28
            u8 m29;           // at 0x29
            u8 m2A;           // at 0x2A
            u8 m2B;           // at 0x2B
            u8 m2C;           // at 0x2C
            u8 m2D;           // at 0x2D
            u8 m2E;           // at 0x2E
            u8 m2F;           // at 0x2F
            u8 m30;           // at 0x30
            u8 m31;           // at 0x31
            u8 m32;           // at 0x32
            u8 m33;           // at 0x33
            u8 m34;           // at 0x34
            u8 m35;           // at 0x35
            u8 m36;           // at 0x36
            u8 m37;           // at 0x37
            u8 m38;           // at 0x38
            u8 m39;           // at 0x39
            u8 m3A;           // at 0x3A
            u8 m3B;           // at 0x3B
            u8 m3C;           // at 0x3C
            u8 pad3D[0x3];    // at 0x3D
            s32 m40;          // at 0x40
        };
    };
    u32 m44;          // at 0x44
    u8 pad48[0x2];    // at 0x48
    u16 m4A;          // at 0x4A

    // Functions of the states
    void state0(f32 value);
    void state1(f32 value);
    void state2(f32 value);
    void state3(f32 value);
    void state4(f32 value);
    void state5(f32 value);
    void state6(f32 value);
    void state7(f32 value);
    void state8(f32 value);
    void state9(f32 value);
};

//! @}

#endif
