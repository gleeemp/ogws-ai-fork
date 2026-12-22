#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPGolScene.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjTree.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>

#include <nw4r/math.h>

//! Distance from the camera, in world units squared
extern const f32 lbl_804C3FE0;

//! Zero
extern const f32 lbl_804C3FE8;

//! Current golf configuration
extern RPGolConfig* lbl_804BF8C4;

//! Player manager singleton
extern RPGolPlayerManager* lbl_804BF8D0;

// Declarations of functions defined in other units
extern "C" f32 PSVECSquareDistance(const Vec* pA, const Vec* pB);
extern "C" void fn_802902CC(RPGolMapObjBase* pObj);
extern "C" void fn_80290304(RPGolMapObjBase* pObj);
extern "C" void fn_80291720(s32 index, RPGrpModel* pModel, s32 useMaterial);
extern "C" void fn_802A39BC(nw4r::math::VEC2* pOut, const nw4r::math::VEC3* pPos,
                            s32 arg2);
extern "C" s32 fn_80296294(RPGolMapObjTree* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0);
extern "C" s32 fn_802963E8(RPGolMapObjTree* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0);

extern "C" s32 fn_802B66C4(s32 arg1, nw4r::math::VEC3* pPos, f32 a, f32 b, f32 c,
                           s32 d, s32 e);
extern "C" s32 fn_802B687C(s32 arg1, nw4r::math::VEC3* pPos, f32 a, f32 b, s32 c,
                           s32 d);
extern "C" s32 fn_802C68A4(s32 arg1, nw4r::math::VEC3* pPos, f32 a, f32 b);

//! Length added to the collision radius
extern const f32 lbl_804C3FE4;

/**
 * @brief Tests the object against the given position and updates it
 *
 * @param pObj Tree object
 * @param arg1 First argument
 * @param arg2 Second argument
 * @param arg3 Third argument
 * @param farg0 Additional length
 */
extern "C" s32 fn_80296294(RPGolMapObjTree* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0) __attribute__((never_inline));

/**
 * @brief Tests the object against the given position and updates it
 *
 * @param pObj Tree object
 * @param arg1 First argument
 * @param arg2 Second argument
 * @param arg3 Third argument
 * @param farg0 Additional length
 */
extern "C" s32 fn_802963E8(RPGolMapObjTree* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0) __attribute__((never_inline));

extern "C" s32 fn_8029BDF8(void* pData, nw4r::math::VEC3* pPos, f32 arg);
extern "C" f32 fn_80295D74(nw4r::math::VEC3* pA, nw4r::math::VEC3* pB,
                           void* pData);
extern "C" char* fn_8029D978();
extern "C" int strcmp(const char* s1, const char* s2);
extern "C" char lbl_8038E4A0[];
extern "C" u8 lbl_804A89CC[];
extern "C" const f32 lbl_804C400C;
extern "C" const f32 lbl_804C4020;
extern "C" const f32 lbl_804C4024;
extern "C" const f32 lbl_804C4028;

/**
 * @brief Constructor
 */
RPGolMapObjTree::RPGolMapObjTree() {
    mpUnk1C = NULL;
    mpUnk20 = NULL;
    mpUnk24 = NULL;
    mpUnk28 = NULL;
    mpUnk2C = NULL;
}

/**
 * @brief Subtracts one position from another
 *
 * @param pOut Result position
 * @param pA First position
 * @param pB Subtracted position
 */
extern "C" nw4r::math::VEC3* fn_80296E30(nw4r::math::VEC3* pOut,
                                         const nw4r::math::VEC3* pA,
                                         const nw4r::math::VEC3* pB) {
    return nw4r::math::VEC3Sub(pOut, pA, pB);
}

/**
 * @brief Updates the object's collision models from the given camera data
 *
 * @param pObj Tree object
 * @param pData Camera data
 */
extern "C" void fn_80296C7C(RPGolMapObjTree* pObj, RPGolCamera* pData) {
    s32 ret = fn_8029BDF8(pData, &pObj->mPos, lbl_804C4020);

    s32 mode = pData->mState;
    if (mode == 3) {
        nw4r::math::VEC3* pRot = pData->mpRow + 2;
        nw4r::math::VEC3 vec = *pData->mpPos;

        vec.x += pRot->x * lbl_804C400C;
        vec.y += pRot->y * lbl_804C400C;
        vec.z += pRot->z * lbl_804C400C;

        nw4r::math::VEC3 diff;
        fn_80296E30(&diff, &vec, &pObj->mPos);

        f32 dist = fn_80295D74(&diff, pRot, lbl_804A89CC);
        dist = dist > lbl_804C3FE8 ? dist : -dist;

        f32 fovY = pData->mFovY;
        if (dist < lbl_804C4024 * fovY) {
            pObj->mpUnk24 = pObj->mpUnk1C;
            pObj->mpUnk2C = pObj->mpUnk28;
        } else {
            pObj->mpUnk24 = NULL;
            pObj->mpUnk2C = NULL;
        }
    } else if (mode == 9) {
        if (strcmp(fn_8029D978(), lbl_8038E4A0 + 0x3D) == 0 &&
            pObj->mUnk18 == 1 && pObj->mPos.z > lbl_804C4028) {
            pObj->mpUnk24 = pObj->mpUnk20;
            pObj->mpUnk2C = NULL;
        } else {
            pObj->mpUnk24 = pObj->mpUnk1C;
            pObj->mpUnk2C = pObj->mpUnk28;
        }
    } else {
        if (ret != 0) {
            pObj->mpUnk24 = pObj->mpUnk1C;
            pObj->mpUnk2C = pObj->mpUnk28;
        } else {
            pObj->mpUnk24 = pObj->mpUnk20;
            pObj->mpUnk2C = NULL;
        }
    }
}

/**
 * @brief Clamps a value to the given range
 *
 * @param value Value to clamp
 * @param min Minimum value
 * @param max Maximum value
 */
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max) {
    if (value < min) {
        return min;
    }

    if (value > max) {
        return max;
    }

    return value;
}

/**
 * @brief Updates or draws the object's models
 *
 * @param pObj Tree object
 */
extern "C" void fn_8029661C(RPGolMapObjTree* pObj) {
    if (pObj->mpUnk24 != NULL && !(pObj->mUnk4C < lbl_804C3FE8)) {
        if (lbl_804BF8C4->field_B4 != 3) {
            RPGolMapObjBase* pModel = pObj->mpUnk2C;

            if (pModel != NULL) {
                fn_80291720(1, pModel->mpModel, 1);
                pObj->mpUnk2C->mpModel->Calc();
            }
        }

        if (pObj->mpUnk24 == pObj->mpUnk20) {
            fn_80290304(pObj->mpUnk24);
        }

        fn_802902CC(pObj->mpUnk24);
    }
}

/**
 * @brief Tests whether the object collides with the given point
 *
 * @param pObj Tree object
 * @param arg1 First argument
 * @param arg2 Second argument
 * @param arg3 Third argument
 * @param farg0 Additional length
 */
extern "C" s32 fn_8029653C(RPGolMapObjTree* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0) {
    nw4r::math::VEC2 pos;

    fn_802A39BC(&pos, &pObj->mPos, arg1);

    f32 len = (pObj->mUnk10 * pObj->mUnk3C.x) + farg0;

    if ((pos.x * pos.x + pos.y * pos.y) > (len * len)) {
        return 0;
    }

    if (pObj->mUnk18 == 1) {
        return fn_802963E8(pObj, arg1, arg2, arg3, farg0);
    }

    return fn_80296294(pObj, arg1, arg2, arg3, farg0);
}

extern "C" s32 fn_802963E8(RPGolMapObjTree* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0) {
    f32 radiusX = pObj->mUnk04 * pObj->mUnk3C.x;
    f32 radiusY = pObj->mUnk08 * pObj->mUnk3C.y;

    if (fn_802B66C4(arg1, &pObj->mPos, farg0, lbl_804C3FE4 + radiusX, radiusY, 0,
                    0)) {
        return fn_802B66C4(arg1, &pObj->mPos, farg0, radiusX, radiusY, arg2,
                           arg3) != 0;
    }

    nw4r::math::VEC3 pos = pObj->mPos;
    pos.y += pObj->mUnk0C * pObj->mUnk3C.y;

    switch (fn_802B687C(arg1, &pos, farg0,
                        pObj->mUnk10 * pObj->mUnk3C.x, arg2, arg3)) {
    default:
        return 2;
    case 0:
        return 0;
    }
}

extern "C" s32 fn_80296294(RPGolMapObjTree* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0) {
    f32 radiusX = pObj->mUnk04 * pObj->mUnk3C.x;
    f32 radiusY = pObj->mUnk08 * pObj->mUnk3C.y;

    if (fn_802B66C4(arg1, &pObj->mPos, farg0, lbl_804C3FE4 + radiusX, radiusY, 0,
                    0)) {
        return fn_802B66C4(arg1, &pObj->mPos, farg0, radiusX, radiusY, arg2,
                           arg3) != 0;
    }

    nw4r::math::VEC3 pos = pObj->mPos;
    pos.y += pObj->mUnk0C * pObj->mUnk3C.y;

    switch (fn_802C68A4(arg1, &pos, pObj->mUnk10 * pObj->mUnk3C.x,
                        pObj->mUnk14 * pObj->mUnk3C.y)) {
    default:
        return 3;
    case 0:
        return 0;
    }
}

/**
 * @brief Tests whether the object is close to the current player's camera
 *
 * @param pObj Tree object
 */
extern "C" void fn_80296244(RPGolMapObjTree* pObj) {
    const Vec* pCameraPos =
        (const Vec*)&lbl_804BF8D0->mpCurrentPlayer->mUnk54;

    pObj->mUnk48 = PSVECSquareDistance(pObj->mPos, pCameraPos) < lbl_804C3FE0;
}

/**
 * @brief Reads the model data held by the object's first map object
 *
 * @param pObj Tree object
 * @return The map object's position pointer
 */
extern "C" nw4r::math::VEC3* fn_80296238(RPGolMapObjTree* pObj) {
    return pObj->mpUnk1C->mpUnk4C;
}
