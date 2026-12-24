#include <Pack/RPSports/RPBowScene/RPBow_Entry.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

//! Number of entries in the pool allocated by fn_80354B44
#define ENTRY_POOL_COUNT 100

/**
 * @brief Destructor of an entry of the array at offset 0xC
 */
UnkB118::~UnkB118() {}

/**
 * @brief Empty constructor of an entry of the array at offset 0x28
 */
UnkC20::UnkC20() {}

/**
 * @brief Allocates the arrays of this object
 *
 * @param pObj Object
 * @param count Number of entries in the array at offset 0xC
 */
extern "C" void fn_80354B44(Unk803547A4* pObj, s32 count) {
    pObj->field_0x08 = count;
    pObj->field_0x18 = count * 8;

    if (count != 0) {
        pObj->field_0x20 = ENTRY_POOL_COUNT;

        pObj->pArrayB = new UnkB118[count];
        pObj->pArrayA = new UnkA20[pObj->field_0x18];
        pObj->pArrayC = new UnkC20[pObj->field_0x20];
    } else {
        pObj->field_0x20 = 0;
        pObj->pArrayB = NULL;
        pObj->pArrayA = NULL;
        pObj->pArrayC = NULL;
    }
}

/**
 * @brief Clears the counts and the current entry of this object
 *
 * @param pObj Object
 */
extern "C" void fn_80354B2C(Unk803547A4* pObj) {
    pObj->field_0x10 = 0;
    pObj->pCurrent = NULL;
    pObj->field_0x1C = 0;
    pObj->field_0x24 = 0;
}

/**
 * @brief Appends a snapshot of the ball to the array at offset 0xC
 *
 * @param pObj Object
 * @param pBall Ball to record
 */
extern "C" void fn_80354914(Unk803547A4* pObj, Bowling::BallBody* pBall) {
    if (pObj->pArrayB == NULL) {
        return;
    }

    if (pObj->field_0x10 >= pObj->field_0x08) {
        return;
    }

    UnkB118* pEntry = &pObj->pArrayB[pObj->field_0x10++];
    pObj->pCurrent = pEntry;
    pEntry->blk0.motion = pBall->motion;
    pEntry->blk0.field_0x20 = pBall->field_0x80;
    pEntry->blk0.field_0x50 = pBall->field_0xB0;
    pEntry->blk0.spin = pBall->spin;
    pEntry->blk0.field_0x8C = pBall->field_0xEC;
    pEntry->blk0.field_0x90 = pBall->field_0xF0;
    pEntry->blk1.position = pBall->position;
    pEntry->blk1.velocity = pBall->velocity;
    pEntry->blk1.field_0x18 = pBall->field_0x28;
    pEntry->blk1.axisZ = pBall->axisZ;
    pEntry->blk1.axisY = pBall->axisY;
    pEntry->blk1.axisX = pBall->axisX;
    pEntry->blk1.field_0x48 = pBall->field_0x58;
    pObj->pCurrent->field_0xEC = 0;
    pObj->pCurrent->field_0x114 = 0;
}

/**
 * @brief Sets three positions of the current entry
 *
 * @param pObj Object
 * @param pPos1 First position
 * @param pPos2 Second position
 * @param pPos3 Third position
 */
extern "C" void fn_803548A8(Unk803547A4* pObj, const nw4r::math::VEC3* pPos1,
                            const nw4r::math::VEC3* pPos2, const nw4r::math::VEC3* pPos3) {
    if (pObj->pCurrent == NULL) {
        return;
    }

    pObj->pCurrent->vec_0xF0 = *pPos1;
    pObj->pCurrent->vec_0xFC = *pPos2;
    pObj->pCurrent->vec_0x108 = *pPos3;
    pObj->pCurrent->field_0x114 = 1;
}

/**
 * @brief Appends entries to the array at offset 0x4
 *
 * @param pObj Object
 * @param pSrc Entries to append
 * @param count Number of entries
 */
extern "C" void fn_80354810(Unk803547A4* pObj, UnkA20* pSrc, s32 count) {
    if (pObj->pCurrent == NULL) {
        return;
    }

    pObj->pCurrent->field_0xE8 = pObj->field_0x1C;
    pObj->pCurrent->field_0xEC = count;

    for (s32 i = 0; i < count; i++) {
        if (pObj->field_0x1C < pObj->field_0x18) {
            pObj->pArrayA[pObj->field_0x1C] = *pSrc;
            pObj->field_0x1C++;
        }
        pSrc++;
    }
}

/**
 * @brief Appends an entry to the array at offset 0x28
 *
 * @param pObj Object
 * @param id Identifier of the entry
 * @param pStart First position of the entry
 * @param pEnd Second position of the entry
 */
extern "C" void fn_803547A4(Unk803547A4* pObj, u8 id, const nw4r::math::VEC3* pStart,
                            const nw4r::math::VEC3* pEnd) {
    if (pObj->pArrayC == NULL) {
        return;
    }

    if (pObj->field_0x24 >= pObj->field_0x20) {
        return;
    }

    UnkC20* pEntry = &pObj->pArrayC[pObj->field_0x24++];
    pEntry->field_0x04 = id;
    pEntry->vec_0x08 = *pStart;
    pEntry->vec_0x14 = *pEnd;
    pEntry->field_0x00 = pObj->field_0x10;
}
