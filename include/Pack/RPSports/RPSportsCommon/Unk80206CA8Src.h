#ifndef RP_SPORTS_COMMON_UNK_80206CA8_SRC_H
#define RP_SPORTS_COMMON_UNK_80206CA8_SRC_H
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Owner of one key-frame group of the table at lbl_804A54FC
 * @details 0xBC bytes: two head words that identify the group, then the five
 * key frames it holds. fn_80206E1C searches lbl_804A54FC for the group whose
 * head matches the key it was given, and fn_80206CA8 builds one entry of such
 * a group. TODO(fork): placeholder name; the class is not named in the binary.
 */
struct Unk80206CA8Src {
    s32 field_0x0;          // at 0x0
    s32 field_0x4;          // at 0x4
    Unk80206A70 entries[5]; // at 0x8
};

//! @}

#endif
