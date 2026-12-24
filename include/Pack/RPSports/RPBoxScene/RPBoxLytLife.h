#ifndef RP_BOX_LYT_LIFE_H
#define RP_BOX_LYT_LIFE_H
#include <Pack/types_pack.h>

#include <revolution/MTX.h>

#include <nw4r/math/math_types.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Forward declarations
class Unk80311DB8Sub;
class RPGrpCamera;
class RPGrpView;
class RPSysEffect;

//! @addtogroup rp_box
//! @{

/**
 * @brief Life gauge effect group of the boxing HUD
 *
 * Its vtable is lbl_803CA180: RP_DEBUG_STUB_1 is the primary base and
 * IRPSysHostIOSocket the second base at 0x4, then the five virtuals at
 * 0x20..0x30. The last vtable word (0x34) is NULL in the retail data.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk80311DB8 : public RP_DEBUG_STUB_1, public IRPSysHostIOSocket {
public:
    /**
     * @brief Constructor
     */
    Unk80311DB8() {}

    /**
     * @brief Destructor
     */
    virtual ~Unk80311DB8(); // at 0x8

    virtual void unk20(u32 drawGroup, s32 kind); // at 0x20
    virtual void unk24();                        // at 0x24
    virtual void unk28(bool flag);               // at 0x28
    virtual void unk2C();                        // at 0x2C
    virtual void unk30(RPGrpView* pView, const nw4r::math::VEC2* pPos,
                       f32 scale); // at 0x30

    RPSysEffect* mp8;          // at 0x8
    Unk80311DB8Sub* mpArr[10]; // at 0xC
    u8 m34;                    // at 0x34
    u8 m35;                    // at 0x35
    char unk36[0x38 - 0x36];    // at 0x36
    nw4r::math::VEC3 m38;      // at 0x38
    f32 m44;                   // at 0x44
    u8 m48;                    // at 0x48
    char unk49[0x4C - 0x49];    // at 0x49
    s32 m4C;                   // at 0x4C
    nw4r::math::MTX34 m50;     // at 0x50
    RPGrpCamera* mp80;         // at 0x80
    s32 m84;                   // at 0x84
    s32 m88;                   // at 0x88
    s32 m8C;                   // at 0x8C
    s32 m90;                   // at 0x90
    s32 m94;                   // at 0x94
};

/**
 * @brief Effects of one life gauge segment
 *
 * Its vtable is lbl_803CA170: RP_DEBUG_STUB_1 is the base, and the only
 * virtuals are the destructor at 0x8 and init at 0xC.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk80311DB8Sub : public RP_DEBUG_STUB_1 {
public:
    /**
     * @brief Destructor
     */
    virtual ~Unk80311DB8Sub(); // at 0x8

    /**
     * @brief Creates the effects of this segment
     *
     * @param drawGroup Drawing group of the effects
     * @param kind Which set of effects to create
     */
    virtual void init(u32 drawGroup, s32 kind); // at 0xC

    nw4r::math::MTX34 m4;    // at 0x4
    u8 m34;                  // at 0x34
    char unk35[0x38 - 0x35]; // at 0x35
    nw4r::math::VEC3 m38;    // at 0x38
    nw4r::math::VEC3 m44;    // at 0x44
    u8 m50;                  // at 0x50
    char unk51[0x54 - 0x51]; // at 0x51
    f32 m54;                 // at 0x54
    s32 m58;                 // at 0x58
    char unk5C[0x60 - 0x5C]; // at 0x5C
    nw4r::math::VEC3 m60;    // at 0x60
    RPSysEffect** mpp6C;     // at 0x6C
    RPSysEffect** mp70;      // at 0x70
};

//! @}

#endif
