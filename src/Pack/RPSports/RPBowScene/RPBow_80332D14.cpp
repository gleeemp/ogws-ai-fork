#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPUtility/RPUtlRandom.h>

#include <cstring>

// Extern Functions
extern "C" void* __ct__18IRPSysHostIOSocketFv(void* pSocket);
extern "C" void* __dt__18IRPSysHostIOSocketFv(void* pSocket, int freeFlag);
extern "C" void* __dt__15RP_DEBUG_STUB_1Fv(void* pStub, int freeFlag);
extern "C" void* __nw__FUl(u32 size);

extern "C" void fn_80346B98(void* pState);
extern "C" void fn_80346BA4(u8 * pLane, void* pState);

extern u8 lbl_804BF9D8;
extern u8 lbl_804BF9D9;

// Extern Data
extern void* lbl_803CA700[];

namespace Bowling {

void fn_8034CFC4(NpcIdleState* pIdleState, int param_2, int param_3);

/**
 * @brief Resets an NPC context before a throw
 *
 * @param pContext NPC context to reset
 */
void fn_80334270(NpcContext* pContext) {
    memset(&pContext->npcState, 0, 0x14);

    pContext->rot_0x1C.x = 0.0f;
    pContext->rot_0x1C.y = 180.0f + 40.0f * RPUtlRandom::getF32() - 20.0f;
    pContext->rot_0x1C.z = 0.0f;

    pContext->field_0x44 = 1;
    pContext->field_0x4C = -1;

    lbl_804BF9D8 = 0;
    fn_8034CFC4(&pContext->subStruct, pContext->laneIdx + 1, pContext->npcIdx);
    lbl_804BF9D9 = 1;
}

/**
 * @brief Calculates the ball transform of an NPC
 *
 * @param[out] pMtx Output matrix
 * @param pContext NPC context
 */
void CalculateNpcBallTransform(nw4r::math::MTX34* pMtx,
                               const NpcContext* pContext) {
    if (pContext->npcState == 0) {
        nw4r::math::MTX34 mtx(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                             0.0f, 0.0f, 1.0f, 9999.0f);
        *pMtx = mtx;
        return;
    }

    EGG::Matrix34f handMtx;
    pContext->mpKokeshi->GetRightHandJointMtx(&handMtx);

    nw4r::math::VEC3 trans(0.0f, -1.2f, 0.6f);
    nw4r::math::VEC3 rot(0.0f, 90.0f, 180.0f);

    nw4r::math::MTX34 rotMtx;
    MTX34RotXYZFIdx(&rotMtx, NW4R_MATH_DEG_TO_FIDX(rot.x),
                    NW4R_MATH_DEG_TO_FIDX(rot.y),
                    NW4R_MATH_DEG_TO_FIDX(rot.z));

    nw4r::math::MTX34 transMtx;
    PSMTXIdentity(transMtx);
    PSMTXTransApply(transMtx, transMtx, trans.x, trans.y, trans.z);
    PSMTXConcat(transMtx, rotMtx, transMtx);
    PSMTXConcat(handMtx, transMtx, transMtx);

    *pMtx = transMtx;
}

/**
 * @brief Initializes the motion state of an NPC to a fresh state
 *
 * @param pContext NPC context to reset
 */
extern "C" void fn_8033435C(NpcContext* pContext) {
    memset(&pContext->npcState, 0, 0x14);

    pContext->field_0x44 = 0;
    pContext->pos_0x10.z = 9999.0f;
}

/**
 * @brief Sets up the models and the movement state of an NPC
 *
 * @param pContext NPC context to set up
 * @param pKokeshi Avatar model of the NPC
 * @param pUnk Third setup parameter
 */
extern "C" void fn_803344BC(NpcContext* pContext, void* pKokeshi, void* pUnk) {
    pContext->mpKokeshi = static_cast<RPSysKokeshi*>(pKokeshi);
    pContext->field_0x8 = pUnk;

    NpcMovementState* pState =
        static_cast<NpcMovementState*>(__nw__FUl(sizeof(NpcMovementState)));

    if (pState != NULL) {
        __ct__18IRPSysHostIOSocketFv(pState);
        *reinterpret_cast<void**>(pState) = static_cast<void*>(lbl_803CA700);
    }

    pContext->movementState = pState;
    pContext->field_0x28 = 0.0f;
}

/**
 * @brief Processes the models of both NPCs of a lane
 *
 * @param pContext NPC context of the lane
 * @param pUnk Second processing parameter
 */
extern "C" void fn_803343A4(NpcContext* pContext, void* pUnk) {
    struct KokeshiModels {
        u8 pad_0x00[0xA4];             // at 0x0
        RPGrpModel* mpNigaoeModel;     // at 0xA4
        RPGrpModel* mpBodyModel;       // at 0xA8
        RPGrpModel* mpLeftHandModel;   // at 0xAC
        RPGrpModel* mpRightHandModel;  // at 0xB0
    };

    void** ppKokeshi = reinterpret_cast<void**>(pContext);

    for (int i = 0; i < 2; i++, ppKokeshi++) {
        reinterpret_cast<KokeshiModels*>(ppKokeshi[1])
            ->mpBodyModel->CreateBoundingInfo(1);
        reinterpret_cast<KokeshiModels*>(ppKokeshi[1])
            ->mpNigaoeModel->CreateBoundingInfo(1);
        reinterpret_cast<KokeshiModels*>(ppKokeshi[1])
            ->mpLeftHandModel->CreateBoundingInfo(1);
        reinterpret_cast<KokeshiModels*>(ppKokeshi[1])
            ->mpRightHandModel->CreateBoundingInfo(1);
    }

    pContext->field_0xC = pUnk;
}

/**
 * @brief Destroys and optionally frees an NPC movement state
 *
 * @param pState Movement state to destroy
 * @param freeFlag Whether the state should be freed
 * @return Destroyed state
 */
extern "C" void* fn_80334524(NpcMovementState* pState, int freeFlag) {
    if (pState != NULL) {
        __dt__18IRPSysHostIOSocketFv(pState, 0);

        if (freeFlag > 0) {
            ::operator delete(pState);
        }
    }

    return pState;
}

/**
 * @brief Destroys and optionally frees an NPC context
 *
 * @param pContext NPC context to destroy
 * @param freeFlag Whether the context should be freed
 * @return Destroyed context
 */
extern "C" void* fn_8033457C(NpcContext* pContext, int freeFlag) {
    if (pContext != NULL) {
        void* pIdleState = &pContext->subStruct;

        if (pIdleState != NULL) {
            __dt__18IRPSysHostIOSocketFv(pIdleState, 0);
        }

        if (pContext != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pContext, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pContext);
        }
    }

    return pContext;
}

/**
 * @brief Updates the lane of an NPC
 *
 * @param pLane Lane to update
 * @param pContext NPC context of the NPC
 */
void UpdateNpcLane(u8* pLane, const NpcContext* pContext) {
    fn_80346BA4(pLane, pContext->movementState);
}

/**
 * @brief Initializes the lane and seat of an NPC
 *
 * @param pContext NPC context to initialize
 * @param laneIdx Index of the lane the NPC bowls on
 * @param npcIdx Index of the NPC on its lane
 */
void InitNpcContext(NpcContext* pContext, int laneIdx, int npcIdx) {
    fn_80346B98(pContext->movementState);

    pContext->flag_51 = 0;

    if (laneIdx == 1 && npcIdx == 0) {
        pContext->flag_51 = 1;
    }

    pContext->laneIdx = laneIdx;
    pContext->npcIdx = npcIdx;
}

} // namespace Bowling
