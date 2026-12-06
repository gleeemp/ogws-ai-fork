#include <Pack/types_pack.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_80263878(void* pObj, int arg);

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_80269D9C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_80263878(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Object whose member function is called by the functions below
 */
class Unk8026A028Obj {
public:
    void vfn_0x0();
};

/**
 * @brief Object whose member function stored at offset 0x8 is called
 */
struct Unk8026A068 {
    u32 unk0;                         // at 0x0
    Unk8026A028Obj* mpObj;            // at 0x4
    void (Unk8026A028Obj::*mpFunc)(); // at 0x8
};

/**
 * @brief Object whose member function stored at offset 0x14 is called
 */
struct Unk8026A098 {
    u32 unk0;                         // at 0x0
    Unk8026A028Obj* mpObj;            // at 0x4
    u32 unk8[3];                      // at 0x8
    void (Unk8026A028Obj::*mpFunc)(); // at 0x14
};

/**
 * @brief Optionally frees the specified object
 *
 * @param pObj Object to free
 * @param freeFlag Whether to free the object
 * @return Freed object
 */
extern "C" void* fn_8026A028(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8026A068(Unk8026A068* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8026A098(Unk8026A098* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8026A198() {}

extern "C" void fn_8026A190(void* pObj, int freeFlag) {
    void* (*fn)(void*, int) = fn_80269D9C;
    fn((u8*)pObj - 0x2c, freeFlag);
}



