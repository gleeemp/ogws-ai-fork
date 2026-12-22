#ifndef RP_GOL_MAP_OBJ_TREE_H
#define RP_GOL_MAP_OBJ_TREE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

#include <nw4r/math.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief One entry of the field manager's tree array
 *
 * fabricated: the class is unnamed in the binary (every symbol of its unit is an
 * fn_/lbl_ placeholder), so it is named after the unit that handles it. Evidence
 * for the layout: the field manager walks 0x54-byte entries (RPGolFieldManager),
 * the constructor at 0x80296E54 runs RP_DEBUG_STUB_1's constructor and stores
 * vtable lbl_803C78F8, the collision functions use 0x4..0x14 as radii and 0x3C
 * as the scale that multiplies them, 0x18 selects between two collision shapes,
 * 0x1C..0x2C hold map objects (fn_802902CC gets 0x24 as an RPGolMapObjBase and
 * fn_80296238 returns the position pointer at 0x1C's +0x4C), and 0x30 is the
 * position the collision code passes to the vector functions.
 */
class RPGolMapObjTree : public RPGolStubHead {
public:
    RPGolMapObjTree();
    virtual ~RPGolMapObjTree() {} // at 0x8

    f32 mUnk04;               // at 0x4
    f32 mUnk08;               // at 0x8
    f32 mUnk0C;               // at 0xC
    f32 mUnk10;               // at 0x10
    f32 mUnk14;               // at 0x14
    s32 mUnk18;               // at 0x18
    RPGolMapObjBase* mpUnk1C; // at 0x1C
    RPGolMapObjBase* mpUnk20; // at 0x20
    RPGolMapObjBase* mpUnk24; // at 0x24
    RPGolMapObjBase* mpUnk28; // at 0x28
    RPGolMapObjBase* mpUnk2C; // at 0x2C
    nw4r::math::VEC3 mPos;     // at 0x30
    nw4r::math::VEC3 mUnk3C;   // at 0x3C
    u8 mUnk48;                // at 0x48
    char unk49[0x4C - 0x49];   // at 0x49
    f32 mUnk4C;               // at 0x4C
    f32 mUnk50;               // at 0x50
};

//! @}

#endif
