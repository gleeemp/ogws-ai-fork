// Behaviour-equivalent tier: the boxing HUD keeps a copy of the message it is given, then
// hands the message to the handler for its type. Type 1 drives the box state directly by
// the message's sub type; types 2, 3 and 4 are passed on unchanged to the next stage.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802CB9F4.h>

//! Layout object the box state is driven through
struct IRPBoxLyt;

//! Boxing HUD object, as seen by this function: the message copy at 0x10 and the box state at 0x58
struct Unk80306C74 {
    u8 pad00[0x10];                  // at 0x0
    Unk80306A48 mMsg;                // at 0x10 (copy of the last message)
    IRPBoxLyt* mp58;                 // at 0x58 (boxGauge_00.brlyt)
};

extern "C" {
void fn_80306C74(Unk80306C74* pObj, Unk80306A48* pMsg);
void fn_80306D54(Unk80306C74* pObj, Unk80306A48* pMsg);
void fn_80306DEC(Unk80306C74* pObj, Unk80306A48* pMsg);
void fn_80309884(IRPBoxLyt* pLyt, Unk80306A48* pMsg);
void fn_803099C8(IRPBoxLyt* pLyt, s32 arg);
void fn_80309B84(IRPBoxLyt* pLyt, s32 reset);
}

extern "C" void fn_80306FB4(Unk80306C74* pObj, Unk80306A48* pMsg) {
    Unk80306A48* pDst = &pObj->mMsg;

    pDst->m00 = pMsg->m00;
    pDst->m04 = pMsg->m04;
    pDst->m08 = pMsg->m08;
    pDst->m0Cw = pMsg->m0Cw;
    pDst->m10w = pMsg->m10w;
    pDst->m14 = pMsg->m14;
    pDst->m18 = pMsg->m18;
    pDst->m1C = pMsg->m1C;
    pDst->m20 = pMsg->m20;
    pDst->m24 = pMsg->m24;
    pDst->m28 = pMsg->m28;
    pDst->m2C = pMsg->m2C;
    pDst->m30 = pMsg->m30;
    pDst->m34 = pMsg->m34;
    pDst->m38 = pMsg->m38;
    pDst->m3C = pMsg->m3C;
    pDst->m40 = pMsg->m40;
    pDst->m44 = pMsg->m44;

    switch (pMsg->m00) {
    case 1:
        switch (pMsg->m04) {
        case 0:
            fn_80309B84(pObj->mp58, 1);
            break;
        case 1:
            fn_803099C8(pObj->mp58, pMsg->m20);
            break;
        case 2:
            fn_80309884(pObj->mp58, pMsg);
            break;
        case 3:
            fn_80309B84(pObj->mp58, 0);
            break;
        }
        break;
    case 2:
        fn_80306DEC(pObj, pMsg);
        break;
    case 3:
        fn_80306D54(pObj, pMsg);
        break;
    case 4:
        fn_80306C74(pObj, pMsg);
        break;
    }
}
