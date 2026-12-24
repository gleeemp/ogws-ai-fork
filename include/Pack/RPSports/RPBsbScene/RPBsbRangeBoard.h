#ifndef RP_SPORTS_BSB_RANGE_BOARD_H
#define RP_SPORTS_BSB_RANGE_BOARD_H
#include <Pack/types_pack.h>

// Forward declarations
class RPBsbField;
class RPBsbGameResultLyt;
class RPBsbRangeBoard;
class Unk80282BC8Obj;
class Unk803C591C;
struct Unk80282BC8Arg;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Object behind the range board's 0x100 member (its first word is a pointer)
 *
 * TODO(fork): placeholder name; only the chain through the first word is used here
 * (fn_8028070C clears a byte at +0x5C of the pointed-to object).
 */
class RPBsbRangeBoardObj100Inner {
public:
    char unk0[0x5C - 0x0]; // at 0x0
    u8 mUnk5C;             // at 0x5C
};

class RPBsbRangeBoardObj100 {
public:
    RPBsbRangeBoardObj100Inner* mpUnk0; // at 0x0
    char unk4[0x10 - 0x4];              // at 0x4
    s32 mUnk10;                         // at 0x10 (mode the pitch states test)
    s32 mUnk14;                         // at 0x14
};

/**
 * @brief Object behind a target's 0x6C member
 *
 * TODO(fork): placeholder name; byte flags at +0x22 (two 8-byte entries) and the
 * pointed-to object's float at +0x58 are read by the state functions.
 */
class RPBsbRangeBoardObj6CInner {
public:
    char unk0[0x58 - 0x0]; // at 0x0
    f32 mUnk58;            // at 0x58
};

class RPBsbRangeBoardObj6C {
public:
    RPBsbRangeBoardObj6CInner* mpUnk0; // at 0x0
    char unk4[0x22 - 0x4];             // at 0x4
    u8 mUnk22[2][8];                   // at 0x22
};

/**
 * @brief Object behind a target's 0x74/0x78 members and the board's 0x108/0x10C
 *
 * TODO(fork): placeholder name; s32 at +0x204, byte at +0x20D and the pointers
 * stored at +0x270/+0x274 are the members the board touches. fn_8026D800.cpp
 * reaches the same object through the scene object's 0x108 and calls
 * fn_80278AF4 on it, as the board's own methods do.
 */
class RPBsbRangeBoardObj74 {
public:
    char unk0[0x28 - 0x0]; // at 0x0 (the vtable pointer is at 0x28)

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
    virtual void unk30(); // at 0x30
    virtual void unk34(); // at 0x34
    virtual void unk38(); // at 0x38
    virtual void unk3C(); // at 0x3C
    virtual void unk40(); // at 0x40
    virtual void unk44(); // at 0x44
    virtual void unk48(); // at 0x48
    virtual void unk4C(); // at 0x4C
    virtual void unk50(); // at 0x50
    virtual void unk54(); // at 0x54

    char unk2C_[0x204 - 0x2C];  // at 0x2C
    s32 mUnk204;                // at 0x204
    char unk208[0x20D - 0x208]; // at 0x208
    u8 mUnk20D;                 // at 0x20D
    char unk20E[0x270 - 0x20E]; // at 0x20E
    void* mpUnk270;             // at 0x270
    void* mpUnk274;             // at 0x274
};

/**
 * @brief Object at the board's 0x118 member and at a target's 0x84 member
 *
 * TODO(fork): placeholder name; the flags word at +0x188 and the pointer at
 * +0xEC are read, and the same object is passed to fn_8026884C from both places.
 */
class RPBsbRangeBoardObj118 {
public:
    char unk0[0xEC - 0x0];      // at 0x0
    void* mpUnkEC;              // at 0xEC
    RPBsbRangeBoard* mpOwner;   // at 0xF0
    char unkF4[0x188 - 0xF4];   // at 0xF4
    u32 mUnk188;                // at 0x188
};

/**
 * @brief Polymorphic object at the board's 0x11C member (vtable pointer at +0x28)
 *
 * TODO(fork): placeholder name; slots at vtable +0x30/+0x34 are called and the
 * byte at +0x485 / float at +0x48C are touched.
 */
class RPBsbRangeBoardObj11C {
public:
    char unk0[0x28 - 0x0]; // at 0x0 (the vtable pointer is at 0x28)

    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30(float f);
    virtual void unk34();

    char unk2C_[0x485 - 0x2C];    // at 0x2C
    u8 mUnk485;                   // at 0x485
    char unk486[0x48C - 0x486];   // at 0x486
    f32 mUnk48C;                  // at 0x48C
};

/**
 * @brief Polymorphic object at the board's 0x120 member (vtable pointer at +0x28)
 *
 * TODO(fork): placeholder name; slot at vtable +0x34 is called, byte at +0xF4,
 * pointer at +0x10C and floats at +0x28C..0x29C are touched.
 */
class RPBsbRangeBoardObj120 {
public:
    char unk0[0x28 - 0x0]; // at 0x0 (the vtable pointer is at 0x28)

    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();

    char unk2C_[0x54 - 0x2C];     // at 0x2C
    s32 mUnk54;                   // at 0x54
    char unk58[0xF4 - 0x58];      // at 0x58
    u8 mUnkF4;                    // at 0xF4
    u8 mUnkF5;                    // at 0xF5
    char unkF6[0x10C - 0xF6];     // at 0xF6
    void* mpUnk10C;               // at 0x10C
    char unk110[0x124 - 0x110];   // at 0x110
    u8 mUnk124;                   // at 0x124
    char unk125[0x280 - 0x125];   // at 0x125
    u8 mUnk280;                   // at 0x280
    char unk281[0x28C - 0x281];   // at 0x281
    f32 mUnk28C;                  // at 0x28C
    f32 mUnk290;                  // at 0x290
    f32 mUnk294;                  // at 0x294
    f32 mUnk298;                  // at 0x298
    f32 mUnk29C;                  // at 0x29C
    char unk2A0[0x2A8 - 0x2A0];   // at 0x2A0
    void* mpUnk2A8;               // at 0x2A8
};

/**
 * @brief Object behind a target's 0x64 member
 *
 * TODO(fork): placeholder name; only its byte at +0x10 is read here.
 */
class RPBsbRangeBoardObj64 {
public:
    char unk0[0x10 - 0x0]; // at 0x0
    u8 mUnk10;             // at 0x10
};

/**
 * @brief Polymorphic object behind a target's 0x4 array members
 *
 * TODO(fork): placeholder name; slot at vtable +0x20 is called, pointers at
 * +0x14/+0x1C are stored/read and bytes at +0x3C/+0x3D/+0xAD are tested.
 */
class RPBsbRangeBoardObj4 {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();

    char unk4[0x14 - 0x4];       // at 0x4 (the vtable pointer is at 0x0)
    void* mpUnk14;               // at 0x14
    char unk18_[0x1C - 0x18];    // at 0x18
    void* mpUnk1C;               // at 0x1C
    char unk20_[0x3C - 0x20];    // at 0x20
    u8 mUnk3C;                   // at 0x3C
    u8 mUnk3D;                   // at 0x3D
    char unk3E[0xAD - 0x3E];     // at 0x3E
    u8 mUnkAD;                   // at 0xAD
    char unkAE[0xB8 - 0xAE];     // at 0xAE
    f32 mUnkB8;                  // at 0xB8
};

/**
 * @brief Object behind a target's 0x128 word (the board's universe object)
 *
 * TODO(fork): placeholder name; slot at vtable +0x14 is called and its member
 * pointer at +0x8 is read. The object the pointer leads to has a byte at +0xAC
 * and a float at +0xB8.
 */
class RPBsbRangeBoardObj128Inner {
public:
    char unk0[0xAC - 0x0];    // at 0x0
    u8 mUnkAC;                // at 0xAC
    char unkAD[0xB8 - 0xAD];  // at 0xAD
    f32 mUnkB8;               // at 0xB8
};

class RPBsbRangeBoardObj128 {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();

    char unk4[0x8 - 0x4];                    // at 0x4 (the vtable pointer is at 0x0)
    RPBsbRangeBoardObj128Inner* mpUnk8;      // at 0x8
};

/**
 * @brief View of the object behind the lbl_804BF730 global
 *
 * TODO(fork): placeholder name; only its pointers at +0x6C/+0x70 are read here.
 */
class RPBsbRangeBoardObj730 {
public:
    char unk0[0x6C - 0x0]; // at 0x0
    void* mpUnk6C;         // at 0x6C
    void* mpUnk70;         // at 0x70
};

/**
 * @brief Virtual view of a sighting target (vtable lbl_803C53F8, six slots)
 *
 * TODO(fork): placeholder name; the target type itself is kept as plain data
 * below (its first word is loaded as a value by fn_8027E41C), so its virtual
 * calls go through this view, as in RPBox_803073D0.
 */
class RPBsbRangeBoardTargetVt {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
};

/**
 * @brief One sighting target of the range board (0x94 bytes)
 *
 * TODO(fork): placeholder name; the unit reaches it as mpTargets[i] in
 * RPBsbRangeBoard and it is not defined anywhere else yet. Its constructor
 * (in RPBsbField) stores vtable lbl_803C53F8 at +0x0, byte 1 at +0xC and
 * clears the words the board reads at +0x6C..0x90.
 */
class RPBsbRangeBoardTarget {
public:
    void** mpVtbl;             // at 0x0
    RPBsbRangeBoardObj4* mpUnk4[2]; // at 0x4
    char unkC[0xD - 0xC];      // at 0xC
    u8 mUnkD;                  // at 0xD
    char unkE[0x14 - 0xE];     // at 0xE
    void* mpUnk14;             // at 0x14
    char unk18[0x1C - 0x18];   // at 0x18
    f32 mUnk1C;                // at 0x1C
    char unk20[0x24 - 0x20];   // at 0x20
    void* mpUnk24;             // at 0x24
    s32 mUnk28;                // at 0x28
    s32 mUnk2C;                // at 0x2C
    s32 mUnk30;                // at 0x30
    void* mpUnk34;             // at 0x34
    char unk38[0x3C - 0x38];   // at 0x38
    u8 mUnk3C;                 // at 0x3C
    u8 mUnk3D;                 // at 0x3D
    char unk3E[0x58 - 0x3E];   // at 0x3E
    void* mpUnk58;             // at 0x58
    char unk5C[0x60 - 0x5C];   // at 0x5C
    void* mpUnk60;             // at 0x60
    RPBsbRangeBoardObj64* mpUnk64; // at 0x64
    u32 mUnk68;                    // at 0x68
    RPBsbRangeBoardObj6C* mpUnk6C; // at 0x6C
    void* mpUnk70;             // at 0x70
    RPBsbRangeBoardObj74* mpUnk74; // at 0x74
    RPBsbRangeBoardObj74* mpUnk78; // at 0x78
    char unk7C[0x84 - 0x7C];   // at 0x7C
    RPBsbRangeBoardObj118* mpUnk84; // at 0x84
    RPBsbRangeBoardObj11C* mpUnk88; // at 0x88
    RPBsbRangeBoardObj120* mpUnk8C; // at 0x8C
    void* mpUnk90;             // at 0x90
};

/**
 * @brief Line the range board creates five of (0x34 bytes, vtable lbl_803C6DD0)
 *
 * TODO(fork): placeholder name; see the unit's fn_8027F8FC. The constructor is
 * 0x34 bytes of operator new, base construction at 0x801BFE4C, the vtable word
 * at 0x0 and an index/mode/timer triple at 0x14..0x1C; the vtable's ten slots
 * are the base object's (0x801BFDF0/DE8/DE4 and 0x801BFE08/E04/E00) with the
 * line's own step function fn_8027E0B8, so the class derives from the object
 * whose node layout is 0x14 bytes. The vtable word is stored by hand after
 * fn_801BFE4C, as in the other units, so it stays a plain member and the class
 * carries no virtuals of its own.
 *
 * The fields the units read: 0x14 is the step inside the mode, 0x18 the mode
 * the constructor numbers 0..4, 0x1C a frame timer, 0x20 the word fn_80264F58
 * writes, 0x24 the range board the line reports to (its 0x118 flags word and
 * its 0x134 object), 0x28 the object fn_80264F58/fn_80265008/fn_80265074 are
 * asked about, 0x2C the animation object fn_80254AD0 samples and 0x30 the
 * field whose data and data-2 objects the mode tests read.
 */
struct RPBsbRangeBoardLine {
    void** mpVtbl;              // at 0x0
    char unk4[0x14 - 0x4];      // at 0x4
    s32 mUnk14;                 // at 0x14
    s32 mUnk18;                 // at 0x18
    f32 mUnk1C;                 // at 0x1C
    s32 mUnk20;                 // at 0x20
    void* mpUnk24;              // at 0x24
    void* mpUnk28;              // at 0x28
    RPBsbRangeBoardObj6CInner* mpUnk2C; // at 0x2C
    void* mpUnk30;              // at 0x30
};

/**
 * @brief Widget at the board's 0x12C/0x130 pair (vtable pointer at +0x0)
 *
 * TODO(fork): placeholder name; the pair is updated with slot 0x0C and the
 * target pointer stored at +0x14 is the selected target (fn_80280BE8).
 */
class RPBsbRangeBoardObj130 {
public:
    virtual void unk08(); // at 0x08
    virtual void unk0C(); // at 0x0C
    virtual void unk10(); // at 0x10
    virtual void unk14(f32 value); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    Unk80282BC8Arg* mpUnk04;         // at 0x04 (the setup argument object)
    char unk08_[0x14 - 0x08];        // at 0x08
    RPBsbRangeBoardTarget* mpUnk14;  // at 0x14
    char unk18_[0x3C - 0x18];        // at 0x18
    u8 mUnk3C;                       // at 0x3C
};

/**
 * @brief The 0x1E0 word as the derived (AreaHit vtable) methods read it
 *
 * TODO(fork): placeholder name; the base state methods keep line pointers at
 * 0x1E0..0x1F0, the derived ones keep the selected target index at 0x1E0 and a
 * float score at 0x1E4, so both views are kept as a union in the board.
 */
struct RPBsbRangeBoardAlt1E0 {
    s32 mUnk1E0;                 // at 0x1E0
    f32 mUnk1E4;                 // at 0x1E4
    char unk1E8[0x1F4 - 0x1E8];  // at 0x1E8
};

/**
 * @brief One embedded state block of the board (0x20 bytes each from 0x2C)
 *
 * TODO(fork): placeholder name; the constructor stores the DF8 vtable, a zero
 * owner and two null member-function pointers into each block.
 */
typedef void (RPBsbRangeBoard::*RPBsbRangeBoardCallback)();

struct RPBsbRangeBoardState {
    void* mpVtbl;                       // at 0x0
    RPBsbRangeBoard* mpOwner;           // at 0x4
    RPBsbRangeBoardCallback mpCallback; // at 0x8
    RPBsbRangeBoardCallback mpUpdate;   // at 0x14

    //! Sets the owner and the two methods it is called through
    void set(RPBsbRangeBoard* pOwner, RPBsbRangeBoardCallback pCallback,
             RPBsbRangeBoardCallback pUpdate) {
        mpOwner = pOwner;
        mpCallback = pCallback;
        mpUpdate = pUpdate;
    }
};

/**
 * @brief Object at the board's 0xEC member (vtable pointer at +0x0)
 *
 * TODO(fork): placeholder name; only slot 0x14 is called on it (fn_80272908).
 */
class RPBsbRangeBoardObjEC {
public:
    virtual void unk08(); // at 0x08
    virtual void unk0C(); // at 0x0C
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
};

/**
 * @brief Object pair at the board's 0x138/0x13C members (vtable pointer at +0x0)
 *
 * TODO(fork): placeholder name; slots 0x10, 0x14 and 0x24 are called on the
 * pair. fn_802720A4 reads a state word at +0x18 and fn_80272428 a flag at
 * +0x28, a float at +0x2C and a float at +0x30 from the same objects.
 */
class RPBsbRangeBoardObj138 {
public:
    virtual void unk08(); // at 0x08
    virtual void unk0C(); // at 0x0C
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
};

/**
 * @brief Sports Pack Baseball range board
 *
 * The board starts with the scene-style prefix at 0x0 (its vtable pointer sits at
 * 0x28) and keeps the sighting targets at mpTargets. The state methods (vtable
 * lbl_803C6D48) read its 0x1D4/0x1D8/0x1DC words as floats and the line pointers
 * at 0x1E0; the derived methods (vtable lbl_803C6E80) read the same words as
 * integer counts / a float score, so both views are kept as unions.
 */
class RPBsbRangeBoard {
public:
    char unk0[0x28 - 0x0]; // at 0x0 (the vtable pointer is at 0x28)

    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C(float f);
    virtual void unk90(void* p);

    union {
        struct {
            RPBsbRangeBoardState mState2C; // at 0x2C
            RPBsbRangeBoardState mState4C; // at 0x4C
            RPBsbRangeBoardState mState6C; // at 0x6C
            RPBsbRangeBoardState mState8C; // at 0x8C
            RPBsbRangeBoardState mStateAC; // at 0xAC
            RPBsbRangeBoardState mStateCC; // at 0xCC
            RPBsbRangeBoardObjEC* mpUnkEC;   // at 0xEC
            f32 mUnkF0;                    // at 0xF0
            f32 mUnkF4;                    // at 0xF4
            f32 mUnkF8;                    // at 0xF8
            s32 mUnkFC;                    // at 0xFC
            RPBsbRangeBoardObj100* mpUnk100; // at 0x100
            char unk104[0x108 - 0x104];    // at 0x104
            RPBsbRangeBoardObj74* mpUnk108; // at 0x108
            RPBsbRangeBoardObj74* mpUnk10C; // at 0x10C
            Unk80282BC8Obj* mpUnk110;         // at 0x110 (its 0x4 word is the controller channel)
            char unk114[0x118 - 0x114];        // at 0x114
            RPBsbRangeBoardObj118* mpUnk118;  // at 0x118
            RPBsbRangeBoardObj11C* mpUnk11C;  // at 0x11C
            RPBsbRangeBoardObj120* mpUnk120;  // at 0x120
            Unk803C591C* mpUnk124;            // at 0x124 (four targets, 0x4F0 bytes each)
            RPBsbRangeBoardTarget* mpUnk128;  // at 0x128 (the selected target)
            RPBsbRangeBoardObj130* mpUnk12C[2]; // at 0x12C
            void* mpUnk134;                // at 0x134
            RPBsbRangeBoardObj138* mpUnk138; // at 0x138
            RPBsbRangeBoardObj138* mpUnk13C; // at 0x13C
            char unk140[0x144 - 0x140];    // at 0x140
            RPBsbRangeBoardState mState144; // at 0x144
            RPBsbRangeBoardState mState164; // at 0x164
            RPBsbRangeBoardState mState184; // at 0x184
            RPBsbRangeBoardState mState1A4; // at 0x1A4
            char unk1C4[0x1C8 - 0x1C4];    // at 0x1C4
            RPBsbGameResultLyt* mpGame;       // at 0x1C8
        };
        RPBsbRangeBoardState mStates[13]; // at 0x2C (the thirteen callback states)
    };
    union {
        RPBsbRangeBoardTarget* mpTargets; // at 0x1CC (sighting-target view)
        RPBsbField* mpFields;             // at 0x1CC (the same array, as constructed)
        RPBsbRangeBoard* mpBoard;         // at 0x1CC (the owning board, as the state methods read it)
    };
    s32 mUnk1D0;                      // at 0x1D0
    union {
        f32 mUnk1D4;     // at 0x1D4 (state-method timer)
        s32 mUnk1D4Int;  // at 0x1D4 (derived-method count)
    };
    union {
        s32 mUnk1D8;      // at 0x1D8 (derived-method count)
        f32 mUnk1D8Float; // at 0x1D8 (state-method timer)
    };
    union {
        s32 mUnk1DC;      // at 0x1DC (derived-method best count)
        f32 mUnk1DCFloat; // at 0x1DC (state-method delta)
    };
    union {
        RPBsbRangeBoardLine* mpLines[5]; // at 0x1E0
        RPBsbRangeBoardAlt1E0 mAlt1E0;   // at 0x1E0
    };
};

//! @}

#endif
