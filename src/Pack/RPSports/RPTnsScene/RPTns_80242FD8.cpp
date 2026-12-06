#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>

// Data left in the retail binary, not yet reproduced from source
extern const char lbl_803C4C90[]; // Virtual function table of this object
extern const char lbl_803C4CB4[]; // Virtual function table of the entries

/**
 * @brief Entry of the object operated on by this unit
 */
struct Unk803C4CB4 {
    void** ppVtbl;         // offset 0x0, size 0x4
    u8 pad_04[0x4];        // offset 0x4, size 0x4
    RPSysLayout* mpLayout; // offset 0x8, size 0x4
    u8 pad_0C[0x34];       // offset 0xC, size 0x34
    u32 mFlags;            // offset 0x40, size 0x4
    s32 mIndex;            // offset 0x44, size 0x4
    s32 field_0x48;        // offset 0x48, size 0x4
    s32 field_0x4C;        // offset 0x4C, size 0x4
    void* mpOwner;         // offset 0x50, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk803C4C90 {
    void** ppVtbl;          // offset 0x0, size 0x4
    u8 pad_04[0x4];         // offset 0x4, size 0x4
    Unk803C4CB4* mpEntry[2]; // offset 0x8, size 0x8
};

// Declarations of functions defined in other units
extern "C" void fn_802400A4(void* pObject);

// Declarations of the runtime routines this unit calls
extern "C" void* __nw__FUl(u32 size);

/**
 * @brief Draws the layout of an entry
 *
 * @param pEntry Entry
 */
extern "C" void fn_80243064(Unk803C4CB4* pEntry) {
    pEntry->mpLayout->draw();
}

/**
 * @brief Plays the dynamic animation of an entry's layout outwards
 *
 * @param pEntry Entry
 */
extern "C" void fn_8024324C(Unk803C4CB4* pEntry) {
    pEntry->mFlags = 4;
    pEntry->field_0x48 = 0;
    pEntry->field_0x4C = 0;

    pEntry->mpLayout->startDynAnmOut(0);
}

/**
 * @brief Constructor
 *
 * @param pObject Object
 */
extern "C" Unk803C4C90* fn_80242FD8(Unk803C4C90* pObject) {
    fn_802400A4(pObject);

    pObject->ppVtbl = (void**)lbl_803C4C90;

    for (s32 i = 1; i >= 0; i--) {
        Unk803C4CB4* pEntry = (Unk803C4CB4*)__nw__FUl(0x54);

        if (pEntry != NULL) {
            fn_802400A4(pEntry);

            pEntry->ppVtbl = (void**)lbl_803C4CB4;
            pEntry->mFlags = 0;
            pEntry->mpOwner = pObject;
            pEntry->mIndex = i;
        }

        pObject->mpEntry[i] = pEntry;
    }

    return pObject;
}
