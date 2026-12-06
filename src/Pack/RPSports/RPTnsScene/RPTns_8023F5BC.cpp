#include <Pack/RPSports/RPTnsScene.h>

// Extern Data
extern "C" struct Unk804A6118 lbl_804A6118;
extern "C" f32 lbl_804C2D34;
extern "C" f32 lbl_804C2D50;
extern "C" f32 lbl_804C2D58;
extern "C" f32 lbl_804C2D5C;
extern "C" f32 lbl_804C2D60;
extern "C" f32 lbl_804C2D64;
extern "C" f32 lbl_804C2D68;
extern "C" f32 lbl_804C2D6C;
extern "C" f32 lbl_804C2D70;
extern "C" f32 lbl_804C2D74;
extern "C" f32 lbl_804C2D78;
extern "C" f32 lbl_804C2D7C;

// Extern Functions
extern "C" void fn_80240008(void* pItem);
extern "C" void fn_8024002C(void* pItem);
extern "C" void fn_80240050(void* pItem);
extern "C" void fn_80240074(void* pItem);
extern "C" void fn_80240090(void* pItem);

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
 * @brief Object whose list this unit walks
 */
struct Unk8023F5BC {
    u8 pad_00[0x4]; // at 0x0
    u8* pList;     // at 0x4
};

/**
 * @brief Cursor list embedded in the object
 */
struct Unk8023F5BCList {
    u8** ppBegin;   // at 0x0
    u8** ppEnd;     // at 0x4
    u8** ppStart;   // at 0x8
    u8** ppStop;    // at 0xC
    u8** ppCursor;  // at 0x10
};

/**
 * @brief Item held by the list
 */
class Unk8023F5BCItem {
public:
    virtual void v08();           // at 0x8
    virtual void v0C();           // at 0xC
    virtual void v10();           // at 0x10
    virtual void v14();           // at 0x14
    virtual void v18();           // at 0x18
    virtual void v1C();           // at 0x1C
    virtual void v20(void* pArg); // at 0x20
};

/**
 * @brief Returns the next item of the list and advances its cursor
 *
 * @param pList List
 */
static inline void* NextItem(Unk8023F5BCList* pList) {
    void* pItem;

    if (pList->ppCursor == pList->ppStop) {
        pItem = NULL;
    } else {
        pItem = *pList->ppCursor;

        u8** ppNext = pList->ppCursor + 1;
        if (ppNext > pList->ppEnd) {
            ppNext = pList->ppBegin;
        }

        pList->ppCursor = ppNext;
    }

    return pItem;
}

/**
 * @brief Initializes the table of this unit
 */
extern "C" void fn_8023F5BC(void) {
    lbl_804A6118.x = lbl_804C2D50;
    lbl_804A6118.y = lbl_804C2D34;
    lbl_804A6118.z = lbl_804C2D58;
    lbl_804A6118.pairs[0][0] = lbl_804C2D5C;
    lbl_804A6118.pairs[0][1] = lbl_804C2D60;
    lbl_804A6118.pairs[1][0] = lbl_804C2D64;
    lbl_804A6118.pairs[1][1] = lbl_804C2D68;
    lbl_804A6118.pairs[2][0] = lbl_804C2D6C;
    lbl_804A6118.pairs[2][1] = lbl_804C2D68;
    lbl_804A6118.pairs[3][0] = lbl_804C2D70;
    lbl_804A6118.pairs[3][1] = lbl_804C2D60;
    lbl_804A6118.vecs[0][0] = lbl_804C2D74;
    lbl_804A6118.vecs[0][1] = lbl_804C2D34;
    lbl_804A6118.vecs[0][2] = lbl_804C2D78;
    lbl_804A6118.vecs[1][0] = lbl_804C2D74;
    lbl_804A6118.vecs[1][1] = lbl_804C2D34;
    lbl_804A6118.vecs[1][2] = lbl_804C2D78;
    lbl_804A6118.vecs[2][0] = lbl_804C2D7C;
    lbl_804A6118.vecs[2][1] = lbl_804C2D34;
    lbl_804A6118.vecs[2][2] = lbl_804C2D74;
    lbl_804A6118.vecs[3][0] = lbl_804C2D7C;
    lbl_804A6118.vecs[3][1] = lbl_804C2D34;
    lbl_804A6118.vecs[3][2] = lbl_804C2D74;
}

/**
 * @brief Calls a virtual function of every item of the list
 *
 * @param pObj Object
 * @param pArg Argument of the virtual function
 */
extern "C" void fn_8023F660(Unk8023F5BC* pObj, void* pArg) {
    void* pItem;

    ((Unk8023F5BCList*)pObj->pList)->ppCursor = ((Unk8023F5BCList*)pObj->pList)->ppStart;
    while ((pItem = NextItem((Unk8023F5BCList*)pObj->pList)) != NULL) {
        ((Unk8023F5BCItem*)pItem)->v20(pArg);
    }
}

/**
 * @brief Empty virtual function
 */
extern "C" void fn_8023F6F8(void) {}

/**
 * @brief Calls the first handler of every item of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023F6FC(Unk8023F5BC* pObj) {
    void* pItem;

    ((Unk8023F5BCList*)pObj->pList)->ppCursor = ((Unk8023F5BCList*)pObj->pList)->ppStart;
    while ((pItem = NextItem((Unk8023F5BCList*)pObj->pList)) != NULL) {
        fn_80240008(pItem);
    }
}

/**
 * @brief Calls the second handler of every item of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023F778(Unk8023F5BC* pObj) {
    void* pItem;

    ((Unk8023F5BCList*)pObj->pList)->ppCursor = ((Unk8023F5BCList*)pObj->pList)->ppStart;
    while ((pItem = NextItem((Unk8023F5BCList*)pObj->pList)) != NULL) {
        fn_8024002C(pItem);
    }
}

/**
 * @brief Calls the third handler of every item of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023F7F4(Unk8023F5BC* pObj) {
    void* pItem;

    ((Unk8023F5BCList*)pObj->pList)->ppCursor = ((Unk8023F5BCList*)pObj->pList)->ppStart;
    while ((pItem = NextItem((Unk8023F5BCList*)pObj->pList)) != NULL) {
        fn_80240050(pItem);
    }
}

/**
 * @brief Calls the fourth handler of every item of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023F870(Unk8023F5BC* pObj) {
    void* pItem;

    ((Unk8023F5BCList*)pObj->pList)->ppCursor = ((Unk8023F5BCList*)pObj->pList)->ppStart;
    while ((pItem = NextItem((Unk8023F5BCList*)pObj->pList)) != NULL) {
        fn_80240074(pItem);
    }
}

/**
 * @brief Calls the fifth handler of every item of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023F8EC(Unk8023F5BC* pObj) {
    void* pItem;

    ((Unk8023F5BCList*)pObj->pList)->ppCursor = ((Unk8023F5BCList*)pObj->pList)->ppStart;
    while ((pItem = NextItem((Unk8023F5BCList*)pObj->pList)) != NULL) {
        fn_80240090(pItem);
    }
}
