// Behaviour-equivalent tier: manager constructor. It installs the class vtable at 0xE4, records
// the entry count at 0xE8, zeroes the six floats at 0xF0..0x104, allocates a flat array of
// `count` entries (0x3C bytes each, an array header at the start) with __construct_new_array
// over a trivial constructor, and then NULLs the first word of every entry.
#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Data defined in the unit
extern "C" u32 lbl_803C1820[10];

// Functions defined in other units
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

/**
 * @brief Entry of the table of this unit
 */
struct Unk801C0D90_Entry {
    void* mpObj;             // at 0x00
    nw4r::math::VEC3 mVec04; // at 0x04
    nw4r::math::VEC3 mVec10; // at 0x10
    nw4r::math::VEC3 mVec1C; // at 0x1C
    nw4r::math::VEC3 mVec28; // at 0x28
    f32 unk34;               // at 0x34
    f32 unk38;               // at 0x38
};

/**
 * @brief Entry constructor (trivial)
 */
extern "C" void fn_801C13D8() {}

/**
 * @brief Manager of the tracked objects of this unit
 */
struct Unk801C0D90 {
    u8 pad_0x00[0xE4];            // at 0x00
    void** mpVtbl;                // at 0xE4
    u8 mCount;                    // at 0xE8
    u8 pad_0xE9[0x3];             // at 0xE9
    Unk801C0D90_Entry* mpEntries; // at 0xEC
    f32 unkF0;                    // at 0xF0
    f32 unkF4;                    // at 0xF4
    f32 unkF8;                    // at 0xF8
    f32 unkFC;                    // at 0xFC
    f32 unk100;                   // at 0x100
    f32 unk104;                   // at 0x104
    u8 unk108;                    // at 0x108
};

/**
 * @brief Creates the table of the specified manager
 *
 * @param pMgr Manager
 * @param count Number of entries
 * @return The manager
 */
extern "C" Unk801C0D90* fn_801C1314(Unk801C0D90* pMgr, int count) {
    pMgr->mpVtbl = (void**)lbl_803C1820;
    pMgr->mCount = count;
    pMgr->mpEntries = NULL;
    pMgr->unk104 = 0.0f;
    pMgr->unk100 = 0.0f;
    pMgr->unkFC = 0.0f;
    pMgr->unkF8 = 0.0f;
    pMgr->unkF4 = 0.0f;
    pMgr->unkF0 = 0.0f;

    pMgr->mpEntries = (Unk801C0D90_Entry*)__construct_new_array(
        ::operator new[](count * sizeof(Unk801C0D90_Entry) + 0x10),
        (void*)fn_801C13D8, NULL, sizeof(Unk801C0D90_Entry), count);

    for (int i = 0; i < pMgr->mCount; i++) {
        pMgr->mpEntries[i].mpObj = NULL;
    }

    return pMgr;
}
