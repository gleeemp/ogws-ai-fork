#ifndef RP_SPORTS_BSB_AREA_HIT_H
#define RP_SPORTS_BSB_AREA_HIT_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>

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
 * TODO(fork): placeholder name. Its known members are the vtable pointer at 0
 * and the flag at 0x5C, cleared by fn_8028204C; fn_802571A0, fn_802574C0 and
 * fn_80257568 take it. Only the slot fn_80256B7C calls is typed.
 */
class RPBsbAreaHitBound {
public:
    virtual void unk08(); // at 0x8
    //! Tests a position and angle against the bound (fn_80256B7C)
    virtual s32 unk0C(RPBsbFieldData2* pData, nw4r::math::VEC3* pVec,
                      f32 value); // at 0xC

    char unk04[0x5C - 0x4]; // at 0x4 (the vtable pointer is at 0x0)
    u8 mUnk5C;             // at 0x5C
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

// Forward declarations
class RPBsbAreaHitTarget;

/**
 * @brief Interface the hit regions report their effect values to
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class. It
 * sits behind the pointer at 0x2C of RPBsbAreaHitOwner and its vtable pointer
 * is at 0x68, so the leading part is declared before the virtuals.
 */
class RPBsbAreaHitEffect {
public:
    char unk00[0x68]; // at 0x0

    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
    virtual void unk28(); // at 0x28
    virtual void unk2C(); // at 0x2C
    virtual void unk30(); // at 0x30
    virtual void unk34(); // at 0x34
    virtual void unk38(); // at 0x38
    virtual void unk3C(); // at 0x3C
    virtual void unk40(); // at 0x40
    virtual void unk44(); // at 0x44
    virtual void unk48(); // at 0x48
    virtual void unk4C(); // at 0x4C
    virtual void unk50(); // at 0x50
    virtual void unk54(s32 arg, s32 zero, f32 value); // at 0x54
};

/**
 * @brief One of the two widget objects at 0x12C/0x130
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class. The
 * pair is advanced with the frame delta (fn_8027162C calls the slot at 0x10 for
 * both) and the second one keeps the field it was told to report to at 0x14
 * (fn_8026C4DC). fn_80271B7C stores the object at 0x11C in the first one's 0x10.
 */
class RPBsbAreaHitOwner {
public:
    virtual void unk08();          // at 0x8
    virtual void unk0C();          // at 0xC
    virtual void unk10(f32 value); // at 0x10
    virtual void unk14();          // at 0x14
    virtual void unk18();          // at 0x18
    virtual void unk1C();          // at 0x1C
    virtual void unk20();          // at 0x20
    virtual void unk24();          // at 0x24

    char unk04[0x10 - 0x04];     // at 0x4 (the vtable pointer is at 0x0)
    RPBsbAreaHitTarget* mpUnk10; // at 0x10 (the object at 0x11C)
    RPBsbField* mpField;         // at 0x14
    char unkGap18[0x2C - 0x18];  // at 0x18
    RPBsbAreaHitEffect* mpUnk2C; // at 0x2C
};

// Forward declarations
class Unk802831B8Scene;

/**
 * @brief One of the three hit checkers at 0x204/0x208/0x20C
 *
 * TODO(fork): placeholder name; no symbol in the binary names this type. The
 * unit only starts, releases and advances it, so only the slots it calls are
 * declared. fn_80283E98, fn_80283EAC, fn_80283EA4 and fn_80283EB4 in
 * RPBsbEnvironment.cpp are the rest of its interface, and they name no class
 * either. The vtable pointer sits at 0 and the members the environment unit
 * reads start at 0x14.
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

    char unk04[0x14 - 0x04]; // at 0x4
    Unk802831B8Scene* mpUnk14; // at 0x14
    s32 mUnk18;                // at 0x18
    f32 mUnk1C;                // at 0x1C
    u32 mUnk20;                // at 0x20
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

    RPBsbAreaHitOwner* mpOwner; // at 0x4
    nw4r::math::MTX34 mMatrix;   // at 0x8
    u8 mUnk38;                  // at 0x38
};

/**
 * @brief One of the four targets at 0x124, and the objects at 0x11C/0x120
 *
 * TODO(fork): placeholder name. Like RPBsbAreaHit it leads with 0x28 bytes of
 * data and then holds the vtable pointer at 0x28, so the members start at 0x2C.
 * The four targets are 0x4F0 bytes apart; the field a target advances is at
 * 0x54, the matrix fn_8027169C builds is at 0x7C and the object the target
 * reports to sits at 0x2B4. fn_80271B7C creates the 0x11C object with
 * fn_80269DF4 (0x498 bytes) and sets its 0x34/0x38/0x114 words.
 */
//! Object at RPBsbAreaHitTarget+0x50, read for two counters at 0x1C and 0x20
//! TODO(fork): placeholder name; only the two counters are reached.
struct RPBsbAreaHitTargetSub {
    char unk00[0x1C];  // at 0x0
    s32 mUnk1C;        // at 0x1C
    s32 mUnk20;        // at 0x20
};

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

    char unkGap[0x34 - 0x2C];       // at 0x2C
    u32 mUnk34;                     // at 0x34 (set when the object is created)
    u32 mUnk38;                     // at 0x38 (the resource the object is given)
    char unk3C[0x50 - 0x3C];        // at 0x3C
    RPBsbAreaHitTargetSub* mpUnk50; // at 0x50 (the object fn_8026BA00 reads its counters from)
    RPBsbField* mpField;            // at 0x54 (the field the target advances)
    char unk58[0x7C - 0x58];        // at 0x58
    f32 mUnk7C[12];                 // at 0x7C (the 3x4 matrix fn_8027169C builds)
    char unkAC[0xF5 - 0xAC];        // at 0xAC
    u8 mUnkF5;                      // at 0xF5
    char unkF6[0x114 - 0xF6];       // at 0xF6
    u32 mUnk114;                    // at 0x114 (set when the object is created)
    char unk118[0x280 - 0x118];     // at 0x118
    u8 mUnk280;                     // at 0x280
    char unk281[0x2A8 - 0x281];     // at 0x281
    void* mpUnk2A8;                 // at 0x2A8
    char unk2AC[0x2B4 - 0x2AC];     // at 0x2AC
    RPBsbAreaHitTarget* mpUnk2B4;   // at 0x2B4 (the object at 0x11C)
    char unk2B8[0x485 - 0x2B8];     // at 0x2B8
    u8 mUnk485;                     // at 0x485
    char unk486[0x4F0 - 0x486];     // at 0x486 (the four targets are 0x4F0 bytes apart)
};

/**
 * @brief Area hit object: speed, timer, state, regions and the field it tests
 *
 * TODO(fork): placeholder name; the unit is retro-fitted from its first
 * function, and no symbol in the binary names the class. Its virtual table
 * pointer sits at 0x28, not 0 (retail loads 0x28(%r3) before every virtual
 * call), so the leading 0x28 bytes are declared before the virtuals and the
 * members after them start at 0x2C; the action pointer the setter fn_801C48F4
 * keeps at 0x4 stays inside that gap. Only the slots the unit calls carry a
 * signature; the rest are numbered by their slot offset.
 *
 * The two six-entry tables at 0x2C and 0x144 hold the blocks the action setter
 * is pointed at, the field this hit belongs to is at 0x128 (RPBsbField's own
 * mpData/mpData2 are the data it reads), the four targets start at the pointer
 * at 0x124 and the two widgets sit at 0x12C, and the five regions at 0x27C are
 * the ones released by fn_80282A8C.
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
    virtual void unk90(void* p);   // at 0x90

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
    RPBsbRangeBoardObj118* mpUnk118;   // at 0x118
    RPBsbAreaHitTarget* mpUnk11C;      // at 0x11C
    RPBsbAreaHitTarget* mpUnk120;      // at 0x120
    RPBsbAreaHitTarget* mpUnk124;      // at 0x124 (the four targets)
    RPBsbField* mpField;               // at 0x128
    RPBsbAreaHitOwner* mpUnk12C[2];    // at 0x12C
    char unk134[0x144 - 0x134];        // at 0x134
    RPBsbAreaHitAction mSubActions[6]; // at 0x144
    RPBsbAreaHitChecker* mpUnk204;     // at 0x204
    RPBsbAreaHitChecker* mpUnk208;     // at 0x208
    RPBsbAreaHitChecker* mpUnk20C;     // at 0x20C
    char unk210[0x248 - 0x210];        // at 0x210
    nw4r::math::VEC3 mUnk248;          // at 0x248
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
