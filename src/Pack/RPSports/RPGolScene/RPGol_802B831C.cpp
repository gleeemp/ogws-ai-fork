#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGol_802B831C.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>

#include <nw4r/math.h>

// Extern Functions
//! Rotates a camera row by an angle (RPGolUtlMtx.cpp)
extern "C" void fn_80295768(f32* pMtx, f32 angle);
//! Sets the field of view of view 4's screen from a camera (RPGolDrawManager.cpp)
extern "C" void fn_8029484C(RPGolDrawManager* pRoot, RPGolCamera* pObj);
//! Transposes the camera matrix into the camera and recalculates it (RPGolCamera.cpp)
extern "C" void fn_8029BE8C(RPGolCamera* pObj);

// Extern Data
//! Draw manager of the golf scene (RPGolDrawManager.cpp)
extern "C" RPGolDrawManager* lbl_804BF870;

/**
 * @brief Destructor
 */
RPGolCameraB831C::~RPGolCameraB831C() {}

/**
 * @brief Constructor
 */
RPGolCameraB831C::RPGolCameraB831C() {
    mState = 8;
}

/**
 * @brief Gets the point a distance along a direction from a base point
 * fabricated: the inlined helper is inferred from the operand order
 */
static inline void AddScaled(nw4r::math::VEC3& rOut, const nw4r::math::VEC3& rBase,
                             const nw4r::math::VEC3& rDir, f32 scale) {
    rOut.x = rBase.x + rDir.x * scale;
    rOut.y = rBase.y + rDir.y * scale;
    rOut.z = rBase.z + rDir.z * scale;
}

/**
 * @brief Places the camera behind the object it follows
 */
void RPGolCameraB831C::Reset() {
    nw4r::math::VEC3 offset;
    nw4r::math::VEC3* pRow;
    nw4r::math::VEC3* pPos;

    lbl_804BF870->mpUnk14->SetOffsetY(-40.0f);

    fn_80295768((f32*)mpRow, -0.4886922f);

    pPos = mpPos;
    pRow = mpRow;

    offset.x = 0.0f;
    offset.y = 30.0f;
    offset.z = 0.0f;

    pPos->x = offset.x;
    pPos->y = offset.y;
    pPos->z = offset.z;

    AddScaled(*pPos, offset, pRow[2], 120.0f);

    mFovY = 20.0f;

    fn_8029484C(lbl_804BF870, this);
    fn_8029BE8C(this);
}

/**
 * @brief Empty override of the camera's unk1C
 */
void RPGolCameraB831C::unk1C() {}
