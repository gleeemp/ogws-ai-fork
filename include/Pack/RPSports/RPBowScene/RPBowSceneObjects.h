#ifndef RP_SPORTS_BOW_SCENE_OBJECTS_H
#define RP_SPORTS_BOW_SCENE_OBJECTS_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <nw4r/math.h>

#include <Pack/RPSports/RPBowScene/bowling.h>

// Forward declarations
namespace Bowling {
struct LaneContext;
struct NpcLaneDataHolder;
struct SceneObjectManager;
struct Unk8032EA58;
} // namespace Bowling

namespace EGG {
class Archive;
} // namespace EGG

class RPBowBallSndObject;
class RPBowScene;
class RPBowSoundActor;
class RPGrpCamera;
class RPGrpScreen;

//! @addtogroup rp_bow
//! @{

// The objects the Bowling scene allocates in its ctor (RPBow_80313028.cpp, 0x803144E0) and keeps in
// its pointer members. No unit names their classes yet, so each one is named after the vtable the
// ctor stores in it: the class of lbl_803CA1C8 is Unk803CA1C8. Their sizes are the `li r3, <size>`
// operands of the `__nw__FUl` calls next to those stores, and every one of them is built by
// `__ct__18IRPSysHostIOSocketFv` followed by the vtable store, so IRPSysHostIOSocket is their base.
// Their deleting destructors (0x803155D4, 0x8031557C, 0x8031562C, 0x80315684, 0x80315738,
// 0x803157D0) destroy that base and free the object, and the ctor's second store writes the same
// vtable at 0, which is the single-inheritance shape.

/**
 * @brief Object at RPBowScene::unkPtr_0xF0
 *
 * 0x17D4 bytes, vtable lbl_803CA1C8. Built in the ctor and handed to fn_80348810.
 */
class Unk803CA1C8 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA1C8(); // at 0x8

    //! Transform fn_8034C230 copies into the scene camera
    nw4r::math::VEC3 mPosition; // at 0x4
    nw4r::math::VEC3 mTarget;   // at 0x10
    nw4r::math::VEC3 mUp;       // at 0x1C
    f32 mAngle;                 // at 0x28
    s32 mMode;                  // at 0x2C

private:
    char unk30[0x17D4 - 0x30];
};

/**
 * @brief Block of the object that fn_8031C078 clears
 */
struct Unk80319C98State {
    // total size: 0xDC
    nw4r::math::VEC3 field_0x00; // offset 0x0, size 0xC
    nw4r::math::VEC3 field_0x0C; // offset 0xC, size 0xC
    f32 field_0x18;       // offset 0x18, size 0x4
    f32 field_0x1C;       // offset 0x1C, size 0x4
    f32 field_0x20;       // offset 0x20, size 0x4
    s32 field_0x24;       // offset 0x24, size 0x4
    f32 field_0x28;       // offset 0x28, size 0x4
    u8 field_0x2C;        // offset 0x2C, size 0x1
    u8 pad_2D[0x3];       // offset 0x2D, size 0x3
    s32 field_0x30;       // offset 0x30, size 0x4
    s32 field_0x34;       // offset 0x34, size 0x4
    f32 field_0x38;       // offset 0x38, size 0x4
    s32 field_0x3C;       // offset 0x3C, size 0x4
    u8 pad_40[0x24];      // offset 0x40, size 0x24
    f32 field_0x64;       // offset 0x64, size 0x4
    f32 field_0x68;       // offset 0x68, size 0x4
    f32 field_0x6C;       // offset 0x6C, size 0x4
    u8 pad_70[0x18];      // offset 0x70, size 0x18
    f32 field_0x88;       // offset 0x88, size 0x4
    f32 field_0x8C;       // offset 0x8C, size 0x4
    s32 field_0x90;       // offset 0x90, size 0x4
    s32 field_0x94;       // offset 0x94, size 0x4
    f32 field_0x98;       // offset 0x98, size 0x4
    u8 pad_9C[0x1C];      // offset 0x9C, size 0x1C
    s32 field_0xB8;       // offset 0xB8, size 0x4
    u8 pad_BC[0x4];       // offset 0xBC, size 0x4
    f32 field_0xC0;       // offset 0xC0, size 0x4
    u8 pad_C4[0x10];      // offset 0xC4, size 0x10
    f32 field_0xD4;       // offset 0xD4, size 0x4
    bool field_0xD8;      // offset 0xD8, size 0x1
    u8 pad_D9[0x3];       // offset 0xD9, size 0x3
};


/**
 * @brief Object at RPBowScene::unkPtr_0xEC, vtable lbl_803CA2C0
 *
 * 0x34C bytes. The first 0x174 bytes are RPGrpCamera's: the object is a camera that
 * the bowling scene drives (RPBow_80319C98.cpp), and fn_8031B3F4 ends by calling its
 * CalcMatrix.
 */
class Unk803CA2C0 : public RPGrpCamera {
public:
    virtual ~Unk803CA2C0();

    //! Switches the camera mode, restarting it when it changes
    void SetMode(s32 mode) { // fabricated
        if (field_0x328 != mode) {
            field_0x328 = mode;
            field_0x32C = -1;
            field_0x334 = 0;
        }
    }

    // total size: 0x34C
    RPGrpScreen* pScreen; // offset 0x178, size 0x4
    Unk80319C98State state;     // offset 0x17C, size 0xDC
    f32 field_0x258;            // offset 0x258, size 0x4
    f32 field_0x25C;            // offset 0x25C, size 0x4
    f32 field_0x260;            // offset 0x260, size 0x4
    f32 field_0x264;            // offset 0x264, size 0x4
    f32 field_0x268;            // offset 0x268, size 0x4
    f32 field_0x26C;            // offset 0x26C, size 0x4
    f32 field_0x270;            // offset 0x270, size 0x4
    f32 field_0x274;            // offset 0x274, size 0x4
    f32 field_0x278;            // offset 0x278, size 0x4
    f32 field_0x27C;            // offset 0x27C, size 0x4
    f32 field_0x280;            // offset 0x280, size 0x4
    f32 field_0x284;            // offset 0x284, size 0x4
    f32 field_0x288;            // offset 0x288, size 0x4
    f32 field_0x28C;            // offset 0x28C, size 0x4
    f32 field_0x290;            // offset 0x290, size 0x4
    f32 field_0x294;            // offset 0x294, size 0x4
    f32 field_0x298;            // offset 0x298, size 0x4
    f32 field_0x29C;            // offset 0x29C, size 0x4
    f32 field_0x2A0;            // offset 0x2A0, size 0x4
    f32 field_0x2A4;            // offset 0x2A4, size 0x4
    f32 field_0x2A8;            // offset 0x2A8, size 0x4
    f32 field_0x2AC;            // offset 0x2AC, size 0x4
    f32 field_0x2B0;            // offset 0x2B0, size 0x4
    f32 field_0x2B4;            // offset 0x2B4, size 0x4
    f32 field_0x2B8;            // offset 0x2B8, size 0x4
    f32 field_0x2BC;            // offset 0x2BC, size 0x4
    f32 field_0x2C0;            // offset 0x2C0, size 0x4
    f32 field_0x2C4;            // offset 0x2C4, size 0x4
    f32 field_0x2C8;            // offset 0x2C8, size 0x4
    f32 field_0x2CC;            // offset 0x2CC, size 0x4
    f32 field_0x2D0;            // offset 0x2D0, size 0x4
    f32 field_0x2D4;            // offset 0x2D4, size 0x4
    f32 field_0x2D8;            // offset 0x2D8, size 0x4
    f32 field_0x2DC;            // offset 0x2DC, size 0x4
    f32 field_0x2E0;            // offset 0x2E0, size 0x4
    f32 field_0x2E4;            // offset 0x2E4, size 0x4
    f32 field_0x2E8;            // offset 0x2E8, size 0x4
    f32 field_0x2EC;            // offset 0x2EC, size 0x4
    f32 field_0x2F0;            // offset 0x2F0, size 0x4
    f32 field_0x2F4;            // offset 0x2F4, size 0x4
    f32 field_0x2F8;            // offset 0x2F8, size 0x4
    f32 field_0x2FC;            // offset 0x2FC, size 0x4
    f32 field_0x300;            // offset 0x300, size 0x4
    f32 field_0x304;            // offset 0x304, size 0x4
    f32 field_0x308;            // offset 0x308, size 0x4
    f32 field_0x30C;            // offset 0x30C, size 0x4
    f32 field_0x310;            // offset 0x310, size 0x4
    s32 field_0x314;            // offset 0x314, size 0x4
    f32 field_0x318;            // offset 0x318, size 0x4
    f32 field_0x31C;            // offset 0x31C, size 0x4
    f32 field_0x320;            // offset 0x320, size 0x4
    f32 field_0x324;            // offset 0x324, size 0x4
    s32 field_0x328;            // offset 0x328, size 0x4
    s32 field_0x32C;            // offset 0x32C, size 0x4
    Unk803CA1C8* pTrack;        // offset 0x330, size 0x4
    u8 field_0x334;             // offset 0x334, size 0x1
    u8 pad_335[0x3];            // offset 0x335, size 0x3
    s32 field_0x338;            // offset 0x338, size 0x4
    s32 field_0x33C;            // offset 0x33C, size 0x4
    u8 field_0x340;             // offset 0x340, size 0x1
    u8 pad_341[0x3];            // offset 0x341, size 0x3
    s32 field_0x344;            // offset 0x344, size 0x4
    u8 field_0x348;             // offset 0x348, size 0x1
    u8 pad_349[0x3];            // offset 0x349, size 0x3
};

/**
 * @brief Object at RPBowScene::unkPtr_0xB0
 *
 * 0x24 bytes, vtable lbl_803CA21C.
 */
class Unk803CA21C : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA21C(); // at 0x8

private:
    char unk04[0x24 - 0x4];
};

/**
 * @brief Object at RPBowScene::mpLanes
 *
 * 0x24 bytes, vtable lbl_803CA230. Set up by fn_80330EBC.
 */
class Unk803CA230 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA230(); // at 0x8

private:
    char unk04[0x24 - 0x4];
};

/**
 * @brief Unnamed controller pad wrapper, the object at RPBowScene::unkPtr_0x114
 *
 * 0x1C bytes
 */
struct BowPad {
    s32 mId;          // at 0x0
    s32 mIndex;       // at 0x4
    u8 mEnabled;      // at 0x8
    u8 mLatch;        // at 0x9
    u8 pad_0xA[0x2];   // at 0xA
    s32 mField_0xC[4]; // at 0xC
};


/**
 * @brief Object at RPBowScene::unkPtr_0xE4, vtable lbl_803CA2D0: the swing state
 * Unk803CA260 keeps at 0x518
 *
 * 0x14C bytes. fn_8031EBC8 sets it up.
 * fn_8031EB18 (RPBowSwing.cpp) clears the 0xDC-byte block at 0x10 of it and
 * fn_80322114 tests the word at 0x78. The fields from 0x10 to 0x60 are read by
 * fn_80320EFC and fn_8032212C. TODO(fork): placeholder name and field names;
 * the class is not modeled yet, the two functions are the evidence.
 */
class Unk803CA2D0 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA2D0(); // at 0x8

    char unk04[0x10 - 0x4]; // at 0x4
    u8 mFlag10;         // at 0x10
    u8 mFlag11;         // at 0x11
    u8 mFlag12;         // at 0x12
    u8 mFlag13;         // at 0x13
    s32 mState14;       // at 0x14
    u8 mFlag18;         // at 0x18
    char unk19[0x3];    // at 0x19
    s32 mState1C;       // at 0x1C
    char unk20[0x4];    // at 0x20
    f32 mAngle24;       // at 0x24
    f32 mAngle28;       // at 0x28
    f32 mAngle2C;       // at 0x2C
    char unk30[0x1C];   // at 0x30
    f32 mField4C;       // at 0x4C
    char unk50[0x8];    // at 0x50
    f32 mField58;       // at 0x58
    f32 mField5C;       // at 0x5C
    s32 mField60;       // at 0x60
    char unk64[0x14];   // at 0x64
    u32 mUnk78;         // at 0x78
    char unk7C[0x24];   // at 0x7C
    f32 mFieldA0;       // at 0xA0
    f32 mFieldA4;       // at 0xA4
    f32 mFieldA8;       // at 0xA8
    f32 mFieldAC;       // at 0xAC
    char unkB0[0x14C - 0xB0]; // at 0xB0
};


/**
 * @brief Block at 0x4E8 of Unk80320EFC, cleared as one piece by the reset
 *
 * TODO(fork): placeholder names; the members are the words fn_803231A4 writes,
 * and nothing in the unit names them yet (R7 open naming).
 */
struct Unk80320EFCBlock {
    // total size: 0x30
    f32 mField4E8;                // at 0x4E8
    f32 mField4EC;                // at 0x4EC
    f32 mUnk4F0;                  // at 0x4F0
    u32 mUnk4F4;                  // at 0x4F4
    u8 mUnk4F8;                   // at 0x4F8
    u8 mUnk4F9;                   // at 0x4F9
    u8 mUnk4FA;                   // at 0x4FA
    u8 mUnk4FB;                   // at 0x4FB
    u8 mUnk4FC;                   // at 0x4FC
    u8 mUnk4FD;                   // at 0x4FD
    u8 mUnk4FE;                   // at 0x4FE
    u8 unk4FF;                    // at 0x4FF
    f32 mUnk500;                  // at 0x500
    s32 mUnk504;                  // at 0x504
    s32 mUnk508;                  // at 0x508
    bool mUnk50C;                 // at 0x50C
    char unk50D[0x3];              // at 0x50D
    s32 mUnk510;                  // at 0x510
    u8 mUnk514;                   // at 0x514
    u8 mUnk515;                   // at 0x515
    char unk516[0x2];              // at 0x516
};

/**
 * @brief Settings block at 0x4 of Unk803CA260, cleared and filled as one piece by fn_80323228
 *
 * 0x4E4 bytes, ending where mBlock begins. Retail reaches the block through a base
 * pointer in fn_80323228 (every store there emits off pObj + 4), so the block is a
 * member of its own, like mBlock at 0x4E8. The struct and member names are
 * fabricated; the fields keep their offset names in Unk803CA260 (R7 open naming).
 */
struct Unk80323228Settings { // fabricated name
    // total size: 0x4E4
    f32 field_0x04;               // at 0x4
    f32 field_0x08;               // at 0x8
    f32 field_0x0C;               // at 0xC
    u8 pad_10[0x450 - 0x10];       // at 0x10
    f32 field_0x450;              // at 0x450
    f32 field_0x454;              // at 0x454
    f32 field_0x458;              // at 0x458
    f32 field_0x45C;              // at 0x45C
    f32 field_0x460;              // at 0x460
    f32 field_0x464;              // at 0x464
    f32 field_0x468;              // at 0x468
    f32 field_0x46C;              // at 0x46C
    f32 field_0x470;              // at 0x470
    f32 field_0x474;              // at 0x474
    f32 field_0x478;              // at 0x478
    f32 field_0x47C;              // at 0x47C
    nw4r::math::VEC3 field_0x480;  // at 0x480
    nw4r::math::VEC3 field_0x48C;  // at 0x48C
    u8 field_0x498;               // at 0x498
    u8 pad_499[0x49C - 0x499];     // at 0x499
    f32 field_0x49C;              // at 0x49C
    f32 field_0x4A0;              // at 0x4A0
    f32 field_0x4A4;              // at 0x4A4
    f32 field_0x4A8;              // at 0x4A8
    u32 field_0x4AC;              // at 0x4AC
    f32 field_0x4B0;              // at 0x4B0
    f32 field_0x4B4;              // at 0x4B4
    f32 field_0x4B8;              // at 0x4B8
    f32 field_0x4BC;              // at 0x4BC
    f32 field_0x4C0;              // at 0x4C0
    f32 field_0x4C4;              // at 0x4C4
    f32 field_0x4C8;              // at 0x4C8
    f32 field_0x4CC;              // at 0x4CC
    f32 field_0x4D0;              // at 0x4D0
    f32 field_0x4D4;              // at 0x4D4
    s32 field_0x4D8;              // at 0x4D8
    f32 field_0x4DC;              // at 0x4DC
    f32 field_0x4E0;              // at 0x4E0
    f32 field_0x4E4;              // at 0x4E4
};


/**
 * @brief Object at RPBowScene::unkPtr_0xA0, vtable lbl_803CA260: the ball aim state
 *
 * 0x538 bytes. Set up by fn_80323228 and driven by RPBow_80320EFC.cpp.
 */
class Unk803CA260 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA260(); // at 0x8

    //! Puts the aim where the last throw left it
    void SetAim(f32 position, f32 angle) { // fabricated
        mBlock.mUnk4F0 = position;
        mBlock.mField4EC = angle;
    }

    // total size: 0x538
    Unk80323228Settings mSettings; // at 0x4, fabricated name
    Unk80320EFCBlock mBlock;       // at 0x4E8
    Unk803CA2D0* mpUnk518;    // at 0x518
    Bowling::LaneContext* mpLane; // at 0x51C
    Bowling::NpcLaneDataHolder* mpNpcLaneData; // at 0x520
    BowPad* mpPad;                 // at 0x524
    u32 field_0x528;               // at 0x528
    RPBowSoundActor* mpSoundActor; // at 0x52C
    RPBowBallSndObject* mpBallSndObject; // at 0x530
    f32 field_0x534;               // at 0x534
};

/**
 * @brief Object at RPBowScene::unkPtr_0xF4
 *
 * 0x218 bytes, vtable lbl_803CA2A8. Set up by fn_80318EB0 and read by fn_80316A7C.
 */
class Unk803CA2A8 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA2A8(); // at 0x8

    char unk04[0xA4 - 0x4];
    //! One entry per lane, handed to the lane fn_80330EBC creates (fn_80327858 keeps it at 0xC)
    void* pUnk_0xA4[7];  // at 0xA4
    char unk0C0[0x218 - 0xC0];
};

/**
 * @brief Primary base of the object at RPBowScene::unkPtr_0xC4
 *
 * Named after its construction vtable lbl_803CA398 (all-zero slots): the ctor in
 * RPBow_80313028 stores it at 0x0 before constructing the IRPSysHostIOSocket
 * subobject at 0x4. The derived vtable lbl_803CA910 overrides its four slots with
 * fn_8034C6B0, fn_8034C230, fn_8034C1AC and fn_8034C6AC.
 */
class Unk803CA398 {
public:
    virtual void VF_0x08(u32 arg0, u32 arg1, u8* pArg2, u32 arg3, s32 arg4);
    virtual s32 VF_0x0C();
    virtual void VF_0x10(u32 arg0, s32 arg1);
    virtual void VF_0x14();
};

/**
 * @brief Object at RPBowScene::unkPtr_0xC4
 *
 * 0x24 bytes, vtable lbl_803CA910: the primary Unk803CA398 subobject at 0x0 and
 * the IRPSysHostIOSocket subobject at 0x4 (the ctor stores lbl_803CA910 + 0x18
 * at 0x4), with the data members after them.
 */
class Unk803CA910 : public Unk803CA398, public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA910();

    virtual void VF_0x08(u32 arg0, u32 arg1, u8* pArg2, u32 arg3, s32 arg4);
    virtual s32 VF_0x0C();
    virtual void VF_0x10(u32 arg0, s32 arg1);
    virtual void VF_0x14();

    Bowling::SceneObjectManager* mpSceneObjectManager; // at 0x8
    Unk803CA1C8* mpTrack;                              // at 0xC
    RPGrpScreen* mpScreen;                             // at 0x10
    RPGrpCamera* mpCamera;                             // at 0x14
    Bowling::NpcLaneDataHolder* unkPtr_0x18;           // at 0x18
    Bowling::LaneContext* unkPtr_0x1C;                 // at 0x1C
    s32 field_0x20;                                    // at 0x20
};

/**
 * @brief Resource holder at lbl_804BF9A8
 *
 * 0x10 bytes, vtable lbl_803CA570. IRPSysHostIOSocket is its only base: the
 * deleting destructor destroys it and frees the object, and the vtable's
 * other two slots are the base's stubs. fn_80320E00 loads the bowling
 * archives and the BowExcelGlobal.bin table into it, and the trajectory
 * units read that table as floats.
 */
class Unk803CA570 : public IRPSysHostIOSocket {
public:
    /**
     * @brief Constructor
     */
    Unk803CA570() : mpTable(NULL) {}

    /**
     * @brief Destructor
     */
    virtual ~Unk803CA570(); // at 0x8

    f32* mpTable;                  // at 0x4 (BowExcelGlobal.bin data)
    EGG::Archive* mpCommonArchive; // at 0x8
    EGG::Archive* mpLocalArchive;  // at 0xC
};

/**
 * @brief Pin status with its constructor defaults
 */
struct RPBowPinDefault : public Bowling::PinStatus {
    RPBowPinDefault() {
        Reset();
    }

    //! Every pin standing
    void Reset() { // fabricated
        pinBits[0] = pinBits[1] = pinBits[2] = pinBits[3] = -1;
        pinCount = 10;
    }
};

/**
 * @brief One entry of the array in Unk803CA274, 0x4C bytes
 */
struct Unk803CA274Entry {
    RPBowPinDefault mPins[3]; // at 0x00
    char unk3C[0x10];         // at 0x3C
};

/**
 * @brief Primary base of the object at RPBowScene::unkPtr_0xFC
 */
class Unk803CA378 {
public:
    virtual u32 VF_0x08();
    virtual s32 VF_0x0C();
    virtual u8 VF_0x10();
    virtual void VF_0x14();
    virtual s32 VF_0x18();
};

/**
 * @brief Object at RPBowScene::unkPtr_0xFC, vtable lbl_803CA274
 *
 * 0xD84 bytes.
 */
class Unk803CA274 : public Unk803CA378, public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA274();

    char unk_08[0x38 - 0x08];         // at 0x08
    RPBowPinDefault field_0x38;       // at 0x38
    RPBowPinDefault field_0x4C;       // at 0x4C
    char unk_60[0x74 - 0x60];         // at 0x60
    Unk803CA274Entry mEntries[44];    // at 0x74
};

/**
 * @brief One block of the object at RPBowScene::unkPtr_0x100, 0xE0 bytes
 */
struct Unk803CA200Block {
    s32 mRackCount;                // at 0x00
    RPBowPinDefault mRacks[10];    // at 0x04: the racks left after each roll
    s32 mScore;                    // at 0xCC
    s32 mExtraCount;               // at 0xD0
    u8 mIsClear[0xC];              // at 0xD4: whether the roll cleared the rack
};

/**
 * @brief Object at RPBowScene::unkPtr_0x100, vtable lbl_803CA200
 *
 * 0x3E4 bytes.
 */
class Unk803CA200 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual BOOL VF_0x10();
    virtual void VF_0x14();
    virtual BOOL VF_0x18();

    //! Roll number of the current frame
    s32 GetRollCount() { // fabricated
        return field_0x3CC >= 0 ? field_0x3CC
                                : mBlocks[mBlockIndex].mExtraCount;
    }

    //! The pins left standing by the last roll
    Bowling::PinStatus& GetPinStatus() { // fabricated
        return field_0x3A0;
    }

    s32 field_0x04;                   // at 0x04
    s32 mBlockIndex;                  // at 0x08
    Unk803CA200Block mBlocks[4];      // at 0x0C
    RPBowPinDefault field_0x38C;      // at 0x38C
    RPBowPinDefault field_0x3A0;      // at 0x3A0
    RPBowPinDefault field_0x3B4;      // at 0x3B4
    u8 field_0x3C8;                   // at 0x3C8
    u8 field_0x3C9;                   // at 0x3C9
    u8 field_0x3CA;                   // at 0x3CA
    s32 field_0x3CC;                  // at 0x3CC
    u8 field_0x3D0;                   // at 0x3D0
    u8 field_0x3D1;                   // at 0x3D1
    s32 field_0x3D4;                  // at 0x3D4
    s32 field_0x3D8;                  // at 0x3D8
    s32 field_0x3DC;                  // at 0x3DC
    f32 field_0x3E0;                  // at 0x3E0
};

/**
 * @brief Object at RPBowScene::unkPtr_0x104 and 0x108, vtable lbl_803CA1E0
 *
 * 0xE4 bytes.
 */
class Unk803CA1E0 {
public:
    Unk803CA1E0();

    void* vtable;                     // at 0x00
    char unk_04[0xBC - 0x04];         // at 0x04
    RPBowPinDefault mStatus;          // at 0xBC
    char unk_D0[0x14];                // at 0xD0
};

/**
 * @brief Object at RPBowScene::unkPtr_0xB4, vtable lbl_803CA6B0
 *
 * 0x78 bytes.
 */
class Unk803CA6B0 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();

    char unk_04[0x78 - 0x04];         // at 0x04
};

/**
 * @brief Object at RPBowScene::unkPtr_0xB8, vtable lbl_803CA758: the play state of
 * the mode RPBow_803363D0.cpp runs
 *
 * 0x6C bytes. The vtable slots are fn_80337EA4, fn_8033763C, fn_8033758C and
 * fn_80337EA0, which that unit keeps as free functions. fn_803380DC stores the
 * scene objects the functions work on.
 */
class Unk803CA758 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();

    Bowling::Unk8032EA58* mpDisplay;                  // at 0x04
    Bowling::SceneObjectManager* mpSceneObjects;      // at 0x08
    Bowling::NpcLaneDataHolder* mpNpcLaneData;        // at 0x0C
    Unk803CA2C0* mpCamera;                            // at 0x10
    Unk803CA200* mpScore;                             // at 0x14
    Unk803CA260* mpAim;                               // at 0x18
    Bowling::LaneContext* mpLane;                     // at 0x1C
    Unk803CA2D0* mpSwing;                             // at 0x20
    BowPad* mpPad;                                    // at 0x24
    RPBowScene* mpScene;                              // at 0x28
    RPBowSoundActor* mpSoundActor;                    // at 0x2C
    u8 field_0x30;                                    // at 0x30
    s32 mState;                                       // at 0x34
    s32 mTimer;                                       // at 0x38
    u8 field_0x3C;                                    // at 0x3C
    u8* field_0x40;                                   // at 0x40
    s32 field_0x44;                                   // at 0x44
    s32 field_0x48;                                   // at 0x48
    s32 field_0x4C;                                   // at 0x4C
    u8 field_0x50;                                    // at 0x50
    u8 field_0x51;                                    // at 0x51
    u8 field_0x52;                                    // at 0x52
    f32 field_0x54;                                   // at 0x54
    f32 field_0x58;                                   // at 0x58
    s32 field_0x5C;                                   // at 0x5C
    u8 field_0x60;                                    // at 0x60
    u8 field_0x61;                                    // at 0x61
    s32 field_0x64;                                   // at 0x64
    s32 field_0x68;                                   // at 0x68
};

/**
 * @brief Lane element of the large objects at RPBowScene::unkPtr_0xBC and 0xC0
 *
 * 0xFC bytes, vtable lbl_803CA640.
 */
class Unk803CA640 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();

    char unk_04[0xFC - 0x04];         // at 0x04
};

/**
 * @brief One 0xF30-byte block of the large lane objects
 */
struct Unk803C1C80CBlock {
    char unk_000[0x1E0];              // at 0x000
    Unk803CA640 mLanes[10];           // at 0x1E0
    char unk_BB8[0x378];              // at 0xBB8
};

/**
 * @brief Object at RPBowScene::unkPtr_0xC0, vtable lbl_803CA880
 *
 * 0x1C80C bytes; derived Unk803CA248 is stored at 0xBC.
 */
class Unk803CA880 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();

    char unk_04[0x30 - 0x04];         // at 0x04
    Unk803C1C80CBlock mBlocks[30];    // at 0x30
    char unk_1C7D0[0x3C];             // at 0x1C7D0
};

/**
 * @brief Object at RPBowScene::unkPtr_0xBC, vtable lbl_803CA248
 *
 * 0x1C80C bytes.
 */
class Unk803CA248 : public Unk803CA880 {
public:
    virtual void VF_0x08();
};

namespace Bowling {

/**
 * @brief Header of the lane resource file
 *
 * The two words are added to the file's own address, so they are offsets
 * inside the file.
 */
struct Unk80341390Res {
    char unk00[0x28]; // at 0x00
    u32 unk28;        // at 0x28
    u32 unk2C;        // at 0x2C
    u32 entryCount;   // at 0x30
};

/**
 * @brief One entry of the two arrays kept by Unk80341390
 */
struct Unk80341504 {
    // total size: 0x524
    u8 pad_00[0x524]; // at 0x000
};

/**
 * @brief Lane resource table at RPBowScene::unkPtr_0xC8 and 0xCC
 *
 * total size: 0x18. RPBow_80340C34.cpp still carries a local copy of this
 * type and its helpers; the two must move here together.
 */
struct Unk80341390 {
    // total size: 0x18
    Unk80341504* pArr_0x0; // at 0x00
    Unk80341504* pArr_0x4; // at 0x04
    Unk80341390Res* pRes;  // at 0x08
    u8* pUnk_0xC;         // at 0x0C
    u8* pUnk_0x10;        // at 0x10
    bool flag_0x14;       // at 0x14
};

} // namespace Bowling

//! @}

#endif
