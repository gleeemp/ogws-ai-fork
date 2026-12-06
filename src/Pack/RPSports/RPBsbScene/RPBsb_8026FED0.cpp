#include <Pack/types_pack.h>

//! Object with a virtual table used to reproduce virtual dispatches
class VtObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
};

// Declarations of functions defined in other units
extern "C" void fn_80272D30(void* pObj, int freeFlag);
extern "C" void __dl__FPv(void* pMem);
extern "C" void fn_801BFD48(void* pObj, u32 flags, s32 arg);

//! Object with a virtual table used to reproduce virtual dispatches
struct BsbInner {
    virtual void v0();
};

struct BsbOuter {
    u8 pad_0[0x4];
    BsbInner* mpObj;              // at 0x4
    void (BsbInner::*mpPmf)();     // at 0x8
    void (BsbInner::*mpPmf2)();    // at 0x14
};

// Declarations of data defined in other units
extern "C" u8 lbl_804A4830[];
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;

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
            __dl__FPv(pObj);
        }
    }

    return pObj;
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
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Calls the member function pointer at offset 0x8
 *
 * @param pObj Object
 */
extern "C" void fn_8027033C(BsbOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf)();
}

/**
 * @brief Calls the member function pointer at offset 0x14
 *
 * @param pObj Object
 */
extern "C" void fn_8027036C(BsbOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf2)();
}

/**
 * @brief Advances the object's state when it is ready
 *
 * @param pObj Object
 */
extern "C" void fn_8027039C(u8* pObj) {
    if (*(s32*)(pObj + 0x18) == 2) {
        *(s32*)(pObj + 0x18) = 3;
    }
}

/**
 * @brief Initializes the object's display
 *
 * @param pObj Object
 */
extern "C" void fn_802703B4(u8* pObj) {
    fn_801BFD48(pObj, 0x4000, 0);

    if (*(s32*)(pObj + 0x18) == 0) {
        *(s32*)(pObj + 0x18) = 1;
    }
}

/**
 * @brief Dispatches the object at offset 0x14
 *
 * @param pObj Object
 */
extern "C" void fn_802703FC(u8* pObj) {
    ((VtObject*)*(void**)(pObj + 0x14))->v7();
}

/**
 * @brief Unused
 */
extern "C" void fn_80270410() {}

/**
 * @brief Notifies the object when the current menu entry is active
 *
 * @param pObj Object
 *
 * @return Always 0
 */
extern "C" s32 fn_80270414(u8* pObj) {
    if (*(u8*)(lbl_804A4830 + 0x14) == lbl_804BF615 && lbl_804BDC0C == 5) {
        VtObject* pSub = (VtObject*)*(void**)(pObj + 0x14);

        if (pSub != NULL) {
            pSub->v5();
        }
    }

    return 0;
}
