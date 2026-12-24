#ifndef RP_BSB_80260314_H
#define RP_BSB_80260314_H
#include <Pack/RPUtility/RPUtlObject.h>
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

#include <egg/math.h>
#include <nw4r/math/math_types.h>
#include <revolution/MTX/vec.h>

//! @addtogroup rp_sports
//! @{

class RPGrpModel;

// Forward declarations
class RPBsbSoundObject;
class RPSysKokeshi;
class Unk80263878Obj;
class Unk80288E90;
struct Unk8026E8ECObj;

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
    virtual f32 VF_0x48();                     // at 0x48
    //! Returns the ratio the owner scales its effect by
    virtual f32 VF_0x4C();                     // at 0x4C
};

/**
 * @brief Data of the model reached at 0x54, a matrix followed by state flags
 */
struct Unk80260314ModelData {
    EGG::Matrix34f mMtx;                // at 0x0
    nw4r::math::MTX34 mMtx30;            // at 0x30
    char unk60[0xA8 - 0x60];             // at 0x60
    u8 mUnkA8;                           // at 0xA8
    u8 mUnkA9;                           // at 0xA9
    char unkAA[0xAD - 0xAA];             // at 0xAA
    u8 mUnkAD;                           // at 0xAD
    char unkAE[0xC0 - 0xAE];             // at 0xAE
    u32 mUnkC0;                          // at 0xC0
};

/**
 * @brief Model reached at 0x54
 */
struct Unk80260314Model {
    char unk00[0x8 - 0x00];              // at 0x0
    Unk80260314ModelData* mpUnk08;       // at 0x8
    u8 mUnk0C;                           // at 0xC
    u8 mUnk0D;                           // at 0xD
    u8 mUnk0E;                           // at 0xE
};

/**
 * @brief Node that starts an effect after a delay
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class. The
 * object at 0x64 is read through this class too, for its key only.
 */
class Unk80260314UtlObj : public Unk803C17F8 {
public:
    Unk80260314UtlObj(RPSysEffect* pEffect);

    virtual ~Unk80260314UtlObj(); // at 0x8
    //! Counts the delay down, starts the effect and leaves the list
    virtual int calc(); // at 0x18

    u32 mUnk14;           // at 0x14 (0 waiting, 1 starting)
    f32 mUnk18;           // at 0x18 (frames left)
    RPSysEffect* mpUnk1C; // at 0x1C
};

/**
 * @brief Object handled by this unit
 *
 * Its virtual table pointer sits at 0x28, not 0 (retail loads 0x28(%r3) before
 * every virtual call), so the leading 0x28 bytes are declared before the
 * slots. Only the four slots the units call carry a signature; the rest are
 * numbered by their slot offset.
 *
 * RPBsb_80269464 drives the same object; the members from 0x414 to 0x494 (the
 * three hands at 0x414/0x434/0x454 and the swing state after them) are the
 * offsets it reads.
 */
struct Unk80260314Obj {
    //! Gets the value at mUnk3E4
    f32 GetUnk3E4() const {
        return mUnk3E4;
    }

    //! Gets the value at mUnk3DC
    f32 GetUnk3DC() const {
        return mUnk3DC;
    }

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
    virtual void VF_0x30(f32 value); // at 0x30
    virtual void VF_0x34();         // at 0x34
    virtual void VF_0x38();         // at 0x38
    virtual void VF_0x3C();         // at 0x3C
    virtual void VF_0x40();         // at 0x40
    virtual void VF_0x44();         // at 0x44
    virtual void VF_0x48();         // at 0x48
    // The five slots from 0x4C return a state word RPBsb_80264194.cpp tests
    // against zero, so they carry its result.
    virtual s32 VF_0x4C();          // at 0x4C
    virtual s32 VF_0x50();          // at 0x50
    virtual s32 VF_0x54();          // at 0x54
    virtual s32 VF_0x58();          // at 0x58
    virtual s32 VF_0x5C();          // at 0x5C
    virtual void VF_0x60();         // at 0x60
    virtual void VF_0x64(f32 value); // at 0x64
    virtual void VF_0x68(f32 value); // at 0x68

    char unk2C[0x30 - 0x2C];             // at 0x2C
    s32 mUnk30;                          // at 0x30
    s32 mUnk34;                          // at 0x34
    s32 mUnk38;                          // at 0x38
    u32 mUnk3C;                          // at 0x3C
    RPSysKokeshi* mpKokeshi;             // at 0x40
    char unk44[0x48 - 0x44];             // at 0x44
    Unk8026E8ECObj* mpUnk48;             // at 0x48
    char unk4C[0x50 - 0x4C];             // at 0x4C
    Unk80260314Vt* mpUnk50;              // at 0x50
    Unk80260314Model* mpUnk54;           // at 0x54
    s32 mUnk58;                          // at 0x58
    RPBsbSoundObject* mpSound5C;         // at 0x5C
    char unk60[0x64 - 0x60];             // at 0x60
    Unk80260314UtlObj* mpUnk64;          // at 0x64
    char unk68[0x70 - 0x68];             // at 0x68
    nw4r::math::VEC3 mUnk70;             // at 0x70
    nw4r::math::MTX34 mMtx7C;            // at 0x7C
    nw4r::math::MTX34 mMtxAC;            // at 0xAC
    Vec mUnkDC;                          // at 0xDC
    nw4r::math::VEC3 mUnkE8;             // at 0xE8
    u8 mUnkF4;                           // at 0xF4
    u8 mUnkF5;                           // at 0xF5
    u8 mUnkF6;                           // at 0xF6
    u8 mUnkF7;                           // at 0xF7
    u32 mUnkF8;                          // at 0xF8
    u32 mUnkFC;                          // at 0xFC
    u32 mUnk100;                         // at 0x100
    u32 mUnk104;                         // at 0x104
    u32 mUnk108;                         // at 0x108
    u32 mUnk10C;                         // at 0x10C
    u32 mUnk110;                         // at 0x110
    s32 mUnk114;                         // at 0x114
    f32 mUnk118;                         // at 0x118
    u32 mUnk11C;                         // at 0x11C
    f32 mUnk120;                         // at 0x120
    u8 mUnk124;                          // at 0x124
    char unk125[0x128 - 0x125];          // at 0x125
    f32 mUnk128;                         // at 0x128
    char unk12C[0x144 - 0x12C];          // at 0x12C
    f32 mUnk144;                         // at 0x144
    f32 mUnk148;                         // at 0x148
    f32 mUnk14C;                         // at 0x14C
    f32 mUnk150;                         // at 0x150
    u8 mUnk154;                          // at 0x154
    char unk155[0x164 - 0x155];          // at 0x155
    nw4r::math::VEC3 mUnk164;            // at 0x164
    nw4r::math::VEC3 mUnk170;            // at 0x170
    nw4r::math::VEC3 mUnk17C;            // at 0x17C
    f32 mUnk188;                         // at 0x188
    f32 mUnk18C;                         // at 0x18C
    f32 mUnk190;                         // at 0x190
    Vec mUnk194;                         // at 0x194
    Vec mUnk1A0;                         // at 0x1A0
    f32 mUnk1AC;                         // at 0x1AC
    f32 mUnk1B0;                         // at 0x1B0
    f32 mUnk1B4;                         // at 0x1B4
    nw4r::math::VEC3 mUnk1B8;            // at 0x1B8 (position RPBsb_80264194 copies)
    nw4r::math::VEC3 mUnk1C4;            // at 0x1C4
    nw4r::math::VEC3 mUnk1D0;            // at 0x1D0
    EGG::Matrix34f mMtx1DC;              // at 0x1DC
    Vec mUnk20C;                         // at 0x20C
    f32 mUnk218;                         // at 0x218
    f32 mUnk21C;                         // at 0x21C
    f32 mUnk220;                         // at 0x220
    f32 mUnk224;                         // at 0x224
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
    EGG::Matrix34f mMtx294[3];           // at 0x294
    EGG::Matrix34f mMtx324[3];           // at 0x324
    f32 mUnk3B4;                         // at 0x3B4
    f32 mUnk3B8;                         // at 0x3B8
    f32 mUnk3BC;                         // at 0x3BC
    f32 mUnk3C0;                         // at 0x3C0
    f32 mUnk3C4;                         // at 0x3C4
    f32 mUnk3C8;                         // at 0x3C8
    nw4r::math::VEC3 mUnk3CC;            // at 0x3CC
    f32 mUnk3D8;                         // at 0x3D8
    f32 mUnk3DC;                         // at 0x3DC
    u8 mUnk3E0;                          // at 0x3E0
    u8 mUnk3E1;                          // at 0x3E1
    char unk3E2[0x3E4 - 0x3E2];          // at 0x3E2
    f32 mUnk3E4;                         // at 0x3E4
    f32 mUnk3E8;                         // at 0x3E8
    char unk3EC[0x3F0 - 0x3EC];          // at 0x3EC
    s32 mUnk3F0;                         // at 0x3F0
    s32 mUnk3F4;                         // at 0x3F4
    f32 mUnk3F8;                         // at 0x3F8
    u8 mUnk3FC;                          // at 0x3FC
    u8 mUnk3FD;                          // at 0x3FD
    u8 mUnk3FE;                          // at 0x3FE
    u8 mUnk3FF;                          // at 0x3FF
    s32 mUnk400;                         // at 0x400 (fielding slot of the player)
    s32 mUnk404;                         // at 0x404
    u8 mUnk408;                          // at 0x408
    u8 mUnk409;                          // at 0x409
    char unk40A[0x40C - 0x40A];          // at 0x40A
    s32 mUnk40C;                         // at 0x40C
    u32 mUnk410;                         // at 0x410
    char unk414[0x434 - 0x414];          // at 0x414
    char unk434[0x454 - 0x434];          // at 0x434
    char unk454[0x474 - 0x454];          // at 0x454
    u8 mUnk474;                          // at 0x474
    u8 mUnk475;                          // at 0x475
    char unk476[0x478 - 0x476];          // at 0x476
    f32 mUnk478;                         // at 0x478
    char unk47C[0x484 - 0x47C];          // at 0x47C
    u8 mUnk484;                          // at 0x484
    u8 mUnk485;                          // at 0x485
    char unk486[0x488 - 0x486];          // at 0x486
    f32 mUnk488;                         // at 0x488
    f32 mUnk48C;                         // at 0x48C
    RPSysEffect* mpUnk490;               // at 0x490
    f32 mUnk494;                         // at 0x494
};

//! @}

#endif
