#ifndef RP_GOL_FIELD_MANAGER_H
#define RP_GOL_FIELD_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <nw4r/math.h>

#include <revolution/MTX/mtx.h>

// Forward declarations
class RPGrpShadowTexture;
class RPSysEffect;

//! fabricated: entry layouts below are inferred from the offsets the units
//! that own the entries read and write (RPGolMapObjTree.cpp,
//! RPGolMapObjTee.cpp, RPGolMapObjMato.cpp, RPGolMapObjPin.cpp,
//! RPGolMapObjMatoPin.cpp); members this unit touches are named by offset.

//! Entry of the 0x54-sized tree array (field manager +0x20)
struct RPGolFieldTreeEntry {
    void* mpVtable;               // at 0x0
    char unk04[0x54 - 0x4];
};

//! Entry of the 0x54-sized tee array (field manager +0x4C)
struct RPGolFieldTeeEntry {
    void* mpVtable;    // at 0x0
    char unk04[0x48 - 0x4];
    void* mpUnk48;     // at 0x48
    void* mpUnk4C;     // at 0x4C
    s32 mUnk50;        // at 0x50
};

//! Entry of the 0x50-sized mato array (field manager +0x34)
struct RPGolFieldMatoEntry {
    char unk00[0x18];
    s32 mUnk18;      // at 0x18
    char unk1C[0x20 - 0x1C];
    f32 mMtx20[12];  // at 0x20
};

//! Entry of the 0xEC-sized pin array (field manager +0x40)
struct RPGolFieldPinEntry {
    char unk00[0x4C];
    nw4r::math::VEC3* mpUnk4C; // at 0x4C
    char unk50[0xEC - 0x50];
};

//! Entry of the 0x70-sized mato-pin array (field manager +0x84)
struct RPGolFieldMatoPinEntry {
    char unk00[0x18];
    s32 mUnk18;  // at 0x18
    char unk1C[0x20 - 0x1C];
    Mtx mMtx20;  // at 0x20
    char unk50[0x70 - 0x50];
};

//! Sub-object at field manager +0x58 (0x54 bytes, built by fn_801C26D0)
struct RPGolFieldSub58 {
    char unk00[0x8];
    void* mpUnk8; // at 0x8
    char unk0C[0x20 - 0xC];
    f32 mUnk20; // at 0x20
    char unk24[0x38 - 0x24];
    f32 mUnk38; // at 0x38
    f32 mUnk3C; // at 0x3C
    f32 mUnk40; // at 0x40
    char unk44[0x50 - 0x44];
    f32 mUnk50; // at 0x50
};

//! Sub-object at field manager +0x68 (0xBC bytes, built by fn_802B8E18)
struct RPGolFieldSub68 {
    char unk00[0x10];
    void* mpUnk10; // at 0x10
    char unk14[0xBC - 0x14];
};

//! Object whose RP_DEBUG_STUB_1 sub-object sits at +0x64 (dtor fn_80291D04;
//! reached from RPGolMapObjPin.cpp's adjustor thunk, this - 0x50)
struct RPGolFieldObj64 {
    char unk00[0x64];
    RP_DEBUG_STUB_1 mUnk64; // at 0x64
};

//! Pair object at field manager +0x54 (0xA4 bytes); second 0x50 sub-object at +0x50
struct RPGolFieldPair {
    char unk00[0x50];
    RP_DEBUG_STUB_1 mUnk50; // at 0x50
    char unk54[0xA4 - 0x54];
};

//! Object reached through lbl_804BF948 + 0xBC
struct RPGolField948Sound {
    char unk00[0xC5];
    u8 mUnkC5; // at 0xC5
};

//! Holder of the sound object (lbl_804BF948)
struct RPGolField948 {
    char unk00[0xBC];
    RPGolField948Sound* mpUnkBC; // at 0xBC
};

//! Mode object (lbl_804BF8C4)
struct RPGolField8C4 {
    char unk00[0x1144];
    s32 mUnk1144; // at 0x1144
};

//! Object reached through lbl_804BF8D0 + 0x334
struct RPGolField8D0Ref {
    char unk00[0x14];
    u32 mUnk14;              // at 0x14
    char unk18[0x6C - 0x18];
    u16 mUnk6C;              // at 0x6C
    char unk6E[0x74 - 0x6E];
    f32 mUnk74;              // at 0x74
    char unk78[0x84 - 0x78];
    u32 mUnk84;              // at 0x84
};

//! Scene object (lbl_804BF8D0)
struct RPGolField8D0 {
    char unk00[0x334];
    RPGolField8D0Ref* mpUnk334; // at 0x334
    char unk338[0x4F0 - 0x338];
    u8 mUnk4F0; // at 0x4F0
};

//! Camera object returned by fn_8028ED90()
struct RPGolFieldAudioObj {
    char unk00[0x48];
    u8 mUnk48; // at 0x48
};

/**
 * @brief Field manager of the golf scene (allocated 0xA8 bytes by
 * fn_80294008, constructed by fn_80293D74; vtable lbl_803C78DC)
 */
class RPGolFieldManager : public RP_DEBUG_STUB_1 {
public:
    RPGrpShadowTexture* mpShadows[3]; // at 0x4
    s32 mUnk10;                       // at 0x10
    char unk14[0x18 - 0x14];
    void* mpUnk18;                    // at 0x18
    s32 mUnk1C;                       // at 0x1C
    RPGolFieldTreeEntry* mpTrees;     // at 0x20
    char unk24[0x2C - 0x24];
    void* mpUnk2C;                    // at 0x2C
    s32 mUnk30;                       // at 0x30
    RPGolFieldMatoEntry* mpMatos;     // at 0x34
    void* mpUnk38;                    // at 0x38
    s32 mUnk3C;                       // at 0x3C
    RPGolFieldPinEntry* mpPins;       // at 0x40
    RPGolFieldPinEntry* mpSelectedPin; // at 0x44
    s32 mUnk48;                       // at 0x48
    RPGolFieldTeeEntry* mpTees;       // at 0x4C
    RPGolFieldTeeEntry* mpSelectedTee; // at 0x50
    RPGolFieldPair* mpUnk54;          // at 0x54
    RPGolFieldSub58* mpUnk58;         // at 0x58
    nw4r::math::VEC3 mUnk5C;          // at 0x5C
    RPGolFieldSub68* mpUnk68;         // at 0x68
    u8 mUnk6C;                        // at 0x6C
    char unk6D[0x70 - 0x6D];
    void* mpUnk70; // at 0x70
    void* mpUnk74; // at 0x74
    void* mpUnk78; // at 0x78
    bool mUnk7C;   // at 0x7C
    char unk7D[0x80 - 0x7D];
    f32 mUnk80;                    // at 0x80
    RPGolFieldMatoPinEntry* mpMatoPins; // at 0x84
    u8 mUnk88;                     // at 0x88
    u8 mUnk89;                     // at 0x89
    char unk8A[0x8C - 0x8A];
    RPSysEffect* mpEffects[6]; // at 0x8C
    u8 mUnkA4;                 // at 0xA4
    char unkA5[0xA8 - 0xA5];
};

#endif
