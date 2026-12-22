#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>

// Extern Functions
extern "C" int fn_802D98BC(void* pObj, int value);

/**
 * @brief Picks the mode for the object's vf12 call from the other object's flag, and,
 *        while the other object reports state 2, updates the state word from the
 *        partner's record
 */
extern "C" void fn_802D235C(Unk802CF94C* pObj, Unk802CF94C* pOther) {
    s32 mode = 2;

    if (pOther->mUnk148 == 0) {
        mode = 1;
    }

    if (pOther->vf14(2) != 0) {
        if (pObj->mUnk2B0 == 0) {
            Unk802CF94C* pPartner = (Unk802CF94C*)pObj->mpUnk0->mpE8[!pObj->mUnk148];

            if (pPartner->mUnk2B0 == 0 && fn_802D98BC(pObj->mpUnk0, 0x22) != 0) {
                pObj->mUnk2B4 = 8;
            } else {
                pObj->mUnk2B4 = 7;
            }
        } else if (pObj->mUnk2B0 == 12) {
            if ((pObj->mUnk680 & 0x01000000) != 0) {
                pObj->mUnk2B4 = 13;
            }
        }
    }

    pObj->vf12(mode);
}
