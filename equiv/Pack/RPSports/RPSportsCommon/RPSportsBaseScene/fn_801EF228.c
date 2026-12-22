// Behaviour-equivalent tier: the base scene's sort of its entries by the key their layout gives. Every entry is
// compared with every other one, and where the outer entry has the larger key and the larger stored order, the two
// swap their stored orders.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>

// Extern Functions
extern "C" void* fn_801F9390(void* pMgr, u32 id);
extern "C" float fn_801F8360(void* pObj, int index);

// Extern Data
extern "C" void* lbl_804BF740;

//! Entry the scene sorts, as this unit reads it
struct RPSportsSortEntry {
    char unk00[0x2C];         // at 0x0
    u32 mId;                  // at 0x2C
    char unk30[0x234 - 0x30]; // at 0x30
    s32 mOrder;               // at 0x234
};

//! Returns the key an entry is sorted by: the layout's value for its id
static float GetSortKey(RPSportsSortEntry* pEntry) {
    return fn_801F8360(fn_801F9390(lbl_804BF740, pEntry->mId), 0);
}

/**
 * @brief Sorts the scene's entries by key, swapping the stored orders of pairs out of order
 *
 * Both loops run their body at least once, as the build's loops do: with a count of zero the body reads the entry
 * before the first one.
 *
 * @param pScene Scene holding the entry pointers from 0x88 and their count at 0x98
 */
extern "C" void fn_801EF228(RPSportsBaseScene* pScene) {
    void** entries = (void**)&pScene->unk88;
    s32 i = (s32)pScene->unk98 - 1;

    do {
        RPSportsSortEntry* pOuter = (RPSportsSortEntry*)entries[i];
        float outerKey = GetSortKey(pOuter);
        s32 j = (s32)pScene->unk98 - 1;

        do {
            if (i != j) {
                RPSportsSortEntry* pInner = (RPSportsSortEntry*)entries[j];
                float innerKey = GetSortKey(pInner);
                if (outerKey > innerKey) {
                    s32 innerOrder = pInner->mOrder;
                    s32 outerOrder = pOuter->mOrder;
                    if (outerOrder > innerOrder) {
                        pOuter->mOrder = innerOrder;
                        pInner->mOrder = outerOrder;
                    }
                }
            }
        } while (--j >= 0);
    } while (--i >= 0);
}
