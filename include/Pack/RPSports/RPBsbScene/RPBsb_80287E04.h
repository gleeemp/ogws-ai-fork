#ifndef RP_SPORTS_BSB_80287E04_H
#define RP_SPORTS_BSB_80287E04_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <Pack/RPUtility/RPUtlBaseSequence.h>

// Forward declarations
class RPSysLayout;
class RPBsbSoundObject;
class Unk80260314Vt;
class RPBsbFielders;
struct RPBsbPmfInner;

/**
 * @brief Leaf object reached through the batting sub-object at 0x54
 *
 * TODO(fork): placeholder name; only the flag bytes at 0xA9/0xAD are read
 * (fn_80288470).
 */
struct RPBsbBattingLeafObj {
    char unk0[0x6C];        // at 0x0
    nw4r::math::VEC3 mUnk6C; // at 0x6C
    char unk78[0xA8 - 0x78]; // at 0x78
    u8 mUnkA8;              // at 0xA8
    u8 mUnkA9;              // at 0xA9
    char unkAA[0xAB - 0xAA]; // at 0xAA
    u8 mUnkAB;              // at 0xAB
    char unkAC[0xAD - 0xAC]; // at 0xAC
    u8 mUnkAD;              // at 0xAD
    char unkAE[0xC0 - 0xAE]; // at 0xAE
    u32 mUnkC0;             // at 0xC0
};

/**
 * @brief Object referenced by the batting sub-object at 0x54
 *
 * TODO(fork): placeholder name; its member at 0x8 is the leaf object whose
 * 0xA9/0xAD bytes fn_80288470 tests.
 */
struct RPBsbBattingSub54Obj {
    char unk0[0x8];                 // at 0x0
    RPBsbBattingLeafObj* mpUnk8;    // at 0x8
    char unk0C[0xE - 0xC];          // at 0xC
    u8 mUnkE;                       // at 0xE

    RPBsbBattingLeafObj* GetUnk8() const {
        return mpUnk8;
    }
};

/**
 * @brief Data before the vtable of the batting sub-object
 */
class RPBsbBattingSubObjVtBase {
public:
    char unk0[0x28]; // at 0x0
};

/**
 * @brief Virtual interface of RPBsbBattingSubObj (vtable at 0x28)
 */
class RPBsbBattingSubObjVt : public RPBsbBattingSubObjVtBase {
public:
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
};

/**
 * @brief Batting sub-object referenced by the batting object at 0x24C
 *
 * TODO(fork): placeholder name; RPBsbBatting.cpp models the same object as
 * its local UnkBattingSub with the same field offsets. The word at 0x28 is
 * the vtable pointer fn_80289F24 calls slot 0xB through.
 */
struct RPBsbBattingSubObj {
    char unk0[0x28];                    // at 0x0
    void* mpUnk28;                      // at 0x28
    char unk2C[0x50 - 0x2C];            // at 0x2C
    Unk80260314Vt* mpUnk50;             // at 0x50
    RPBsbBattingSub54Obj* mpUnk54;      // at 0x54
    char unk58[0x5C - 0x58];            // at 0x58
    RPBsbSoundObject* mpSound5C;        // at 0x5C
    char unk60[0x70 - 0x60];            // at 0x60
    nw4r::math::VEC3 mUnk70;            // at 0x70
    f32 mUnk7C[12];                     // at 0x7C
    char unkAC[0xDC - 0xAC];            // at 0xAC
    nw4r::math::VEC3 mUnkDC;            // at 0xDC
    nw4r::math::VEC3 mUnkE8;            // at 0xE8
    u8 mUnkF4;                          // at 0xF4
    u8 mUnkF5;                          // at 0xF5
    char unkF6[0x10C - 0xF6];           // at 0xF6
    s32 mUnk10C;                        // at 0x10C
    char unk110[0x114 - 0x110];         // at 0x110
    s32 mUnk114;                        // at 0x114
    f32 mUnk118;                        // at 0x118
    char unk11C[0x124 - 0x11C];         // at 0x11C
    u8 mUnk124;                         // at 0x124
    char unk125[0x164 - 0x125];         // at 0x125
    nw4r::math::VEC3 mUnk164;           // at 0x164
    nw4r::math::VEC3 mUnk170;           // at 0x170
    char unk17C[0x188 - 0x17C];         // at 0x17C
    nw4r::math::VEC3 mUnk188;           // at 0x188
    char unk194[0x1B8 - 0x194];         // at 0x194
    nw4r::math::VEC3 mUnk1B8;           // at 0x1B8
    char unk1C4[0x1D0 - 0x1C4];         // at 0x1C4
    nw4r::math::VEC3 mUnk1D0;           // at 0x1D0
    char unk1DC[0x20C - 0x1DC];         // at 0x1DC
    nw4r::math::VEC3 mUnk20C;           // at 0x20C
    char unk218[0x224 - 0x218];         // at 0x218
    f32 mUnk224;                        // at 0x224
    char unk228[0x234 - 0x228];         // at 0x228
    RPBsbFielders* mpUnk234;              // at 0x234
    char unk238[0x3C0 - 0x238];         // at 0x238
    f32 mUnk3C0;                        // at 0x3C0
    f32 mUnk3C4;                        // at 0x3C4
    f32 mUnk3C8;                        // at 0x3C8
    nw4r::math::VEC3 mUnk3CC;           // at 0x3CC
    f32 mUnk3D8;                        // at 0x3D8
    f32 mUnk3DC;                        // at 0x3DC
    u8 mUnk3E0;                         // at 0x3E0
    u8 mUnk3E1;                         // at 0x3E1
    char unk3E2[0x3E4 - 0x3E2];         // at 0x3E2
    f32 mUnk3E4;                        // at 0x3E4
    f32 mUnk3E8;                        // at 0x3E8
    s32 mUnk3EC;                        // at 0x3EC
    u32 mUnk3F0;                        // at 0x3F0
    u32 mUnk3F4;                        // at 0x3F4
    char unk3F8[0x3FD - 0x3F8];         // at 0x3F8
    u8 mUnk3FD;                         // at 0x3FD
    u8 mUnk3FE;                         // at 0x3FE
    u8 mUnk3FF;                         // at 0x3FF
    s32 mUnk400;                        // at 0x400
    s32 mUnk404;                        // at 0x404
    u8 mUnk408;                         // at 0x408
    u8 mUnk409;                         // at 0x409
    char unk40A[0x40C - 0x40A];         // at 0x40A
    s32 mUnk40C;                        // at 0x40C
    s32 mUnk410;                        // at 0x410
};

/**
 * @brief Batting object whose sub-object pointer sits at 0x24C
 *
 * TODO(fork): placeholder name; RPBsbBatting.cpp models the same object as
 * its local UnkBatting. Its seventeen state steps (0x20 stride) are what
 * fn_801C48F4/fn_801C4900 are handed.
 *
 * TODO(fork): the virtuals below are declared but defined nowhere, so no unit
 * emits this class's vtable. Retail puts it in RPBsb_80287E04's .data at
 * 0x803C7478 (0xA8 bytes, 40 slots: fn_80288E50, update/enterStart of the
 * base, then fn_80288xxx of that unit and fn_80287D90..fn_80285D00 of the
 * preceding unit), and the constructor's vptr store is the relocation that no
 * unit resolves, so that unit cannot be linked until they are defined there.
 */
class RPBsbBattingObj : public RPUtlBaseSequence {
public:
    RPBsbBattingObj();

public:
    virtual void VF_0x18(RPBsbBattingSubObj* pArg); // at 0x18
    virtual void VF_0x1C();                          // at 0x1C
    virtual void VF_0x20();                         // at 0x20
    virtual void VF_0x24();                         // at 0x24
    virtual void VF_0x28();                         // at 0x28
    virtual void VF_0x2C();                         // at 0x2C
    virtual void VF_0x30();                         // at 0x30
    virtual void VF_0x34();                         // at 0x34
    virtual void VF_0x38();                         // at 0x38
    virtual void VF_0x3C();                         // at 0x3C
    virtual void VF_0x40();                         // at 0x40
    virtual void VF_0x44();                         // at 0x44
    virtual void VF_0x48();                         // at 0x48
    virtual void VF_0x4C();                         // at 0x4C
    virtual void VF_0x50();                         // at 0x50
    virtual void VF_0x54();                         // at 0x54
    virtual void VF_0x58();                         // at 0x58
    virtual void VF_0x5C();                         // at 0x5C
    virtual void VF_0x60();                         // at 0x60
    virtual void VF_0x64();                         // at 0x64
    virtual void VF_0x68();                         // at 0x68
    virtual void VF_0x6C();                         // at 0x6C
    virtual void VF_0x70();                         // at 0x70
    virtual void VF_0x74();                         // at 0x74
    virtual void VF_0x78();                         // at 0x78
    virtual void VF_0x7C();                         // at 0x7C
    virtual void VF_0x80();                         // at 0x80
    virtual void VF_0x84();                         // at 0x84
    virtual void VF_0x88();                         // at 0x88
    virtual void VF_0x8C();                         // at 0x8C
    virtual void VF_0x90();                         // at 0x90
    virtual void VF_0x94();                         // at 0x94
    virtual void VF_0x98();                         // at 0x98
    virtual void VF_0x9C();                         // at 0x9C
    virtual void VF_0xA0();                         // at 0xA0
    virtual void VF_0xA4();                         // at 0xA4

public:
    RPUtlSequenceState<RPBsbBattingObj> mUnk2C;            // at 0x2C
    RPUtlSequenceState<RPBsbBattingObj> mUnk4C;            // at 0x4C
    RPUtlSequenceState<RPBsbBattingObj> mUnk6C;            // at 0x6C
    RPUtlSequenceState<RPBsbBattingObj> mUnk8C;            // at 0x8C
    RPUtlSequenceState<RPBsbBattingObj> mUnkAC;            // at 0xAC
    RPUtlSequenceState<RPBsbBattingObj> mUnkCC;            // at 0xCC
    RPUtlSequenceState<RPBsbBattingObj> mUnkEC;            // at 0xEC
    RPUtlSequenceState<RPBsbBattingObj> mUnk10C;           // at 0x10C
    RPUtlSequenceState<RPBsbBattingObj> mUnk12C;           // at 0x12C
    RPUtlSequenceState<RPBsbBattingObj> mUnk14C;           // at 0x14C
    RPUtlSequenceState<RPBsbBattingObj> mUnk16C;           // at 0x16C
    RPUtlSequenceState<RPBsbBattingObj> mUnk18C;           // at 0x18C
    RPUtlSequenceState<RPBsbBattingObj> mUnk1AC;           // at 0x1AC
    RPUtlSequenceState<RPBsbBattingObj> mUnk1CC;           // at 0x1CC
    RPUtlSequenceState<RPBsbBattingObj> mUnk1EC;           // at 0x1EC
    RPUtlSequenceState<RPBsbBattingObj> mUnk20C;           // at 0x20C
    RPUtlSequenceState<RPBsbBattingObj> mUnk22C;           // at 0x22C
    RPBsbBattingSubObj* mpUnk24C;       // at 0x24C
    s32 mUnk250;                        // at 0x250
    f32 mUnk254;                        // at 0x254
    u8 mUnk258;                         // at 0x258
};

/**
 * @brief Pane holder created at 0x2B4 of its owner (0x40 bytes)
 *
 * TODO(fork): placeholder name; nine batting sub-objects sit at 0x14, the
 * setter fn_80289FE8 stores another at 0x38 and the owner pointer at 0x3C.
 */
class Unk803C7548 {
public:
    Unk803C7548();

    virtual ~Unk803C7548();          // at 0x8
    virtual void calc(f32 step); // at 0xC
    virtual void draw();         // at 0x10

public:
    s32 mUnk4;                          // at 0x4
    u32 mUnk8;                          // at 0x8
    f32 mUnkC;                          // at 0xC
    u8 mUnk10;                          // at 0x10
    char unk11[0x14 - 0x11];            // at 0x11
    RPBsbBattingSubObj* mpUnk14[9];     // at 0x14
    RPBsbBattingSubObj* mpUnk38;        // at 0x38
    void* mpUnk3C;                      // at 0x3C
};

/**
 * @brief Pane holder created at 0x2B8 of its owner (0x44 bytes)
 *
 * TODO(fork): placeholder name; the two counters at 0x10 are indexed by the
 * selector at 0x8 and hold a pane index into the nine pointers at 0x18.
 */
class Unk803C7560 {
public:
    Unk803C7560();

    virtual ~Unk803C7560();          // at 0x8
    virtual void calc(f32 step); // at 0xC
    virtual void draw();         // at 0x10

public:
    s32 mUnk4;                          // at 0x4
    u32 mUnk8;                          // at 0x8
    f32 mUnkC;                          // at 0xC
    s32 mUnk10[2];                      // at 0x10
    RPBsbBattingSubObj* mpUnk18[9];     // at 0x18
    RPBsbBattingSubObj* mpUnk3C;        // at 0x3C
    char unk40[0x44 - 0x40];            // at 0x40
};

/**
 * @brief Animation object reached through a layout holder at 0x4
 *
 * TODO(fork): placeholder name; only the flag byte at 0x5 is tested
 * (fn_8028A2E8), matching RPUtlLytAnm's mFlags in RPUtlLyt.cpp.
 */
struct RPBsbLytAnmHolder {
    char unk0[0x5];     // at 0x0
    u8 mUnk5;           // at 0x5
};

/**
 * @brief Layout holder whose layout pointer sits at 0x18
 *
 * TODO(fork): placeholder name; the layout at 0x18 and the pane table at
 * 0x24 match RPUtlLyt in RPUtlLyt.cpp, whose fn_801C43D0 registers panes.
 */
struct RPBsbLytHolder {
    void* mpUnk0;                   // at 0x0
    RPBsbLytAnmHolder* mpUnk4;      // at 0x4
    void* mpUnk8;                   // at 0x8
    char unkC[0x14 - 0xC];          // at 0xC
    void* mpUnk14;                  // at 0x14
    RPSysLayout* mpUnk18;           // at 0x18
    void* mpUnk1C;                  // at 0x1C
    s32 mUnk20;                     // at 0x20
    void** mppUnk24;                // at 0x24
    s32 mUnk28;                     // at 0x28
};

/**
 * @brief Object sequenced by fn_8028A2E8 (state at 0x14)
 *
 * TODO(fork): placeholder name; it follows the 0x14-byte object-node
 * prefix fn_801BFD20 advances (RPUtlObjectData), then two layout holders
 * and two panes it binds and unbinds.
 */
struct RPBsbLytSeqObj {
    char unk0[0x14];                // at 0x0
    s32 mUnk14;                     // at 0x14
    RPBsbLytHolder* mpUnk18;        // at 0x18
    RPBsbLytHolder* mpUnk1C;        // at 0x1C
    void* mpUnk20;                  // at 0x20
    void* mpUnk24;                  // at 0x24
};

/**
 * @brief Object sequenced by fn_8028A424 (state at 0x14, timer at 0x18)
 *
 * TODO(fork): placeholder name; like RPBsbLytSeqObj it follows the
 * 0x14-byte object-node prefix, but keeps a count at 0x1C and a pane
 * index at 0x20 instead.
 */
struct RPBsbCountTextObj {
    char unk0[0x14];                // at 0x0
    s32 mUnk14;                     // at 0x14
    f32 mUnk18;                     // at 0x18
    s32 mUnk1C;                     // at 0x1C
    s32 mUnk20;                     // at 0x20
    RPBsbLytHolder* mpUnk24;        // at 0x24
    char unk28[0x2C - 0x28];        // at 0x28
    RPBsbLytHolder* mpUnk2C;        // at 0x2C
};

#endif
