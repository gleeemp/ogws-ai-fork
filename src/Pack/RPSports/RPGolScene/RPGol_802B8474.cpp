#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGol_802B831C.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>

#include <nw4r/math.h>

//! Transposes the camera matrix into the camera and recalculates it (RPGolCamera.cpp)
extern "C" void fn_8029BE8C(RPGolCamera* pObj);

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
