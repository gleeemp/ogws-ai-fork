#ifndef RP_SPORTS_COMMON_UNK_80206B6C_H
#define RP_SPORTS_COMMON_UNK_80206B6C_H
#include <Pack/types_pack.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Layout and animation object held by the layout replay functions
 * @details The layout is drawn by fn_80206B3C and calculated by fn_80206B54
 * while the flag at 0x8 is set; fn_80206BEC creates both from an archive.
 * TODO(fork): placeholder name; the class is not named in the binary.
 */
struct Unk80206B6C {
    RPSysLayout* mpLayout;    // at 0x0
    RPSysLytAnmObj* mpAnmObj;  // at 0x4
    u8 mUnk08;                // at 0x8
};

//! @}

#endif
