#ifndef RP_SPORTS_80213E14_H
#define RP_SPORTS_80213E14_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>

// Forward declarations
class RPSysNWC24Manager;

//! @addtogroup rp_sports
//! @{

/**
 * @brief One 0x10-byte entry of the socket's ring
 */
struct Unk80213E14Entry {
    s16 mUnk00; // at 0x0
    s16 mUnk02; // at 0x2
    s32 mUnk04; // at 0x4
    s32 mUnk08; // at 0x8
    s32 mUnk0C; // at 0xC
};

/**
 * @brief The socket's ring of entries, seen from its count
 * @details This is the tail of Unk80213E14Socket starting at its mCount, which
 * is the second argument of fn_80213E14 and fn_802131C8: the count at 0x0, a
 * work value at 0x4 and the entries from 0x8, 0x10 bytes each. The socket keeps
 * the same fields under its own names, so the two descriptions must agree.
 * TODO(fork): placeholder name and member names; no symbol in the binary names
 * the type.
 */
struct Unk80213E14List {
    s32 mCount;                      // at 0x0
    s32 mUnk04;                      // at 0x4
    Unk80213E14Entry mEntries[0x40]; // at 0x8

    // fabricated: the append fn_80213E14 and fn_80211B60 both open-code
    void append(s16 unk00, s16 unk02, s32 unk04, s32 unk08, s32 unk0C) {
        mEntries[mCount].mUnk00 = unk00;
        mEntries[mCount].mUnk02 = unk02;
        mEntries[mCount].mUnk04 = unk04;
        mEntries[mCount].mUnk08 = unk08;
        mEntries[mCount].mUnk0C = unk0C;
        mCount++;
    }
};

/**
 * @brief Host I/O socket created by this unit (placeholder name)
 * @details 0x418 bytes, vtable lbl_803C3718. fn_8021442C creates it, fn_802143E8
 * deletes it, fn_80214320 attaches its WiiConnect24 manager, and fn_80214390 is
 * its deleting destructor.
 */
class Unk80213E14Socket : public IRPSysHostIOSocket {
public:
    Unk80213E14Socket() {
        mpNwc24Mgr = NULL;
    }
    virtual ~Unk80213E14Socket(); // at 0x8

    RPSysNWC24Manager* mpNwc24Mgr; // at 0x4
    void* mpUnk08;                // at 0x8
    u8 mUnk0C;                    // at 0xC
    s32 mCount;                   // at 0x10
    s32 mUnk14;                   // at 0x14
    Unk80213E14Entry mEntries[0x40]; // at 0x18
};

//! @}

#endif
