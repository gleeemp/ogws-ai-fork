#ifndef RP_UTILITY_DEBUG_STUB_1_OBJ_H
#define RP_UTILITY_DEBUG_STUB_1_OBJ_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

//! @addtogroup rp_utility
//! @{

/******************************************************************************
 *
 * RPUtlDebugStub1Obj
 *
 ******************************************************************************/

/**
 * @brief Debug stub the RP utility library keeps in its two lists (0x10 bytes)
 *
 * Evidence: RPUtlDebugStub1.cpp defines its constructor (which runs
 * RP_DEBUG_STUB_1's, stores the vtable at 0x803C18A0 and clears both links and
 * the flags) and its destructor, the deleting destructor that vtable carries at
 * 0x8; RPUtlDebugStub1.cpp's list functions walk the two links, the first of
 * which marks the stub in its flags at 0xC, and RPUtlDebugStub2.cpp walks the
 * same lists and calls the slots from 0xC to 0x24.
 *
 * The destructor and the empty slots are inline: classes derived from this one
 * call RP_DEBUG_STUB_1's destructor directly.
 *
 * TODO(fork): placeholder name, taken from the vtable label the object stores:
 * no string or symbol carries its name, and the unit calls it Unk801C29B4. The
 * seven slots are placeholders too: each one is empty in retail, so nothing but
 * their call sites in RPUtlDebugStub2.cpp says what they were called.
 */
class Unk803C18A0 : public RP_DEBUG_STUB_1 {
public:
    Unk803C18A0();
    virtual ~Unk803C18A0() {} // at 0x8

    virtual void unk0C() {} // at 0xC
    virtual void unk10() {} // at 0x10
    virtual void unk14() {} // at 0x14
    virtual void unk18() {} // at 0x18
    virtual void unk1C() {} // at 0x1C
    virtual void unk20() {} // at 0x20
    virtual void unk24() {} // at 0x24

    Unk803C18A0* mpNext;    // at 0x4
    Unk803C18A0* mpNextUnk; // at 0x8
    u16 mFlags;             // at 0xC
};

//! @}

#endif
