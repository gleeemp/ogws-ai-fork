#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>

#include <nw4r/math.h>

extern "C" {
void fn_80295768(f32* pMtx, f32 angle);
void fn_8029484C(RPGolDrawManager* pRoot, RPGolCamera* pObj);
void fn_8029BE8C(RPGolCamera* pObj);
RPGolDrawManager* lbl_804BF870;
}

/**
 * @brief Places the camera behind the object it follows
 */
extern "C" void Reset__16RPGolCameraB831CFv(RPGolCamera* pObj) {
    nw4r::math::VEC3 offset;
    nw4r::math::VEC3* pRow;
    nw4r::math::VEC3* pPos;

    lbl_804BF870->mpUnk14->SetOffsetY(-40.0f);

    fn_80295768((f32*)pObj->mpRow, -0.4886922f);

    pPos = pObj->mpPos;
    pRow = pObj->mpRow;

    offset.x = 0.0f;
    offset.y = 30.0f;
    offset.z = 0.0f;

    pPos->x = offset.x;
    pPos->y = offset.y;
    pPos->z = offset.z;

    pPos->x = offset.x + pRow[2].x * 120.0f;
    pPos->y = offset.y + pRow[2].y * 120.0f;
    pPos->z = offset.z + pRow[2].z * 120.0f;

    pObj->mFovY = 20.0f;

    fn_8029484C(lbl_804BF870, pObj);
    fn_8029BE8C(pObj);
}
