// Behaviour-equivalent tier: applies the chosen hands and moves to the next step.
#include <decomp/decomp.h>

#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysPlayerSelectScene.h>
#include <Pack/RPSystem/RPSportsPlayerData.h>

/**
 * @brief Sub-object at 0x80 of the player select scene, as seen by this unit
 */
struct Unk801D80 {
    u8 pad_00[0x4];  // at 0x0
    s32 field_0x04; // at 0x4
    u8 pad_08[0x4];  // at 0x8
    s32 field_0x0C; // at 0xC
    s32 field_0x10; // at 0x10
};

extern "C" RPSportsPlayerSelectMenu* lbl_804BF700;
extern "C" s32 fn_801E53EC(void* pObj);
extern "C" s32 fn_801E5348(void* pObj, s32 idx);
extern "C" s32 fn_801E53D8(void* pObj);
extern "C" void fn_801D67BC(void* pObj, s32 idx);
extern "C" void fn_801D9BC0(void* pObj);
extern "C" void fn_801D3720(RPSysPlayerSelectScene* pObj, s32 state, s32 flag);

/**
 * @brief Sets the hand of the selected player and moves to the next step
 *
 * @param pObj Scene
 */
extern "C" void fn_801D3C48(RPSysPlayerSelectScene* pObj) {
    RPSportsPlayerSelectMenu* pMenu = lbl_804BF700;

    pMenu->VF_0x14();
    fn_801D67BC(pObj->mpUnk74, pObj->mPlayer);
    fn_801D9BC0(pObj->mpUnk88);

    if (fn_801E53EC(pMenu)) {
        RPSportsPlayerData* pData = RPSysPlayerMgr::instance()
                                        ->getPlayer(pObj->mPlayer)
                                        .getSportsPlayerData();

        pData->setHandPrimary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 0),
            RPSportsPlayerData::ESport_Tns);
        pData->setHandPrimary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 1),
            RPSportsPlayerData::ESport_Bsb);
        pData->setHandSecondary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 2),
            RPSportsPlayerData::ESport_Bsb);
        pData->setHandPrimary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 3),
            RPSportsPlayerData::ESport_Box);
        pData->setHandPrimary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 4),
            RPSportsPlayerData::ESport_Gol);
        pData->setHandPrimary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 5),
            RPSportsPlayerData::ESport_Bow);

        if (pObj->mPlayer + 1 >= pObj->mpUnk80->field_0x10 + 1) {
            fn_801D3720(pObj, 0xB, 1);
        } else {
            fn_801D3720(pObj, 4, 1);
        }
    } else if (fn_801E53D8(pMenu)) {
        pObj->mState = 3;
    }
}
