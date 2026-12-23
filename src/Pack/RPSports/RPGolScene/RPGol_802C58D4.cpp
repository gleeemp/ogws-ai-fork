#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGol_802C5B10.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" nw4r::math::VEC3* fn_80292294(void* pArg);
extern "C" nw4r::math::VEC3* fn_80296E30(nw4r::math::VEC3* pOut,
                                        const nw4r::math::VEC3* pA,
                                        const nw4r::math::VEC3* pB);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);

// Extern Data
extern "C" f32 lbl_804C4BA0;
extern "C" f32 lbl_804C4BA4;
extern "C" f32 lbl_804C4BA8;
extern "C" void* lbl_804BF868;

/**
 * @brief Tests whether this object sits at one of the two distance marks
 *
 * @param pObj Object
 */
extern "C" BOOL fn_802C5A14(RPGolCameraC5B10* pObj) {
    if (pObj->mUnkA0 != 0) {
        return FALSE;
    }

    RPGolSimulateManagerObj* pGol = lbl_804BF890->pCurrent;

    BOOL enabled = FALSE;
    if (pGol->field_138 == 0 && pGol->field_114 >= 0) {
        enabled = TRUE;
    }

    if (!enabled) {
        return FALSE;
    }

    nw4r::math::VEC3* pMark = fn_80292294(lbl_804BF868);

    nw4r::math::VEC2 d;
    d.y = pObj->mUnk78.z - pGol->field_F8;
    d.x = pObj->mUnk78.x - pGol->field_F0;

    BOOL hit = d.x * d.x + d.y * d.y > 900.0f;
    if (hit) {
        nw4r::math::VEC2 dm;
        dm.y = pGol->field_E4.z - pMark->z;
        dm.x = pGol->field_E4.x - pMark->x;

        hit = dm.x * dm.x + dm.y * dm.y > 10000.0f;
    }

    return hit;
}

/**
 * @brief Projects a point into the camera's normalized depth
 *
 * @param pObj Camera object
 * @return Depth ratio in [0, 1], or 0 when the point is behind the near plane
 */
// TODO(fork): 99% registers: the FPR holding the square root differs (f3 in
// retail, f4 here). The constants are externs because the 0.0, 0.005 and 1.0
// operations stay unfolded in retail.
extern "C" f32 fn_802C58D4(RPGolCameraC5B10* pObj) {
    nw4r::math::VEC3 v;

    fn_80296E30(&v, &pObj->mUnk78, pObj->mpPos);

    f32 x = nw4r::math::VEC3Dot(&v, &pObj->mpRow[0]);
    f32 y = nw4r::math::VEC3Dot(&v, &pObj->mpRow[1]);
    f32 z = nw4r::math::VEC3Dot(&v, &pObj->mpRow[2]);

    if (z < 1.0f) {
        f32 depth =
            nw4r::math::FSqrt(x * x + y * y) / (-z * pObj->mFovY);
        f32 t = lbl_804C4BA4;
        f32 range = lbl_804C4BA8 - t;

        t = t == range ? t : t + (depth - t) * lbl_804C4BA0 / range;

        return fn_8029683C(t, 0.0f, 1.0f);
    }

    return 0.0f;
}
