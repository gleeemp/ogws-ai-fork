#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>

#include <Pack/RPGraphics/RPGrpScreen.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <Pack/types_pack.h>

#include <nw4r/math.h>

/**
 * @brief Constructor
 */
Unk8026E440::Unk8026E440() {
    mpUnk30 = NULL;
    mpUnk34 = NULL;
    mUnk08.x = mUnk08.y = mUnk08.z = 0.0f;
    mUnk20.x = 1.0f;
    mUnk20.y = 0.0f;
    mUnk20.z = 1.0f;
    mUnk14.x = 0.0f;
    mUnk14.y = 1.0f;
    mUnk14.z = 0.0f;
    mUnk2C = 1.0f;
}

/**
 * @brief Constructor
 *
 * @param id Number of the shot
 * @param rPos Camera position
 * @param rAt Point the camera looks at
 * @param fovy Field of view
 */
Unk8026E440::Unk8026E440(s32 id, const nw4r::math::VEC3& rPos,
                         const nw4r::math::VEC3& rAt, f32 fovy) {
    mUnk04 = id;
    mUnk08.x = rPos.x;
    mUnk08.y = rPos.y;
    mUnk08.z = rPos.z;
    mUnk20.x = rAt.x;
    mUnk20.y = rAt.y;
    mUnk20.z = rAt.z;
    mUnk2C = fovy;
    mUnk14.x = 0.0f;
    mUnk14.y = 1.0f;
    mUnk14.z = 0.0f;
}
/**
 * @brief Destructor
 */
Unk8026E440::~Unk8026E440() {}

/**
 * @brief Copies the bat's pose to the draw objects and updates the swing angle
 *
 * @param pObj Object holding the pose
 * @param f Swing scale
 */
extern "C" void fn_8026E440(Unk8026E440* pObj, f32 f) {
    Unk8026E440Target* pTarget;

    pTarget = pObj->mpUnk30;
    pTarget->mUnkC0.x = pObj->mUnk08.x;
    pTarget->mUnkC0.y = pObj->mUnk08.y;
    pTarget->mUnkC0.z = pObj->mUnk08.z;

    pTarget = pObj->mpUnk30;
    pTarget->mUnkCC.x = pObj->mUnk20.x;
    pTarget->mUnkCC.y = pObj->mUnk20.y;
    pTarget->mUnkCC.z = pObj->mUnk20.z;

    pTarget = pObj->mpUnk30;
    pTarget->mUnkF4.x = pObj->mUnk14.x;
    pTarget->mUnkF4.y = pObj->mUnk14.y;
    pTarget->mUnkF4.z = pObj->mUnk14.z;

    f32 angle = pObj->mUnk2C * f;
    RPGrpScreen* pAngle = pObj->mpUnk34;

    pAngle->SetFovy(angle);
}
