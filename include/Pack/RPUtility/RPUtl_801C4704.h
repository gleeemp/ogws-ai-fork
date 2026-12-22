#ifndef RP_UTILITY_801C4704_H
#define RP_UTILITY_801C4704_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>

//! @addtogroup rp_utility
//! @{

// Forward declarations
class RPSysLytAnmObj;

/**
 * @brief Unnamed base level between Unk803C19E0 and IRPSysHostIOSocket
 *
 * The deleting destructor at 0x801C47CC tests `this` twice before it destroys
 * the IRPSysHostIOSocket base, and MWCC only emits the second test when a base
 * with an inlined destructor sits between the class and IRPSysHostIOSocket
 * (the same shape bowling.h records for NpcContextBase). The binary has no
 * symbol or vtable for it, so the name is a placeholder.
 *
 * // fabricated
 */
class Unk803C19E0Base : public IRPSysHostIOSocket {
public:
    virtual ~Unk803C19E0Base() {} // at 0x8
};

/**
 * @brief Host I/O socket whose vtable is __vt__11Unk803C19E0 (4 bytes)
 *
 * Evidence: its constructor runs IRPSysHostIOSocket's and stores the vtable,
 * the deleting destructor is the one the vtable carries at 0x8, and
 * RPBow_80313028 allocates 4 bytes for it before calling the constructor with
 * three ignored arguments. The slot at 0x14 returns 0, and fn_801C478C is
 * called on the same object.
 *
 * TODO(fork): placeholder name, taken from the vtable label: no string or
 * symbol carries the class's name. The 0x14 slot is a placeholder too.
 */
class Unk803C19E0 : public Unk803C19E0Base {
public:
    Unk803C19E0();
    virtual ~Unk803C19E0(); // at 0x8

    virtual u32 unk14(); // at 0x14
};

/**
 * @brief Layout object whose animation fn_801C4704 restarts
 *
 * Evidence: RPUtlLytBase.cpp keeps one at 0xB0 and calls fn_801C4704 on it,
 * and the object at 0x10 is used as an RPSysLytAnmObj: the flag byte at 0x5,
 * the enable halfword at 0x6, the start frame at 0x8 and the frame at 0x14 are
 * its RPSysFrameCtrl, so the three stores are RPSysLytAnmObj::restart().
 *
 * TODO(fork): placeholder name and only the members this unit touches; the
 * class is not named in the binary.
 */
class Unk801C4704 : public IRPSysHostIOSocket {
public:
    char unk04[0x8 - 0x4];    // at 0x4
    u32 mUnk08;              // at 0x8
    char unk0C[0x10 - 0xC];   // at 0xC
    RPSysLytAnmObj* mpAnmObj; // at 0x10
};

//! @}

#endif
