// Behaviour-equivalent tier: stops the pin animation, sets the model's colour animation to frame zero and
// kills the object's three effects, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjMatoPin.h>

// Extern Data
extern "C" f32 lbl_804C4C38;

/**
 * @brief Stops this object's animation and its effects
 *
 * @param pObj Object
 */
extern "C" void fn_802C71A4(RPGolMapObjMatoPin* pObj) {
    pObj->unk50 = 0;
    pObj->mpModel->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Clr, 0, lbl_804C4C38);

    pObj->mpEffects[0]->forceKill();
    pObj->mpEffects[1]->forceKill();
    pObj->mpEffects[2]->forceKill();
}
