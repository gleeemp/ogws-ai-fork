#ifndef RP_BOX_LYT_EX_H
#define RP_BOX_LYT_EX_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlState.h>

#include <nw4r/math/math_vec2.h>
#include <nw4r/math/math_types.h>

//! @addtogroup rp_box
//! @{

// Forward declarations
struct RPBoxBallUnkFC;
struct Unk802C9A24Obj;
struct Unk80311040;

extern "C" RPBoxBallUnkFC* fn_802FFC18(RPBoxBallUnkFC* pBlock);

//! Node of the animation tree the state object holds
struct Unk80311040Node {
    u8 unk0[0xC4];  // at 0x0
    f32 unkC4;      // at 0xC4
    u8 unkC8[0x4];  // at 0xC8
    f32 unkCC;      // at 0xCC
};

//! Sub-object of the animation state
struct Unk80311040Sub {
    u8 unk0[0x3E0];            // at 0x0
    s32 unk3E0;                // at 0x3E0
    s32 unk3E4;                // at 0x3E4
    u8 unk3E8[0x4D4 - 0x3E8];  // at 0x3E8
    s32 unk4D4;                // at 0x4D4
    u8 unk4D8[0x680 - 0x4D8];  // at 0x4D8
    u32 unk680;                // at 0x680
};

//! Animation state the state object holds at 0xFC
struct Unk80311040Anm {
    u8 unk0[0xC4];           // at 0x0
    Unk80311040Node* unkC4;  // at 0xC4
    u8 unkC8[0x44];          // at 0xC8
    f32 unk10C;              // at 0x10C
    u8 unk110[0x2BC];        // at 0x110
    f32 unk3CC;              // at 0x3CC
    u8 unk3D0[0x4];          // at 0x3D0
    s32 unk3D4;              // at 0x3D4
    u8 unk3D8[0x8];          // at 0x3D8
    s32 unk3E0;              // at 0x3E0
};

//! Object held by the state at 0xB8
struct Unk80311040StateB8 {
    u8 unk0[0x28]; // at 0x0
    u8 unk28;      // at 0x28
};

/**
 * @brief Six-word block the owner keeps at 0x24..0x38 and at 0x3C..0x50
 *
 * fn_802F678C copies the pair of blocks word by word into the copies at 0x54
 * and 0x6C, and fn_802F69F0 sets the first block of each hand.
 *
 * fabricated: the first three words are read as a POD vector so that the
 * copies use word moves, while the layout extension still writes them as
 * single floats.
 */
struct Unk80311040Block {
    union {
        struct {
            f32 unk0; // at 0x0
            f32 unk4; // at 0x4
            f32 unk8; // at 0x8
        };
        nw4r::math::_VEC3 unkVec; // at 0x0
    };
    u32 unkC;  // at 0xC
    u8 unk10;  // at 0x10
    f32 unk14; // at 0x14
};

/**
 * @brief Object whose field at 0x14 the layout extension tests
 *
 * The owner keeps it at 0x10. fn_802F678C compares the mode at 0x14 with 2 and
 * fn_802F5A7C reads the controller index at 0x18 and the flags at 0x1E.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
struct Unk80311040State {
    u8 unk0[0x14];          // at 0x0
    s32 unk14;              // at 0x14 (mode, compared against 2)
    u8 unk18;               // at 0x18 (controller index)
    u8 unk19[0x3];          // at 0x19
    u8 unk1C;               // at 0x1C
    u8 unk1D;               // at 0x1D
    u16 unk1E;              // at 0x1E (flags: 0x20 selects the controller's own index)
    Unk80311040Block unk20; // at 0x20 (copy of the owner's block)
    Unk80311040Block unk38; // at 0x38 (copy of the owner's block)
    s32 unk50;              // at 0x50
    u8 unk54[0x74 - 0x54];  // at 0x54
    s32 unk74;              // at 0x74
    u8 unk78[0x8];          // at 0x78
    s32 unk80;              // at 0x80
    f32 unk84;              // at 0x84
    u8 unk88[0xB8 - 0x88];  // at 0x88
    Unk80311040StateB8* unkB8; // at 0xB8
    u8 unkBC[0xC4 - 0xBC];  // at 0xBC
    Unk80311040Node* unkC4; // at 0xC4
    u8 unkC8[0xE8 - 0xC8];  // at 0xC8
    Unk80311040Sub* unkE8[5]; // at 0xE8
    Unk80311040Anm* unkFC;  // at 0xFC
    u8 unk100[0x3CC - 0x100]; // at 0x100
    f32 unk3CC;             // at 0x3CC
};

/**
 * @brief Object fn_80311040 initializes the layout extension from
 *
 * fn_802F6C20 constructs it (0xBC bytes, vtable lbl_803C9878): the two layout
 * objects at 0x18, the layout extension at 0xB0 and the mode at 0x14. Its
 * vtable holds the deleting destructor fn_802F6BE0 and the virtuals at 0xC,
 * 0x10 and 0x14 (fn_802F5A74, fn_802F5A6C and fn_802F6CD0), which are still
 * free functions because their bodies live in RPBox_802F5818.cpp only.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt. The
 * vtable pointer is not at 0x0, so the pointer is declared where the binary
 * stores it instead of declaring the virtuals here.
 */
struct Unk80311040Owner {
    //! Gets the value at unk14
    s32 GetUnk14() const {
        return unk14;
    }

    f32 unk0;                  // at 0x0
    u16 unk4;                  // at 0x4
    u16 unk6;                  // at 0x6
    u8 unk8[0x4];              // at 0x8
    void* mpVtbl;              // at 0xC (lbl_803C9878)
    Unk80311040State* mpState; // at 0x10
    s32 unk14;                 // at 0x14 (mode: 0 idle, 1 intro, 2 play, 3 outro)
    Unk802C9A24Obj* unk18[2];  // at 0x18 (one layout object per hand)
    u16 unk20;                 // at 0x20
    u8 unk22[0x24 - 0x22];     // at 0x22
    Unk80311040Block unk24;    // at 0x24
    Unk80311040Block unk3C;    // at 0x3C
    Unk80311040Block unk54;    // at 0x54 (copy of unk24)
    Unk80311040Block unk6C;    // at 0x6C (copy of unk3C)
    f32 unk84[2][3];           // at 0x84 (two vectors, one per hand)
    f32 unk9C[2];              // at 0x9C (one value per hand)
    f32 unkA4[3];              // at 0xA4 (vector)
    Unk80311040* mpLytEx;      // at 0xB0 (0x14C bytes, fn_80311040)
    u32 unkB4[2];              // at 0xB4 (one value per hand)
};

//! Index into the pose and scale function tables
enum ERPBoxLytState {
    ERPBoxLytState_None = -1,
    ERPBoxLytState_0,
    ERPBoxLytState_1,
    ERPBoxLytState_2,
    ERPBoxLytState_3
};

//! State the layout extension holds twice, at 0x10 and at 0x30
struct Unk80311040Timer : public RPUtlStateBase<ERPBoxLytState> {
    void* mpVtbl; // at 0x1C
};

//! Three-byte entry of the animation table
struct Unk80311040Entry {
    u8 unk0; // at 0x0
    u8 unk1; // at 0x1
    u8 unk2; // at 0x2
};

/**
 * @brief Layout extension of one hand, initialized by fn_80311040
 *
 * 0x14C bytes. It keeps the owner's two blocks at 0x4 and 0x8 so that it can
 * interpolate between the current and the previous frame, and the block
 * fn_802FFC18 builds at 0xC.
 *
 * The 19 parameter bytes at 0x64 are blended from the table lbl_80391F98.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
struct Unk80311040 {
    Unk80311040Owner* mpOwner;     // at 0x0
    Unk80311040Block* mpBlock;     // at 0x4 (the owner's block at 0x24)
    Unk80311040Block* mpPrevBlock; // at 0x8 (the owner's block at 0x54)
    RPBoxBallUnkFC* unk0C;        // at 0xC
    Unk80311040Timer unk10;        // at 0x10
    Unk80311040Timer unk30;        // at 0x30
    u8 unk50;                      // at 0x50
    u8 unk51;                      // at 0x51
    u8 unk52;                      // at 0x52
    u8 unk53;                      // at 0x53
    f32 unk54;                     // at 0x54
    f32 unk58;                     // at 0x58
    s32 unk5C;                     // at 0x5C
    void* unk60;                   // at 0x60
    u8 mParam[0x13];               // at 0x64
    Unk80311040Entry unk77;        // at 0x77
    u8 unk7A[0x2];                 // at 0x7A
    f32 unk7C;                     // at 0x7C
    f32 unk80;                     // at 0x80
    f32 unk84;                     // at 0x84
    u16 unk88;                     // at 0x88
    u8 unk8A[0x2];                 // at 0x8A
    f32 unk8C;                     // at 0x8C
    f32 unk90;                     // at 0x90
    f32 unk94;                     // at 0x94
    u8 unk98;                      // at 0x98
    s8 unk99;                      // at 0x99
    u8 unk9A[0x2];                 // at 0x9A
    f32 unk9C;                     // at 0x9C
    f32 unkA0;                     // at 0xA0
    f32 unkA4;                     // at 0xA4
    s32 unkA8;                     // at 0xA8
    s32 unkAC;                     // at 0xAC (index of the hand)
    nw4r::math::_VEC2 unkB0;        // at 0xB0
    nw4r::math::_VEC2 unkB8;        // at 0xB8
    nw4r::math::_VEC2 unkC0;        // at 0xC0
    nw4r::math::_VEC2 unkC8;        // at 0xC8
    nw4r::math::_VEC2 unkD0;        // at 0xD0
    nw4r::math::_VEC2 unkD8;        // at 0xD8
    nw4r::math::_VEC2 unkE0;        // at 0xE0
    nw4r::math::_VEC2 unkE8;        // at 0xE8
    nw4r::math::_VEC2 unkF0;        // at 0xF0
    nw4r::math::_VEC2 unkF8[2];     // at 0xF8
    nw4r::math::_VEC2 unk108[2];    // at 0x108
    nw4r::math::_VEC2 unk118[2];    // at 0x118
    nw4r::math::_VEC2 unk128[2][2]; // at 0x128 (two per hand)
    void* unk148;                  // at 0x148 (vtable)
};

extern "C" void fn_80310058(Unk80311040* pObj);
extern "C" void fn_80310068(Unk80311040* pObj);
extern "C" Unk80311040* fn_80311040(Unk80311040* pObj,
                                    Unk80311040Owner* pOwner);

//! @}

#endif
