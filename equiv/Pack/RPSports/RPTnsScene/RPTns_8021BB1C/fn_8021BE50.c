#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPTnsSndObject.h>

inline RPTnsSndEntry** RPTnsSndEntryList::Next(RPTnsSndEntry** pp) {
    pp++;
    if (pp > mpEnd) {
        pp = mpBase;
    }
    return pp;
}

inline RPTnsSndEntry** RPTnsSndEntryList::Prev(RPTnsSndEntry** pp) {
    pp--;
    if (pp < mpBase) {
        pp = mpEnd;
    }
    return pp;
}

inline bool RPTnsSndEntryList::Remove(RPTnsSndEntry* pEntry) {
    RPTnsSndEntry** pIt = mpHead;
    while (pIt != mpTail) {
        if (pEntry == *pIt) {
            RPTnsSndEntry** pNext = Next(pIt);
            while (pNext != mpTail) {
                if (pNext == mpFree) {
                    mpFree = pIt;
                }
                *pIt = *pNext;
                pIt = pNext;
                pNext = Next(pNext);
            }
            if (mpTail == mpFree) {
                mpTail = Prev(mpTail);
                mpFree = mpTail;
            } else {
                mpTail = Prev(mpTail);
            }
            return true;
        }
        pIt = Next(pIt);
    }
    return false;
}

/**
 * @brief Returns an entry to the ring and updates the current-entry pointers
 *
 * @param pObj Object
 * @param pEntry Entry
 * @param arg Whether the entry becomes the current one
 */
extern "C" void fn_8021BE50(RPTnsSndObject* pObj, RPTnsSndEntry* pEntry,
                           s32 arg) {
    if (arg != 0) {
        if (pObj->mpUnkC4->Remove(pEntry)) {
            pObj->mpEntryCC = pEntry;
        }
    } else {
        pObj->mpUnkC4->Remove(pEntry);
        if (pObj->mpEntryCC == pEntry) {
            pObj->mpEntryCC = NULL;
        }
    }
    if (pObj->mpEntryC8 == pEntry) {
        pObj->mpEntryC8 = NULL;
    }
}
