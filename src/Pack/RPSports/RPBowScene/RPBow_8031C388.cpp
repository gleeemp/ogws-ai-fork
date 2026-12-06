#include <Pack/RPSports/RPBowScene/bowling.h>

// Declarations of functions defined in other units
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

/**
 * @brief Object operated on by this unit
 */
struct Unk8031C388 {
    // total size: 0x50
    u8 pad_00[0x4];        // offset 0x0, size 0x4
    void* pUnk_0x04[4];    // offset 0x4, size 0x10
    u32 unk_0x14[4];       // offset 0x14, size 0x10
    u32 field_0x24;        // offset 0x24, size 0x4
    u32 field_0x28;        // offset 0x28, size 0x4
    u32 field_0x2C;        // offset 0x2C, size 0x4
    u32 field_0x30;        // offset 0x30, size 0x4
    u32 field_0x34;        // offset 0x34, size 0x4
    u32 field_0x38;        // offset 0x38, size 0x4
    u32 field_0x3C;        // offset 0x3C, size 0x4
    u32 field_0x40;        // offset 0x40, size 0x4
    u32 field_0x44;        // offset 0x44, size 0x4
    u32 field_0x48;        // offset 0x48, size 0x4
    f32 field_0x4C;        // offset 0x4C, size 0x4
};

/**
 * @brief Unused stub
 */
extern "C" void fn_8031EFE0() {}

/**
 * @brief Resets the animation state of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8031EF2C(Unk8031C388* pObj) {
    pObj->field_0x44 = 1;
    pObj->field_0x48 = 0;
    pObj->field_0x4C = 0.0f;
}

/**
 * @brief Sets one entry of two arrays of this object
 *
 * @param pObj Unknown object
 * @param index Entry index
 * @param a First value
 * @param b Second value
 */
extern "C" void fn_8031EF48(Unk8031C388* pObj, u32 index, u32 a, u32 b) {
    pObj->pUnk_0x04[index] = (void*)a;
    pObj->unk_0x14[index] = b;
}

/**
 * @brief Copies the model parameters of this object
 *
 * @param pObj Unknown object
 * @param a Unknown parameter
 * @param b Unknown parameter
 * @param c Unknown parameter
 * @param d Unknown parameter
 * @param e Unknown parameter
 * @param f Unknown parameter
 * @param g Unknown parameter
 * @param h Unknown parameter
 */
extern "C" void fn_8031EF5C(Unk8031C388* pObj, u32 a, u32 b, u32 c, u32 d,
                            u32 e, u32 f, u32 g, u32 h) {
    pObj->field_0x24 = a;
    pObj->field_0x28 = b;
    pObj->field_0x2C = c;
    pObj->field_0x30 = d;
    pObj->field_0x34 = e;
    pObj->field_0x3C = f;
    pObj->field_0x38 = g;
    pObj->field_0x40 = h;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk8031C388* fn_8031EF84(Unk8031C388* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
