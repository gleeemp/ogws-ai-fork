#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>

extern "C" {
// Extern Functions
void fn_80290D50(void* pArg);
void fn_80292678(void* pArg1, void* pArg2);
void fn_80294584(void* pArg);

// Extern Data
extern void* lbl_804BF868;
extern void* lbl_804BF870;
}

/**
 * @brief Stores three floats in a vector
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
RPGolCameraAnim::~RPGolCameraAnim() {}

/**
 * @brief Constructor
 */
RPGolCameraAnim::RPGolCameraAnim() {
    mAnmScn = nw4r::g3d::ResAnmScn(NULL);
    mState = 9;
    m50 = 0;
}

/**
 * @brief Resets the camera animation of this object
 */
void RPGolCameraAnim::unk14() {
    m4C = 0;
    unk1C();
    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, this);
    fn_80290D50(lbl_804BF868);
}

/**
 * @brief Sets up the camera animation of this object
 *
 * @param pObj Object
 * @param handle Handle of the file resource
 * @param pName Name of the camera animation
 * @param frameEnd Last frame of the animation
 */
extern "C" void fn_802B6A68(RPGolCameraAnim* pObj, RPGrpHandle handle,
                            const char* pName, s32 frameEnd) {

    pObj->m50 = frameEnd;
    pObj->mAnmScn = RPGrpModelResManager::GetCurrent()
                        ->GetData<RPGrpModelResManager::Type_ResAnmScn>(handle,
                                                                      pName);
}

/**
 * @brief Rewinds the animation, whatever the source is
 */
void RPGolCameraAnim::unk18(const RPGolCamera* /* pSrc */) {
    unk14();
}

/**
 * @brief Loads the specified frame of the camera animation
 */
void RPGolCameraAnim::unk1C() {
    if (m4C < m50) {
        mpCamera->LoadScnCameraMatrix(mAnmScn, 0,
                                           (f32)m4C++);

        nw4r::math::MTX34& rMtx = mpCamera->mWorldMtx;
        SetVec3(mMtx[0], rMtx._00, rMtx._10, rMtx._20);
        SetVec3(mMtx[1], rMtx._01, rMtx._11, rMtx._21);
        SetVec3(mMtx[2], rMtx._02, rMtx._12, rMtx._22);
        SetVec3(mMtx[3], rMtx._03, rMtx._13, rMtx._23);
    }
}
