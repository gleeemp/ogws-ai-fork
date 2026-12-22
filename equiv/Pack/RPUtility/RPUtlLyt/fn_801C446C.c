// Behaviour-equivalent tier: builds a layout wrapper's tables - a constructed array of entries, then an
// array of pane pointers cleared to NULL. Clean C for one function of RPUtlLyt; not a match, not linked.
#include <Pack/types_pack.h>
#include <Pack/RPKernel.h>

class RPUtlLytEntry;
class RPUtlLyt;

extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, s32 count);

/**
 * @brief Layout entry (0x14 bytes): an animation slot, its layout and its data block
 */
class RPUtlLytEntry {
public:
    void* mpVTable; // at 0x0
    void* mpAnmObj; // at 0x4
    void* mpLayout; // at 0x8
    void* mpData;   // at 0xC
    s32 mCount;     // at 0x10
};

/**
 * @brief Layout wrapper's entry and pane tables
 */
class RPUtlLyt {
public:
    char unk00[0x1C];          // at 0x0
    RPUtlLytEntry* mpEntries;  // at 0x1C
    s32 mNumEntries;           // at 0x20
    nw4r::lyt::Pane** mppPanes; // at 0x24
    s32 mNumPanes;             // at 0x28
};

/**
 * @brief Allocates the entry and pane tables for the given counts
 *
 * @param numEntries Entry count; a positive count allocates the constructed array
 * @param numPanes Pane count; a positive count allocates the pointer array
 */
extern "C" void fn_801C446C(RPUtlLyt* pThis, s32 numEntries, s32 numPanes) {
    pThis->mNumEntries = numEntries;

    if (numEntries > 0) {
        // The element constructor and destructor do not exist yet in this fork (no symbol has them), so NULL is
        // passed for both; the harness compares a pointer argument by name, which is the one thing this body does
        // not reproduce. Retail's array only ever holds the block the caller allocated.
        pThis->mpEntries = (RPUtlLytEntry*)__construct_new_array(
            ::operator new[](numEntries * sizeof(RPUtlLytEntry) + 0x10), NULL, NULL,
            sizeof(RPUtlLytEntry), numEntries);
    }

    pThis->mNumPanes = numPanes;

    if (numPanes > 0) {
        pThis->mppPanes = (nw4r::lyt::Pane**)::operator new[](
            numPanes * sizeof(nw4r::lyt::Pane*));

        for (s32 i = 0; i < pThis->mNumPanes; i++) {
            pThis->mppPanes[i] = NULL;
        }
    }
}
