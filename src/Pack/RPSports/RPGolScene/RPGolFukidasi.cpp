#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802908E8(RPGolSimulateManagerItem* pItem, u16 model,
                            const char* pName, int mode, u8 drawScene, u32 viewNo,
                            u32 arg7, u32 arg8, u32 unused);
extern "C" void fn_8028FD84(RPGolSimulateManagerItem* pItem, void* pArg,
                            u16* pColor);
extern "C" void fn_8028FBFC(RPGolSimulateManagerItem* pItem, const char* pName,
                            const EGG::ResTIMG* pRes);

// Extern Data
extern "C" RPGolPlayerManager* lbl_804BF8D0;
extern "C" const u8 lbl_804C3F76;
extern "C" const u8 lbl_804C3F7D;
extern "C" const char lbl_8038EC38[];
extern "C" const char* lbl_804BE870;
extern "C" const char* lbl_804BE878;
extern "C" const u8 lbl_8038EC28[];

/**
 * @brief Sets the scale of the balloon's joint and the face it shows
 *
 * @param pMtx Local matrix of the joint the model hands the callback
 */
void RPGolSimulateManagerItem::EditJointLocalMtx(RPGrpModel* /* pModel */,
                                                 u16 /* idx */,
                                                 nw4r::math::MTX34* pMtx,
                                                 nw4r::math::VEC3* /* pScale */) {
    f32 scale = mUnk54 != 0 ? (-1.0f) : 1.0f;

    pMtx->_22 = scale;
    pMtx->_00 = scale;

    RPGrpModel* pModel = mpModel;

    // The face of the balloon is selected by name
    u16 face = pModel->GetJointIndex(lbl_8038EC38 + 0x6F);
    pModel->SetCallbackJointIndex(face);
}

/**
 * @brief Applies the vertical offset of the balloon's face
 *
 * @param pItem Item
 * @param offset Offset to add to the face indices
 */
extern "C" void fn_802B0394(RPGolSimulateManagerItem* pItem, s32 offset) {
    pItem->mpModel->unk3 = lbl_804C3F76 + offset;
    pItem->mpModel->unk4 = lbl_804C3F7D + offset;
}

/**
 * @brief Creates the models of one player's balloon and binds its textures
 *
 * @param pItem Item
 * @param idx Player index
 */
extern "C" void fn_802B0798(RPGolSimulateManagerItem* pItem, s32 idx) {
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_804BE870, RPGolResourceManager::EArchive_GameCommon);

    fn_802908E8(pItem, model, lbl_804BE878, 1, 0, 1, 0x109, 0, 1);

    u16 color[4];
    color[0] = lbl_8038EC28[idx * 4 + 0];
    color[1] = lbl_8038EC28[idx * 4 + 1];
    color[2] = lbl_8038EC28[idx * 4 + 2];
    color[3] = lbl_8038EC28[idx * 4 + 3];
    fn_8028FD84(pItem, NULL, color);

    fn_8028FBFC(pItem, lbl_8038EC38 + 0xAF,
                lbl_804BF8D0->mPlayers[idx].mpUnk2C);

    pItem->mpModel->SetCallback(pItem);
}
