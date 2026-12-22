// Behaviour-equivalent tier: moves the training menu's game cursor from one entry to another.
// The entry being left and the entry being entered each get their layout animation swapped
// (open or closed) and the cursor follows the new entry's bounding pane. The title message
// is rewritten for an entry, and the panel is switched only when the 3-entry row changes.
#include <Pack/types_pack.h>
#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>

// Extern Functions
extern "C" void fn_801CE31C(Unk801CDD90* pTable, s32 index, s32 mode,
                            RPSysLayout* pLayout);
extern "C" void* fn_801CE134(Unk801CDD90* pTable, s32 index);
extern "C" void fn_801C8A08(void* pCursor, void* pBounding);
extern "C" void fn_801D6224(void* pObj, s32, s32, RPSysMessage* pMsg, u32 id,
                            u32 id2, ...);

// Extern Data
extern "C" u32 lbl_80388FA8[];

/**
 * @brief Steps the training menu cursor from its current entry to a new one
 *
 * @param pThis Training menu object
 * @param index Entry to move the cursor to, or -1 for none
 */
extern "C" void fn_801FE230(Unk801FE230* pThis, s32 index) {
    s32 prev = pThis->mUnk94;

    if (prev == index) {
        return;
    }

    if (prev != -1) {
        s32 mode = pThis->mGameOpen[prev] == 1 ? 2 : 6;
        fn_801CE31C(pThis->mpUnk24, prev, mode, pThis->mpLayout);
    }

    if (index != -1) {
        s32 mode = pThis->mGameOpen[index] == 1 ? 1 : 5;
        fn_801CE31C(pThis->mpUnk24, index, mode, pThis->mpLayout);

        void* pBounding = fn_801CE134(pThis->mpUnk24, index);
        pThis->mUnkA0 = pBounding;
        if (pBounding != NULL) {
            fn_801C8A08(&pThis->mCursor, pBounding);
        }

        u32 titleId;
        u32 titleId2;
        if (pThis->mGameOpen[index] == 1) {
            titleId = lbl_80388FA8[index * 2];
            titleId2 = lbl_80388FA8[index * 2 + 1];
        } else {
            titleId = lbl_80388FA8[30];
            titleId2 = lbl_80388FA8[31];
        }
        fn_801D6224(pThis->mpUnkC0, 0, 1, pThis->mpTitleMsg, titleId, titleId2,
                    0);
    }

    // Moving within the same row of three needs no panel change.
    s32 sameRow = prev / 3 == index / 3;
    s32 bothValid = (prev < 0 && index < 0) || (prev >= 0 && index >= 0);
    if (sameRow && bothValid) {
        return;
    }

    if (prev != -1) {
        fn_801CE31C(pThis->mpUnk64, prev / 3, 2, pThis->mpLayout);
    }
    if (index != -1) {
        fn_801CE31C(pThis->mpUnk64, index / 3, 1, pThis->mpLayout);
    }
}
