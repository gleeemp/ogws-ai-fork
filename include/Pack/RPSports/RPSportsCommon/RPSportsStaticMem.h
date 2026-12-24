#ifndef RP_SPORTS_COMMON_STATIC_MEM_H
#define RP_SPORTS_COMMON_STATIC_MEM_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSportsPlayerData.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Static memory manager created by fn_801E74B0 and held by lbl_804BF708
 * @details fn_801E72D0 resets the object: 0x4 is the sport, 0x8 is the state
 * and 0xC is the training game, which RPSports_801F7B80.cpp passes as
 * RPSportsPlayerData::EGame and RPGolConfig's view of the object switches
 * over as 0..2.
 */
struct Unk801E7290;

extern "C" void fn_801E72D0(Unk801E7290* pObj);

class Unk801E7290 {
public:
    Unk801E7290() { fn_801E72D0(this); }
    virtual ~Unk801E7290();

    u32 field_0x4;      // at 0x4
    u32 field_0x8;      // at 0x8
    RPSportsPlayerData::EGame mGame; // at 0xC
    u32 field_0x10;     // at 0x10
    u32 arr_0x14[0x23]; // at 0x14
    union {
        u32 field_0xA0;  // at 0xA0
        u16 arr_0xA2[2]; // at 0xA0
    };
    u16 arr_0xA4[2]; // at 0xA4
    u16 field_0xA8;  // at 0xA8
    u8 pad_0xAA[2];  // at 0xAA
    u32 field_0xAC;  // at 0xAC
    u32 field_0xB0;  // at 0xB0
    u32 arr_0xB4[3]; // at 0xB4
    u32 arr_0xC0[3]; // at 0xC0
    u8 field_0xCC;   // at 0xCC
    u8 pad_0xCD[3];  // at 0xCD
};

//! @}

#endif
