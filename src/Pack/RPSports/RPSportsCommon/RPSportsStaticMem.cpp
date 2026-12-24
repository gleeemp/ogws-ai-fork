#include <decomp/decomp.h>

#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

// Declarations of data defined in other units
extern "C" char lbl_803C25E8[];

//! @brief The static memory manager
void* lbl_804BF708;

/**
 * @brief 3-word vector
 */
extern "C" void fn_801E72D0(Unk801E7290* pObj);

/**
 * @brief 3-word vector
 */
struct Vec3i {
    u32 x; // offset 0x0, size 0x4
    u32 y; // offset 0x4, size 0x4
    u32 z; // offset 0x8, size 0x4
};

/**
 * @brief Creates the static memory manager
 */
extern "C" void fn_801E74B0() {
    Unk801E7290* pObj = new Unk801E7290;

    if (pObj != NULL) {
        pObj->vtable = lbl_803C25E8;
        fn_801E72D0(pObj);
    }

    lbl_804BF708 = pObj;
}

/**
 * @brief Sets a value in the 2D table
 *
 * @param pObj Object
 * @param value Value
 * @param row Row
 * @param col Column
 */
extern "C" void fn_801E7498(Unk801E7290* pObj, u32 value, u32 row, u32 col) {
    ((u32(*)[4])pObj->arr_0x14)[row][col] = value;
}

/**
 * @brief Gets a value from the 2D table
 *
 * @param pObj Object
 * @param row Row
 * @param col Column
 */
extern "C" u32 fn_801E7480(Unk801E7290* pObj, u32 row, u32 col) {
    return ((u32(*)[4])pObj->arr_0x14)[row][col];
}

/**
 * @brief Sets a 16-bit value for the current slot
 *
 * @param pObj Object
 * @param value Value
 */
extern "C" void fn_801E746C(Unk801E7290* pObj, u16 value) {
    pObj->arr_0xA2[1 + pObj->field_0xB0] = value;
}

/**
 * @brief Changes to a scene based on the current mode
 *
 * @param pObj Object
 */
extern "C" void fn_801E7440(Unk801E7290* pObj) {
    if (pObj->field_0xB0 < 3) {
        RPSysSceneCreator::instance()->changeSceneAfterFade(12, false);
    } else {
        RPSysSceneCreator::instance()->changeSceneAfterFade(13, false);
    }
}

/**
 * @brief Copies two 3-word vectors into the slot tables
 *
 * @param pObj Object
 * @param pVecA First vector
 * @param pVecB Second vector
 */
extern "C" void fn_801E740C(Unk801E7290* pObj, Vec3i* pVecA, Vec3i* pVecB) {
    pObj->arr_0xB4[0] = pVecA->x;
    pObj->arr_0xC0[0] = pVecB->x;
    pObj->arr_0xB4[1] = pVecA->y;
    pObj->arr_0xC0[1] = pVecB->y;
    pObj->arr_0xB4[2] = pVecA->z;
    pObj->arr_0xC0[2] = pVecB->z;
}

/**
 * @brief Converts an index and an offset to a byte value
 *
 * @param index Index
 * @param offset Offset
 */
extern "C" u8 fn_801E73F8(void* pThis, u32 index, u32 offset) {
    (void)pThis;
    return (u8)(offset + index * 3);
}

/**
 * @brief Sets a 16-bit value
 *
 * @param pObj Object
 * @param value Value
 * @param index Index
 */
extern "C" void fn_801E73E8(Unk801E7290* pObj, u16 value, u32 index) {
    pObj->arr_0xA4[index] = value;
}

/**
 * @brief Gets a 16-bit value
 *
 * @param pObj Object
 * @param index Index
 */
extern "C" u16 fn_801E73D8(Unk801E7290* pObj, u32 index) {
    return pObj->arr_0xA4[index];
}

/**
 * @brief Gets the two values for the specified slot
 *
 * @param pObj Object
 * @param slot Slot index
 * @param pValueA[out] First value
 * @param pValueB[out] Second value
 */
extern "C" void fn_801E73BC(Unk801E7290* pObj, u32* pValueA, u32* pValueB, u32 slot) {
    *pValueA = pObj->arr_0xB4[slot];
    *pValueB = pObj->arr_0xC0[slot];
}

/**
 * @brief Sets the "initialized" flag
 *
 * @param pObj Object
 */
extern "C" void fn_801E73B0(Unk801E7290* pObj) {
    pObj->field_0xCC = 1;
}

/**
 * @brief Initializes the static memory manager
 *
 * @param pObj Object
 */
extern "C" void fn_801E72D0(Unk801E7290* pObj) {
    pObj->field_0x4 = 0;
    pObj->field_0x8 = 2;
    pObj->mGame = RPSportsPlayerData::EGame_1st;
    pObj->field_0x10 = 0;
    for (int i = 0; i < 35; i++) {
        pObj->arr_0x14[i] = 0;
    }
    pObj->field_0xA0 = 0;
    pObj->field_0xAC = 0;
    pObj->field_0xB0 = 0;
    pObj->arr_0xA4[0] = 0;
    pObj->arr_0xB4[0] = 0;
    pObj->arr_0xC0[0] = 0;
    pObj->arr_0xA4[1] = 0;
    pObj->arr_0xB4[1] = 1;
    pObj->arr_0xC0[1] = 0;
    pObj->field_0xA8 = 0;
    pObj->arr_0xB4[2] = 2;
    pObj->arr_0xC0[2] = 0;
    pObj->field_0xCC = 0;
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" Unk801E7290* fn_801E7290(Unk801E7290* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        delete pObj;
    }

    return pObj;
}
