// Behaviour-equivalent tier: builds the player's Mii golfer - loads its
// resources, binds body/face/hand models to their animations, registers the
// twelve character animations and stores the three joint indices - written
// from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerModel.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

extern "C" void fn_8029064C(void* pModel, void* pAnm, const char* pName);
extern "C" void fn_801FFE90(void* pObj, void* pArg);

extern char lbl_8038ECF8[];
extern const char* lbl_803C8098[];
extern u16 lbl_804BF928;
extern u16 lbl_804BF92A;
extern u16 lbl_804BF92C;

/**
 * @brief Constructs the player model
 *
 * @param pThis Player model to construct
 */
extern "C" void fn_802B1648(RPGolPlayerModel* pThis) {
    RPSysKokeshiOverloadInfo info;
    info.SetClothesType(5);

    pThis->LoadResource(&info);
    pThis->ApplyLightTexture(0);

    fn_8029064C(pThis->mpUnkBC, pThis->GetBodyModel(), lbl_8038ECF8 + 0xB4);
    fn_8029064C(pThis->mpUnkC0, pThis->GetNigaoeModel(), lbl_8038ECF8 + 0xC0);
    fn_8029064C(pThis->mpUnkC4, pThis->GetLeftHandModel(),
                lbl_8038ECF8 + 0xCC);

    pThis->mpUnkBC->mpModel->CreateBoundingInfo(1);
    pThis->mpUnkC0->mpModel->CreateBoundingInfo(1);
    pThis->mpUnkC4->mpModel->CreateBoundingInfo(1);

    fn_801FFE90(pThis->mpUnkC8, pThis->mpUnkC0->mpModel);

    RPGrpHandle modelIdx = RPGolResourceManager::createModel(
        lbl_8038ECF8 + 0xD8, RPGolResourceManager::EArchive_GameCommon);

    RPGrpModelAnm* pAnm = pThis->mpUnkBC->mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 0xC);

    for (RPGrpModelAnm::AnmIdx i = 0; i < 0xC; i++) {
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, i, modelIdx,
                                lbl_803C8098[i], 0);
        pAnm->Start(RPGrpModelAnm::Anm_Chr, i, 1.0f);

        if (i <= 2 || (i >= 6 && i <= 8)) {
            pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, 1.0f);
        } else {
            pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, 0.0f);
        }
    }

    RPGrpModel* pModel = pThis->mpUnkBC->mpModel;
    pModel->SetCallback(pThis);

    lbl_804BF928 = pModel->GetJointIndex(lbl_8038ECF8 + 0xED);
    lbl_804BF92A = pModel->GetJointIndex(lbl_8038ECF8 + 0xF5);
    lbl_804BF92C = pModel->GetJointIndex(lbl_8038ECF8 + 0xFD);
}
