#ifndef RP_SPORTS_UTLFRAMEARRAY_H
#define RP_SPORTS_UTLFRAMEARRAY_H
#include <Pack/types_pack.h>

//! 16-byte entry shared by several helpers: one packed transform
struct UnkFrameEntry {
    u16 m0;  // at 0x0: id, 0xFFFF when empty
    u8 m2;   // at 0x2: quaternion x * 64
    u8 m3;   // at 0x3: quaternion y * 64
    u8 m4;   // at 0x4: quaternion z * 64
    u8 m5;   // at 0x5: quaternion w * 64
    u16 m6;  // at 0x6: position x * 64
    u16 m8;  // at 0x8: position y * 64
    u16 mA;  // at 0xA: position z * 64
    u32 mC;  // at 0xC: per-entry payload
};

//! Inner object with an array and a vtable pointer at offset 8
struct UnkInnerBase {
    void* m0; // at 0x0
    void* m4; // at 0x4
};

class UnkInnerObj : public UnkInnerBase {
public:
    virtual void v0();
    virtual void v1(void* pSrc, void* pDst);
};

//! Array of entry blocks, with its vtable at 0x8 (lbl_803C1AE8)
struct UnkArray {
    u16 mCount;              // at 0x0: number of blocks
    UnkFrameEntry** mpData;  // at 0x4: block pointer array
    void* mpVTable;          // at 0x8
    s32 mEntryCount;         // at 0xC: entries per block
};

//! Function-pointer table
struct UnkTable {
    void (*e0)();
    void (*e4)();
    void (*e8)();
    void (*eC)();
};

//! Outer object pointing at a function table from 0x8
struct UnkVirtualHolder {
    u8 pad[0x8];
    UnkTable* mpTable; // at 0x8
};

//! Virtual interface whose vtable pointer sits at offset 8
struct UnkOuterVirtBase {
    u8 pad[0x8];
};

struct UnkOuterVirt : UnkOuterVirtBase {
    virtual void e0();
    virtual void e4();
};

#endif
