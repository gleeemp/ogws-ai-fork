#ifndef RP_BOX_MAIN_GAME_H
#define RP_BOX_MAIN_GAME_H
#include <Pack/RPUtility/RPUtlState.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_box
//! @{

// Declarations of functions defined in other units
extern "C" void* fn_801C2E04(void* pObj);

/**
 * @brief Base of the object at RPBoxScene::mp9C, up to its interface vtable
 *
 * Its constructor is fn_801C2E04, shared with the debug-stub manager of
 * RPUtlDebugStub2.cpp (Unk801C2B64, whose interface sits at 0x408).
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet.
 */
class RPBoxMainGameObj9CBase {
public:
    //! Constructor, fn_801C2E04 of RPUtlDebugStub2.cpp, inline in the scene
    RPBoxMainGameObj9CBase() {
        fn_801C2E04(this);
    }

    u8 unk0[0x408]; // at 0x0
};

/**
 * @brief View of the object at RPBoxScene::mp9C
 *
 * RPBoxScene.cpp allocates it with 0x43C bytes; the interface vtable sits at
 * 0x408 and the boxing scene's own fields follow it.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet.
 */
class RPBoxMainGameObj9C : public RPBoxMainGameObj9CBase {
public:
    //! Constructor
    RPBoxMainGameObj9C() {}

    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
    virtual void vf05(); // at 0x1C
    virtual void vf06(); // at 0x20
    virtual void vf07(); // at 0x24
    virtual void vf08(); // at 0x28
    virtual void vf09(); // at 0x2C
    virtual void vf10(); // at 0x30
    virtual void vf11(); // at 0x34

    void* unk40C;           // at 0x40C
    void* unk410;           // at 0x410
    void* unk414;           // at 0x414
    void* unk418;           // at 0x418
    void* unk41C[3];        // at 0x41C
    void* unk428;           // at 0x428
    void* unk42C;           // at 0x42C
    void* unk430;           // at 0x430
    void* unk434;           // at 0x434
    void* unk438;           // at 0x438
};

/**
 * @brief View of the object at RPBoxScene::mpAC
 *
 * RPBoxScene.cpp allocates it with 0xF0 bytes and its interface vtable
 * pointer sits at 0xEC (calls at 0x18, 0x1C, 0x20 and 0x28 are virtuals
 * 5 to 7 and 9 of that table). fn_802CE2D0 tests the same object's state at
 * 0x0, 0x4 and 0x18.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet.
 */
class RPBoxMainGameObjAC {
public:
    u32 m0;                 // at 0x0
    u8 m4;                  // at 0x4
    u8 m5;                  // at 0x5
    u8 m6;                  // at 0x6
    u8 m7;                  // at 0x7
    f32 m8;                 // at 0x8
    f32 mC;                 // at 0xC
    u32 m10;                // at 0x10
    void* unk14;            // at 0x14 (vtable of an embedded debug stub)
    u8 m18;                 // at 0x18
    u8 m19;                 // at 0x19
    u8 m1A;                 // at 0x1A
    u8 m1B;                 // at 0x1B
    f32 m1C;                // at 0x1C
    f32 m20;                // at 0x20
    s32 m24;                // at 0x24
    void* unk28;            // at 0x28 (vtable of an embedded debug stub)
    u8 unk2C[0xE0 - 0x2C];   // at 0x2C
    u32 mE0;                // at 0xE0
    u8 mE4;                 // at 0xE4
    u8 unkE5[0xE8 - 0xE5];   // at 0xE5
    u32 mE8;                // at 0xE8

    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
    virtual void vf05(); // at 0x1C
    virtual void vf06(); // at 0x20
    virtual void vf07(); // at 0x24
    virtual void vf08(); // at 0x28
};

class RPGrpCamera;
class RPGrpScreen;
class Unk802E9604Cam;
struct UnkBoxRecord;

//! Colour block stored at 0x68
struct RPBoxCamColor {
    u8 r; // at 0x0
    u8 g; // at 0x1
    u8 b; // at 0x2
    u8 a; // at 0x3
};

//! Camera slot of the object below
struct RPBoxCamSlot {
    f32 mUnk00;              // at 0x0
    RPGrpCamera* mpCamera;   // at 0x4
    RPGrpScreen* mpScreen;   // at 0x8
    Unk802E9604Cam* mpUnk0C; // at 0xC
    UnkBoxRecord* mpRecord;  // at 0x10
};

/**
 * @brief States of the camera object below
 *
 * TODO(fork): placeholder names. The state template gets an enum here: with
 * an integer type the compiler compares the states in another order.
 */
enum ERPBoxCamState {
    ERPBoxCamState_Idle = 0,
    ERPBoxCamState_1 = 1,
    ERPBoxCamState_2 = 2,
    ERPBoxCamState_3 = 3,
    ERPBoxCamState_4 = 4,
    ERPBoxCamState_7 = 7,
    ERPBoxCamState_8 = 8,
    ERPBoxCamState_9 = 9,
    ERPBoxCamState_10 = 10,
    ERPBoxCamState_11 = 11,
    ERPBoxCamState_12 = 12,
    ERPBoxCamState_13 = 13,

    ERPBoxCamState_ForceS32 = 0x7FFFFFFF
};

/**
 * @brief Camera object of the boxing scene (RPBoxScene::mpA0)
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet.
 */
class RPBoxMainGameObjA0 {
public:
    //! Constructor
    RPBoxMainGameObjA0();

    s32 mState;                              // at 0x0
    RPUtlState<ERPBoxCamState> mUnk04;       // at 0x4
    RPUtlState<u8> mUnk24;   // at 0x24
    f32 mUnk38;              // at 0x38
    RPBoxCamSlot mSlots[2];    // at 0x3C
    u32 mUnk64;              // at 0x64
    RPBoxCamColor mUnk68;    // at 0x68
    bool mUnk6C;             // at 0x6C
    u16 mUnk6E;              // at 0x6E
};

//! @}

#endif
