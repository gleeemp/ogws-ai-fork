#include <Pack/RPSports/RPTnsScene.h>

#include <revolution/GX.h>

// Declarations of functions defined in other units
extern "C" void fn_802392B8(void* pObj);
extern "C" void fn_8023B1F0(void* pValue, void* pArg0, void* pArg1);
extern "C" void fn_8023B3A8(void* pValue, void* pArg0, void* pArg1);

/**
 * @brief Value of one entry of the list this unit walks
 */
struct Unk80239500Value {
    void* pUnk_0x0; // at 0x0
};

/**
 * @brief Entry of the list this unit walks
 */
struct Unk80239500Node {
    Unk80239500Value* pValue;     // at 0x0
    Unk80239500Node* pUnk_0x4;    // at 0x4
};

/**
 * @brief Iterator over the entries of the list
 */
struct Unk80239500Iter {
    u8 pad_00[0xC];              // at 0x0
    Unk80239500Node* pFirst;     // at 0xC
    u8 pad_10[0x10];             // at 0x10
    Unk80239500Node* pCurrent;   // at 0x20
    Unk80239500Node* pNextNode;  // at 0x24

    /**
     * @brief Moves the iterator back to the head of the list
     */
    void Reset() {
        pCurrent = NULL;
        pNextNode = pFirst;
    }

    /**
     * @brief Advances the iterator to the next entry
     *
     * @return Value of the entry, or NULL at the end of the list
     */
    void* Next();
};

/**
 * @brief Manager holding the iterator this unit walks
 */
struct Unk80239500Mgr {
    u8 pad_00[0xC];             // at 0x0
    Unk80239500Iter* pIter;     // at 0xC
};

/**
 * @brief Scene object drawn by this unit
 */
struct Unk802392B8 {
    u8 pad_00[0x8];            // at 0x0
    Unk80239500Mgr* pMgr;      // at 0x8
    void* pUnk_0xC;            // at 0xC
    void* pUnk_0x10;           // at 0x10
};

/**
 * @brief Advances the iterator to the next entry
 *
 * @return Value of the entry, or NULL at the end of the list
 */
void* Unk80239500Iter::Next() {
    if (pNextNode == NULL) {
        return NULL;
    }

    pCurrent = pNextNode;
    pNextNode = pCurrent->pUnk_0x4;

    return pCurrent->pValue->pUnk_0x0;
}

/**
 * @brief Draws the blends of the scene object with the blend mode of the
 * tennis scene
 *
 * @param pObj Scene object
 */
extern "C" void fn_80239500(Unk802392B8* pObj) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_FALSE);

    pObj->pMgr->pIter->Reset();

    void* pValue;
    while ((pValue = pObj->pMgr->pIter->Next()) != NULL) {
        fn_8023B1F0(pValue, pObj->pUnk_0xC, pObj->pUnk_0x10);
    }
}

/**
 * @brief Draws the blends of the scene object with the blend mode of the
 * opponent
 *
 * @param pObj Scene object
 */
extern "C" void fn_802395A4(Unk802392B8* pObj) {
    fn_802392B8(pObj);

    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_TRUE);

    pObj->pMgr->pIter->Reset();

    void* pValue;
    while ((pValue = pObj->pMgr->pIter->Next()) != NULL) {
        fn_8023B3A8(pValue, pObj->pUnk_0xC, pObj->pUnk_0x10);
    }
}
