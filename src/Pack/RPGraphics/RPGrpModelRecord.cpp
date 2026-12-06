#include <Pack/RPGraphics.h>

#include <MSL/new>
#include <revolution/MTX.h>

extern "C" void fn_801B4648() {}

extern "C" void fn_801B4AE0() {}

extern "C" void __dl__FPv(void* pBlock);

extern "C" void* fn_801B4608(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

extern "C" void* fn_801B4AE4(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

extern "C" void* fn_801B4B24(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Recorded matrix entry
 */
struct RPGrpModelRecordMtx {
    Mtx mMtx;    // at 0x0
    Mtx* mpMtx;  // at 0x30
};

/**
 * @brief View of the recorded matrix array used by its unnamed functions
 */
struct RPGrpModelRecordMtxArrayView {
    u16 mCount;                    // at 0x0
    RPGrpModelRecordMtx* mpData;   // at 0x4
    void* mpVtable;                // at 0x8
    u16 mFrameNum;                 // at 0xC
};

extern "C" void fn_801B3DF0(RPGrpModelRecordMtxArrayView* pArray,
                            RPGrpModelRecordMtx* pEntry) {
    for (int i = 0; i < pArray->mFrameNum; i++) {
        PSMTXIdentity(pEntry->mpMtx[i]);
    }

    PSMTXIdentity(pEntry->mMtx);
}

/**
 * @brief View of a record's matrix at the start of its recorded transform
 */
struct RPGrpModelRecordMtxView {
    Mtx mMtx;         // at 0x0
    Mtx* mpMtxArray;  // at 0x30
};

extern "C" void* __nwa__FUl(u32 size);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);



extern "C" void fn_801B4598(RPGrpModelRecordMtxArrayView* pArray,
                            RPGrpModelRecordMtx* pEntry,
                            RPGrpModelRecordMtxView* pView) {
    for (int i = 0; i < pArray->mFrameNum; i++) {
        PSMTXCopy(pView->mpMtxArray[i], pEntry->mpMtx[i]);
    }

    PSMTXCopy(pView->mMtx, pEntry->mMtx);
}
