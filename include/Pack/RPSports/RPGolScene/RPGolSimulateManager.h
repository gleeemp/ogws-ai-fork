#ifndef RP_GOL_SIMULATE_MANAGER_H
#define RP_GOL_SIMULATE_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPSports/RPGolScene/RPGolArray.h>
#include <Pack/RPSports/RPGolScene/RPGolArrayEntry12.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

#include <nw4r/math.h>

//! @addtogroup rp_gol
//! @{

class RPSysEffect;
class RPGolClub795C;
class RPGolBallSndObject;

extern "C" void fn_8029A038();
extern "C" void fn_8029ADBC();

/**
 * @brief Element of the 4-entry array at RPGolSimulateManagerObj::0xA0
 *
 * fabricated name: its constructor and destructor are separate functions in
 * RPGolMapObjBall.cpp, and the constructor writes the
 * u16 at 0 and the three words copied from lbl_804A89CC.
 */
class RPGolArrayEntry10 {
public:
    RPGolArrayEntry10();
    ~RPGolArrayEntry10();

    u16 mUnk0;             // at 0x0
    char unk2[2];          // at 0x2
    nw4r::math::VEC3 mPos; // at 0x4
};

/**
 * @brief One simulation object (the ball state) of the golf simulation manager
 *
 * The type is named after the unit that owns its array; its layout is the one
 * the units that touch it prove: RPGolSimulateManager.cpp constructs four of
 * them 0x1AC bytes apart and its constructor in RPGolMapObjBall.cpp fills the
 * members below.
 */
class RPGolSimulateManagerObj : public RPGolMapObjBase {
public:
    /**
     * @brief Constructor
     *
     * @param noEffect Whether the ball goes without its effects and its sound
     */
    RPGolSimulateManagerObj(int noEffect = 0);
    virtual ~RPGolSimulateManagerObj() {} // at 0x8

    u8 field_50;                    // at 0x50
    char unk51[0x54 - 0x51];
    s32 field_54;                   // at 0x54
    s32 field_58;                   // at 0x58
    u8 field_5C;                    // at 0x5C
    u8 field_5D;                    // at 0x5D
    u8 field_5E;                    // at 0x5E
    char unk5F[0x60 - 0x5F];
    nw4r::math::VEC3 field_60;       // at 0x60 (position copied from 0x4C)
    nw4r::math::VEC3 field_6C;       // at 0x6C
    nw4r::math::VEC3 field_78;       // at 0x78
    f32 field_84;                   // at 0x84
    f32 field_88;                   // at 0x88
    f32 field_8C;                   // at 0x8C
    u16 field_90;                   // at 0x90
    u16 field_92;                   // at 0x92
    s32 field_94;                   // at 0x94
    s32 field_98;                   // at 0x98
    s32 field_9C;                   // at 0x9C
    RPGolArray<RPGolArrayEntry10> mA0; // at 0xA0 (positions fn_8029A724 fills)
    nw4r::math::VEC3 field_AC;       // at 0xAC
    u8 field_B8;                    // at 0xB8
    char unkB9[0xBC - 0xB9];
    s32 field_BC;                   // at 0xBC
    nw4r::math::VEC3 field_C0;       // at 0xC0
    f32 field_CC;                   // at 0xCC
    f32 field_D0;                   // at 0xD0
    f32 field_D4;                   // at 0xD4
    f32 field_D8;                   // at 0xD8
    f32 field_DC;                   // at 0xDC
    f32 field_E0;                   // at 0xE0
    //! Position of the ball: fn_802970BC compares its y with the height of the
    //! ground, and the camera units subtract it from the camera's own position
    nw4r::math::VEC3 field_E4;       // at 0xE4
    f32 field_F0;                   // at 0xF0
    f32 field_F4;                   // at 0xF4
    f32 field_F8;                   // at 0xF8
    //! Point the tilt of the camera is measured from (fn_802B65D0 turns it)
    nw4r::math::VEC3 field_FC;       // at 0xFC
    s32 field_108;                  // at 0x108 (frame the ball is at)
    s32 field_10C;                  // at 0x10C
    s32 field_110;                  // at 0x110
    s32 field_114;                  // at 0x114
    s32 field_118;                  // at 0x118
    s32 field_11C;                  // at 0x11C
    u16 field_120;                  // at 0x120
    char unk122[0x124 - 0x122];
    s32 field_124;                  // at 0x124
    u8 field_128;                   // at 0x128
    u8 field_129;                   // at 0x129
    char unk12A[2];
    f32 field_12C;                  // at 0x12C
    f32 field_130;                  // at 0x130
    f32 field_134;                  // at 0x134
    u32 field_138;                  // at 0x138
    RPSysEffect* field_13C;          // at 0x13C
    RPSysEffect* field_140;          // at 0x140
    RPGolBallSndObject* field_144;  // at 0x144
    u8 field_148;                   // at 0x148
    u8 field_149;                   // at 0x149
    u8 field_14A;                   // at 0x14A
    u8 field_14B;                   // at 0x14B
    RPGolClub795C* mp14C;           // at 0x14c
    RPGolMapObjBase field_150;      // at 0x150
    nw4r::math::VEC3 field_1A0;      // at 0x1A0
};

/**
 * @brief Item of the four-element array owned by the manager
 *
 * 0x60 bytes with two polymorphic bases: the map object that shows the balloon
 * and, at 0x50, the callback its model calls back through (the same pair
 * RPGolMapObjPin has). The members below are what fn_802B02F8, fn_802B02A8 and
 * fn_802B020C (RPGol_802AFDD8.cpp) and RPGolFukidasi.cpp reach.
 */
class RPGolSimulateManagerItem : public RPGolMapObjBase,
                                 public IRPGrpModelCallback {
public:
    RPGolSimulateManagerItem() {}
    virtual ~RPGolSimulateManagerItem() {} // at 0x8

    virtual void EditJointLocalMtx(RPGrpModel* pModel, u16 idx,
                                   nw4r::math::MTX34* pMtx,
                                   nw4r::math::VEC3* pScale);

    u8 mUnk54;                // at 0x54 (flag fn_802B020C writes)
    char unk55[0x58 - 0x55];  // at 0x55
    u32 mUnk58;               // at 0x58
    u32 mUnk5C;               // at 0x5C (cleared whenever mUnk58 is set)
};

/**
 * @brief Golf simulation manager
 */
class RPGolSimulateManager : public RPGolStubHead {
public:
    /**
     * @brief Constructor
     */
    RPGolSimulateManager() {
        fn_8029ADBC();
        fn_8029A038();
        pItems = new RPGolSimulateManagerItem[4];
    }

    virtual ~RPGolSimulateManager() {} // at 0x8

    RPGolSimulateManagerObj objects[4]; // at 0x4
    //! Object the camera units follow: the ball the scene is playing
    RPGolSimulateManagerObj* pCurrent;  // at 0x6B4
    RPGolSimulateManagerItem* pItems;    // at 0x6B8
};

//! Instance of the golf simulation manager
extern "C" RPGolSimulateManager* lbl_804BF890;

//! @}

#endif
