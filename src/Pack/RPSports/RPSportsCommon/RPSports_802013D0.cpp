#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysLayout.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk802013D0 {
    // total size: 0x260
    u8 pad_00[0x170];        // offset 0x0, size 0x170
    RPSysLayout* pLayout;    // offset 0x170, size 0x4
    u8 pad_174[0x25D - 0x174]; // offset 0x174, size 0xE9
    u8 field_0x25D;          // offset 0x25D, size 0x1
};

/**
 * @brief Unused stub
 */
extern "C" void fn_80201A2C() {}

/**
 * @brief Clears a flag of this object
 *
 * @param pObj Object
 */
extern "C" void fn_80201A30(Unk802013D0* pObj) {
    pObj->field_0x25D = 0;
}

/**
 * @brief Calculates the layout of this object
 *
 * @param pObj Object
 */
extern "C" void fn_80201A3C(Unk802013D0* pObj) {
    pObj->pLayout->calc();
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80201A44() {}
