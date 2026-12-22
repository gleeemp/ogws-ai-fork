// Behaviour-equivalent tier: builds the orthonormal frame of one kokeshi avatar, facing the
// camera. The frame's translation is the model's screen position mapped to world space,
// lifted by the manager's height offset.
#include <types.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <egg/math/eggMatrix.h>
#include <egg/math/eggVector.h>
#include <nw4r/math.h>

/**
 * @brief Sports menu Kokeshi avatar manager, as seen by this function
 */
struct RPSysMenuKokeshiMgr {
    u8 pad_00[0x51];         // at 0x0
    u8 mScreen;              // at 0x51
    u8 pad_52[0xE];          // at 0x52
    f32 mField60;            // at 0x60
    f32 mField64;            // at 0x64
    RPGrpCamera* mpCamera;   // at 0x68
};

/**
 * @brief Points the model's frame at the camera and places it at its screen position
 */
extern "C" void fn_801D9078(EGG::Matrix34f* pMtx, RPSysMenuKokeshiMgr* pThis, void* pModel) {
    EGG::Matrix34f modelMtx = *reinterpret_cast<EGG::Matrix34f*>(static_cast<u8*>(pModel) + 0x84);

    nw4r::math::VEC2 screenPos;
    screenPos.x = modelMtx(0, 3);
    screenPos.y = modelMtx(1, 3);

    EGG::Vector3f pos;
    RPGrpRenderer::GetCurrent()->GetView(pThis->mScreen)->GetScreenToWorld(&pos, screenPos);
    pos.y += pThis->mField60;

    EGG::Matrix34f camMtx = *reinterpret_cast<EGG::Matrix34f*>(pThis->mpCamera);
    EGG::Vector3f camPos;
    camMtx.getTranslation(camPos);

    EGG::Vector3f dir = camPos - pos;
    EGG::Vector3f up(0.0f, 1.0f, 0.0f);
    EGG::Vector3f vx = up.cross(dir);
    EGG::Vector3f vy = dir.cross(vx);
    up = vy;  // the copy the frame keeps: normalised in its own slot, as the unit does

    vx.normalise();
    up.normalise();
    dir.normalise();

    pMtx->setBase(0, vx);
    pMtx->setBase(1, up);
    pMtx->setBase(2, dir);
    pMtx->setTranslation(pos);
}
