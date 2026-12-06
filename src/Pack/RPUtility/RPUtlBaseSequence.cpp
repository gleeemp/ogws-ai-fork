#include <Pack/RPUtility.h>

/**
 * @brief View of a node with its virtual interface
 */
class Unk801C492CObj {
public:
    virtual void vfn_0x8(int flag) = 0; // at 0x8
    virtual void vfn_0xC() = 0;         // at 0xC
    virtual void vfn_0x10() = 0;        // at 0x10
};

/**
 * @brief View of the object called by fn_801C4AD4 and fn_801C4B04
 */
class Unk801C4AD4Obj {
public:
    void vfn_0xC();
};

/**
 * @brief Object operated on by fn_801C4900 and fn_801C4914
 */
struct Unk801C4900 {
    u32 unk0; // at 0x0
    u32 unk4; // at 0x4
    u32 unk8; // at 0x8
};

/**
 * @brief Object whose two nodes are advanced by fn_801C492C
 */
struct Unk801C492C {
    Unk801C492CObj* mpCurrent; // at 0x0
    Unk801C492CObj* mpNext;    // at 0x4
};

/**
 * @brief Object whose stored member function is called by fn_801C4AD4
 */
struct Unk801C4AD4 {
    u32 unk0;                         // at 0x0
    Unk801C4AD4Obj* mpObj;            // at 0x4
    void (Unk801C4AD4Obj::*mpFunc)(); // at 0x8
};

/**
 * @brief Object whose stored member function is called by fn_801C4B04
 */
struct Unk801C4B04 {
    u32 unk0;                         // at 0x0
    Unk801C4AD4Obj* mpObj;            // at 0x4
    u32 unk8[3];                      // at 0x8
    void (Unk801C4AD4Obj::*mpFunc)(); // at 0x14
};

/**
 * @brief Tests whether the specified object holds the specified value
 *
 * @param pObj Unknown object
 * @param value Value to compare with
 */
extern "C" BOOL fn_801C4900(Unk801C4900* pObj, u32 value) {
    return pObj->unk0 == value;
}

/**
 * @brief Points the object at its own tail and clears its flag
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_801C4914(Unk801C4900* pObj) {
    pObj->unk0 = (u32)pObj + 0x8;
    pObj->unk4 = 0;

    return TRUE;
}

/**
 * @brief Advances the object to its next node
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801C492C(Unk801C492C* pObj) {
    Unk801C492CObj* pNext = pObj->mpNext;

    if (pNext != NULL) {
        pObj->mpCurrent = pNext;
        pObj->mpNext = NULL;

        pNext->vfn_0xC();
    }

    pObj->mpCurrent->vfn_0x10();
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_801C4A54(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_801C4A94(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801C4AD4(Unk801C4AD4* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801C4B04(Unk801C4B04* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_801C4B34(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_801C4B74() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_801C4B78() {}
