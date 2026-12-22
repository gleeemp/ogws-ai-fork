#ifndef RP_SPORTS_BSB_MOTION_H
#define RP_SPORTS_BSB_MOTION_H
#include <Pack/types_pack.h>

// Forward declarations
struct Unk80259C14;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Object holding a controller channel and related state (0x10 bytes)
 *
 * The table is lbl_803C5AB0, whose only slot is the destructor fn_80260110;
 * fn_80260150 is the constructor. The pointer at 0x8 is the controller sample
 * recorder of RPBsbCharacter (Unk80259C14) the unit updates at 0x80260084.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class MotionObj {
public:
    virtual ~MotionObj(); // at 0x8

    s32 mChannel;         // at 0x4
    Unk80259C14* mpUnk08; // at 0x8
    s32 mUnk0C;           // at 0xC
};

//! @}

#endif
