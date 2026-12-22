#include <Pack/types_pack.h>

#include <revolution/MTX/mtx.h>
#include <revolution/MTX/mtxvec.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjPin.h>

// Declarations of data defined in other units
const f32 lbl_8038EA00[16] = {0.0f, 0.133f, 0.266f, 0.4f, 0.533f, 0.666f, 0.8f, 0.933f, 1.066f, 1.3f, 1.433f, 1.566f, 1.6f, 1.733f, 1.866f, 2.0f};
const f32 lbl_8038EA40[16] = {1.0f, 1.2f, 1.4f, 1.8f, 2.0f, 2.2f, 2.4f, 2.8f, 3.0f, 3.2f, 3.4f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f};

// Declarations of functions defined in other units
extern "C" void fn_802956EC(f32* pMtx, f32 angle);

/**
 * @brief Sets up the blend weights at the specified index
 *
 * @param pObj Object
 * @param index Table index
 * @param value Angle
 */
extern "C" void fn_802ADD2C(RPGolMapObjPin* pObj, int index, f32 value) {
    RPGrpModelAnm* pAnm = pObj->mpModel->GetModelAnm();
    f32 a = lbl_8038EA00[index];
    f32 b = lbl_8038EA40[index];
    f32 w[3];

    if (a < 1.0f) {
        w[1] = a;
        w[0] = 1.0f - a;
        w[2] = 0.0f;
    } else {
        w[0] = 0.0f;
        w[1] = 2.0f - a;
        w[2] = a - 1.0f;
    }

    for (u8 i = 0; i < 3; i++) {
        if (w[i] <= 0.0f) {
            pAnm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, i, 0);
        } else {
            pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, i, i);
            pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, i, w[i], 0);
        }
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, b);
    }

    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Shp, 0, lbl_8038EA40[index]);
    fn_802956EC(pObj->mpUnk48, value);
    pObj->mUnkB4 = (f32)index / 15.0f;
}

/**
 * @brief Tests a point against this object's plane and returns the contact
 *
 * @param pObj Object
 * @param pVec Point to test
 * @param pOut Contact normal
 * @param pDist Contact distance
 * @return Whether the point touches the plane
 */
extern "C" int fn_802ADBA0(RPGolMapObjPin* pObj, const Vec* pVec, Vec* pOut,
                           f32* pDist) {
    Mtx mtx;
    Mtx inv;
    Vec vec;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            mtx[i][j] = pObj->mUnkBC[j][i];
        }
    }

    PSMTXInverse(mtx, inv);
    PSMTXMultVec(inv, pVec, &vec);

    if (vec.z * vec.z > 7.8399997f) {
        return 0;
    }

    if (vec.y * vec.y > 7.8399997f) {
        return 0;
    }

    if (vec.x * vec.x > 4.0f) {
        return 0;
    }

    if (vec.x > 0.0f) {
        pOut->x = pObj->mUnkBC[0][0];
        pOut->y = pObj->mUnkBC[0][1];
        pOut->z = pObj->mUnkBC[0][2];
        *pDist = vec.x - 1.0f;
    } else {
        pOut->x = -pObj->mUnkBC[0][0];
        pOut->y = -pObj->mUnkBC[0][1];
        pOut->z = -pObj->mUnkBC[0][2];
        *pDist = -vec.x - 1.0f;
    }

    return 1;
}

/**
 * @brief Adds to this object's value, saturating it at 1.0
 *
 * @param pObj Object
 * @param value Value to add
 */
extern "C" void fn_802ADB7C(RPGolMapObjPin* pObj, f32 value) {
    f32 result = pObj->mUnkB8 + value;
    pObj->mUnkB8 = (result > 1.0f) ? 1.0f : result;
}
