// Behaviour-equivalent tier: the camera manager's per-frame update. It checks the distance of the
// current camera object to the target and listener, notes the camera angle state, advances the
// change timer and refreshes every camera object.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

// Extern Functions
extern "C" nw4r::math::VEC3* fn_80292294(void* pArg);
extern "C" f32 fn_802B7448();
extern "C" s32 fn_802970BC(RPGolSimulateManagerObj* pObj);
extern "C" void fn_8029BBE0();
extern "C" s32 fn_8029BBB4();
extern "C" void fn_8029BBEC();
extern "C" void fn_8029BCC4(f32 f1, f32 f2, f32 f3, f32 f4);
extern "C" void fn_8029BE8C(void* pObj);
extern "C" void fn_80294900(void* pMgr, void* pObj);
extern "C" void fn_80290390(void* pObj);

// Extern Data
extern "C" RPGolCameraManager* lbl_804BF860;
extern "C" void* lbl_804BF868;
extern "C" void* lbl_804BF870;
extern "C" RPGolWind8D0* lbl_804BF8D0;
extern "C" f32 lbl_804C3EB0;
extern "C" f32 lbl_804C3EB4;
extern "C" f32 lbl_804C3EB8;
extern "C" f32 lbl_804C3EBC;
extern "C" f32 lbl_804C3EC0;
extern "C" f32 lbl_804C3EC4;
extern "C" f32 lbl_804C3EC8;

/**
 * @brief Updates the camera manager's state and objects
 *
 * @param pMgr Camera manager
 */
extern "C" void fn_8028F0E8(RPGolCameraManager* pMgr) {
    RPGolSimulateManager* pSim = (RPGolSimulateManager*)lbl_804BF890;
    RPGolSimulateManagerObj* pCtx = pSim->pCurrent;
    nw4r::math::VEC3* pSelf = pCtx->mpUnk4C;
    nw4r::math::VEC3* pTarget = fn_80292294(lbl_804BF868);
    RPGolWind334* pAudio = lbl_804BF8D0->mp334;

    s32 state = lbl_804BF860->mp0C->mState;
    bool enabled = true;
    bool is12 = state == 1 || state == 2;
    if (!is12 && state != 5) {
        enabled = false;
    }

    if (enabled) {
        f32 radius = fn_802B7448();
        f32 dz = pSelf->z - pTarget->z;
        f32 dx = pSelf->x - pTarget->x;
        f32 distSq = dx * dx + dz * dz;

        if (distSq > radius * radius) {
            if (distSq < lbl_804C3EB0) {
                f32 targetDz = pAudio->m54.z - pTarget->z;
                f32 targetDx = pAudio->m54.x - pTarget->x;
                f32 targetSq = targetDx * targetDx + targetDz * targetDz;

                if (targetSq > lbl_804C3EB4) {
                    if (pCtx->field_84 < lbl_804C3EB8) {
                        fn_8029BBE0();
                    }
                }
            }
        }
    }

    if (pCtx->field_138 == 0 && pCtx->field_114 >= 0) {
        if (fn_802970BC(pCtx) != 0) {
            if (pSelf->y < pTarget->y) {
                f32 radius = fn_802B7448();
                f32 dz = pSelf->z - pTarget->z;
                f32 dx = pSelf->x - pTarget->x;
                f32 distSq = dx * dx + dz * dz;

                if (distSq < radius * radius) {
                    state = lbl_804BF860->mp0C->mState;

                    if (state == 1 || state == 2 || state == 5) {
                        fn_8029BCC4(lbl_804C3EBC, lbl_804C3EC0, lbl_804C3EC4, lbl_804C3EC8);
                        goto after;
                    }
                }
            }
        }
    }

    if (pCtx->field_90 == 10) {
        u32 next = pMgr->m14 + 1;
        pMgr->m14 = next;
        if ((s32)next >= 8) {
            f32 targetDz = pAudio->m54.z - pTarget->z;
            f32 targetDx = pAudio->m54.x - pTarget->x;
            f32 targetSq = targetDx * targetDx + targetDz * targetDz;

            if (targetSq > lbl_804C3EB4) {
                fn_8029BBE0();
            }
        }
    } else {
        u32 next = pMgr->m14 - 1;
        pMgr->m14 = next;
        if ((s32)next < 0) {
            pMgr->m14 = 0;
        }
    }

after:
    if (fn_8029BBB4() == 0) {
        pMgr->mp08->unk1C();
    }
    fn_8029BE8C(pMgr->mp0C);
    fn_80294900(lbl_804BF870, pMgr->mp0C);
    fn_80290390(((RPGolCamera*)pMgr->mp0C)->mpRow);
    pMgr->mp30->unk1C();
    fn_8029BE8C(pMgr->mp30);
    fn_8029BBEC();
}
