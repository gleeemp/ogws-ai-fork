#include <Pack/RPSports/RPBsbScene/RPBsb_8026FED0.h>

// Declarations of functions defined in other units
extern "C" void fn_80272D30(void* pObj, int freeFlag);
extern "C" void fn_80272D70(Unk803C6148* pObj);
extern "C" void fn_801BFD48(Unk803C17F8* pNode, s32 key,
                            Unk803C17F8* pAfter);

//! Bundle of the two member function pointers one callback block gets
struct BsbPair {
    BsbPmf mpUpdate;   // at 0x0
    BsbPmf mpCallback; // at 0xC
};

// Declarations of data defined in other units
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_803C6148[];
extern "C" u8 lbl_803C620C[];
extern "C" BsbPair lbl_803C60B8[6];
extern "C" BsbPmf __ptmf_null;

/**
 * @brief Tells the object at 0x14 that the current mode's menu entry is active
 *
 * @param pObj Object at the ball's 0x13C
 *
 * @return Always 0
 */
extern "C" s32 fn_80270414(Unk803C64F8* pObj) {
    if (lbl_804A4830.mUnk14 == lbl_804BF615 && lbl_804BDC0C == 5) {
        Unk803C76F0* pUnk14 = pObj->mpUnk14;

        if (pUnk14 != NULL) {
            pUnk14->unk1C();
        }
    }

    return 0;
}

/**
 * @brief Unused
 */
extern "C" void fn_80270410() {}

/**
 * @brief Tells the object at 0x14 to finish
 *
 * @param pObj Object at the ball's 0x13C
 */
extern "C" void fn_802703FC(Unk803C64F8* pObj) {
    pObj->mpUnk14->unk24();
}

/**
 * @brief Registers the object in the global list and starts it
 *
 * @param pObj Object at the ball's 0x13C
 */
extern "C" void fn_802703B4(Unk803C64F8* pObj) {
    fn_801BFD48(pObj, 0x4000, NULL);

    if (pObj->mMode == 0) {
        pObj->mMode = 1;
    }
}

/**
 * @brief Advances the object to step 3 when it waits in step 2
 *
 * @param pObj Object at the ball's 0x13C
 */
extern "C" void fn_8027039C(Unk803C64F8* pObj) {
    if (pObj->mMode == 2) {
        pObj->mMode = 3;
    }
}

/**
 * @brief Calls the member function pointer at offset 0x14
 *
 * @param pObj State block
 */
extern "C" void fn_8027036C(BsbOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf2)();
}

/**
 * @brief Calls the member function pointer at offset 0x8
 *
 * @param pObj State block
 */
extern "C" void fn_8027033C(BsbOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf)();
}

/**
 * @brief Destructor that only frees the object
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802702FC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructor
 *
 * @param pObj Shot actor
 * @return Constructed shot actor
 */
// TODO(fork): 65.17% registers: the table base loads after the base constructor call and each
// pair's address adds fold into one base, so pObj sits in r31 instead of r30.
extern "C" Unk803C6148* fn_8026FF28(Unk803C6148* pObj) {
    fn_80272D70(pObj);
    // RULE-EXCEPTION: R4, the vtable pointer is the compiler's implicit member
    *(void**)((u8*)pObj + 0x28) = lbl_803C6148;

    pObj->mCallbacks[0].mpVtbl = lbl_803C620C;
    pObj->mCallbacks[0].mpObj = NULL;
    pObj->mCallbacks[0].mpPmf = __ptmf_null;
    pObj->mCallbacks[0].mpPmf2 = __ptmf_null;

    pObj->mCallbacks[1].mpVtbl = lbl_803C620C;
    pObj->mCallbacks[1].mpObj = NULL;
    pObj->mCallbacks[1].mpPmf = __ptmf_null;
    pObj->mCallbacks[1].mpPmf2 = __ptmf_null;

    pObj->mCallbacks[2].mpVtbl = lbl_803C620C;
    pObj->mCallbacks[2].mpObj = NULL;
    pObj->mCallbacks[2].mpPmf = __ptmf_null;
    pObj->mCallbacks[2].mpPmf2 = __ptmf_null;

    pObj->mCallbacks[3].mpVtbl = lbl_803C620C;
    pObj->mCallbacks[3].mpObj = NULL;
    pObj->mCallbacks[3].mpPmf = __ptmf_null;
    pObj->mCallbacks[3].mpPmf2 = __ptmf_null;

    pObj->mCallbacks[4].mpVtbl = lbl_803C620C;
    pObj->mCallbacks[4].mpObj = NULL;
    pObj->mCallbacks[4].mpPmf = __ptmf_null;
    pObj->mCallbacks[4].mpPmf2 = __ptmf_null;

    pObj->mCallbacks[5].mpVtbl = lbl_803C620C;
    pObj->mCallbacks[5].mpObj = NULL;
    pObj->mCallbacks[5].mpPmf = __ptmf_null;
    pObj->mCallbacks[5].mpPmf2 = __ptmf_null;

    pObj->mpUnk204 = NULL;
    pObj->mpUnk208 = NULL;
    pObj->mpUnk20C = NULL;
    pObj->mpUnk210 = NULL;
    pObj->mpUnk214 = NULL;
    pObj->mUnk218 = 0;
    pObj->mUnk21C = 0;
    pObj->mUnk220 = 0;
    pObj->mUnk224 = 0;
    pObj->mUnk230 = 0.0f;
    pObj->mUnk234 = 0.0f;

    {
        BsbPair pair;
        pair.mpUpdate = lbl_803C60B8[0].mpUpdate;
        pair.mpCallback = lbl_803C60B8[0].mpCallback;
        pObj->mCallbacks[0].mpObj = (BsbInner*)pObj;
        pObj->mCallbacks[0].mpPmf = pair.mpCallback;
        pObj->mCallbacks[0].mpPmf2 = pair.mpUpdate;
    }
    {
        BsbPair pair;
        pair.mpUpdate = lbl_803C60B8[1].mpUpdate;
        pair.mpCallback = lbl_803C60B8[1].mpCallback;
        pObj->mCallbacks[1].mpObj = (BsbInner*)pObj;
        pObj->mCallbacks[1].mpPmf = pair.mpCallback;
        pObj->mCallbacks[1].mpPmf2 = pair.mpUpdate;
    }
    {
        BsbPair pair;
        pair.mpUpdate = lbl_803C60B8[2].mpUpdate;
        pair.mpCallback = lbl_803C60B8[2].mpCallback;
        pObj->mCallbacks[2].mpObj = (BsbInner*)pObj;
        pObj->mCallbacks[2].mpPmf = pair.mpCallback;
        pObj->mCallbacks[2].mpPmf2 = pair.mpUpdate;
    }
    {
        BsbPair pair;
        pair.mpUpdate = lbl_803C60B8[3].mpUpdate;
        pair.mpCallback = lbl_803C60B8[3].mpCallback;
        pObj->mCallbacks[3].mpObj = (BsbInner*)pObj;
        pObj->mCallbacks[3].mpPmf = pair.mpCallback;
        pObj->mCallbacks[3].mpPmf2 = pair.mpUpdate;
    }
    {
        BsbPair pair;
        pair.mpUpdate = lbl_803C60B8[4].mpUpdate;
        pair.mpCallback = lbl_803C60B8[4].mpCallback;
        pObj->mCallbacks[4].mpObj = (BsbInner*)pObj;
        pObj->mCallbacks[4].mpPmf = pair.mpCallback;
        pObj->mCallbacks[4].mpPmf2 = pair.mpUpdate;
    }
    {
        BsbPair pair;
        pair.mpUpdate = lbl_803C60B8[5].mpUpdate;
        pair.mpCallback = lbl_803C60B8[5].mpCallback;
        pObj->mCallbacks[5].mpObj = (BsbInner*)pObj;
        pObj->mCallbacks[5].mpPmf = pair.mpCallback;
        pObj->mCallbacks[5].mpPmf2 = pair.mpUpdate;
    }
    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_8026FED0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_80272D30(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
