#include <Pack/types_pack.h>

#include <egg/math/eggVector.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C16A4.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// The two values this file reads are entries of the next file's pool
// (RPGol_802C445C.cpp): 0.0f, and the 0.5f the lerp runs at.
extern "C" const f32 lbl_804C4B08;
extern "C" const f32 lbl_804C4B38;

extern "C" void fn_802C442C(EGG::Vector3f* pOut, const EGG::Vector3f* pA,
                           const EGG::Vector3f* pB) {
    nw4r::math::VEC3Lerp(pOut, pA, pB, lbl_804C4B38);
}

/**
 * @brief Sets an object's field and clears its float
 *
 * @param pObj Object
 * @param value Value stored in the object
 */
extern "C" void fn_802C441C(RPGolCameraObj* pObj, void* value) {
    pObj->m78 = value;
    pObj->m7C = lbl_804C4B08;
}
