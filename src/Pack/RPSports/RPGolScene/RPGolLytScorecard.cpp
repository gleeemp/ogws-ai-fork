#include <Pack/RPKernel/RPSysLayout.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk802C0C38 {
    // total size: 0x20
    u8 pad_00[0xC];        // at 0x0
    RPSysLayout* pLayout;  // at 0xC
    u8 pad_10[0xC];        // at 0x10
    u32 field_0x1C;        // at 0x1C
};

/**
 * @brief Draws the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802C0C48(Unk802C0C38* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the object has no layout state
 *
 * @param pObj Object
 */
extern "C" u32 fn_802C0C38(Unk802C0C38* pObj) {
    return pObj->field_0x1C == NULL;
}

/**
 * @brief Resets the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802C133C(Unk802C0C38* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x1C = NULL;
}
