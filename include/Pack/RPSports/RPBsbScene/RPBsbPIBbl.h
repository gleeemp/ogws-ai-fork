#ifndef RP_SPORTS_BSB_PIBBL_H
#define RP_SPORTS_BSB_PIBBL_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Layout wrapper driven by this unit (vtable lbl_803C75F8, 0x34 bytes)
 *
 * It extends the layout wrapper RPUtlLyt.cpp implements (Unk803C19A8 is its
 * view: constructor fn_801C46AC, layout at 0x18) and adds the members from
 * 0x2C that this unit's state machine reads and writes.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbPIBblLyt : public Unk803C19A8 {
public:
    virtual ~RPBsbPIBblLyt(); // at 0x8
    //! RPUtlLyt's entry and pane arrays (RPUtlLyt.cpp), not used here
    u8 unk1C[0x2C - 0x1C]; // at 0x1C
    f32 mUnk2C;           // at 0x2C
    s32 mState;           // at 0x30
    s32 mUnk34;           // at 0x34
    u8 mUnk38;            // at 0x38
    u8 mUnk39;            // at 0x39
};

//! @}

#endif
