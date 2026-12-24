#ifndef RP_GOL_FIELD_MANAGER_H
#define RP_GOL_FIELD_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/RPSports/RPGolScene/RPGolWindStubObj.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjMato.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjMatoPin.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjPin.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjTee.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjTree.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjTreeWater.h>
#include <Pack/RPUtility/RPUtlDohGraphSun.h>

#include <nw4r/math.h>

#include <revolution/MTX/mtx.h>

// Forward declarations
class RPGrpShadowTexture;
class RPSysEffect;

//! Map object kept at field manager +0x2C (set up by fn_802B5638)
//! fabricated: name, the class adds nothing but its destructor
class RPGolFieldModel2C : public RPGolMapObjBase {
public:
    virtual ~RPGolFieldModel2C() {} // at 0x8
};

//! Map object kept at field manager +0x38 (set up by fn_802B56B8)
//! fabricated: name, the class adds nothing but its destructor
class RPGolFieldModel38 : public RPGolMapObjBase {
public:
    virtual ~RPGolFieldModel38() {} // at 0x8
};

//! Pair of map objects at field manager +0x54 (0xA4 bytes), the second one at +0x50.
//! fn_802B7458, called on it through fn_802B7670, reads the first one's position,
//! rebuilds the second one's matrix and position and sets the flag at +0xA0.
class RPGolFieldPair : public RPGolMapObjBase {
public:
    virtual ~RPGolFieldPair() {} // at 0x8

    RPGolMapObjBase mUnk50; // at 0x50
    u8 mUnkA0;              // at 0xA0 (whether an entry was accepted)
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

//! Object reached through lbl_804BF8D0 + 0x334
struct RPGolField8D0Ref {
    char unk00[0x14];
    u32 mUnk14;              // at 0x14
    char unk18[0x3C - 0x18];
    f32 mUnk3C;              // at 0x3C
    nw4r::math::VEC2 mUnk40; // at 0x40 (read by fn_802926EC's projection)
    char unk48[0x54 - 0x48];
    //! Translation of the field's basis, as a vector and as its three floats
    union {
        nw4r::math::_VEC3 mPos; // at 0x54
        struct {
            f32 mUnk54;        // at 0x54 (translation x)
            f32 mUnk58;        // at 0x58 (translation y; fn_802B8568 subtracts it)
            f32 mUnk5C;        // at 0x5C (translation z)
        };
    };
    char unk60[0x6C - 0x60];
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
class RPGolFieldManager : public RPGolStubHead {
public:
    RPGolFieldManager();
    virtual ~RPGolFieldManager() {} // at 0x8

    RPGrpShadowTexture* mpShadows[3]; // at 0x4
    s32 mUnk10;                       // at 0x10
    char unk14[0x18 - 0x14];
    void* mpUnk18;                    // at 0x18
    s32 mUnk1C;                       // at 0x1C
    RPGolMapObjTree* mpTrees;         // at 0x20
    s32 mUnk24;                       // at 0x24
    RPGolMapObjTreeWater* mpWaterTrees;// at 0x28
    RPGolFieldModel2C* mpUnk2C;       // at 0x2C
    s32 mUnk30;                       // at 0x30
    RPGolMapObjMato* mpMatos;         // at 0x34
    RPGolFieldModel38* mpUnk38;       // at 0x38
    s32 mUnk3C;                       // at 0x3C
    RPGolMapObjPin* mpPins;           // at 0x40
    RPGolMapObjPin* mpSelectedPin;    // at 0x44
    s32 mUnk48;                       // at 0x48
    RPGolMapObjTee* mpTees;           // at 0x4C
    RPGolMapObjTee* mpSelectedTee;    // at 0x50
    RPGolFieldPair* mpUnk54;          // at 0x54
    RPUtlDohGraphSun* mpSun;          // at 0x58
    nw4r::math::VEC3 mUnk5C;          // at 0x5C
    RPGolWindStubObj* mpUnk68;        // at 0x68
    u8 mUnk6C;                        // at 0x6C
    char unk6D[0x70 - 0x6D];
    RPGolMapObjBase* mpUnk70;         // at 0x70
    RPGolMapObjBase* mpUnk74;         // at 0x74
    RPGolMapObjBase* mpUnk78;         // at 0x78
    bool mUnk7C;   // at 0x7C
    char unk7D[0x80 - 0x7D];
    f32 mUnk80;                    // at 0x80
    RPGolMapObjMatoPin* mpMatoPins;   // at 0x84
    u8 mUnk88;                     // at 0x88
    u8 mUnk89;                     // at 0x89
    char unk8A[0x8C - 0x8A];
    RPSysEffect* mpEffects[6]; // at 0x8C
    u8 mUnkA4;                 // at 0xA4
    char unkA5[0xA8 - 0xA5];
};

#endif
