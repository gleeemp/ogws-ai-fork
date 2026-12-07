#ifndef RP_SPORTS_BSB_AREA_HIT_H
#define RP_SPORTS_BSB_AREA_HIT_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbField.h>

//! @addtogroup rp_bsb
//! @{

/**
 * @brief One block of the two action tables of RPBsbAreaHit (0x20 bytes)
 *
 * TODO(fork): placeholder name and body. No code reads inside a block: the
 * unit hands its address to fn_801C48F4, which keeps it in the object at 0x4,
 * and to fn_801C4900.
 */
struct RPBsbAreaHitAction {
    char unk00[0x20]; // at 0x0
};

/**
 * @brief Object the collision calls of RPBsbAreaHit take, reached through 0x100
 *
 * TODO(fork): placeholder name. Its only known member is the flag at 0x5C,
 * cleared by fn_8028204C; fn_802571A0, fn_802574C0 and fn_80257568 take it.
 */
struct RPBsbAreaHitBound {
    char unk00[0x5C]; // at 0x0
    u8 mUnk5C;        // at 0x5C
};

/**
 * @brief Object at RPBsbAreaHit+0x100 holding the bound object
 *
 * TODO(fork): placeholder name; the unit only reads its first word.
 */
struct RPBsbAreaHitHolder {
    RPBsbAreaHitBound* mpBound; // at 0x0
};

/**
 * @brief Sports manager at lbl_804BF730, holding the object at 0x70
 *
 * TODO(fork): placeholder name; RPBsbBall.cpp declares the same object as
 * Unk8024E9F4Mgr with its member at 0x6C, and only the member at 0x70 is
 * reached here.
 */
struct RPBsbAreaHitManager {
    char unk00[0x70]; // at 0x0
    void* mpUnk70;    // at 0x70
};

/**
 * @brief Object at 0x130, which keeps the field it was told to report to
 *
 * TODO(fork): placeholder name; only fn_8026C4DC reads it in this unit.
 */
struct RPBsbAreaHitOwner {
    char unk00[0x14]; // at 0x0
    void* mpField;    // at 0x14
};

/**
 * @brief One of the three hit checkers at 0x204/0x208/0x20C
 *
 * TODO(fork): placeholder name; no symbol in the binary names this type. The
 * unit only starts, releases and advances it, so only the slots it calls are
 * declared. fn_80283E98, fn_80283EAC, fn_80283EA4 and fn_80283EB4 in
 * RPBsbEnvironment.cpp are the rest of its interface, and they name no class
 * either.
 */
class RPBsbAreaHitChecker {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
};

/**
 * @brief One of the five hit regions at 0x27C, with the flag at 0x38
 *
 * TODO(fork): placeholder name; no symbol in the binary names this type.
 */
class RPBsbAreaHitRegion {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    char unk04[0x38 - 0x04]; // at 0x4
    u8 mUnk38;               // at 0x38
};

/**
 * @brief Object at 0x11C/0x120, advanced and released through its 0x28 pointer
 *
 * TODO(fork): placeholder name. Its members at 0x280, 0x2A8 and 0x485 are the
 * ones this unit reaches; like RPBsbAreaHit it leads with 0x28 bytes of data
 * and then the pointer whose object the virtual calls run on.
 */
class RPBsbAreaHitTarget {
public:
    char unk00[0x28]; // at 0x0

    virtual void unk08();          // at 0x8
    virtual void unk0C();          // at 0xC
    virtual void unk10();          // at 0x10
    virtual void unk14();          // at 0x14
    virtual void unk18();          // at 0x18
    virtual void unk1C();          // at 0x1C
    virtual void unk20();          // at 0x20
    virtual void unk24();          // at 0x24
    virtual void unk28();          // at 0x28
    virtual void unk2C();          // at 0x2C
    virtual void unk30(f32 value); // at 0x30
    virtual void unk34();          // at 0x34

    char unkGap[0x280 - 0x2C]; // at 0x2C
    u8 mUnk280;                 // at 0x280
    char unk281[0x2A8 - 0x281]; // at 0x281
    void* mpUnk2A8;             // at 0x2A8
    char unk2AC[0x485 - 0x2AC]; // at 0x2AC
    u8 mUnk485;                 // at 0x485
};

/**
 * @brief Area hit object: speed, timer, state, regions and the field it tests
 *
 * TODO(fork): placeholder name; the unit is retro-fitted from its first
 * function, and no symbol in the binary names the class. Its virtual table
 * pointer sits at 0x28, not 0 (retail loads 0x28(%r3) before every virtual
 * call), so the leading 0x28 bytes are declared before the virtuals and the
 * members after them start at 0x2C; the action pointer the setter fn_801C48F4
 * keeps at 0x4 stays inside that gap. Only the four slots the unit calls carry
 * a signature; the rest are numbered by their slot offset.
 *
 * The two six-entry tables at 0x2C and 0x144 hold the blocks the action setter
 * is pointed at, the field this hit belongs to is at 0x128 (RPBsbField's own
 * mpData/mpData2 are the data it reads), and the five regions at 0x27C are the
 * ones released by fn_80282A8C.
 */
class RPBsbAreaHit {
public:
    char unk00[0x28]; // at 0x0

    virtual void unk08();          // at 0x8
    virtual void unk0C();          // at 0xC
    virtual void unk10();          // at 0x10
    virtual void unk14();          // at 0x14
    virtual void unk18();          // at 0x18
    virtual void unk1C();          // at 0x1C
    virtual void unk20();          // at 0x20
    virtual void unk24();          // at 0x24
    virtual void unk28();          // at 0x28
    virtual void unk2C();          // at 0x2C
    virtual void unk30(f32 value); // at 0x30
    virtual void unk34();          // at 0x34
    virtual void unk38();          // at 0x38
    virtual void unk3C();          // at 0x3C
    virtual void unk40();          // at 0x40
    virtual void unk44();          // at 0x44
    virtual void unk48();          // at 0x48
    virtual void unk4C();          // at 0x4C
    virtual void unk50();          // at 0x50
    virtual void unk54();          // at 0x54
    virtual void unk58();          // at 0x58
    virtual void unk5C();          // at 0x5C
    virtual void unk60();          // at 0x60
    virtual void unk64();          // at 0x64
    virtual void unk68();          // at 0x68
    virtual void unk6C();          // at 0x6C
    virtual void unk70();          // at 0x70
    virtual void unk74();          // at 0x74
    virtual void unk78();          // at 0x78
    virtual void unk7C();          // at 0x7C
    virtual void unk80();          // at 0x80
    virtual void unk84();          // at 0x84
    virtual void unk88();          // at 0x88
    virtual void unk8C(f32 value); // at 0x8C

    RPBsbAreaHitAction mActions[6];    // at 0x2C
    char unkEC[0xF0 - 0xEC];           // at 0xEC
    f32 mUnkF0;                        // at 0xF0
    f32 mUnkF4;                        // at 0xF4
    f32 mUnkF8;                        // at 0xF8
    s32 mUnkFC;                        // at 0xFC
    RPBsbAreaHitHolder* mpUnk100;      // at 0x100
    void* mpUnk104;                    // at 0x104
    void* mpUnk108;                    // at 0x108
    char unk10C[0x118 - 0x10C];        // at 0x10C
    void* mpUnk118;                    // at 0x118
    RPBsbAreaHitTarget* mpUnk11C;      // at 0x11C
    RPBsbAreaHitTarget* mpUnk120;      // at 0x120
    char unk124[0x128 - 0x124];        // at 0x124
    RPBsbField* mpField;               // at 0x128
    char unk12C[0x130 - 0x12C];        // at 0x12C
    RPBsbAreaHitOwner* mpUnk130;       // at 0x130
    char unk134[0x144 - 0x134];        // at 0x134
    RPBsbAreaHitAction mSubActions[6]; // at 0x144
    RPBsbAreaHitChecker* mpUnk204;     // at 0x204
    RPBsbAreaHitChecker* mpUnk208;     // at 0x208
    RPBsbAreaHitChecker* mpUnk20C;     // at 0x20C
    char unk210[0x254 - 0x210];        // at 0x210
    s32 mUnk254;                       // at 0x254
    s32 mUnk258;                       // at 0x258
    s32 mUnk25C;                       // at 0x25C
    u8 mUnk260;                        // at 0x260
    u8 mUnk261;                        // at 0x261
    char unk262[0x264 - 0x262];        // at 0x262
    nw4r::math::VEC3 mUnk264;          // at 0x264
    u32 mUnk270;                       // at 0x270
    u32 mUnk274;                       // at 0x274
    f32 mUnk278;                       // at 0x278
    RPBsbAreaHitRegion* mpUnk27C[5];   // at 0x27C
};

//! @}

#endif
