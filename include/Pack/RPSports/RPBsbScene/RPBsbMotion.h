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
 * The only virtual is the destructor. The pointer at 0x8 is the controller sample
 * recorder of RPBsbCharacter (Unk80259C14) the unit updates at 0x80260084.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class MotionObj {
public:
    MotionObj();
    virtual ~MotionObj(); // at 0x8

    s32 mChannel;         // at 0x4
    Unk80259C14* mpUnk08; // at 0x8
    s32 mUnk0C;           // at 0xC
};

//! @}

#endif
