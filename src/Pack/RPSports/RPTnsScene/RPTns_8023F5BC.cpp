#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

// Extern Data
extern "C" struct Unk804A6118 lbl_804A6118;

// Extern Functions
extern "C" void fn_80240008(Unk8023F968* pItem);
extern "C" void fn_8024002C(Unk8023F968* pItem);
extern "C" void fn_80240050(Unk8023F968* pItem);
extern "C" void fn_80240074(Unk8023F968* pItem);
extern "C" void fn_80240090(Unk8023F968* pItem);

/**
 * @brief Court dimensions of the tennis scene
 */
struct Unk804A6118 {
    f32 x;            // at 0x0
    f32 y;            // at 0x4
    f32 z;            // at 0x8
    f32 unk0C;        // at 0xC
    f32 pairs[4][2];  // at 0x10
    f32 vecs[4][3];   // at 0x30
};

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
 * @brief Empty virtual function
 */
extern "C" void fn_8023F6F8(void) {}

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

/**
 * @brief Initializes the table of this unit
 */
extern "C" void fn_8023F5BC(void) {
    lbl_804A6118.x = 0.5f;
    lbl_804A6118.y = 0.0f;
    lbl_804A6118.z = 1.0f;
    lbl_804A6118.pairs[0][0] = -170.0f;
    lbl_804A6118.pairs[0][1] = -45.0f;
    lbl_804A6118.pairs[1][0] = 170.0f;
    lbl_804A6118.pairs[1][1] = 75.0f;
    lbl_804A6118.pairs[2][0] = -85.0f;
    lbl_804A6118.pairs[2][1] = 75.0f;
    lbl_804A6118.pairs[3][0] = 85.0f;
    lbl_804A6118.pairs[3][1] = -45.0f;
    lbl_804A6118.vecs[0][0] = 25.0f;
    lbl_804A6118.vecs[0][1] = 0.0f;
    lbl_804A6118.vecs[0][2] = 125.0f;
    lbl_804A6118.vecs[1][0] = 25.0f;
    lbl_804A6118.vecs[1][1] = 0.0f;
    lbl_804A6118.vecs[1][2] = 125.0f;
    lbl_804A6118.vecs[2][0] = -25.0f;
    lbl_804A6118.vecs[2][1] = 0.0f;
    lbl_804A6118.vecs[2][2] = 25.0f;
    lbl_804A6118.vecs[3][0] = -25.0f;
    lbl_804A6118.vecs[3][1] = 0.0f;
    lbl_804A6118.vecs[3][2] = 25.0f;
}
