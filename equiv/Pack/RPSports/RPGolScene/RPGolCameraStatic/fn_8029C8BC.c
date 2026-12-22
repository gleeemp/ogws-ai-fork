// Behaviour-equivalent tier: starts the static camera, taking its position from
// the scene camera (the game mode's entry when the mode uses one).
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>

#include <nw4r/math.h>

extern "C" {
// Extern Functions
void fn_80290CFC(void* pArg);
void* fn_80292294(void* pArg);
void fn_80292678(void* pArg1, void* pArg2);
void fn_80294584(void* pArg);
void fn_80296E30(void* pDst, void* pArg1, void* pArg2);
void fn_8029C5FC(RPGolCameraStatic* pObj, int flag);
void fn_802A37C8(void* pDst, void* pSrc);

// Extern Data
extern void* lbl_804BF868;
extern void* lbl_804BF870;
extern f32 lbl_804C4180;

extern Unk8029C180Root* lbl_804BF8D0;
extern RPGolConfig* lbl_804BF8C4;
}

/**
 * @brief Starts the camera of this unit
 *
 * @param pObj Object
 */
extern "C" void fn_8029C8BC(RPGolCameraStatic* pObj) {
    pObj->m54 = false;
    pObj->m50 = lbl_804C4180;
    pObj->m55 = false;

    s32 mode = lbl_804BF8C4->field_94;
    Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;

    if (mode == 3 || mode == 6) {
        nw4r::math::VEC3 pos;

        fn_80296E30(&pos, fn_80292294(lbl_804BF868), &pContext->mPos);
        fn_802A37C8(&pObj->m48, &pos);
    } else {
        pObj->m48 = pContext->field_0x40;
        pObj->m4C = pContext->field_0x44;
    }

    fn_8029C5FC(pObj, 1);
    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, pObj);
    fn_80290CFC(lbl_804BF868);
}
