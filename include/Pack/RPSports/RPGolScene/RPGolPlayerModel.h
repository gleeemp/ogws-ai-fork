#ifndef RP_SPORTS_GOL_PLAYER_MODEL_H
#define RP_SPORTS_GOL_PLAYER_MODEL_H
#include <Pack/types_pack.h>

// Forward declarations
class RPGolMapObjBase;

//! @addtogroup rp_gol
//! @{

/**
 * @brief Mii golfer the player drives at +0x28 (0x100 bytes)
 *
 * Layout evidence: fn_802B18B4 (RPGolAvatar.cpp) builds it for a
 * `::operator new(0x100)` block, gives it the three vtables of lbl_803C80C8
 * (its own at +0x0, an RPSysKokeshi at +0x4 and a third polymorphic base at
 * +0xB8), then fills +0xBC, +0xC0 and +0xC4 with fn_80290A48, the constructor
 * of the 0x50-byte RPGolMapObjBase, and copies a 0x30-byte sound value to
 * +0xD0. Only the members the golf units reach are named.
 *
 * TODO(fork): placeholder name, and an incomplete hierarchy: the class is
 * unnamed in the binary and its bases are not declared here, so the bytes
 * before +0xBC and those from +0xC8 on stay unnamed.
 */
class RPGolPlayerModel {
public:
    char unk00[0xBC - 0x00];
    RPGolMapObjBase* mpUnkBC; // at 0xBC
    RPGolMapObjBase* mpUnkC0; // at 0xC0
    RPGolMapObjBase* mpUnkC4; // at 0xC4
    char unkC8[0xCC - 0xC8];
    f32 mUnkCC; // at 0xCC
    char unkD0[0x100 - 0xD0];
};

//! @}

#endif
