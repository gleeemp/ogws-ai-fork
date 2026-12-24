#ifndef RP_SPORTS_TNS_80233BF4_H
#define RP_SPORTS_TNS_80233BF4_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Object the scene context holds at 0x30, as fn_80233BF4 sees it
 *
 * TODO(fork): placeholder; fn_80233BF4 passes the pointer at 0xC to
 * fn_80240074. RPTns_80232118 reads its words at 0x1C and 0x20, and
 * RPTns_802385EC passes the pointers at 0x8, 0x1C and 0x20 to fn_80240074,
 * fn_80246F80 and fn_80247450.
 *
 * fabricated: name and body; the class is unnamed in the binary.
 */
struct Unk80233BF4Sub {
    char unk00[0x8 - 0x0]; // at 0x0
    void* mpUnk08;         // at 0x8
    void* mpUnk0C;         // at 0xC
    char unk10[0x1C - 0x10]; // at 0x10
    void* mpUnk1C;         // at 0x1C
    void* mpUnk20;         // at 0x20
};

//! @}

#endif
