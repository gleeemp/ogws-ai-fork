#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

// Data left in the retail binary, not yet reproduced from source
extern const char lbl_803C4C90[]; // Virtual function table of this object
extern const char lbl_803C4CB4[]; // Virtual function table of the entries

struct Unk803C4C90;

/**
 * @brief Entry of the object operated on by this unit
 */
struct Unk803C4CB4 {
    void** ppVtbl;                    // offset 0x0, size 0x4
    u8 pad_04[0x4];                   // offset 0x4, size 0x4
    RPSysLayout* mpLayout;            // offset 0x8, size 0x4
    RPSysLytAnmObj* mpAnmObj[6];      // offset 0xC, size 0x18
    nw4r::lyt::Pane* mpPane[7];        // offset 0x24, size 0x1C
    u32 mFlags;                       // offset 0x40, size 0x4
    s32 mIndex;                       // offset 0x44, size 0x4
    s32 mAnmIndex;                    // offset 0x48, size 0x4
    s32 field_0x4C;                   // offset 0x4C, size 0x4
    Unk803C4C90* mpOwner;             // offset 0x50, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk803C4C90 {
    void** ppVtbl;           // offset 0x0, size 0x4
    u8 pad_04[0x4];          // offset 0x4, size 0x4
    Unk803C4CB4* mpEntry[2]; // offset 0x8, size 0x8
    s32 field_0x10;          // offset 0x10, size 0x4
};

// Declarations of functions defined in other units
extern "C" void fn_802400A4(void* pObject);

/**
 * @brief Plays the dynamic animation of an entry's layout outwards
 *
 * @param pEntry Entry
 */
extern "C" void fn_8024324C(Unk803C4CB4* pEntry) {
    pEntry->mFlags = 4;
    pEntry->mAnmIndex = 0;
    pEntry->field_0x4C = 0;

    pEntry->mpLayout->startDynAnmOut(0);
}

/**
 * @brief Constructor
 *
 * @param pObject Object
 */
// TODO(fork): 0%: first body, not yet measured
extern "C" void fn_8024306C(Unk803C4CB4* pEntry) {
    u32 flags = pEntry->mFlags;

    if (flags & 1) {
        if (!(flags & 2)) {
            pEntry->mFlags = (flags | 2) & ~4;
            pEntry->mpLayout->startDynAnmIn(0);
        } else if (pEntry->mpLayout->isFinishedDynAnmIn()) {
            pEntry->mFlags |= 4;
        } else {
            pEntry->mFlags &= ~4;
        }
    } else if (flags & 2) {
        pEntry->mFlags = flags & ~6;
        pEntry->mpLayout->startDynAnmOut(0);
    } else if (pEntry->mpLayout->isFinishedDynAnmOut()) {
        pEntry->mFlags |= 4;
    } else {
        pEntry->mFlags &= ~4;
    }

    pEntry->mpLayout->unbindAllAnmObj();

    s32 index = pEntry->mpOwner->field_0x10;
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObj[index - 1], pEntry->mpPane[0], true);

    pEntry->mpPane[3]->SetVisible(index >= 3);
    pEntry->mpPane[2]->SetVisible(index >= 2);

    for (s32 i = 2; i >= 0; i--) {
        if (pEntry->field_0x4C > i) {
            pEntry->mpPane[i + 4]->SetVisible(true);
            RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObj[i + 3], pEntry->mpPane[i + 4],
                                          true);
        } else {
            pEntry->mpPane[i + 4]->SetVisible(false);
        }
    }

    RPSysLytAnmObj* pAnmObj = pEntry->mpAnmObj[pEntry->mAnmIndex + 2];
    if (pAnmObj->isFinished()) {
        pEntry->mFlags &= ~8;
    }

    pEntry->mpLayout->calc();
}

// Declarations of the runtime routines this unit calls

/**
 * @brief Draws the layout of an entry
 *
 * @param pEntry Entry
 */
extern "C" void fn_80243064(Unk803C4CB4* pEntry) {
    pEntry->mpLayout->draw();
}

/**
 * @brief Allocates and initialises one entry, 0x54 bytes
 *
 * @param index Index the entry is stored at
 * @param pOwner Object the entry belongs to
 */
// fabricated: name only; the shape is the createChild helper of RPTns_802499F8.cpp
static inline Unk803C4CB4* createEntry(s32 index, Unk803C4C90* pOwner) {
    Unk803C4CB4* pEntry = (Unk803C4CB4*)::operator new(0x54);
    if (pEntry != NULL) {
        fn_802400A4(pEntry);
        pEntry->ppVtbl = (void**)lbl_803C4CB4;
        pEntry->mFlags = 0;
        pEntry->mpOwner = pOwner;
        pEntry->mIndex = index;
    }
    return pEntry;
}

// TODO(fork): 95.11% other: retail keeps the scaled index in its own register and adds the
// base per store (li r28,4; add r3,r26,r28; stw 8(r3); subi r28,r28,4); this compiler folds
// base + 4i into a walking pointer in its strength-reduction pass and drops the add. Only a
// pointer-to-pointer base or an unsigned index conversion reproduces the offset form, and
// both cost more elsewhere. The same wall holds in fn_80249D6C (batch 367).
extern "C" Unk803C4C90* fn_80242FD8(Unk803C4C90* pObject) {
    fn_802400A4(pObject);

    pObject->ppVtbl = (void**)lbl_803C4C90;

    for (s32 i = 1; i >= 0; i--) {
        pObject->mpEntry[i] = createEntry(i, pObject);
    }

    return pObject;
}
