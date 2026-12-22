#include <Pack/types_pack.h>
#include <Pack/RPUtility/RPUtlVec3.h>

// Extern Functions

/**
 * @brief Object whose stored member function is called by the functions below
 */
class Unk80268EF0Obj {
public:
    void vfn_0x0();
};

/**
 * @brief Object whose member function stored at offset 0x8 is called
 */
struct Unk80268EF0 {
    u32 unk0;                         // at 0x0
    Unk80268EF0Obj* mpObj;            // at 0x4
    void (Unk80268EF0Obj::*mpFunc)(); // at 0x8
};

/**
 * @brief Object whose member function stored at offset 0x14 is called
 */
struct Unk80268F20 {
    u32 unk0;                         // at 0x0
    Unk80268EF0Obj* mpObj;            // at 0x4
    u32 unk8[3];                      // at 0x8
    void (Unk80268EF0Obj::*mpFunc)(); // at 0x14
};

extern f32 lbl_804BE1D0;
extern f32 lbl_804BE1D4;
f32 lbl_804BE1D8 = 6.0f;
f32 lbl_804BE1DC = 6.0f;

//! Position the pitcher releases the ball from // fabricated
RPUtlVec3 lbl_804A740C(lbl_804BE1D8, lbl_804BE1D4 - lbl_804BE1D0, lbl_804BE1DC);

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80268F20(Unk80268F20* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80268EF0(Unk80268EF0* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_80268EB0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
