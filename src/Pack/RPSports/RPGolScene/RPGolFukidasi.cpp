#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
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
extern "C" s32 fn_8028ED9C();
extern "C" void fn_8028FCF0(RPGolMapObjBase* pObj, const char* pName, s32 index,
                            const GXColorS10* pPos);
extern "C" f32 fn_8029BD90(RPGolCamera* pThis, const nw4r::math::VEC3* pPos);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);
extern "C" void fn_802904BC(RPGolMapObjBase* pObj);
extern "C" void fn_802902CC(RPGolMapObjBase* pObj);

// Extern Data
extern "C" RPGolPlayerManager* lbl_804BF8D0;
extern "C" RPGolCameraManager* lbl_804BF860;
extern "C" const u8 lbl_804C3F76;
extern "C" const u8 lbl_804C3F7D;
extern "C" const char lbl_8038EC38[];
extern "C" const char* lbl_804BE870;
extern "C" const char* lbl_804BE878;
extern "C" const u8 lbl_8038EC28[];

//! Linear interpolation that falls back to the start value for an empty range
static inline f32 Interp(f32 value, f32 min, f32 max, f32 start, f32 delta) {
    max -= min;
    if (0.0f == max) {
        return start;
    }
    return start + delta * (value - min) / max;
}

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
 * @brief Updates the balloon's fade, scale, matrix and face
 *
 * @param pItem Item
 * @param pObj Simulation object whose position the balloon follows
 */
// TODO(fork): 99.15% scheduling: the draw-group byte store is scheduled
// before the source pointer load; retail loads the source pointer first.
extern "C" void fn_802B03B8(RPGolSimulateManagerItem* pItem,
                            RPGolSimulateManagerObj* pObj) {
    if (fn_8028ED9C() != 0) {
        BOOL visible = lbl_804BF8D0->mpCurrentPlayer->mUnk74 != 0.0f;
        if (visible) {
            return;
        }
    }

    f32 alpha =
        Interp((f32)(s32)pItem->mUnk5C, 0.0f, 30.0f, 255.0f, -255.0f);
    u8 alpha8 = (u8)(s32)alpha;

    GXColorS10 color = {0, 0, 0, alpha8};
    GXColorS10 dummy = {0, 0, 0, (s16)(0.2f * (f32)(s32)alpha8)};

    fn_8028FCF0(pItem, lbl_8038EC38 + 0x78, 1, &color);
    fn_8028FCF0(pItem, lbl_8038EC38 + 0x83, 1, &color);
    fn_8028FCF0(pItem, lbl_8038EC38 + 0x8F, 1, &dummy);
    fn_8028FCF0(pItem, lbl_8038EC38 + 0x9A, 1, &dummy);

    if (pItem->mUnk58 != 0x80000000) {
        pItem->mUnk58--;
    }

    if ((s32)pItem->mUnk58 < 0) {
        if ((s32)pItem->mUnk5C < 30) {
            pItem->mUnk5C++;
        } else {
            return;
        }
    }

    pItem->mpModel->mDrawGroup = 2;
    *pItem->mpUnk4C = *pObj->mpUnk4C;

    f32 dist =
        fn_8029BD90((RPGolCamera*)lbl_804BF860->mp0C, pItem->mpUnk4C);
    if (dist < 0.0f) {
        return;
    }

    f32 scale;
    if (dist < 150.0f) {
        scale = Interp(dist, 0.0f, 150.0f, 0.001f, 14.999f);
        scale = fn_8029683C(scale, 0.001f, 15.0f);
    } else if (dist < 3000.0f) {
        scale = Interp(dist, 3000.0f, 150.0f, 180.0f, -165.0f);
    } else {
        scale = Interp(dist, 3000.0f, 0.0f, 180.0f, -179.999f);
    }

    pItem->mScale.x = scale;
    pItem->mScale.y = scale;
    pItem->mScale.z = scale;

    const f32* pSrc = (const f32*)((RPGolCamera*)lbl_804BF860->mp0C)->mpRow;

    if (pItem->mUnk54 != 0) {
        f32* pDst = pItem->mpUnk48;
        pDst[0] = -pSrc[0];
        pDst[1] = -pSrc[1];
        pDst[2] = -pSrc[2];

        pDst = pItem->mpUnk48;
        pDst[6] = -pSrc[6];
        pDst[7] = -pSrc[7];
        pDst[8] = -pSrc[8];

        pDst = pItem->mpUnk48;
        pDst[3] = pSrc[3];
        pDst[4] = pSrc[4];
        pDst[5] = pSrc[5];
    } else {
        f32* pDst = pItem->mpUnk48;
        for (int i = 0; i < 9; i++) {
            pDst[i] = pSrc[i];
        }
    }

    fn_802904BC(pItem);

    RPGrpModel* pModel = pItem->mpModel;
    u16 face = pModel->GetJointIndex(lbl_8038EC38 + 0xA6);
    pModel->SetCallbackJointIndex(face);

    fn_802902CC(pItem);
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
