#ifndef RP_SPORTS_BSB_8026E8D4_H
#define RP_SPORTS_BSB_8026E8D4_H
#include <Pack/types_pack.h>

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Polymorphic object whose only virtual is the destructor (0x18 bytes)
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk8026EC9C {
public:
    Unk8026EC9C();
    virtual ~Unk8026EC9C(); // at 0x8

    void* unk4; // at 0x4
    s32 unk8;   // at 0x8
    f32 unkC;   // at 0xC
    f32 unk10;  // at 0x10
    f32 unk14;  // at 0x14
};

//! @}

#endif
