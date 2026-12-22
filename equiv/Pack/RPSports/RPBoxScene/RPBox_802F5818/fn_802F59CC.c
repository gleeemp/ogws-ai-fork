#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802F5A68.h>

extern "C" void fn_802F5A30(s32 count);

/**
 * @brief Constructor of the boxing scene's message object
 *
 * @param pMsg Message object
 */
extern "C" void fn_802F59CC(Unk802F5A68Msg* pMsg) {
    pMsg->mUnk00 = 1.0f;
    fn_802F5A30(8);

    pMsg->mUnk0C = 2;
    pMsg->mUnk10 = 0;
    pMsg->mUnk04 = pMsg->mUnk00;
    pMsg->mUnk08 = 1.0f;
    pMsg->mUnk12 = 0;
    pMsg->mUnk14 = 0;
    pMsg->mUnk16 = 0;
}
