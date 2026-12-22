#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/types_pack.h>

extern "C" const f32 lbl_804C3318;

//! Fabricated class; the angle RPBsb_8024F1FC.cpp reads
RPUtlVec3 lbl_804A6454(5.0f, 0.0f, lbl_804C3318);

// Extern Functions
extern "C" void fn_80272D30(void* pObj, int arg);

/**
 * @brief Object whose stored member function is called by the functions below
 */
class Unk80252D94Obj {
public:
    void vfn_0x0();
};

/**
 * @brief Object whose member function stored at offset 0x8 is called
 */
struct Unk80252DD4 {
    u32 unk0;                         // at 0x0
    Unk80252D94Obj* mpObj;            // at 0x4
    void (Unk80252D94Obj::*mpFunc)(); // at 0x8
};

/**
 * @brief Object whose member function stored at offset 0x14 is called
 */
struct Unk80252E04 {
    u32 unk0;                         // at 0x0
    Unk80252D94Obj* mpObj;            // at 0x4
    u32 unk8[3];                      // at 0x8
    void (Unk80252D94Obj::*mpFunc)(); // at 0x14
};

/**
 * @brief Returns zero
 */
extern "C" s32 fn_80252E40() {
    return 0;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80252E3C() {}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_80252E34() {
    return 0;
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80252E04(Unk80252E04* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80252DD4(Unk80252DD4* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Optionally frees the specified object
 *
 * @param pObj Object to free
 * @param freeFlag Whether to free the object
 * @return Freed object
 */
extern "C" void* fn_80252D94(void* pObj, int freeFlag) {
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
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802528C4(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_80272D30(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
