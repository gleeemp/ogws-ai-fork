// Behaviour-equivalent tier: copies another object's transform data into the golf map object's matrix and
// scale, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

/**
 * @brief Copies the transform data of another object into this one
 *
 * @param pObj Map object
 * @param pSrc Source object data
 */
extern "C" void fn_80290658(RPGolMapObjBase* pObj, void* pSrc) {
    // The source object data: its position at 0x8, a rotation vector at 0x14 and three
    // matrix rows from 0x20; the two rows at 0x2C and 0x38 are written in reverse order
    struct Source {
        u8 mPad0[0x8];
        nw4r::math::VEC3 mPos;   // at 0x8
        nw4r::math::VEC3 mRotX;  // at 0x14
        nw4r::math::VEC3 mRow2;  // at 0x20
        nw4r::math::VEC3 mRow3;  // at 0x2C
        nw4r::math::VEC3 mPos2;  // at 0x38
    };

    Source* pData = (Source*)pSrc;
    nw4r::math::VEC3* pPos;
    f32* pMtx;

    pObj->mpUnk8 = pSrc;

    pPos = pObj->mpUnk4C;
    *pPos = pData->mPos;

    pMtx = pObj->mpUnk48;
    pMtx[0] = pData->mPos2.x;
    pMtx[1] = pData->mPos2.y;
    pMtx[2] = pData->mPos2.z;
    pMtx[3] = pData->mRow3.x;
    pMtx[4] = pData->mRow3.y;
    pMtx[5] = pData->mRow3.z;
    pMtx[6] = pData->mRow2.x;
    pMtx[7] = pData->mRow2.y;
    pMtx[8] = pData->mRow2.z;

    pObj->mScale = pData->mRotX;
}
