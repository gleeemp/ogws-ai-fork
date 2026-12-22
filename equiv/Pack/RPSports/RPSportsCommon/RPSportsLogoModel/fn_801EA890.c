// Behaviour-equivalent tier: resets the logo model to its rest pose - the camera goes back to the origin,
// the logo is placed on the origin plane, scaled up, and its character animation is started from its
// animation object's vtable. The object itself has no unit header, so it is laid out here at the offsets
// the original stores to and reads.
#include <types.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>

//! The unit's constants for the rest pose (0, 0, 1)
extern const f32 lbl_804C1F50;
extern const f32 lbl_804C1F54;
extern const f32 lbl_804C1F58;

/**
 * @brief Logo model object with a camera, a model and a placement
 * @details The unit keeps this object as raw offsets only; the members are what fn_801EA7EC reads.
 */
typedef struct LogoModel {
    u8 pad0[0x8];         // at 0x0
    RPGrpModel* pModel;   // at 0x8
    RPGrpCamera* pCamera; // at 0xC
    f32 x;                // at 0x10
    f32 y;                // at 0x14
    f32 z;                // at 0x18
    f32 scaleX;           // at 0x1C
    f32 scaleY;           // at 0x20
    f32 scaleZ;           // at 0x24
} LogoModel;

/**
 * @brief Resets the camera and animation state
 */
extern "C" void fn_801EA890(LogoModel* pThis) {
    RPGrpCamera* pCamera = pThis->pCamera;

    pCamera->mPosition.x = lbl_804C1F50;
    pCamera->mPosition.y = lbl_804C1F50;
    pCamera->mPosition.z = lbl_804C1F54;

    pThis->x = lbl_804C1F50;
    pThis->y = lbl_804C1F50;
    pThis->z = lbl_804C1F50;

    pThis->scaleX = lbl_804C1F58;
    pThis->scaleY = lbl_804C1F58;
    pThis->scaleZ = lbl_804C1F58;

    pThis->pModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0, lbl_804C1F54);
}
