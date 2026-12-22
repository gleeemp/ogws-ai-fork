// Behaviour-equivalent tier: classifies a trail angle against the upper and
// lower bounds and the sound object's own angle, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>

// Data left in the retail binary
extern "C" const f32 lbl_804C2374;
extern "C" const f32 lbl_804C2378;

// Functions defined in other units
extern "C" f32* fn_8021CB54(RPTnsSndObject* pObj);

/**
 * @brief Chooses which of the three trail angles applies
 *
 * @param pObj Object
 * @param pAngle Angle to classify
 * @return 0 above the upper bound, 1 below the lower bound, else the
 * comparison with the object's own angle
 */
extern "C" int fn_80218920(Unk803C38F8* pObj, f32* pAngle) {
    if (*pAngle >= lbl_804C2374) {
        return 0;
    }
    if (*pAngle <= lbl_804C2378) {
        return 1;
    }
    return *fn_8021CB54(pObj->mpSound) > *pAngle;
}
