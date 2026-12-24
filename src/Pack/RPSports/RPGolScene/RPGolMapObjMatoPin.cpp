#include <Pack/types_pack.h>

#include <revolution/MTX/mtx.h>
#include <revolution/MTX/mtxvec.h>

#include <nw4r/math.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjMatoPin.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

// Extern Functions
extern "C" void fn_802902CC(RPGolMapObjBase* pObj);
extern "C" void fn_802904BC(void* pObj);
extern "C" void fn_8028EAE0(void* pSys, void* pPos);

// Extern Data
extern void* lbl_804BF860;

// Extern Functions
extern "C" void fn_802908E8(void* pObj, u16 model, const char* pName, int mode,
                            u8 drawScene, u32 viewNo, u32 arg7, u32 arg8,
                            u32 unused);
extern "C" void fn_80290588(RPGolMapObjBase* pObj, u16 model, u32 anm,
                            const char* pName, u32 flag);

// Extern Data
extern "C" u8 lbl_804C3F7D;

// Data
extern "C" const char lbl_8038FAA0[0x60] =
    "G3D/glf_matoPIN.brres\0"
    "glf_matoPIN\0"
    "Gol_matohit_pinlight\0"
    "Gol_matohit_glow\0"
    "Gol_matohit_ring";

const char* lbl_804BE8C8 = lbl_8038FAA0;
const char* lbl_804BE8CC = lbl_8038FAA0 + 0x16;

// Extern Functions
extern "C" void fn_80290580(void* pObj);
extern "C" void fn_802904BC(void* pObj);

/**
 * @brief Constructor
 */
RPGolMapObjMatoPin::RPGolMapObjMatoPin() {
    mpEffects[0] = new RPSysEffect(lbl_8038FAA0 + 0x22, 0, 0);
    mpEffects[1] = new RPSysEffect(lbl_8038FAA0 + 0x37, 0, 0);
    mpEffects[2] = new RPSysEffect(lbl_8038FAA0 + 0x48, 0, 0);
}

/**
 * @brief Sets up this object's model
 *
 * @param pObj Object
 */
extern "C" void fn_802C7234(RPGolMapObjMatoPin* pObj) {
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_804BE8C8, RPGolResourceManager::EArchive_GameCommon);
    fn_802908E8(pObj, model, lbl_804BE8CC, 1, 0, 1, 0x108, 0, 1);
    fn_80290588(pObj, model, RPGrpModelAnm::Anm_Clr, lbl_804BE8CC, 1);
    pObj->mpModel->unk4 = lbl_804C3F7D;
}

/**
 * @brief Clears the flag and resets the frame of the object's animation and its effects
 *
 * @param pObj Object
 */
extern "C" void fn_802C71A4(RPGolMapObjMatoPin* pObj) {
    pObj->unk50 = 0;
    pObj->mpModel->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
    pObj->mpEffects[0]->forceKill();
    pObj->mpEffects[1]->forceKill();
    pObj->mpEffects[2]->forceKill();
}

/**
 * @brief Updates the pin's matrix and passes it to its effects
 *
 * @param pObj Object
 */
extern "C" void fn_802C6F64(RPGolMapObjMatoPin* pObj) {
    if (pObj->unk50 != 0) {
        fn_80290580(pObj);
        const f32 (*pMtx)[4] = pObj->mUnk54;
        if (pMtx != NULL) {
            nw4r::math::VEC3* pDst =
                reinterpret_cast<nw4r::math::VEC3*>(pObj->mMtx);
            const f32 (*pSrc)[4] = pMtx;
            nw4r::math::VEC3* pVec = pObj->mpUnk4C;
            {
                f32 x, y, z;
                z = pSrc[2][0];
                y = pSrc[1][0];
                x = pSrc[0][0];
                pDst[0].x = x;
                pDst[0].y = y;
                pDst[0].z = z;
            }
            {
                f32 x, y, z;
                z = pSrc[2][1];
                y = pSrc[1][1];
                x = pSrc[0][1];
                pDst[1].x = x;
                pDst[1].y = y;
                pDst[1].z = z;
            }
            {
                f32 x, y, z;
                z = pSrc[2][2];
                y = pSrc[1][2];
                x = pSrc[0][2];
                pDst[2].x = x;
                pDst[2].y = y;
                pDst[2].z = z;
            }
            {
                f32 x, y, z;
                z = pSrc[2][3];
                y = pSrc[1][3];
                x = pSrc[0][3];
                pDst[3].x = x;
                pDst[3].y = y;
                pDst[3].z = z;
            }
            PSMTXMultVec(pMtx, (const Vec*)&pObj->mUnk58, (Vec*)pVec);
            fn_802904BC(pObj);
            nw4r::g3d::ScnObj* pScnObj = pObj->mpModel->GetScnObj();
            nw4r::math::MTX34 mtx =
                *pScnObj->GetMtxPtr(nw4r::g3d::ScnObj::MTX_LOCAL);
            pObj->mpEffects[0]->setMtx(mtx);
            mtx._03 = 0.8f * mtx._01 + mtx._03;
            mtx._13 = 0.8f * mtx._11 + mtx._13;
            mtx._23 = 0.8f * mtx._21 + mtx._23;
            pObj->mpEffects[1]->setMtx(mtx);
            pObj->mpEffects[2]->setMtx(mtx);
        } else {
            const nw4r::math::MTX34* pMat = pObj->mpModel->GetScnObj()
                ->GetMtxPtr(nw4r::g3d::ScnObj::MTX_LOCAL);
            pObj->mpEffects[0]->setMtx(*pMat);
            pObj->mpEffects[1]->setMtx(*pMat);
            pObj->mpEffects[2]->setMtx(*pMat);
        }
        pObj->mpEffects[0]->update();
        pObj->mpEffects[1]->update();
        pObj->mpEffects[2]->update();
    }
}

// Extern Data

/**
 * @brief Places this object at the given position
 *
 * @param pObj Object
 * @param pPos Position
 * @param pMtx Placement matrix, or NULL
 */
extern "C" void fn_802C6E84(RPGolMapObjMatoPin* pObj, const nw4r::math::VEC3* pPos,
                            const f32 (*pMtx)[4]) {
    pObj->unk50 = 1;
    pObj->mpEffects[0]->create();
    pObj->mpEffects[1]->create();
    pObj->mpEffects[2]->create();
    nw4r::math::VEC3* pDst = pObj->mpUnk4C;
    pDst->x = pPos->x;
    pDst->y = pPos->y;
    pDst->z = pPos->z;
    if (pMtx != NULL) {
        pObj->mUnk54 = pMtx;
        f32 y = pPos->y;
        y += 0.5f;
        pObj->mUnk58.x = pPos->x;
        pObj->mUnk58.z = pPos->z;
        pObj->mUnk58.y = y;
    } else {
        pObj->mUnk54 = NULL;
    }
    fn_802904BC(pObj);
    fn_8028EAE0(lbl_804BF860, pObj->mpUnk4C);
}

/**
 * @brief Starts this object's pin animation if it is enabled
 *
 * @param pObj Object
 */
extern "C" void fn_802C6E70(RPGolMapObjMatoPin* pObj) {
    if (pObj->unk50 != 0) {
        fn_802902CC(pObj);
    }
}

/**
 * @brief Calls a virtual function and converts its result to an integer
 *
 * @param pObj Object
 */
extern "C" int fn_802C6E28(RPGolMapObjMatoPin* pObj) {
    return (int)pObj->mpModel->GetModelAnm()->GetFrame(RPGrpModelAnm::Anm_Clr,
                                                       0);
}
