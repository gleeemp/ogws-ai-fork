#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>

// Declarations of functions defined in other units
extern "C" void fn_801BE340(void* pObj);
extern "C" void fn_8022BC38(Unk803C4358* pObj);
extern "C" void fn_8022BCFC(Unk803C4358* pObj);

/**
 * @brief Loads the models of the pool's nodes and starts their animations
 *
 * @param pObj Object owning the pool
 */
extern "C" void fn_8022B3DC(Unk803C4314* pObj) {
    s32 i;

    for (i = 0x2F; i >= 0; i--) {
        fn_8022BCFC(pObj->mpPool->mpObject[i]);
    }
}

/**
 * @brief Moves the nodes of one list into the other for an amount
 *
 * @param pObj Object owning the pool
 * @param value Amount
 */
extern "C" void fn_8022AC7C(Unk803C4314* pObj, f32 value) {
    s32 count;

    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }

    count = (s32)(value * 43.0f) + 5;

    while (--count >= 0) {
        pObj->mpPool->Acquire();
    }
}

/**
 * @brief Updates the visible flag and the transform of every node of the pool
 *
 * @param pObj Object owning the pool
 */
extern "C" void fn_8022ABFC(Unk803C4314* pObj) {
    Unk803C4358* pNode;
    pObj->mpPool->mpActiveList->Rewind();

    while ((pNode = pObj->mpPool->mpActiveList->Next()) != NULL) {
        fn_8022BC38(pNode);
    }
}

/**
 * @brief Enters the models of the pool's visible nodes into the draw list
 *
 * @param pObj Object owning the pool
 */
extern "C" void fn_8022AB5C(Unk803C4314* pObj) {
    Unk803C4358* pNode;
    pObj->mpPool->mpActiveList->Rewind();

    while ((pNode = pObj->mpPool->mpActiveList->Next()) != NULL) {
        if (pNode->mUnk18 != 0) {
            fn_801BE340(pNode->mpUnk0C);
            fn_801BE340(pNode->mpUnk08);
        }
    }
}

/**
 * @brief Starts a blended animation on every node, then marks every node
 *
 * @param pObj Object owning the pool
 */
extern "C" void fn_8022A988(Unk803C4314* pObj) {
    Unk803C4358* pNode;

    pObj->mpPool->mpActiveList->Rewind();

    while ((pNode = pObj->mpPool->mpActiveList->Next()) != NULL) {
        RPGrpModelAnm* pAnm = pNode->mpUnk0C->mpModel->GetModelAnm();

        s32 numFrame = pAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, 0);

        pAnm->StartBlend(RPGrpModelAnm::Anm_Chr, 1, 10.0f,
                         (f32)numFrame * RPTnsRandom::getF32());
    }

    pObj->mpPool->mpActiveList->Rewind();

    while ((pNode = pObj->mpPool->mpActiveList->Next()) != NULL) {
        pNode->mUnk1C |= 1;
    }
}

// Extern Data (fn_8022AD90)
extern "C" f32 lbl_804A4770[3];
extern "C" f32 lbl_804A4788[3];

/**
 * @brief Makes every node of the pool free
 *
 * @param pPool Pool
 */
static inline void ResetPool(Unk803C4308* pPool) {
    pPool->Reset();
}

/**
 * @brief Moves the second model of the node
 *
 * @param pEntry Node
 * @param rPos Position
 * @param rRot Rotation
 */
static inline void PlaceEntry(Unk803C4358* pEntry, const nw4r::math::VEC3& rPos,
                              const nw4r::math::MTX33& rRot) {
    pEntry->mpUnk0C->mVec08 = rPos;
    pEntry->mpUnk0C->mMtx14 = rRot;
}

/**
 * @brief Resets the pool's lists and randomly places its entries
 *
 * @param pOuter Object owning the pool
 */
extern "C" void fn_8022AD90(Unk803C4314* pOuter) {
    s32 i;
    s32 order[0x30];
    nw4r::math::VEC3 pos;
    nw4r::math::MTX33 mtx;

    ResetPool(pOuter->mpPool);

    i = 0x2f;
    do {
        Unk803C4358* pEntry = pOuter->mpPool->GetObject(i);

        pEntry->mUnk10 = 0.0f;
        pEntry->mUnk14 = 0.0f;
        pEntry->mUnk18 = 0;
        pEntry->mUnk1C = 0;
        pEntry->mUnk20.x = lbl_804A4770[0];
        pEntry->mUnk20.y = lbl_804A4770[1];
        pEntry->mUnk20.z = lbl_804A4770[2];

        RPGrpModelAnm* pAnm = pEntry->mpUnk0C->mpModel->GetModelAnm();
        s32 numFrame = pAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, 0);

        pAnm->Start(RPGrpModelAnm::Anm_Chr, 0,
                    (f32)numFrame * RPTnsRandom::getF32());
    } while (--i >= 0);

    s32* pOrder = order;
    i = 0x2f;
    do {
        *pOrder++ = i;
    } while (--i >= 0);

    i = 0x2f;
    do {
        s32 j = RPTnsRandom::getS32(i);
        s32 atI = order[i];
        s32 atJ = order[j];
        order[j] = atI;
        order[i] = atJ;
    } while (--i >= 1);

    f32 z = -160.0f;
    f32 step = 320.0f / 23.0f;

    i = 0x2f;
    do {
        Unk803C4358* pEntry = pOuter->mpPool->GetObject(order[i]);

        pos.x = 102.0f;
        pos.y = 0.0f;
        pos.z = z;
        pos.x += 2.0f * RPTnsRandom::getSignedF32();
        pos.z += 3.0f * RPTnsRandom::getSignedF32();

        mtx._20 = -1.0f;
        mtx._21 = 0.0f;
        mtx._22 = 0.0f;
        mtx._00 = 0.0f;
        mtx._01 = 0.0f;
        mtx._02 = 1.0f;
        mtx._10 = lbl_804A4788[0];
        mtx._11 = lbl_804A4788[1];
        mtx._12 = lbl_804A4788[2];

        PlaceEntry(pEntry, pos, mtx);

        z += step;
    } while (--i >= 0x18);

    z = -160.0f;
    do {
        Unk803C4358* pEntry = pOuter->mpPool->GetObject(order[i]);

        pos.x = -102.0f;
        pos.y = 0.0f;
        pos.z = z;
        pos.x += 2.0f * RPTnsRandom::getSignedF32();
        pos.z += 3.0f * RPTnsRandom::getSignedF32();

        mtx._20 = 1.0f;
        mtx._21 = 0.0f;
        mtx._22 = 0.0f;
        mtx._00 = 0.0f;
        mtx._01 = 0.0f;
        mtx._02 = -1.0f;
        mtx._10 = lbl_804A4788[0];
        mtx._11 = lbl_804A4788[1];
        mtx._12 = lbl_804A4788[2];

        PlaceEntry(pEntry, pos, mtx);

        z += step;
    } while (--i >= 0);
}
