#ifndef RP_SPORTS_LYT_RIMOCON_ENTRY_H
#define RP_SPORTS_LYT_RIMOCON_ENTRY_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

/**
 * @brief Rimocon (Wii Remote) entry of the Cow Racing / physical menu screens
 * @details Fields whose purpose is not yet known are named by offset.
 */
class RPSysLytRimoconEntry {
public:
    void* mpVTable;                  // at 0x0
    u8 mUnk04[0x8 - 0x4];            // at 0x4
    u8 mUnk08;                       // at 0x8
    u8 mUnk09[0xC - 0x9];            // at 0x9
    //! Animation selected for each button panel, 3 = none
    s32 mUnk0C[6];                   // at 0xC
    //! Button animation the screen has applied
    s32 mUnk24[4];                   // at 0x24
    //! Button animation the screen asks for
    s32 mUnk34[4];                   // at 0x34
    RPSysLayout* mpLayout;           // at 0x44
    RPSysLytAnmObj* mpAnmObjs[49];   // at 0x48
};

#endif
