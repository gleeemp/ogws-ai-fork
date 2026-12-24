#include <Pack/types_pack.h>

#include <string.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C7384.h>

extern "C" {
// Extern Functions
void fn_80292678(RPGolFieldManager* pObj, void* pArg);
f32 fn_8029BD90(RPGolCamera* pThis, const nw4r::math::VEC3* pPos);
void fn_80290B4C(RPGolFieldManager* pObj, const f32* pVec);
void fn_80290D50(RPGolFieldManager* pObj);
char* fn_8029D978();

// Extern Data
extern RPGolFieldManager* lbl_804BF868;

}

/**
 * @brief Stores one three-float row at the given destination
 * fabricated: the inlined helper is inferred from the call's argument order
 */
static inline void SetVec3(nw4r::math::VEC3& rDst, f32 x, f32 y, f32 z) {
    rDst.x = x;
    rDst.y = y;
    rDst.z = z;
}

/**
 * @brief Destructor
 */
RPGolCameraC7384::~RPGolCameraC7384() {}

/**
 * @brief Constructor
 */
RPGolCameraC7384::RPGolCameraC7384() {
    mState = 3;
    mpCamera->SetCameraType(RPGrpCamera::ECameraType_Orbit);
}

/**
 * @brief Sets the target, rotation and distance of the camera from the layout name
 */
void RPGolCameraC7384::unk14() {
    RPGrpCamera* pCamera = mpCamera;
    const char* pName = fn_8029D978();

    fn_80290D50(lbl_804BF868);

    if (strcmp(pName, "fc8") == 0) {
        pCamera->mTarget.x = 655.0f;
        pCamera->mTarget.y = (-27.0f);
        pCamera->mTarget.z = (-2260.0f);
        pCamera->mRotation.x = (-9.0f);
        pCamera->mRotation.y = 131.0f;
        pCamera->mRotation.z = 0.0f;
        pCamera->mDistance = (-1.0f);

        nw4r::math::VEC3 v;
        v.x = 1245.0f;
        v.y = (-700.0f);
        v.z = 93.0f;

        fn_80290B4C(lbl_804BF868, (const f32*)&v);
    } else if (strcmp(pName, "fc16") == 0) {
        pCamera->mTarget.x = (-450.0f);
        pCamera->mTarget.y = 280.0f;
        pCamera->mTarget.z = (-2460.0f);
        pCamera->mRotation.x = (-9.0f);
        pCamera->mRotation.y = (-165.0f);
        pCamera->mRotation.z = 0.0f;
        pCamera->mDistance = (-1.0f);

        nw4r::math::VEC3 v;
        v.x = 517.0f;
        v.y = (-1670.0f);
        v.z = 3000.0f;

        fn_80290B4C(lbl_804BF868, (const f32*)&v);
    } else if (strcmp(pName, "fc13") == 0) {
        pCamera->mTarget.x = (-21.0f);
        pCamera->mTarget.y = (-36.0f);
        pCamera->mTarget.z = (-1980.0f);
        pCamera->mRotation.x = 18.5f;
        pCamera->mRotation.y = (-167.0f);
        pCamera->mRotation.z = 0.0f;
        pCamera->mDistance = (-1.0f);

        nw4r::math::VEC3 v;
        v.x = 1915.0f;
        v.y = 3070.0f;
        v.z = 9450.0f;

        fn_80290B4C(lbl_804BF868, (const f32*)&v);
    }
}

/**
 * @brief Copies the transposed world matrix of the camera
 */
void RPGolCameraC7384::unk1C() {
    RPGrpCamera* pCamera = mpCamera;

    SetVec3(mMtx[0], pCamera->mWorldMtx._00, pCamera->mWorldMtx._10,
            pCamera->mWorldMtx._20);
    SetVec3(mMtx[1], pCamera->mWorldMtx._01, pCamera->mWorldMtx._11,
            pCamera->mWorldMtx._21);
    SetVec3(mMtx[2], pCamera->mWorldMtx._02, pCamera->mWorldMtx._12,
            pCamera->mWorldMtx._22);
    SetVec3(mMtx[3], pCamera->mWorldMtx._03, pCamera->mWorldMtx._13,
            pCamera->mWorldMtx._23);

    fn_80292678(lbl_804BF868, this);
}

/**
 * @brief Runs the camera update for an object that has none
 */
void RPGolCameraC7384::unk18(const RPGolCamera* /* pSrc */) {
    unk14();
}

/**
 * @brief Measures the depth of the parameter's vector along the view
 *
 * @param pObj Parameter holding the vector to measure
 * @return Depth of the vector
 */
f32 RPGolCameraC7384::unk0C(void* pObj) {
    return fn_8029BD90(this, ((RPGolCameraC7384Param*)pObj)->mpUnk4C);
}
