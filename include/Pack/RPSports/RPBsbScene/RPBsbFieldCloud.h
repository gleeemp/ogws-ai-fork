#ifndef RP_SPORTS_BSB_FIELD_CLOUD_H
#define RP_SPORTS_BSB_FIELD_CLOUD_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <nw4r/math.h>

//! @addtogroup rp_bsb
//! @{

// Forward declarations
class RPGrpCaptureTexture;
class RPGrpModel;
class RPGrpShadowTexture;
class RPSysKokeshi;
class RPSysKokeshiIcon;
class RPUtlModelDebugObj;
class Unk801FE230Expression;
struct RPBsbFieldData2;

/**
 * @brief Base of RPBsbFieldCloud at 0x0 (vtable lbl_803C5480)
 *
 * The vtable holds eleven slots up to 0x30; only the destructor and slot 0xC
 * are declared, the two at 0x14 and 0x18 are null in the binary. Slot 0xC is
 * the field state test: RPBsbFieldScore.cpp calls it with the shared
 * RPBsbFieldData2, a position and a scale, and RPBsbAvatarAnim.cpp's
 * fn_80256E68 is its target.
 *
 * TODO(fork): placeholder names; the base is RPBsb_8026D800.cpp's local
 * Unk8026E8BC there (vtable lbl_803C6090: fn_8026E87C, fn_8026E62C,
 * fn_8026E838 and a null slot).
 */
class RPBsbFieldCloudBase {
public:
    virtual ~RPBsbFieldCloudBase(); // at 0x8

    //! Fills the shared field state from this cloud's position
    // fabricated: the slots above 0xC are never called from here, so only this
    // one carries a name; it is fn_80256E68 in RPBsbAvatarAnim.cpp.
    virtual s32 TestFieldState(RPBsbFieldData2* pState,
                               const nw4r::math::VEC3* pPos, f32 scale); // at 0xC

    void* mpUnk4; // at 0x4
};

/**
 * @brief Model-owning base of RPBsbFieldCloud at 0x8 (vtable lbl_803C1870)
 *
 * The 8 bytes here are RP_DEBUG_STUB_1's vtable pointer and the model: the
 * object is shorter than RPUtlModelDebugObj, whose flag at 0x8 would push the
 * cloud's own members to 0x14. fn_801C1908 in RPUtlModelDebug.cpp constructs
 * it (it calls __ct__15RP_DEBUG_STUB_1Fv, clears the model and stores the
 * vtable); RPUtlModelDebugObj.h describes the 0xC-byte object the cloud
 * allocates at 0x60 and 0x64.
 *
 * TODO(fork): placeholder name.
 */
class RPBsbFieldCloudModel : public RP_DEBUG_STUB_1 {
public:
    RPGrpModel* mpModel; // at 0x4
};

/**
 * @brief Baseball field cloud (vtable lbl_803C5480)
 *
 * The model of the second base sits at 0xC. The model set at 0x40 is a
 * RPSysKokeshi: fn_801C143C and fn_801C1444 in
 * RPUtlKokeshi.cpp read its right-hand (0xB0) and left-hand (0xAC) models, and
 * the 0xA4/0xA8 words this unit reads are its face and body models.
 *
 * TODO(fork): placeholder member names. The constructor's PSMTXIdentity
 * (fn_801BEB18) writes a whole 0x30-byte matrix at 0x1C, while the model and
 * sound pointers are read from the same storage at 0x40, so both views are
 * declared as one union; everything from 0xB8 to 0xF5, 0xF6 to 0x104 and
 * 0x108 to 0x154 is untouched by this unit.
 */
class RPBsbFieldCloud : public RPBsbFieldCloudBase {
public:
    RP_DEBUG_STUB_1 mUnk08;    // at 0x8
    RPGrpModel* mpModel;       // at 0xC
    f32 mUnk10; // at 0x10
    f32 mUnk14; // at 0x14
    f32 mUnk18; // at 0x18

    union {
        nw4r::math::_MTX34 mUnk1C; // at 0x1C

        struct {
            char unk1C[0x40 - 0x1C];             // at 0x1C
            RPSysKokeshi* mpKokeshi;             // at 0x40
            Unk801FE230Expression* mpExpression; // at 0x44
            char unk48[0x4C - 0x48];             // at 0x48
        } mPointers;
    };

    void* mpUnk4C;            // at 0x4C
    RPGrpShadowTexture* mpUnk50; // at 0x50
    RPGrpShadowTexture* mpUnk54; // at 0x54
    f32 mUnk58;               // at 0x58
    u8 mUnk5C;                // at 0x5C
    RPUtlModelDebugObj* mpUnk60;  // at 0x60
    RPUtlModelDebugObj* mpUnk64;  // at 0x64
    RPGrpCaptureTexture* mpUnk68; // at 0x68
    union {
        struct {
            void* mpUnk6C;          // at 0x6C
            nw4r::math::_VEC3 mUnk70; // at 0x70
        };
        // fabricated: fn_80256890 reads the same bytes as two arrays
        struct {
            u32 mUnk6C[2]; // at 0x6C
            u32 mUnk74[2]; // at 0x74
        };
    };
    RPSysKokeshiIcon* mpUnk7C[2]; // at 0x7C
    char unk84[0x88 - 0x84];   // at 0x84
    nw4r::math::MTX34 mUnk88;  // at 0x88
    char unkB8[0xF5 - 0xB8];   // at 0xB8
    u8 mUnkF5;                 // at 0xF5
    char unkF6[0x104 - 0xF6];  // at 0xF6
    u32 mUnk104;               // at 0x104
    char unk108[0x154 - 0x108]; // at 0x108
    u8 mUnk154;                // at 0x154
    char unk155[0x164 - 0x155]; // at 0x155
    f32 mUnk164[3];             // at 0x164
    char unk170[0x3FC - 0x170]; // at 0x170
    u8 mUnk3FC;                 // at 0x3FC
};

//! @}

#endif
