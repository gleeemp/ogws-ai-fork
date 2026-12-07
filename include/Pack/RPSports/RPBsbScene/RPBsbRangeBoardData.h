#ifndef RP_SPORTS_BSB_RANGE_BOARD_DATA_H
#define RP_SPORTS_BSB_RANGE_BOARD_DATA_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

//! @addtogroup rp_bsb
//! @{

/******************************************************************************
 *
 * Unk803C70C8Target
 *
 ******************************************************************************/

/**
 * @brief Object behind a pane's 0x4 pointer
 *
 * TODO(fork): placeholder name; the board writes bytes 3 and 4 of it, one per
 * pane (6..10), so it is what the pane draws with.
 */
struct Unk803C70C8Target {
    char unk00[0x3 - 0x0]; // at 0x0
    u8 mUnk03;             // at 0x3
    u8 mUnk04;             // at 0x4
};

/******************************************************************************
 *
 * Unk803C70C8
 *
 ******************************************************************************/

/**
 * @brief Pane the range board creates five of (0x3C bytes, vtable lbl_803C70C8)
 *
 * TODO(fork): placeholder name taken from the table's own label; the class is
 * the one RPBsb_802831B8.cpp implements (fn_802838BC is slot 0x8 there), and it
 * is created inline by fn_80282F08: fn_801C1908 is the base constructor, then
 * the table is stored, the byte at 0x38 is cleared and the member object at 0x8
 * is initialised. Slots beyond 0x20 are zero in the binary's table, so they are
 * not declared.
 */
class Unk803C70C8 {
public:
    virtual void unk08();                                      // at 0x08 fn_802838BC
    virtual void unk0C(void* pModel, void* pAnm, const char* pName); // at 0x0C fn_802838AC
    virtual void unk10(void* pModel, void* pAnm, const char* pName); // at 0x10 fn_8028370C
    virtual void unk14(void* pModel, void* pAnm, const char* pName); // at 0x14 fn_802837DC
    virtual void unk18();                                      // at 0x18 fn_802836FC
    virtual void unk1C();                                      // at 0x1C fn_80283678
    virtual void unk20();                                      // at 0x20 fn_80283638

    Unk803C70C8Target* mpTarget;   // at 0x4
    char mGap08[0x38 - 0x08];      // at 0x8 (initialised by fn_801BEB18)
    u8 mUnk38;                     // at 0x38
};

/******************************************************************************
 *
 * Unk803C591C
 *
 ******************************************************************************/

/**
 * @brief One of the four targets the board keeps at 0x124 (0x4F0 bytes)
 *
 * TODO(fork): placeholder name taken from the class's own table label, which
 * its constructor fn_8025EBE8 stores at 0x28. The board allocates four of them
 * with `new[]` (0x4F0 each) and drives one at a time; only the members and the
 * two slots this unit reaches are declared.
 */
class Unk803C591C {
public:
    char unk00[0x28 - 0x0]; // at 0x0 (the vtable pointer is at 0x28)

    virtual void unk08(); // at 0x08
    virtual void unk0C(); // at 0x0C
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
    virtual void unk28(); // at 0x28

    char unk2C[0x34 - 0x2C]; // at 0x2C
    s32 mUnk34;              // at 0x34
    char unk38[0xDC - 0x38]; // at 0x38
    nw4r::math::VEC3 mUnkDC;   // at 0xDC
    char unkE8[0xF5 - 0xE8];   // at 0xE8
    u8 mUnkF5;                 // at 0xF5
    char unkF6[0x114 - 0xF6];  // at 0xF6
    s32 mUnk114;               // at 0x114
    char unk118[0x4F0 - 0x118]; // at 0x118 (the class is 0x4F0 bytes)
};

/******************************************************************************
 *
 * Unk80282BC8Widget
 *
 ******************************************************************************/

/**
 * @brief Widget the board creates and drives every frame (vtable pointer at 0x0)
 *
 * TODO(fork): placeholder name. Seven constructors of the game create objects
 * of this shape (fn_80254340 0x94, fn_8026DB18 0x50, fn_8026CEA0 0x88,
 * fn_80283D90 0x30, fn_80283F8C 0x24, fn_8027B75C 0x24, fn_802756B0 0x30) and
 * the unit only ever calls the slots below on them, so one declaration carries
 * the shared shape until each class is known. Slot 0x08 takes the object the
 * widget is pointed at, 0x0C/0x10/0x14 start, step and release it.
 */
class Unk80282BC8Widget {
public:
    virtual void unk08(void* pArg); // at 0x08
    virtual void unk0C();           // at 0x0C
    virtual void unk10();           // at 0x10
    virtual void unk14();           // at 0x14
    virtual void unk18();           // at 0x18
    virtual void unk1C();           // at 0x1C
    virtual void unk20();           // at 0x20
    virtual void unk24();           // at 0x24

    void* mpUnk04;           // at 0x4
    char unkGap08[0x14 - 0x08]; // at 0x8
    void* mpUnk14;           // at 0x14
    f32 mUnk18;              // at 0x18
    f32 mUnk1C;              // at 0x1C
    f32 mUnk20;              // at 0x20
    char unkGap24[0x38 - 0x24]; // at 0x24
    u8 mUnk38;               // at 0x38
};

/******************************************************************************
 *
 * Unk80282BC8Seq
 *
 ******************************************************************************/

/**
 * @brief Panel object the board keeps at 0x11C (its vtable pointer sits at 0x28)
 *
 * TODO(fork): placeholder name; the same object answers at 0x11C/0x120 of the
 * game objects of the neighbouring units. This unit only releases it (0x28) and
 * stops it (0x2C), and the leading 0x28 bytes are declared before the virtuals
 * because retail loads the table from there.
 */
class Unk80282BC8Seq {
public:
    char unk00[0x28 - 0x0]; // at 0x0 (the vtable pointer is at 0x28)

    virtual void unk08(); // at 0x08
    virtual void unk0C(); // at 0x0C
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
    virtual void unk28(); // at 0x28
    virtual void unk2C(); // at 0x2C
};

/******************************************************************************
 *
 * Unk80282BC8Data
 *
 ******************************************************************************/

/**
 * @brief Data object the board keeps at 0x118 (0x18C bytes)
 *
 * TODO(fork): placeholder name; its constructor is fn_80268A30, fn_80268894
 * hands it the field vector and its 0xF0 word is a pointer back at the board.
 */
struct Unk80282BC8Data {
    char unk000[0xF0 - 0x000]; // at 0x0
    void* mpGame;              // at 0xF0 (the range board)
};

/******************************************************************************
 *
 * Unk80282BC8Obj
 *
 ******************************************************************************/

/**
 * @brief Object whose 0x4 word points at another object
 *
 * TODO(fork): placeholder name; the board reads it at 0x110 (the layout the
 * panes live in) and writes it at 0x12C (0x50 bytes, constructor fn_8026DB18)
 * and 0x130 (0x88 bytes, constructor fn_8026CEA0).
 */
struct Unk80282BC8Obj {
    char unk00[0x4 - 0x0]; // at 0x0
    void* mpUnk04;         // at 0x4
};

/******************************************************************************
 *
 * Unk80282BC8Arg
 *
 ******************************************************************************/

/**
 * @brief Argument object the board's setup is called with
 *
 * TODO(fork): placeholder name; its first word is the field vector fn_8025749C
 * reads, and the objects at 0x12C/0x130 keep it as the owner at their 0x4.
 */
struct Unk80282BC8Arg {
    void* mpUnk00; // at 0x0
};

/******************************************************************************
 *
 * Unk803C6FF0
 *
 ******************************************************************************/

/**
 * @brief Game object the range board data of one match lives in (0x290 bytes)
 *
 * TODO(fork): placeholder name taken from the object's own table label. The
 * factory fn_8027AE18 allocates it for one game mode with
 * `operator new(0x290)` and calls the constructor fn_80283210, which stores
 * lbl_803C6FF0 at 0x28; every virtual call of the unit loads the table from
 * there, so the leading 0x28 bytes are declared before the virtuals and the
 * members after them start at 0x2C. The table has 47 slots (0x08..0xC0); the
 * three this unit implements are slots 0x18 (fn_80282F08), 0x1C (fn_80282D6C)
 * and 0x20 (fn_80282BC8).
 *
 * The object owns four targets at 0x124, the widget chain at 0x128/0x204..0x210
 * and the five panes at 0x27C ("bbl_RangeBoard_A".."_C" and the two arrows of
 * the unit's strings). Member names are placeholders by offset.
 */
class Unk803C6FF0 {
public:
    char unk00[0x28 - 0x0]; // at 0x0 (the vtable pointer is at 0x28)

    virtual void unk08();             // at 0x08 fn_802831B8
    virtual void unk0C();             // at 0x0C fn_801C492C
    virtual void unk10();             // at 0x10 fn_801C4B74
    virtual void unk14();             // at 0x14 fn_80282990
    virtual void unk18();             // at 0x18 fn_80282F08
    virtual void unk1C();             // at 0x1C fn_80282D6C
    virtual void unk20();             // at 0x20 fn_80282BC8
    virtual void unk24();             // at 0x24 fn_80282B2C
    virtual void unk28();             // at 0x28 fn_80282A8C
    virtual void unk2C();             // at 0x2C fn_80270E14
    virtual void unk30();             // at 0x30 fn_80270E10
    virtual void unk34();             // at 0x34 fn_80282A84
    virtual void unk38();             // at 0x38 fn_80282A80
    virtual void unk3C();             // at 0x3C fn_80282A78
    virtual void unk40();             // at 0x40 fn_80270E18
    virtual void unk44();             // at 0x44 fn_802817A0
    virtual void unk48();             // at 0x48 fn_80282A10
    virtual void unk4C();             // at 0x4C fn_80282A00
    virtual void unk50();             // at 0x50 fn_80282998
    virtual void unk54();             // at 0x54 fn_802687F8
    virtual void unk58();             // at 0x58 fn_80252E40
    virtual void unk5C();             // at 0x5C fn_8027281C
    virtual void unk60();             // at 0x60 fn_80272644
    virtual void unk64();             // at 0x64 fn_80272428
    virtual void unk68();             // at 0x68 fn_802720A4
    virtual void unk6C();             // at 0x6C fn_80272090
    virtual void unk70();             // at 0x70 fn_80271F14
    virtual void unk74();             // at 0x74 fn_80282910
    virtual void unk78();             // at 0x78 fn_802828BC
    virtual void unk7C();             // at 0x7C fn_80282124
    virtual void unk80();             // at 0x80 fn_8028204C
    virtual void unk84();             // at 0x84 fn_80271F00
    virtual void unk88();             // at 0x88 fn_80271EFC
    virtual void unk8C();             // at 0x8C fn_80271580
    virtual void unk90();             // at 0x90 fn_80271204
    virtual void unk94();             // at 0x94 fn_8028298C
    virtual void unk98();             // at 0x98 fn_80282954
    virtual void unk9C();             // at 0x9C fn_80282894
    virtual void unkA0();             // at 0xA0 fn_80282704
    virtual void unkA4();             // at 0xA4 fn_8028269C
    virtual void unkA8();             // at 0xA8 fn_80282644
    virtual void unkAC();             // at 0xAC fn_802825F8
    virtual void unkB0();             // at 0xB0 fn_80282508
    virtual void unkB4();             // at 0xB4 fn_802824D0
    virtual void unkB8();             // at 0xB8 fn_80282398
    virtual void unkBC();             // at 0xBC fn_80282274
    virtual void unkC0();             // at 0xC0 fn_80282180

    char unkGap2C[0x110 - 0x2C];       // at 0x2C
    Unk80282BC8Obj* mpUnk110;          // at 0x110
    char unk114[0x118 - 0x114];        // at 0x114
    Unk80282BC8Data* mpUnk118;         // at 0x118
    Unk80282BC8Seq* mpUnk11C;          // at 0x11C
    char unk120[0x124 - 0x120];        // at 0x120
    Unk803C591C* mpTargets;            // at 0x124 (four, 0x4F0 bytes each)
    Unk80282BC8Widget* mpUnk128;       // at 0x128
    Unk80282BC8Obj* mpUnk12C;          // at 0x12C
    Unk80282BC8Obj* mpUnk130;          // at 0x130
    char unk134[0x204 - 0x134];        // at 0x134
    Unk80282BC8Widget* mpUnk204;       // at 0x204
    Unk80282BC8Widget* mpUnk208;       // at 0x208
    Unk80282BC8Widget* mpUnk20C;       // at 0x20C
    Unk80282BC8Widget* mpUnk210;       // at 0x210
    char unk214[0x218 - 0x214];       // at 0x214
    char mUnk218[0x248 - 0x218];       // at 0x218 (initialised by fn_801BEB18)
    f32 mUnk248;                       // at 0x248
    f32 mUnk24C;                       // at 0x24C
    f32 mUnk250;                       // at 0x250
    char unk254[0x258 - 0x254];        // at 0x254
    s32 mUnk258;                       // at 0x258 (-1 until a player is picked)
    s32 mUnk25C;                       // at 0x25C
    u8 mUnk260;                        // at 0x260
    u8 mUnk261;                        // at 0x261
    char unk262[0x27C - 0x262];        // at 0x262
    Unk803C70C8* mpPanels[5];          // at 0x27C
};

//! @}

#endif
