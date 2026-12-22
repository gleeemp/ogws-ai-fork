#include <Pack/RPSports/RPBsbScene/RPBsb_8026FED0.h>

// Declarations of functions defined in other units
extern "C" void fn_80272D30(void* pObj, int freeFlag);
extern "C" void fn_801BFD48(Unk803C17F8* pNode, s32 key,
                            Unk803C17F8* pAfter);

//! Object the two callbacks of a state block belong to
class BsbInner {
public:
    virtual void v0();
};

/**
 * @brief State block of the shot actor's 0x144: its table at 0x0, the object
 * the callbacks belong to at 0x4 and two member functions at 0x8 and 0x14
 * (0x20 bytes, vtable lbl_803C620C)
 *
 * fn_8026FF28 stores lbl_803C620C, a zero word and two null member functions
 * into each of the actor's five blocks.
 *
 * TODO(fork): placeholder names; the block class has no header yet and
 * RPBsbRangeBoard.h keeps its own copy of the same layout.
 */
struct BsbOuter {
    u8 pad_0[0x4];
    BsbInner* mpObj;           // at 0x4
    void (BsbInner::*mpPmf)();  // at 0x8
    void (BsbInner::*mpPmf2)(); // at 0x14
};

// Declarations of data defined in other units
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;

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
