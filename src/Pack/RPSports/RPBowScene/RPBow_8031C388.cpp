#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <egg/math.h>

#include <nw4r/g3d.h>

// Declarations of data in other units
extern f32 gLaneXOffsets__7Bowling[];

/**
 * @brief Positions and submits the models of this object
 *
 * @param pObj Object operated on
 */
// TODO(fork): 99.59% registers: in the second pass the offsets walk sits in r28 against retail's
// r30 and the element address in r30 against r28, which also moves the walk's increment past the
// compare.
extern "C" void fn_8031ECB4(Unk803CA430* pObj) {
    EGG::Matrix34f mtx;
    PSMTXIdentity(mtx);

    for (s32 i = 0; i < 4; i++) {
        if (pObj->drawFlags & (1 << i)) {
            nw4r::g3d::ScnObj* pScnObj = pObj->pLaneModels[i]->GetScnObj();

            if (pScnObj != NULL) {
                pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
            }

            pObj->pLaneModels[i]->UpdateFrame();
            pObj->pLaneModels[i]->Calc();
            pObj->pLaneModels[i]->Entry();
        }
    }

    if (pObj->drawFlags & 1) {
        const f32* pOffsets = gLaneXOffsets__7Bowling;
        for (s32 i = 0; i < 4; i++, pOffsets++) {
            RPGrpModel*& rModel = pObj->pModels[i == pObj->modelIndex][i];

            mtx[0][3] = *pOffsets;

            nw4r::g3d::ScnObj* pScnObj = rModel->GetScnObj();

            if (pScnObj != NULL) {
                pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
            }

            rModel->UpdateFrame();
            rModel->Calc();
            rModel->Entry();
        }
    }

    if (pObj->drawFlags & 2) {
        for (s32 i = 0; i < 2; i++) {
            mtx[0][3] = i == 0 ? -pObj->pairOffset : pObj->pairOffset;

            nw4r::g3d::ScnObj* pScnObj = pObj->pPairModels[i * 2]->GetScnObj();

            if (pScnObj != NULL) {
                pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
            }

            pObj->pPairModels[i * 2]->UpdateFrame();
            pObj->pPairModels[i * 2]->Calc();
            pObj->pPairModels[i * 2]->Entry();

            EGG::Matrix34f mirror = mtx;
            mirror._10 *= -1.0f;
            mirror._11 *= -1.0f;
            mirror._12 *= -1.0f;
            mirror._13 *= -1.0f;

            pScnObj = pObj->pPairModels[i * 2 + 1]->GetScnObj();

            if (pScnObj != NULL) {
                pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mirror);
            }

            pObj->pPairModels[i * 2 + 1]->UpdateFrame();
            pObj->pPairModels[i * 2 + 1]->Calc();
            pObj->pPairModels[i * 2 + 1]->Entry();
        }
    }
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8031EFE0() {}

/**
 * @brief Resets the animation state of this object
 *
 * @param pObj Object operated on
 */
extern "C" void fn_8031EF2C(Unk803CA430* pObj) {
    pObj->drawFlags = 1;
    pObj->modelIndex = 0;
    pObj->pairOffset = 0.0f;
}

/**
 * @brief Sets one entry of two arrays of this object
 *
 * @param pObj Object operated on
 * @param index Entry index
 * @param pModelA Model stored in the first row
 * @param pModelB Model stored in the second row
 */
extern "C" void fn_8031EF48(Unk803CA430* pObj, u32 index, RPGrpModel* pModelA,
                           RPGrpModel* pModelB) {
    pObj->pModels[0][index] = pModelA;
    pObj->pModels[1][index] = pModelB;
}

/**
 * @brief Copies the model parameters of this object
 *
 * @param pObj Object operated on
 * @param pLane0 Model 0 of the lane row
 * @param pLane1 Model 1 of the lane row
 * @param pLane2 Model 2 of the lane row
 * @param pLane3 Model 3 of the lane row
 * @param pPair0 Model 0 of the pair row
 * @param pPair2 Model 2 of the pair row
 * @param pPair1 Model 1 of the pair row
 * @param pPair3 Model 3 of the pair row
 */
extern "C" void fn_8031EF5C(Unk803CA430* pObj, RPGrpModel* pLane0,
                           RPGrpModel* pLane1, RPGrpModel* pLane2,
                           RPGrpModel* pLane3, RPGrpModel* pPair0,
                           RPGrpModel* pPair2, RPGrpModel* pPair1,
                           RPGrpModel* pPair3) {
    pObj->pLaneModels[0] = pLane0;
    pObj->pLaneModels[1] = pLane1;
    pObj->pLaneModels[2] = pLane2;
    pObj->pLaneModels[3] = pLane3;
    pObj->pPairModels[0] = pPair0;
    pObj->pPairModels[2] = pPair2;
    pObj->pPairModels[1] = pPair1;
    pObj->pPairModels[3] = pPair3;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk803CA430* fn_8031EF84(Unk803CA430* pObj, int freeFlag) {
    if (pObj != NULL) {
        pObj->Unk803CA430::~Unk803CA430();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
