// Behaviour-equivalent tier: resets the cursor entries, rebinds the cursor
// animation objects to their panes and restarts them.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <nw4r/lyt.h>

// Data in the retail binary
extern "C" void* lbl_804BF740;

// Functions defined in other units
extern "C" s32 fn_801F9410(void* pMgr);
extern "C" void fn_801F1C2C(void* pObj);

/**
 * @brief Object at 0x38 of an entry
 */
struct Unk80200A88State {
    u8 pad00[0x80]; // at 0x0
    s32 mUnk80;     // at 0x80
};

/**
 * @brief Entry of the parallel arrays at 0x70
 */
struct Unk80200A88Entry {
    RPSysLayout* mpLayout;       // at 0x0
    u8 pad04[0x18 - 0x04];        // at 0x4
    nw4r::lyt::Pane* mpPane18;    // at 0x18
    u8 pad1C[0x38 - 0x1C];        // at 0x1C
    Unk80200A88State* mpState38; // at 0x38
    s32 mUnk3C;                  // at 0x3C
};

/**
 * @brief Cursor object reset by this function
 */
struct Unk80200A88 {
    u8 pad00[0x18];                // at 0x0
    s32 mUnk18;                    // at 0x18
    u8 pad1C[0x24 - 0x1C];          // at 0x1C
    RPSysLayout* mpLayout;         // at 0x24
    RPSysLytAnmObj* mpAnmObjs[2];   // at 0x28
    u8 pad30[0x3C - 0x30];          // at 0x30
    nw4r::lyt::Pane* mpPane0;       // at 0x3C
    u8 pad40[0x6C - 0x40];          // at 0x40
    s32 mFlags;                    // at 0x6C
    Unk80200A88Entry* mpEntries[4]; // at 0x70
    s32 mCount;                    // at 0x80
    s32 mIndex;                    // at 0x84
};

/**
 * @brief Resets the cursor entries and restarts the cursor animation
 *
 * Every entry's animation objects are unbound and its pane is shown or hidden
 * from the entry's state; the object count is refreshed and clamped, the
 * cursor animations are rebound and rewound, and the cursor's state is reset.
 *
 * @param pObj Object
 */
extern "C" void fn_80200A88(Unk80200A88* pObj) {
    pObj->mFlags = 4;

    for (s32 i = 3; i >= 0; i--) {
        Unk80200A88Entry* pEntry = pObj->mpEntries[i];

        pEntry->mpLayout->unbindAllAnmObj();

        if (pEntry->mUnk3C == 0) {
            pEntry->mpPane18->SetVisible(pEntry->mpState38->mUnk80 == 2);
        } else {
            pEntry->mpPane18->SetVisible(true);
        }
    }

    s32 count = fn_801F9410(lbl_804BF740);
    pObj->mCount = count;
    if (count < 2) {
        pObj->mCount = 2;
    }

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObjs[0], pObj->mpPane0, true);

    pObj->mpAnmObjs[0]->play(0);
    pObj->mpAnmObjs[0]->stop();
    pObj->mpAnmObjs[1]->play(0);
    pObj->mpAnmObjs[1]->stop();

    fn_801F1C2C(pObj);
    pObj->mUnk18 = 0;
    pObj->mIndex = 0x3C;
}
