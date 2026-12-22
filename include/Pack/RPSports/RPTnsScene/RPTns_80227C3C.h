#ifndef RP_SPORTS_TNS_80227C3C_H
#define RP_SPORTS_TNS_80227C3C_H
#include <Pack/RPSports/RPTnsScene/RPTns_8022F1EC.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Vector of three floats
 */
struct UnkVec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Argument object passed by the caller
 */
struct Unk80227C3CArg {
    u8 pad_0x0[0x8]; // at 0x0
    UnkVec3 vec;     // at 0x8
};

/**
 * @brief Tennis scene state object, vtable lbl_803C4288
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_80228164 runs the Unk803C38D8 constructor (fn_80216EA8) and
 * then stores this vtable, so it derives from it. The scene manager allocates
 * it with operator new(0xB4), keeps it at 0x178 and reads its state word at
 * 0x4. The five virtuals after the destructor are the slots lbl_803C4288
 * overrides: fn_802280C4 at 0xC, fn_8022808C at 0x10, fn_80227F48 at 0x14,
 * fn_80227BD8 at 0x18 and fn_80227A10 at 0x1C; the last two are defined in
 * other units, so the class declares them but defers to those symbols.
 */
class Unk80227C3C : public Unk803C38D8 {
public:
    virtual ~Unk80227C3C(); // at 0x8

    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C

public:
    s32 state;          // at 0x4
    u32 field_0x8;      // at 0x8
    u32 field_0xC;      // at 0xC
    u32 field_0x10;     // at 0x10
    u32 field_0x14;     // at 0x14
    s32 field_0x18[4];  // at 0x18
    u32 field_0x28[4];  // at 0x28 (the look-up table fn_80216D5C fills)
    u32 field_0x38;     // at 0x38
    u32 field_0x3C;     // at 0x3C
    u32 field_0x40;     // at 0x40
    u32 field_0x44;     // at 0x44
    u32 field_0x48;     // at 0x48
    u32 field_0x4C;     // at 0x4C
    u32 field_0x50;     // at 0x50
    u32 field_0x54;     // at 0x54
    u32 field_0x58;     // at 0x58
    u32 field_0x5C;     // at 0x5C
    u32 field_0x60;     // at 0x60
    u32 field_0x64;     // at 0x64
    u32 field_0x68;     // at 0x68
    u32 field_0x6C;     // at 0x6C
    u32 field_0x70;     // at 0x70
    u32 field_0x74;     // at 0x74
    u32 field_0x78;     // at 0x78
    u32 field_0x7C;     // at 0x7C
    u32 field_0x80;     // at 0x80
    s32 field_0x84;     // at 0x84
    u32 field_0x88;     // at 0x88
    u32 field_0x8C;     // at 0x8C
    u32 field_0x90;     // at 0x90
    u32 field_0x94;     // at 0x94
    u32 field_0x98;     // at 0x98
    u32 field_0x9C;     // at 0x9C
    UnkVec3 field_0xA0; // at 0xA0
    u32 field_0xAC;     // at 0xAC
    s32 field_0xB0;     // at 0xB0
};

//! @}

#endif
