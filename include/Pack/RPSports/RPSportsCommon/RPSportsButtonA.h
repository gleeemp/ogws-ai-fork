#ifndef RP_SPORTS_BUTTON_A_H
#define RP_SPORTS_BUTTON_A_H
#include <Pack/types_pack.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Layout button, as seen by the units that create and drive one
 * @details fn_801D0044 (RPSportsButtonA.cpp) creates its layout and animation
 * objects, fn_801CFD64 attaches a pane to it, fn_801CFFE8 releases them and
 * fn_801CFE90 draws it while unk20 is set. unk21 is the flag the button copies
 * onto its pane's visible bit.
 * TODO(fork): placeholder name; fn_801FFCAC allocates 0x24 bytes for it while
 * this layout is 0x30, so one of the two is still short of evidence.
 */
struct UnkButtonA {
    void* unk00;    // at 0x0
    void* unk04;    // at 0x4
    void* unk08;    // at 0x8
    s32 unk0C;      // at 0xC
    u32 unk10;      // at 0x10
    void* unk14;    // at 0x14
    void* unk18;    // at 0x18
    void* unk1C;    // at 0x1C
    u8 unk20;       // at 0x20
    u8 unk21;       // at 0x21
    u8 pad_22[0x6]; // at 0x22
    u32 unk28;      // at 0x28
    void* unk2C;    // at 0x2C
};

//! @}

#endif
