#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlRandom.h>

#include <cmath>
#include <cstring>
#include <string.h>

// Extern Functions
extern "C" void* __dt__18IRPSysHostIOSocketFv(void* pSocket, int freeFlag);
extern "C" void* __dt__15RP_DEBUG_STUB_1Fv(void* pStub, int freeFlag);

extern "C" void fn_80346B98(void* pState);
extern "C" void fn_80346BA4(u8 * pLane, void* pState);

extern u8 lbl_804BF9D8;
extern u8 lbl_804BF9D9;
extern s32 lbl_804BF9F4;

namespace Bowling {

void fn_8034CFC4(NpcIdleState* pIdleState, int param_2, int param_3);
NpcIdleStateSub* fn_8034C95C(NpcIdleState* pState);
void fn_8034656C(nw4r::math::VEC3* pOut, NpcMovementState* pState, f32 frame);
void fn_803466B0(NpcMovementState* pState, const nw4r::math::VEC3* pPos);
void fn_803466E4(nw4r::math::VEC3* pOut, NpcMovementState* pState, f32 a,
                 f32 b, u8* pFlag);
void fn_803468FC(nw4r::math::VEC3* pOut, NpcMovementState* pState, f32 frame,
                 f32 z, u8* pFlag, f32* pT);
extern "C" void fn_801C37EC(RPGrpModel* pModel, int arg1, int arg2,
                            GXColor* pColor);
extern "C" bool fn_801C3490(void* pCullingCtx,
                            const nw4r::math::VEC3* pCenter, f32 radius);

/**
 * @brief Updates an NPC's movement, animation and models
 *
 * @param pContext NPC context to update
 * @param pCullCtx Culling context used to submit the models
 */
// TODO(fork): 88.42% registers: stack slots and registers of the locals differ; all logic is present.
extern "C" void fn_80332D14(NpcContext* pContext, void* pCullCtx) {
    if (pContext->field_0x44 == 0) {
        return;
    }

    pContext->triggerTransition = 0;
    if (pContext->stateFrameCounter < 0) {
        pContext->stateFrameCounter = 0;
    }

    NpcStates state = pContext->npcState;
    nw4r::math::VEC3 startPos = pContext->pos_0x10;
    f32 targetYaw = pContext->rot_0x1C.y;
    f32 yawOffset = 0.0f;
    f32 yawRate = 0.1f;
    bool smile = false;

    switch (state) {
    case NPC_STATE_IDLE: {
        if (pContext->stateFrameCounter == 0) {
            if (pContext->field_0x4C != 6) {
                pContext->field_0x4C = 6;

                RPGrpModelAnm* pAnm =
                    pContext->mpKokeshi->GetBodyModel()->GetModelAnm();
                f32 rnd = RPUtlRandom::getF32() *
                          (f32)pAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, 6);

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                        RPGrpModelAnm::Anm_Chr, 6, 60.0f, rnd);
                }
            }

            pContext->subStruct.sub.field_0x2C = 1;
            pContext->subStruct.sub.unk_0x8 = lbl_804BF9F4;
        }

        NpcIdleStateSub* pSub = fn_8034C95C(&pContext->subStruct);
        nw4r::math::VEC3 pos;
        fn_803468FC(&pos, pContext->movementState, 0.0f,
                    pContext->targetZPos, &pContext->isHoldingBall, NULL);
        pContext->pos_0x10 = pos + pSub->pos;
        targetYaw = pSub->targetRotation;
        yawRate = pSub->rotationSpeed;
        break;
    }

    case NPC_STATE_WALK_TO_APPROACH_AREA: {
        if (pContext->stateFrameCounter == 0) {
            if (pContext->field_0x4C != 7) {
                pContext->field_0x4C = 7;

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                        RPGrpModelAnm::Anm_Chr, 7, 30.0f, 0.0f);
                }
            }
        }

        f32 t;
        nw4r::math::VEC3 pos;
        fn_803468FC(&pos, pContext->movementState,
                    (f32)pContext->stateFrameCounter, pContext->targetZPos,
                    &pContext->isHoldingBall, &t);
        pContext->pos_0x10 = pos;

        if (pContext->movementState->isMovementComplete != 0) {
            pContext->triggerTransition = 1;

            if (pContext->field_0x4C != 1) {
                pContext->field_0x4C = 1;

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                        RPGrpModelAnm::Anm_Chr, 1, 30.0f, 0.0f);
                }
            }
        } else if (pContext->isHoldingBall != 0 &&
                   pContext->field_0x4C != 0) {
            pContext->field_0x4C = 0;

            RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
            for (int i = 0; i < 2; i++) {
                ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                    RPGrpModelAnm::Anm_Chr, 0, 30.0f, 0.0f);
            }
        }

        yawOffset = 360.0f * std::sin(0.5f * t * 3.14159f);
        if (pContext->flag_A4 == 0) {
            yawOffset *= -1.0f;
        }

        if (pContext->triggerTransition != 0) {
            targetYaw = 180.0f;
        } else {
            nw4r::math::VEC3 diff = pContext->pos_0x10 - startPos;
            if (std::fabs(diff.x) > 0.0f || std::fabs(diff.z) > 0.0f) {
                targetYaw = std::atan2(diff.x, diff.z) * 180.0f / 3.14159f;
            }
        }
        break;
    }

    case NPC_STATE_BOWL: {
        if (pContext->stateFrameCounter == 0) {
            if (pContext->field_0x4C != 2) {
                pContext->field_0x4C = 2;

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                        RPGrpModelAnm::Anm_Chr, 2, 10.0f, 0.0f);
                }
            }

            pContext->pos_0x10.z = 24.0f;
            pContext->field_0x3A = RPUtlRandom::getU32(8) + 110;
        }

        if (pContext->stateFrameCounter == 210) {
            if (pContext->field_0x4C != 3) {
                pContext->field_0x4C = 3;

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->Start(
                        RPGrpModelAnm::Anm_Chr, 3, 0.0f);
                }
            }

            pContext->pos_0x10.z = 4.05f;
        }

        if (pContext->stateFrameCounter > 210) {
            pContext->triggerTransition = 1;
        }

        if (pContext->stateFrameCounter == pContext->field_0x3A) {
            pContext->triggerThrow = 1;
            pContext->isHoldingBall = 0;
        }

        targetYaw = 180.0f;
        break;
    }

    case NPC_STATE_WALK_TO_BALL_RETURN: {
        if (pContext->stateFrameCounter == 0) {
            if (pContext->field_0x4C != 4) {
                pContext->field_0x4C = 4;

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                        RPGrpModelAnm::Anm_Chr, 4, 30.0f, 0.0f);
                }
            }

            nw4r::math::VEC3 pos = pContext->pos_0x10;
            fn_803466B0(pContext->movementState, &pos);
        }

        if (pContext->stateFrameCounter == 55) {
            if (pContext->field_0x4C != 5) {
                pContext->field_0x4C = 5;

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                        RPGrpModelAnm::Anm_Chr, 5, 10.0f, 0.0f);
                }
            }
        }

        if (pContext->stateFrameCounter < 65) {
            break;
        }

        if (pContext->stateFrameCounter == 65) {
            RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
            for (int i = 0; i < 2; i++) {
                RPGrpModelAnm* pAnm =
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm();
                pAnm->Start(RPGrpModelAnm::Anm_Chr, 7,
                            pAnm->GetFrame(RPGrpModelAnm::Anm_Chr, 5));
            }

            pContext->rot_0x1C.y += 180.0f;
        }

        nw4r::math::VEC3 pos;
        fn_803466E4(&pos, pContext->movementState,
                    (f32)(pContext->stateFrameCounter - 65),
                    pContext->targetZPos, &pContext->isHoldingBall);
        pContext->pos_0x10 = pos;

        if (pContext->movementState->isMovementComplete != 0) {
            pContext->triggerTransition = 1;

            if (pContext->field_0x4C != 1) {
                pContext->field_0x4C = 1;

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                        RPGrpModelAnm::Anm_Chr, 1, 30.0f, 0.0f);
                }
            }
        } else if (pContext->stateFrameCounter > 185) {
            if (pContext->field_0x4C != 0) {
                pContext->field_0x4C = 0;

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                        RPGrpModelAnm::Anm_Chr, 0, 30.0f, 0.0f);
                }
            }
        }

        if (pContext->triggerTransition != 0) {
            targetYaw = 180.0f;
        } else {
            nw4r::math::VEC3 diff = pContext->pos_0x10 - startPos;
            if (std::fabs(diff.x) > 0.0f || std::fabs(diff.z) > 0.0f) {
                targetYaw = std::atan2(diff.x, diff.z) * 180.0f / 3.14159f;
            }
        }

        if (pContext->stateFrameCounter < 185) {
            yawRate = 0.01f;
        }
        break;
    }

    case NPC_STATE_WALK_BACK_TO_SEAT: {
        s32 boundary = (pContext->flag_A5 != 0) ? 131 : 65;

        if (pContext->stateFrameCounter == 0) {
            if (pContext->field_0x4C != 4) {
                pContext->field_0x4C = 4;

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                        RPGrpModelAnm::Anm_Chr, 4, 30.0f, 0.0f);
                }
            }

            nw4r::math::VEC3 pos = pContext->pos_0x10;
            fn_803466B0(pContext->movementState, &pos);
        }

        if (pContext->stateFrameCounter == 55 &&
            pContext->flag_A5 != 0 && pContext->field_0x4C != 8) {
            pContext->field_0x4C = 8;

            RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
            for (int i = 0; i < 2; i++) {
                ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                    RPGrpModelAnm::Anm_Chr, 8, 30.0f, 0.0f);
            }
        }

        if (pContext->flag_A5 != 0 && pContext->stateFrameCounter > 55) {
            smile = true;
        }

        if (pContext->stateFrameCounter == boundary - 10) {
            if (pContext->field_0x4C != 5) {
                pContext->field_0x4C = 5;

                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    ppKokeshi[i]->GetBodyModel()->GetModelAnm()->StartBlend(
                        RPGrpModelAnm::Anm_Chr, 5, 10.0f, 0.0f);
                }
            }
        }

        if (pContext->stateFrameCounter >= boundary) {
            if (pContext->stateFrameCounter == boundary) {
                RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
                for (int i = 0; i < 2; i++) {
                    RPGrpModelAnm* pAnm =
                        ppKokeshi[i]->GetBodyModel()->GetModelAnm();
                    pAnm->Start(RPGrpModelAnm::Anm_Chr, 7,
                                pAnm->GetFrame(RPGrpModelAnm::Anm_Chr, 5));
                }

                pContext->rot_0x1C.y -= 180.0f;
            }

            nw4r::math::VEC3 pos;
            fn_8034656C(&pos, pContext->movementState,
                        (f32)(pContext->stateFrameCounter - boundary));
            pContext->pos_0x10 = pos;

            if (pContext->movementState->isMovementComplete != 0) {
                pContext->triggerTransition = 1;
                pContext->npcState = NPC_STATE_IDLE;
                pContext->stateFrameCounter = -1;
            }

            nw4r::math::VEC3 diff = pContext->pos_0x10 - startPos;
            if (std::fabs(diff.x) > 0.0f || std::fabs(diff.z) > 0.0f) {
                targetYaw = std::atan2(diff.x, diff.z) * 180.0f / 3.14159f;
            }
        }

        if (pContext->stateFrameCounter < boundary + 120) {
            yawRate = 0.01f;
        }
        break;
    }

    default:
        break;
    }

    if (std::fabs(targetYaw - pContext->rot_0x1C.y) >
        std::fabs(targetYaw + 360.0f - pContext->rot_0x1C.y)) {
        targetYaw += 360.0f;
    }
    if (std::fabs(targetYaw - pContext->rot_0x1C.y) >
        std::fabs(targetYaw - 360.0f - pContext->rot_0x1C.y)) {
        targetYaw -= 360.0f;
    }

    pContext->rot_0x1C.y += yawRate * (targetYaw - pContext->rot_0x1C.y);
    pContext->stateFrameCounter++;

    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 rotMtx;
    PSMTXIdentity(mtx);
    PSMTXTransApply(mtx, mtx, pContext->pos_0x10.x, pContext->pos_0x10.y,
                    pContext->pos_0x10.z);
    MTX34RotXYZFIdx(&rotMtx, NW4R_MATH_DEG_TO_FIDX(pContext->rot_0x1C.x),
                    NW4R_MATH_DEG_TO_FIDX(pContext->rot_0x1C.y + yawOffset),
                    NW4R_MATH_DEG_TO_FIDX(pContext->rot_0x1C.z));
    PSMTXConcat(mtx, rotMtx, mtx);

    nw4r::math::MTX34 flipMtx = mtx;
    flipMtx._10 *= -1.0f;
    flipMtx._11 *= -1.0f;
    flipMtx._12 *= -1.0f;
    flipMtx._13 *= -1.0f;

    nw4r::math::VEC3 scale(0.7f, 0.7f, 0.7f);

    RPSysKokeshiManager::ChangeExpression(
        pContext->mpKokeshi->GetNigaoeModel(),
        smile ? RFLExp_Smile : RFLExp_Normal);

    RPSysKokeshi** ppKokeshi = &pContext->mpKokeshi;
    for (int i = 0; i < 2; i++) {
        RPSysKokeshi* pKokeshi = ppKokeshi[i];
        nw4r::math::MTX34 leftMtx;
        nw4r::math::MTX34 rightMtx;
        nw4r::math::MTX34 headMtx;

        if (pKokeshi->GetBodyModel()->GetScnObj() != NULL) {
            pKokeshi->GetBodyModel()->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, i == 0 ? &mtx : &flipMtx);
        }
        pKokeshi->GetBodyModel()->SetBaseScale(scale);
        pKokeshi->GetBodyModel()->UpdateFrame();

        if (pContext->npcState == NPC_STATE_IDLE && lbl_804BF9D8 == 0) {
            continue;
        }

        pKokeshi->GetBodyModel()->Calc();
        pKokeshi->GetHeadJointMtx((EGG::Matrix34f*)&headMtx);
        pKokeshi->GetLeftHandJointMtx((EGG::Matrix34f*)&leftMtx);
        pKokeshi->GetRightHandJointMtx((EGG::Matrix34f*)&rightMtx);

        if (i == 0 && pContext->pos_0x10.z < 47.0f) {
            nw4r::math::MTX34 handMtx = mtx;
            handMtx._03 = 0.25f * leftMtx._03 + 0.5f * headMtx._03 +
                          0.25f * rightMtx._03;
            handMtx._13 = 0.01f;
            handMtx._23 = 0.25f * leftMtx._23 + 0.5f * headMtx._23 +
                          0.25f * rightMtx._23;

            if (pContext->field_0xC->GetScnObj() != NULL) {
                pContext->field_0xC->GetScnObj()->SetMtx(
                    nw4r::g3d::ScnObj::MTX_LOCAL, &handMtx);
            }
            pContext->field_0xC->SetBaseScale(scale);
            pContext->field_0xC->UpdateFrame();
            pContext->field_0xC->Calc();
            pContext->field_0xC->Entry();

            f32 t = pContext->pos_0x10.z - 45.5f;
            t *= 0.6667f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            if (t < 0.0f) {
                t = 0.0f;
            }

            GXColor color;
            color.r = 0;
            color.g = 0;
            color.b = 0;
            color.a = (u8)(s32)((1.0f - t) * 60.0f);
            fn_801C37EC(pContext->field_0xC, 0, 0, &color);
        }

        if (pContext->flag_A4 == 0) {
            nw4r::math::MTX34 mirrorZ(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                      0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f);
            PSMTXConcat(headMtx, mirrorZ, headMtx);
            PSMTXConcat(leftMtx, mirrorZ, leftMtx);
            PSMTXConcat(rightMtx, mirrorZ, rightMtx);
        }

        if (i != 0) {
            nw4r::math::MTX34 mirrorX(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                      0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
            PSMTXConcat(headMtx, mirrorX, headMtx);
        }

        if (pKokeshi->GetNigaoeModel()->GetScnObj() != NULL) {
            pKokeshi->GetNigaoeModel()->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, &headMtx);
        }
        pKokeshi->GetNigaoeModel()->SetBaseScale(scale);
        pKokeshi->GetNigaoeModel()->UpdateFrame();
        pKokeshi->GetNigaoeModel()->Calc();

        if (pKokeshi->GetLeftHandModel()->GetScnObj() != NULL) {
            pKokeshi->GetLeftHandModel()->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, &leftMtx);
        }
        pKokeshi->GetLeftHandModel()->SetBaseScale(scale);
        pKokeshi->GetLeftHandModel()->UpdateFrame();
        pKokeshi->GetLeftHandModel()->Calc();

        if (pKokeshi->GetRightHandModel()->GetScnObj() != NULL) {
            pKokeshi->GetRightHandModel()->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, &rightMtx);
        }
        pKokeshi->GetRightHandModel()->SetBaseScale(scale);
        pKokeshi->GetRightHandModel()->UpdateFrame();
        pKokeshi->GetRightHandModel()->Calc();

        if (i == 1 && lbl_804BF9D9 == 0 && pContext->pos_0x10.z > 55.0f) {
            continue;
        }

        for (int j = 0; j < 4; j++) {
            RPGrpModel* pModel = NULL;
            if (j == 0) {
                pModel = pKokeshi->GetBodyModel();
            }
            if (j == 1) {
                pModel = pKokeshi->GetNigaoeModel();
            }
            if (j == 2) {
                pModel = pKokeshi->GetLeftHandModel();
            }
            if (j == 3) {
                pModel = pKokeshi->GetRightHandModel();
            }

            EGG::ModelBoundingInfo::SphereShape& rSphere =
                pModel->GetBoundingInfo()->getShapeSphere();
            f32 radius =
                (pContext->field_0x4C == 2 && j == 0) ? 3.0f : 1.0f;
            if (fn_801C3490(pCullCtx, &rSphere.center,
                            rSphere.r * radius)) {
                pModel->Entry();
            }
        }
    }
}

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
extern "C" void fn_803344BC(NpcContext* pContext, RPSysKokeshi* pKokeshi,
                            RPSysKokeshi* pUnk) {
    pContext->mpKokeshi = pKokeshi;
    pContext->field_0x8 = pUnk;

    NpcMovementState* pState = new NpcMovementState();

    pContext->movementState = pState;
    pContext->field_0x28 = 0.0f;
}

/**
 * @brief Processes the models of both NPCs of a lane
 *
 * @param pContext NPC context of the lane
 * @param pUnk Second processing parameter
 */
extern "C" void fn_803343A4(NpcContext* pContext, RPGrpModel* pUnk) {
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
 * @brief Destructor
 */
NpcMovementState::~NpcMovementState() {}

/**
 * @brief Destroys and optionally frees an NPC context
 *
 * @param pContext NPC context to destroy
 * @param freeFlag Whether the context should be freed
 * @return Destroyed context
 */
/**
 * @brief Destructor
 */
NpcContext::~NpcContext() {}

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
