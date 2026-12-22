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

extern const f32 lbl_804C4C40;
extern const f32 lbl_804C4C44;
extern const f32 lbl_804C4C48;
extern const f32 lbl_804C4C4C;
extern const f32 lbl_804C4C50;
extern const f32 lbl_804C4C54;
extern const f32 lbl_804C4C58;
extern const f32 lbl_804C4C5C;
extern const f32 lbl_804C4C60;
extern const f32 lbl_804C4C64;
extern const f32 lbl_804C4C68;
extern const f32 lbl_804C4C6C;
extern const f32 lbl_804C4C70;
extern const f32 lbl_804C4C74;
extern const f32 lbl_804C4C78;
extern const f32 lbl_804C4C7C;
extern const f32 lbl_804C4C80;
extern const f32 lbl_804C4C84;
extern const f32 lbl_804C4C88;
extern const f32 lbl_804C4C8C;
extern const f32 lbl_804C4C90;
extern const f32 lbl_804C4C94;
extern const f32 lbl_804C4C98;
extern const f32 lbl_804C4C9C;
extern const f32 lbl_804C4CA0;
}

/**
 * @brief Measures the depth of the parameter's vector along the view
 *
 * @param pObj Camera
 * @param pArg Parameter holding the vector to measure
 * @return Depth of the vector
 */
extern "C" f32 fn_802C7384(RPGolCamera* pObj, RPGolCameraC7384Param* pArg) {
    return fn_8029BD90(pObj, pArg->mpUnk4C);
}

/**
 * @brief Runs the camera update for an object that has none
 *
 * @param pObj Camera
 */
extern "C" void fn_802C738C(RPGolCamera* pObj) {
    pObj->unk14();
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
 * @brief Copies the transposed world matrix of the camera
 *
 * @param pObj Camera
 */
extern "C" void fn_802C739C(RPGolCamera* pObj) {
    RPGrpCamera* pCamera = pObj->mpCamera;

    SetVec3(pObj->mMtx[0], pCamera->mWorldMtx._00, pCamera->mWorldMtx._10,
            pCamera->mWorldMtx._20);
    SetVec3(pObj->mMtx[1], pCamera->mWorldMtx._01, pCamera->mWorldMtx._11,
            pCamera->mWorldMtx._21);
    SetVec3(pObj->mMtx[2], pCamera->mWorldMtx._02, pCamera->mWorldMtx._12,
            pCamera->mWorldMtx._22);
    SetVec3(pObj->mMtx[3], pCamera->mWorldMtx._03, pCamera->mWorldMtx._13,
            pCamera->mWorldMtx._23);

    fn_80292678(lbl_804BF868, pObj);
}

/**
 * @brief Sets the target, rotation and distance of the camera from the layout name
 *
 * @param pObj Camera
 */
extern "C" void fn_802C740C(RPGolCamera* pObj) {
    RPGrpCamera* pCamera = pObj->mpCamera;
    const char* pName = fn_8029D978();

    fn_80290D50(lbl_804BF868);

    if (strcmp(pName, "fc8") == 0) {
        pCamera->mTarget.x = lbl_804C4C40;
        pCamera->mTarget.y = lbl_804C4C44;
        pCamera->mTarget.z = lbl_804C4C48;
        pCamera->mRotation.x = lbl_804C4C4C;
        pCamera->mRotation.y = lbl_804C4C50;
        pCamera->mRotation.z = lbl_804C4C54;
        pCamera->mDistance = lbl_804C4C58;

        nw4r::math::VEC3 v;
        v.x = lbl_804C4C5C;
        v.y = lbl_804C4C60;
        v.z = lbl_804C4C64;

        fn_80290B4C(lbl_804BF868, (const f32*)&v);
    } else if (strcmp(pName, "fc16") == 0) {
        pCamera->mTarget.x = lbl_804C4C68;
        pCamera->mTarget.y = lbl_804C4C6C;
        pCamera->mTarget.z = lbl_804C4C70;
        pCamera->mRotation.x = lbl_804C4C4C;
        pCamera->mRotation.y = lbl_804C4C74;
        pCamera->mRotation.z = lbl_804C4C54;
        pCamera->mDistance = lbl_804C4C58;

        nw4r::math::VEC3 v;
        v.x = lbl_804C4C78;
        v.y = lbl_804C4C7C;
        v.z = lbl_804C4C80;

        fn_80290B4C(lbl_804BF868, (const f32*)&v);
    } else if (strcmp(pName, "fc13") == 0) {
        pCamera->mTarget.x = lbl_804C4C84;
        pCamera->mTarget.y = lbl_804C4C88;
        pCamera->mTarget.z = lbl_804C4C8C;
        pCamera->mRotation.x = lbl_804C4C90;
        pCamera->mRotation.y = lbl_804C4C94;
        pCamera->mRotation.z = lbl_804C4C54;
        pCamera->mDistance = lbl_804C4C58;

        nw4r::math::VEC3 v;
        v.x = lbl_804C4C98;
        v.y = lbl_804C4C9C;
        v.z = lbl_804C4CA0;

        fn_80290B4C(lbl_804BF868, (const f32*)&v);
    }
}

/**
 * @brief Constructor
 */
RPGolCameraC7384::RPGolCameraC7384() {
    mState = 3;
    mpCamera->SetCameraType(RPGrpCamera::ECameraType_Orbit);
}

/**
 * @brief Destructor
 */
RPGolCameraC7384::~RPGolCameraC7384() {}
