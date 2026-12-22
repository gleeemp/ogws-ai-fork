#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>

// Declarations of data defined in this unit
extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E14;
extern "C" f32 lbl_804C4E18;

/**
 * @brief Blends between the two size fields, in a mode-dependent order
 *
 * @param pObj Object to read
 */
extern "C" f32 fn_802D0DE8(Unk802CF94C* pObj) {
    if (pObj->mUnk2B0 == 3) {
        return lbl_804C4E18 +
               (lbl_804C4E14 -
                (lbl_804C4E10 * (lbl_804C4E14 - pObj->mUnk158) +
                 pObj->mUnk3C4 * pObj->mUnk158));
    }

    if (pObj->mUnk3D8 > 0.0f) {
        return pObj->mUnk3C4 +
               ((pObj->mUnk3D0 - pObj->mUnk3C4) *
                    (lbl_804C4E14 - pObj->mUnk3D8) +
                lbl_804C4E14 * pObj->mUnk3D8);
    }

    return pObj->mUnk158;
}
