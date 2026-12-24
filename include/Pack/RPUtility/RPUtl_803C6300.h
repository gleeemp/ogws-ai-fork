#ifndef RP_UTILITY_803C6300_H
#define RP_UTILITY_803C6300_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Base of the layout screens that a game object drives
 *
 * The baseball guide screens and the boxing HUD screens grow from it. All of it
 * is inline: a unit that builds a screen emits the table and the three
 * functions, and the linker keeps the first copy.
 *
 * TODO(fork): placeholder name, taken from its vtable; no symbol names the
 * class.
 */
class Unk803C6300 : public RP_DEBUG_STUB_1 {
public:
    virtual ~Unk803C6300() {} // at 0x8

    virtual void unk0C() = 0; // at 0xC
    virtual void unk10() {}   // at 0x10

    //! Loads the layout of a screen that is given its name
    virtual void VF_0x14(const char*) {} // at 0x14

    virtual void unk18() = 0; // at 0x18
    virtual void unk1C() = 0; // at 0x1C
    virtual void unk20() = 0; // at 0x20
    virtual void unk24() = 0; // at 0x24
};

//! @}

#endif
