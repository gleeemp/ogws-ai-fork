#include <types.h>

// Extern Functions
extern "C" void* __nw__FUl(u32 size);

/**
 * @brief Object referenced by the fields at 0x64 and 0x68
 */
struct UnkPtrlF7320 {
    u8 pad_00[0x8];   // at 0x0
    u8 mUnk08;        // at 0x8
};

/**
 * @brief Object created by fn_802F7320
 */
struct UnkF7320 {
    s32 mUnk00;             // at 0x0
    u16 mUnk04;             // at 0x4
    u8 pad_06[0x2];         // at 0x6
    u16 mUnk08;             // at 0x8
    u8 pad_0A[0x2];         // at 0xA
    UnkPtrlF7320* mUnk0C;   // at 0xC
};

/**
 * @brief Object operated on by this unit
 */
struct UnkF71B0 {
    u8 pad_00[0x40];        // at 0x0
    UnkF7320* mUnk40;       // at 0x40
    u8 pad_44[0x20];        // at 0x44
    UnkPtrlF7320* mUnk64;   // at 0x64
    u8 mUnk68;              // at 0x68
};

/**
 * @brief Creates the object held at 0x40 and fills it from the fields at 0x64
 *
 * @param pObj Object
 */
extern "C" void fn_802F7320(UnkF71B0* pObj) {
    UnkF7320* p = (UnkF7320*)__nw__FUl(0x10);

    p->mUnk00 = 2;
    p->mUnk04 = pObj->mUnk64->mUnk08;
    p->mUnk08 = pObj->mUnk68;
    p->mUnk0C = pObj->mUnk64;
    pObj->mUnk40 = p;
}
