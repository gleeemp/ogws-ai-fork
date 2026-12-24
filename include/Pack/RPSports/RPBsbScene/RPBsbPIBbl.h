#ifndef RP_SPORTS_BSB_PIBBL_H
#define RP_SPORTS_BSB_PIBBL_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>

// Forward declarations
class RPSysKokeshiIcon;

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
    f32 mUnk2C;           // at 0x2C
    s32 mState;           // at 0x30
    RPSysKokeshiIcon* mpIcon34; // at 0x34
    RPSysKokeshiIcon* mpIcon38; // at 0x38
};

//! @}

#endif
