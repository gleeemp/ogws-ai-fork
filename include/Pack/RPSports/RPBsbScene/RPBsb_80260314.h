#ifndef RP_BSB_80260314_H
#define RP_BSB_80260314_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

#include <nw4r/math/math_types.h>
#include <revolution/MTX/vec.h>

//! @addtogroup rp_sports
//! @{

class RPGrpModel;

// Forward declarations
class RPBsbSoundObject;
class Unk80263878Obj;
class Unk80288E90;

/**
 * @brief Interface of the object reached at 0x50 (16 slots, the last one scales by two ratios)
 */
class Unk80260314Vt {
public:
    virtual void VF_0x8();  // at 0x8
    virtual void VF_0xC();  // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    virtual void VF_0x28(); // at 0x28
    virtual void VF_0x2C(); // at 0x2C
    virtual void VF_0x30(); // at 0x30
    virtual void VF_0x34(); // at 0x34
    virtual void VF_0x38(); // at 0x38
    virtual void VF_0x3C(); // at 0x3C
    virtual void VF_0x40(); // at 0x40

    virtual f32 VF_0x44(f32 value, f32 ratio); // at 0x44
};

/**
 * @brief Data of the model reached at 0x54, a matrix followed by state flags
 */
struct Unk80260314ModelData {
    nw4r::math::MTX34 mMtx;              // at 0x0
    char unk30[0xA9 - 0x30];             // at 0x30
    u8 mUnkA9;                           // at 0xA9
    char unkAA[0xAD - 0xAA];             // at 0xAA
    u8 mUnkAD;                           // at 0xAD
};

/**
 * @brief Model reached at 0x54
 */
struct Unk80260314Model {
    char unk00[0x8 - 0x00];              // at 0x0
    Unk80260314ModelData* mpUnk08;       // at 0x8
    char unk0C[0xD - 0xC];               // at 0xC
    u8 mUnk0D;                           // at 0xD
    u8 mUnk0E;                           // at 0xE
};

/**
 * @brief Owner of the models reached at 0x40
 */
struct Unk80260314Holder {
    char unk00[0xA4 - 0x00];             // at 0x0
    RPGrpModel* mpModel;                 // at 0xA4
    RPGrpModel* mpUnkA8;                 // at 0xA8
};

/**
 * @brief View of the utility objects reached at 0x64 and 0x250, which carry a key or
 * state word at 0xC and are linked into the utility object list by their key
 */
struct Unk80260314UtlObj {
    char unk00[0xC - 0x00];              // at 0x0
    s32 mUnk0C;                          // at 0xC
    u32 mUnk10;                          // at 0x10
    u32 mUnk14;                          // at 0x14
    f32 mUnk18;                          // at 0x18
};

/**
 * @brief Object handled by this unit
 *
 * Its virtual table pointer sits at 0x28, not 0 (retail loads 0x28(%r3) before
 * every virtual call), so the leading 0x28 bytes are declared before the
 * slots. Only the four slots the units call carry a signature; the rest are
 * numbered by their slot offset.
 */
struct Unk80260314Obj {
    char unk00[0x28]; // at 0x0

    virtual void VF_0x8();          // at 0x8
    virtual void VF_0xC();          // at 0xC
    virtual void VF_0x10();         // at 0x10
    virtual void VF_0x14();         // at 0x14
    virtual void VF_0x18();         // at 0x18
    virtual void VF_0x1C();         // at 0x1C
    virtual void VF_0x20();         // at 0x20
    virtual void VF_0x24();         // at 0x24
    virtual void VF_0x28();         // at 0x28
    virtual void VF_0x2C();         // at 0x2C
    virtual void VF_0x30();         // at 0x30
    virtual void VF_0x34();         // at 0x34
    virtual void VF_0x38();         // at 0x38
    virtual void VF_0x3C();         // at 0x3C
    virtual void VF_0x40();         // at 0x40
    virtual void VF_0x44();         // at 0x44
    virtual void VF_0x48();         // at 0x48
    virtual void VF_0x4C();         // at 0x4C
    virtual void VF_0x50();         // at 0x50
    virtual void VF_0x54();         // at 0x54
    virtual void VF_0x58();         // at 0x58
    virtual void VF_0x5C();         // at 0x5C
    virtual void VF_0x60();         // at 0x60
    virtual void VF_0x64(f32 value); // at 0x64
    virtual void VF_0x68(f32 value); // at 0x68

    char unk2C[0x40 - 0x2C];             // at 0x2C
    Unk80260314Holder* mpHolder;         // at 0x40
    char unk44[0x48 - 0x44];             // at 0x44
    void* mpUnk48;                       // at 0x48
    char unk4C[0x50 - 0x4C];             // at 0x4C
    Unk80260314Vt* mpUnk50;              // at 0x50
    Unk80260314Model* mpUnk54;           // at 0x54
    char unk58[0x5C - 0x58];             // at 0x58
    RPBsbSoundObject* mpSound5C;         // at 0x5C
    char unk60[0x64 - 0x60];             // at 0x60
    Unk80260314UtlObj* mpUnk64;          // at 0x64
    char unk68[0x7C - 0x68];             // at 0x68
    nw4r::math::MTX34 mMtx7C;            // at 0x7C
    char unkAC[0xDC - 0xAC];             // at 0xAC
    Vec mUnkDC;                          // at 0xDC
    char unkE8[0xF4 - 0xE8];             // at 0xE8
    u8 mUnkF4;                           // at 0xF4
    u8 mUnkF5;                           // at 0xF5
    char unkF6[0x114 - 0xF6];            // at 0xF6
    s32 mUnk114;                         // at 0x114
    f32 mUnk118;                         // at 0x118
    char unk11C[0x164 - 0x11C];          // at 0x11C
    nw4r::math::VEC3 mUnk164;            // at 0x164
    nw4r::math::VEC3 mUnk170;            // at 0x170
    nw4r::math::VEC3 mUnk17C;            // at 0x17C
    char unk188[0x194 - 0x188];          // at 0x188
    Vec mUnk194;                         // at 0x194
    Vec mUnk1A0;                         // at 0x1A0
    char unk1AC[0x1C4 - 0x1AC];          // at 0x1AC
    nw4r::math::VEC3 mUnk1C4;            // at 0x1C4
    nw4r::math::VEC3 mUnk1D0;            // at 0x1D0
    nw4r::math::MTX34 mMtx1DC;           // at 0x1DC
    Vec mUnk20C;                         // at 0x20C
    char unk218[0x228 - 0x218];          // at 0x218
    f32 mUnk228;                         // at 0x228
    f32 mUnk22C;                         // at 0x22C
    Unk80288E90* mpUnk230;               // at 0x230
    char unk234[0x238 - 0x234];          // at 0x234
    RPSysEffect* mpUnk238;                // at 0x238
    RPSysEffect* mpUnk23C;                // at 0x23C
    RPSysEffect* mpUnk240;                // at 0x240
    char unk244[0x248 - 0x244];          // at 0x244
    u8 mUnk248;                          // at 0x248
    s32 mUnk24C;                         // at 0x24C
    Unk80260314UtlObj* mpUnk250;         // at 0x250
    char unk254[0x258 - 0x254];          // at 0x254
    Unk80263878Obj* mpMtx258;            // at 0x258
    nw4r::math::MTX34 mMtx25C;           // at 0x25C
    Unk80263878Obj* mpMtx28C;            // at 0x28C
    Unk80263878Obj* mpMtx290;            // at 0x290
    char unk294[0x3B4 - 0x294];          // at 0x294
    f32 mUnk3B4;                         // at 0x3B4
    f32 mUnk3B8;                         // at 0x3B8
    f32 mUnk3BC;                         // at 0x3BC
    char unk3C0[0x3D8 - 0x3C0];          // at 0x3C0
    f32 mUnk3D8;                         // at 0x3D8
    f32 mUnk3DC;                         // at 0x3DC
    char unk3E0[0x3E1 - 0x3E0];          // at 0x3E0
    u8 mUnk3E1;                          // at 0x3E1
    char unk3E2[0x3FD - 0x3E2];          // at 0x3E2
    u8 mUnk3FD;                          // at 0x3FD
    u8 mUnk3FE;                          // at 0x3FE
    u8 mUnk3FF;                          // at 0x3FF
    char unk400[0x409 - 0x400];          // at 0x400
    u8 mUnk409;                          // at 0x409
    char unk40A[0x40C - 0x40A];          // at 0x40A
    s32 mUnk40C;                         // at 0x40C
    u32 mUnk410;                         // at 0x410
};

//! @}

#endif
