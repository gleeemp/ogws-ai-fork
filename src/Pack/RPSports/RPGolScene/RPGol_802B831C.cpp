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
RPGolCameraB8474::~RPGolCameraB8474() {}

/**
 * @brief Constructor
 */
RPGolCameraB8474::RPGolCameraB8474() {
    f32* pRow;
    f32* pPos;

    mState = 7;

    pRow = (f32*)mpRow;
    pRow[0] = 1.0f;
    pRow[1] = 0.0f;
    pRow[2] = 0.0f;
    pRow[3] = 0.0f;
    pRow[4] = 1.0f;
    pRow[5] = 0.0f;
    pRow[6] = 0.0f;
    pRow[7] = 0.0f;
    pRow[8] = 1.0f;

    pPos = (f32*)mpPos;
    pPos[0] = 0.0f;
    pPos[1] = 0.0f;
    pPos[2] = 100.0f;

    fn_8029BE8C(this);
}

/**
 * @brief Empty override of the camera's unk1C
 */
void RPGolCameraB8474::unk1C() {}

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

// TODO(fork): 99.32% registers: one fmadds has its multiply operands swapped
// (retail multiplies the row by the scale, MWCC colours them the other way);
// register allocation only.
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

    pPos->x = offset.x + pRow[2].x * 120.0f;
    pPos->y = offset.y + pRow[2].y * 120.0f;
    pPos->z = offset.z + pRow[2].z * 120.0f;

    mFovY = 20.0f;

    fn_8029484C(lbl_804BF870, this);
    fn_8029BE8C(this);
}

/**
 * @brief Empty override of the camera's unk1C
 */
void RPGolCameraB831C::unk1C() {}
