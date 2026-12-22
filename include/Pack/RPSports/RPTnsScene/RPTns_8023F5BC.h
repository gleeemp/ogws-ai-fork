#ifndef RP_SPORTS_TNS_8023F5BC_H
#define RP_SPORTS_TNS_8023F5BC_H
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Court dimensions of the tennis scene
 */
struct Unk804A6118 {
    f32 x;            // at 0x0
    f32 y;            // at 0x4
    f32 z;            // at 0x8
    f32 unk0C;        // at 0xC
    f32 pairs[4][2];  // at 0x10
    f32 vecs[4][3];   // at 0x30
};

//! @}

#endif
