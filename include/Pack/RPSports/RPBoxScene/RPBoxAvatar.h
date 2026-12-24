#ifndef RP_BOX_AVATAR_H
#define RP_BOX_AVATAR_H
#include <Pack/RPUtility/RPUtlState.h>
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802F1CEC.h>

// Forward declarations
class RPGrpCaptureTexture;
class RPGrpScreen;
class RPSysMiddleDB;
class RPGrpModel;

//! @addtogroup rp_box
//! @{

//! @brief Item of the lists the avatar manager updates (fabricated name)
class Unk802F5084Item {
public:
    virtual void v08();
    virtual void v0C(int arg); // at 0xC
};

/**
 * @brief Two models the avatar manager updates together
 *
 * TODO(fork): placeholder name; the pair is only walked two pointers at a
 * time.
 */
struct Unk802F5084Pair {
    Unk802F5084Item* mpUnk0; // at 0x0
    Unk802F5084Item* mpUnk4; // at 0x4
};

//! Animation of the avatar, by the strength of the fight
enum EUnk803C9828Anm {
    EUnk803C9828Anm_0,
    EUnk803C9828Anm_1,
    EUnk803C9828Anm_2
};

/**
 * @brief Avatar of the boxing scene (0x2EC bytes)
 *
 * TODO(fork): placeholder name, from the vtable address.
 */
class Unk803C9828 : public Unk803C18A0 {
public:
    Unk803C9828();

    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    void fn_802F4758();
    void fn_802F438C();

    //! Mii database the icons are picked from
    RPSysMiddleDB* mpMiddleDB; // at 0x10
    //! Capture texture the avatar models are built from
    RPGrpCaptureTexture* mpCapTexture; // at 0x14
    //! Models of the avatar, selected by the index at 0x2A4
    RPGrpModel* mpModels[3]; // at 0x18
    //! First table of model pairs. TODO(fork): the count is unknown; the
    //! array is sized to reach the table at 0xA4.
    Unk802F5084Pair mPairs0[16]; // at 0x24
    //! Second table of model pairs. TODO(fork): the count is unknown; the
    //! array is sized to reach 0x124.
    Unk802F5084Pair mPairs1[16]; // at 0xA4
    char unk124[0x2A4 - 0x124]; // at 0x124
    u32 mUnk2A4;               // at 0x2A4
    s16 mUnk2A8;               // at 0x2A8
    u16 mUnk2AA;               // at 0x2AA
    u16 mIconSize[2];          // at 0x2AC
    f32 mUnk2B0;               // at 0x2B0
    f32 mUnk2B4;               // at 0x2B4
    f32 mUnk2B8;               // at 0x2B8
    f32 mUnk2BC;               // at 0x2BC
    f32 mUnk2C0;               // at 0x2C0
    f32 mUnk2C4;               // at 0x2C4
    EUnk803C9828Anm mUnk2C8;   // at 0x2C8
    //! Animation the avatar plays
    RPUtlState<EUnk803C9828Anm> mAnm; // at 0x2CC
};

/**
 * @brief Object the global lbl_804BF958 points at, the boxing scene
 *
 * TODO(fork): placeholder name; this unit only follows its pointer at 0xB4.
 */
struct Unk802F4F40Local;

// Forward declarations
struct Unk802F6CD8;

//! Sub-object the scene reaches at 0x9C
struct Unk802F4F40Sub9C {
    char unk00[0x438]; // at 0x0
    void* mpUnk438;    // at 0x438
};

//! Sub-object the scene reaches at 0xAC
struct Unk802F4F40SubAC {
    s32 mUnk0;               // at 0x0
    u8 mUnk4;                // at 0x4
    char unk05[0x38 - 0x5];  // at 0x5
    s32 mUnk38;              // at 0x38
    char unk3C[0xCC - 0x3C]; // at 0x3C
    u8 mUnkCC;               // at 0xCC
};

//! Sub-object the scene reaches at 0xA0
struct Unk802F4F40SubA0 {
    char unk00[0x4]; // at 0x0
    s32 mUnk4;       // at 0x4
};

struct Unk802F4F40Scene {
    char unk00[0x9C];             // at 0x0
    Unk802F4F40Sub9C* mpUnk9C;    // at 0x9C
    Unk802F4F40SubA0* mpUnkA0;    // at 0xA0
    void* mpSound;                // at 0xA4
    char unkA8[0xAC - 0xA8];      // at 0xA8
    Unk802F4F40SubAC* mpUnkAC;    // at 0xAC
    Unk802F6CD8* mpB0;            // at 0xB0
    Unk802F4F40Local* mpUnkB4;    // at 0xB4
    char unkB8[0xD8 - 0xB8];      // at 0xB8
    RPGrpScreen* mpScreen;        // at 0xD8
};

/**
 * @brief Object the scene's pointer at 0xB4 refers to
 *
 * TODO(fork): placeholder name; the fields the avatar reads.
 */
struct Unk802F4F40Local {
    char unk00[0x32]; // at 0x0
    u8 mUnk32;        // at 0x32
    u8 mUnk33;        // at 0x33
    char unk34[0x6];  // at 0x34
    u8 mUnk3A;        // at 0x3A
    u8 mUnk3B;        // at 0x3B
    u8 mUnk3C;        // at 0x3C
    u32 mUnk40;       // at 0x40
    u32 mUnk44;       // at 0x44
};

/**
 * @brief Object fn_802F57A0 and fn_802F57CC fill in
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet. The
 * word at 0xC is always 2 and comes first in the table lbl_80390D00, whose
 * entries are 0xC bytes of the same shape.
 */
struct Unk802F57A0Obj {
    f32 mUnk00; // at 0x0
    f32 mUnk04; // at 0x4
    f32 mUnk08; // at 0x8
    u32 mUnk0C; // at 0xC
    u16 mUnk10; // at 0x10
    u16 mUnk12; // at 0x12
    u16 mUnk14; // at 0x14
    u16 mUnk16; // at 0x16
};

//! @}

#endif
