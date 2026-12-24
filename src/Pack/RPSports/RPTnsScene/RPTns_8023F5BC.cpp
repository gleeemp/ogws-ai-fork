#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023F5BC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_80240008(Unk8023F968* pItem);
extern "C" void fn_8024002C(Unk8023F968* pItem);
extern "C" void fn_80240050(Unk8023F968* pItem);
extern "C" void fn_80240074(Unk8023F968* pItem);
extern "C" void fn_80240090(Unk8023F968* pItem);

/**
 * @brief Cursor list embedded in the object: a ring of widget pointers
 */
struct Unk8023F5BCList {
    Unk8023F968** ppBegin;  // at 0x0
    Unk8023F968** ppEnd;    // at 0x4
    Unk8023F968** ppStart;  // at 0x8
    Unk8023F968** ppStop;   // at 0xC
    Unk8023F968** ppCursor; // at 0x10
};

/**
 * @brief Object whose list this unit walks
 */
struct Unk8023F5BC {
    char unk00[0x4];        // at 0x0
    Unk8023F5BCList* pList; // at 0x4
};

/**
 * @brief Returns the next item of the list and advances its cursor
 *
 * @param pList List
 */
static inline Unk8023F968* NextItem(Unk8023F5BCList* pList) {
    Unk8023F968* pItem;

    if (pList->ppCursor == pList->ppStop) {
        pItem = NULL;
    } else {
        pItem = *pList->ppCursor;

        Unk8023F968** ppNext = pList->ppCursor + 1;
        if (ppNext > pList->ppEnd) {
            ppNext = pList->ppBegin;
        }

        pList->ppCursor = ppNext;
    }

    return pItem;
}

/**
 * @brief Calls the fifth handler of every item of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023F8EC(Unk8023F5BC* pObj) {
    Unk8023F968* pItem;

    pObj->pList->ppCursor = pObj->pList->ppStart;
    while ((pItem = NextItem(pObj->pList)) != NULL) {
        fn_80240090(pItem);
    }
}

/**
 * @brief Calls the fourth handler of every item of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023F870(Unk8023F5BC* pObj) {
    Unk8023F968* pItem;

    pObj->pList->ppCursor = pObj->pList->ppStart;
    while ((pItem = NextItem(pObj->pList)) != NULL) {
        fn_80240074(pItem);
    }
}

/**
 * @brief Calls the third handler of every item of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023F7F4(Unk8023F5BC* pObj) {
    Unk8023F968* pItem;

    pObj->pList->ppCursor = pObj->pList->ppStart;
    while ((pItem = NextItem(pObj->pList)) != NULL) {
        fn_80240050(pItem);
    }
}

/**
 * @brief Calls the second handler of every item of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023F778(Unk8023F5BC* pObj) {
    Unk8023F968* pItem;

    pObj->pList->ppCursor = pObj->pList->ppStart;
    while ((pItem = NextItem(pObj->pList)) != NULL) {
        fn_8024002C(pItem);
    }
}

/**
 * @brief Calls the first handler of every item of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023F6FC(Unk8023F5BC* pObj) {
    Unk8023F968* pItem;

    pObj->pList->ppCursor = pObj->pList->ppStart;
    while ((pItem = NextItem(pObj->pList)) != NULL) {
        fn_80240008(pItem);
    }
}

/**
 * @brief Does nothing
 */
void Unk8023F968::v5(void* /* pArg */) {}

/**
 * @brief Calls a virtual function of every item of the list
 *
 * @param pObj Object
 * @param pArg Argument of the virtual function
 */
extern "C" void fn_8023F660(Unk8023F5BC* pObj, void* pArg) {
    Unk8023F968* pItem;

    pObj->pList->ppCursor = pObj->pList->ppStart;
    while ((pItem = NextItem(pObj->pList)) != NULL) {
        pItem->v5(pArg);
    }
}
