#ifndef RP_SPORTS_BSB_8024F1FC_H
#define RP_SPORTS_BSB_8024F1FC_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Callback object the global lbl_804BF840 points to
 *
 * TODO(fork): placeholder name; RPBsbScene.cpp declares its virtual table (the
 * slots at 0x8..0x54) as its own UnkCallback, and this unit only sets the byte
 * at 0xAC and hands the object to fn_80283FE0.
 */
struct Unk804BF840 {
    char unk00[0xAC]; // at 0x0
    u8 mUnkAC;        // at 0xAC
};

extern "C" Unk804BF840* lbl_804BF840;

// Forward declarations
class Unk8024F1FCGame;
struct Unk8024F1FCData;
struct Unk8024F1FCScore;

/**
 * @brief Widget the game object below drives every frame
 *
 * TODO(fork): placeholder name; no symbol and no string names this type. The
 * game object keeps eight of them at 0x27C..0x294 and one at 0x2BC, and reaches
 * the same slots through 0x128 and 0x2B0..0x2B8; whether those are two different
 * classes is still open, so the slots and members both kinds use are declared
 * here. Slot 0xC takes the frame's delta as a float, 0x14 starts the widget,
 * 0x24 and 0x10 are the ones the release and draw paths call.
 */
class Unk8024F1FCWidget {
public:
    virtual void unk08();          // at 0x8
    virtual void unk0C(f32 value); // at 0xC
    virtual void unk10();          // at 0x10
    virtual void unk14();          // at 0x14
    virtual void unk18();          // at 0x18
    virtual s32 unk1C();           // at 0x1C
    virtual void unk20();          // at 0x20
    virtual void unk24();          // at 0x24

    char unk04[0x8 - 0x04]; // at 0x4
    s32 mUnk8;              // at 0x8
    void* mpUnk0C;          // at 0xC
    char unk10_[0x14 - 0x10]; // at 0x10
    u32 mUnk14;              // at 0x14
    f32 mUnk18;              // at 0x18
    char unkGap1C[0x20 - 0x1C]; // at 0x1C
    u8 mUnk20;               // at 0x20
    char unk21[0x34 - 0x21]; // at 0x21
    u32 mUnk34;              // at 0x34
    u32 mUnk38;              // at 0x38
    char unk3C[0x50 - 0x3C]; // at 0x3C
    u32 mUnk50;              // at 0x50
    u32 mUnk54;              // at 0x54
    char unk58[0xD0 - 0x58]; // at 0x58
    f32 mUnkD0[3];           // at 0xD0
};

/**
 * @brief Panel object the game object keeps at 0x11C, 0x120 and 0x278
 *
 * TODO(fork): placeholder name; the unit only advances and releases it, so the
 * slots it calls carry their offset as a name. Its virtual table pointer sits at
 * 0x28 (retail loads 0x28(%r3) before every call), so the leading 0x28 bytes are
 * declared before the virtuals and the members after them start at 0x2C. The
 * same object type answers at 0x11C/0x120 in RPBsbAreaHit.h, whose
 * RPBsbAreaHitTarget declares the panel slots up to 0x34.
 */
class Unk8024F1FCSeq {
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

    char unkGap2C[0x54 - 0x2C]; // at 0x2C
    u32 mUnk54;                // at 0x54
    char unk58[0xF4 - 0x58];   // at 0x58
    u8 mUnkF4;                 // at 0xF4
    char unkF5[0x124 - 0xF5];  // at 0xF5
    u32 mUnk124;               // at 0x124
    char unk128[0x1DC - 0x128]; // at 0x128
    f32 mUnk1DC;               // at 0x1DC
    char unk1E0[0x2A8 - 0x1E0]; // at 0x1E0
    void* mpUnk2A8;            // at 0x2A8
    char unk2AC[0x2B4 - 0x2AC]; // at 0x2AC
    void* mpUnk2B4;            // at 0x2B4
};

/**
 * @brief Vector object the player table points to at 0x8
 *
 * TODO(fork): placeholder name; the three floats are copied to the widget at
 * 0x2B0 every frame, nothing else of the object is known.
 */
struct Unk8024F1FCVector {
    char unk00[0x8]; // at 0x0
    f32 mUnk08;      // at 0x8
    f32 mUnk0C;      // at 0xC
    f32 mUnk10;      // at 0x10
};

/**
 * @brief Player table the game object keeps at 0x100
 *
 * TODO(fork): placeholder name. Its first word is the object fn_80257610 and
 * fn_80257738 take, its member at 0x8 is the vector above, and the flag at 0x22
 * of a slot is read with an 8-byte stride (fn_802500F4, fn_802507CC).
 */
struct Unk8024F1FCData {
    void* mpUnk000;                 // at 0x0
    char unk004[0x8 - 0x4];         // at 0x4
    Unk8024F1FCVector* mpUnk008;    // at 0x8
    char unk00C[0x18 - 0xC];        // at 0xC
    f32 mUnk18;                    // at 0x18

    /**
     * @brief Tests whether the player slot is the CPU player
     *
     * @param index Slot index
     */
    u8 GetSlotFlag(s32 index) const {
        return *(u8*)((u8*)this + index * 8 + 0x22);
    }
};

/**
 * @brief Game data object the game object keeps at 0x118
 *
 * TODO(fork): placeholder name; the unit only passes it to fn_80268754 and
 * fn_80268750, hands its pointer at 0xEC to a virtual function of the game
 * object, and reads the flag word at 0x188.
 */
struct Unk8024F1FCScore {
    char unk000[0x0EC - 0x000]; // at 0x0
    void* mpUnk0EC;             // at 0xEC
    char unk0F0[0x180 - 0x0F0]; // at 0xF0
    void* mpUnk180;             // at 0x180
    char unk184[0x188 - 0x184]; // at 0x184
    u32 mUnk188;                // at 0x188
};

/**
 * @brief One block of the seven action tables at 0x144
 *
 * TODO(fork): placeholder name. The unit hands its address to fn_801C48F4,
 * which keeps it in the object at 0x4, and to the state functions of the game;
 * RPBsbAreaHit.h declares the same block as RPBsbAreaHitAction.
 */
struct Unk8024F1FCAction {
    void* mpVTable;                    // at 0x0
    Unk8024F1FCGame* mpOwner;          // at 0x4
    void (Unk8024F1FCGame::*mpCallback)(); // at 0x8
    void (Unk8024F1FCGame::*mpUpdate)();   // at 0x14
};

/**
 * @brief Match setup argument passed to fn_802512FC
 *
 * TODO(fork): placeholder name; only the float at 0x18 and the second
 * player's CPU flag at 0x2A are read here.
 */
struct Unk8024F1FCArg {
    char unk00[0x18];      // at 0x0
    f32 mUnk18;            // at 0x18
    char unk1C[0x2A - 0x1C]; // at 0x1C
    u8 mUnk2A;             // at 0x2A
};

/**
 * @brief Game object of one baseball match
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class. The
 * object is 0x2C0 bytes (the factory at RPBsb_8027AE18.cpp allocates it with
 * operator new and calls the constructor at 0x8025291C), and its virtual table
 * pointer sits at 0x28, not 0: the constructor stores the table at 0x28 and
 * every virtual call loads it from there, so the leading 0x28 bytes are
 * declared before the virtuals and the members after them start at 0x2C. Only
 * the slot this unit calls (0x90, which takes the game's handle) carries a
 * signature; the rest are numbered by their offset.
 *
 * The six action blocks at 0x144 are the ones the state functions hand to
 * fn_801C48F4, the panels at 0x11C/0x120/0x278 are the ones drawn and advanced
 * every frame, and the table at 0x100 is the player table above.
 */
class Unk8024F1FCGame {
public:
    char unk00[0x28]; // at 0x0

    virtual void unk08();             // at 0x8
    virtual void unk0C();             // at 0xC
    virtual void unk10();             // at 0x10
    virtual void unk14();             // at 0x14
    virtual void unk18();             // at 0x18
    virtual void unk1C();             // at 0x1C
    virtual void unk20();             // at 0x20
    virtual void unk24();             // at 0x24
    virtual void unk28();             // at 0x28
    virtual void unk2C();             // at 0x2C
    virtual void unk30();             // at 0x30
    virtual void unk34();             // at 0x34
    virtual void unk38();             // at 0x38
    virtual void unk3C();             // at 0x3C
    virtual void unk40();             // at 0x40
    virtual void unk44();             // at 0x44
    virtual void unk48();             // at 0x48
    virtual void unk4C();             // at 0x4C
    virtual void unk50();             // at 0x50
    virtual void unk54();             // at 0x54
    virtual void unk58();             // at 0x58
    virtual void unk5C();             // at 0x5C
    virtual void unk60();             // at 0x60
    virtual void unk64();             // at 0x64
    virtual void unk68();             // at 0x68
    virtual void unk6C();             // at 0x6C
    virtual void unk70();             // at 0x70
    virtual void unk74();             // at 0x74
    virtual void unk78();             // at 0x78
    virtual void unk7C();             // at 0x7C
    virtual void unk80();             // at 0x80
    virtual void unk84();             // at 0x84
    virtual void unk88();             // at 0x88
    virtual void unk8C();             // at 0x8C
    virtual void unk90(void* pHandle); // at 0x90
    virtual void unk94();              // at 0x94
    virtual void unk98();              // at 0x98
    virtual void unk9C();              // at 0x9C
    virtual void unkA0();              // at 0xA0
    virtual void unkA4();              // at 0xA4
    virtual void unkA8();              // at 0xA8
    virtual void unkAC();              // at 0xAC
    virtual void unkB0();              // at 0xB0
    virtual void unkB4();              // at 0xB4
    virtual void unkB8();              // at 0xB8
    virtual void unkBC();              // at 0xBC
    virtual void unkC0();              // at 0xC0

    char unkGap2C[0xF0 - 0x2C]; // at 0x2C
    f32 mUnkF0;                 // at 0xF0
    f32 mUnkF4;                 // at 0xF4
    f32 mUnkF8;                 // at 0xF8
    s32 mUnkFC;                 // at 0xFC
    Unk8024F1FCData* mpData;    // at 0x100
    s32 mUnk104;                // at 0x104
    Unk8026F108* mpUnk108;      // at 0x108
    Unk8026F108* mpUnk10C;      // at 0x10C
    char unk110[0x118 - 0x110]; // at 0x110
    Unk8026F118* mpScore;       // at 0x118
    Unk8024F1FCSeq* mpUnk11C;   // at 0x11C
    Unk8024F1FCSeq* mpUnk120;   // at 0x120
    u32 mUnk124;                // at 0x124
    Unk8024F1FCWidget* mpUnk128; // at 0x128
    Unk8024F1FCWidget* mpUnk12C[2]; // at 0x12C
    char unk134[0x144 - 0x134]; // at 0x134
    Unk8024F1FCAction mActions[7]; // at 0x144
    s32 mUnk224;                // at 0x224
    s32 mUnk228;                // at 0x228
    s32 mUnk22C[9];             // at 0x22C
    s32 mUnk250[3][3];             // at 0x250
    u8 mUnk274;                 // at 0x274
    char unk275[0x278 - 0x275]; // at 0x275
    Unk8024F1FCSeq* mpUnk278;   // at 0x278
    Unk8024F1FCWidget* mpUnk27C; // at 0x27C
    Unk8024F1FCWidget* mpUnk280; // at 0x280
    Unk8024F1FCWidget* mpUnk284; // at 0x284
    Unk8024F1FCWidget* mpUnk288; // at 0x288
    Unk8024F1FCWidget* mpUnk28C; // at 0x28C
    Unk8024F1FCWidget* mpUnk290; // at 0x290
    Unk8024F1FCWidget* mpUnk294; // at 0x294
    Unk8024F1FCWidget* mpUnk298[2]; // at 0x298
    void* mpUnk2A0;             // at 0x2A0
    void* mpUnk2A4;             // at 0x2A4
    void* mpUnk2A8;             // at 0x2A8
    void* mpUnk2AC;             // at 0x2AC
    Unk8024F1FCWidget* mpUnk2B0; // at 0x2B0
    Unk8024F1FCWidget* mpUnk2B4; // at 0x2B4
    Unk8024F1FCWidget* mpUnk2B8; // at 0x2B8
    Unk8024F1FCWidget* mpUnk2BC; // at 0x2BC
};

//! @}

#endif
