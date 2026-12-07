#ifndef RP_AUDIO_TNS_SND_OBJECT_H
#define RP_AUDIO_TNS_SND_OBJECT_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelRecord.h>

#include <egg/gfxe.h>

#include <nw4r/math.h>

//! @addtogroup rp_audio
//! @{

// Forward declarations
class RPTnsSndPosSource; // fabricated: see below

/**
 * @brief Tennis scene sound object (fabricated name)
 *
 * @details The real class name is not in symbols.txt (its methods are the
 * fn_8021C9D4..fn_8021DB78 group in TRPSndObject4.cpp). The layout below is
 * proven by the offsets those methods use: pointer members at 0x8..0x14,
 * model holder at 0x1C, model records at 0x24/0x28, manager index at 0x40,
 * four mirrored position vectors at 0x44, state at 0xBC and flags at 0xC0.
 * The class name is invented and marked fabricated; member names are by
 * offset where no use proves a meaning.
 */
class RPTnsSndObject {
public:
    char unk0[0x8]; // at 0x0
    void* mpUnk08;  // at 0x8
    RPTnsSndPosSource* mpUnk0C; // at 0xC
    void* mpUnk10;             // at 0x10
    void* mpUnk14;             // at 0x14
    EGG::ShadowTexture* mpShadowTexture; // at 0x18
    void* mpUnk1C; // at 0x1C
    char unk20[0x24 - 0x20]; // at 0x20
    RPGrpModelRecord* mpRecord1; // at 0x24
    RPGrpModelRecord* mpRecord2; // at 0x28
    char unk2C[0x3C - 0x2C]; // at 0x2C
    u32 mUnk3C; // at 0x3C
    u32 mUnk40; // at 0x40
    nw4r::math::VEC3 mVecs[4]; // at 0x44
    char unk74[0x80 - 0x74]; // at 0x74
    u32 mUnk80; // at 0x80
    char unk84[0xBC - 0x84]; // at 0x84
    u32 mUnkBC; // at 0xBC
    u32 mFlagsC0; // at 0xC0
    u32* mpUnkC4; // at 0xC4
    void* mpPairs[14]; // at 0xC8
};

/**
 * @brief Position source object held at RPTnsSndObject+0xC (fabricated)
 *
 * @details Five position vectors start at 0x8 (stride 0xC); the mirror
 * methods in TRPSndObject4.cpp read elements 0, 2, 3 and 4, and the
 * fn_8021CB48/fn_8021CB54 accessors return elements 1 and 0.
 */
struct RPTnsSndPosSource {
    char unk0[0x8]; // at 0x0
    nw4r::math::VEC3 mVecs[5]; // at 0x8
};

/**
 * @brief Per-object info array reached through the sound manager (fabricated)
 */
struct RPTnsSndInfoArray {
    char unk0[0x14]; // at 0x0
    u32 mUnk14;      // at 0x14
    u32 mFlags[1];   // at 0x18
};

/**
 * @brief Manager subobject holding the info array pointer (fabricated)
 */
struct RPTnsSndInfoHolder {
    char unk0[0x1A0]; // at 0x0
    RPTnsSndInfoArray* mpInfo; // at 0x1A0
};

/**
 * @brief Sound manager reached through lbl_804BF768 (fabricated)
 */
struct RPTnsSndMgr {
    char unk0[0x18]; // at 0x0
    u32* mpTable;    // at 0x18
    char unk1C[0x24 - 0x1C]; // at 0x1C
    RPTnsSndInfoHolder* mpInfoHolder; // at 0x24
};

/**
 * @brief Object behind RPTnsSndObject+0x1C, holding a model (fabricated)
 */
struct RPTnsSndModelHolder {
    char unk0[0x4]; // at 0x0
    RPGrpModel* mpModel; // at 0x4
};

/**
 * @brief Object returned for RPTnsSndObject+0x14 (fabricated)
 */
struct RPTnsSndUnkObj {
    char unk0[0x1EC]; // at 0x0
    void* mpUnk1EC;   // at 0x1EC
};

//! @}

#endif
