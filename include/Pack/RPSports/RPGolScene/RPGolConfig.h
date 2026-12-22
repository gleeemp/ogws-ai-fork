#ifndef RP_GOL_CONFIG_H
#define RP_GOL_CONFIG_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGol_802AD660.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Golf configuration
 *
 * Every member sits at the offset its unit reads; the singleton pointer is
 * lbl_804BF8C4. Its deleting destructor has two null checks before it reaches
 * RP_DEBUG_STUB_1, so an intermediate class with an inline destructor sits
 * between them: RPGolStubHead is that class (RPGol_802AD660.h), reused rather
 * than declared again. fabricated: the class is unnamed in the binary, so it
 * keeps the name its unit gave it.
 */
class RPGolConfig : public RPGolStubHead {
public:
    RPGolConfig();
    virtual ~RPGolConfig(); // at 0x8

    s32 field_04[9][4];     // at 0x4
    s32 field_94;          // at 0x94
    s32 field_98;          // at 0x98
    u8 field_9C;           // at 0x9C
    u8 field_9D;           // at 0x9D
    char unk9E[0xA0 - 0x9E]; // at 0x9E
    s32 field_A0;          // at 0xA0
    s32 field_A4;          // at 0xA4
    s32 field_A8;          // at 0xA8
    s32 field_AC;          // at 0xAC
    s32 field_B0;          // at 0xB0
    s32 field_B4;          // at 0xB4
    s32 field_B8;          // at 0xB8
    s32 field_BC;          // at 0xBC
    s32 field_C0;          // at 0xC0
    s32 field_C4[0x10];    // at 0xC4
    s32 field_104[0x10];   // at 0x104
    s32 field_144[16][32]; // at 0x144
    s32 field_944[16][32]; // at 0x944
    s32 field_1144;        // at 0x1144
    s32 field_1148[11];    // at 0x1148
    s32 field_1174[11][32]; // at 0x1174
    s32 field_16F4[11][32]; // at 0x16F4
};

//! @}

#endif
