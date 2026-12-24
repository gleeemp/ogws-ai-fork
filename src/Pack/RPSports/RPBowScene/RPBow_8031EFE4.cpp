#include <Pack/RPKernel.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>
#include <string.h>

// Declarations of functions defined in other units
extern "C" void fn_801FFD00(Unk801FE230Expression* pExpression);
extern "C" void fn_801C37EC(RPGrpModel* pModel, int arg1, int arg2,
                            GXColor color);

// Declarations of functions defined in this unit
extern "C" void fn_8031FEB8(Bowling::NpcLaneDataHolder* pObj);

extern "C" Unk803CA570* lbl_804BF9A8;

//! Frame count of the shadow animation (value 30 in retail's .sdata2)
extern "C" const int lbl_804C5D50;

/**
 * @brief Interpolates one column of a table of pairs
 */
static inline f32 LerpTableX(const nw4r::math::VEC2* pTable, f32 t) {
    f32 frac = t - (int)t;
    return frac * (pTable[(int)t + 1].x - pTable[(int)t].x) + pTable[(int)t].x;
}

static inline f32 LerpTableY(const nw4r::math::VEC2* pTable, f32 t) {
    f32 frac = t - (int)t;
    return frac * (pTable[(int)t + 1].y - pTable[(int)t].y) + pTable[(int)t].y;
}

/**
 * @brief Wraps an angle in degrees to [-180, 180]
 */
static inline f32 WrapDegrees(f32 angle) {
    while (angle > 180.0f) {
        angle -= 360.0f;
    }
    while (angle < -180.0f) {
        angle += 360.0f;
    }
    return angle;
}

/**
 * @brief Gets a full turn from a half turn
 */
static inline f32 FullTurn(f32 half) {
    return half + half;
}

// TODO(fork): 92% scheduling: the matrix math matches, the register order of
// the PSMTX calls does not.
extern "C" void fn_8031EFE4(nw4r::math::MTX34* pOut,
                            const Bowling::NpcLaneDataHolder* pObj) {
    EGG::Matrix34f handMtx;
    pObj->mpKokeshi[pObj->field_0x08][0]->GetRightHandJointMtx(&handMtx);

    nw4r::math::MTX34 rotMtx;
    nw4r::math::VEC3 pos(0.6f, 0.0f, -1.2f);
    nw4r::math::VEC3 rot(-90.0f, 0.0f, 180.0f);

    MTX34RotXYZFIdx(&rotMtx, NW4R_MATH_DEG_TO_FIDX(rot.x),
                    NW4R_MATH_DEG_TO_FIDX(rot.y),
                    NW4R_MATH_DEG_TO_FIDX(rot.z));

    if (pObj->flags[pObj->field_0x08] == 0) {
        nw4r::math::MTX34 mirrorMtx(1.0f, 0.0f, 0.0f, 0.0f,
                                    0.0f, 1.0f, 0.0f, 0.0f,
                                    0.0f, 0.0f, -1.0f, 0.0f);
        PSMTXConcat(rotMtx, mirrorMtx, rotMtx);
    }

    PSMTXIdentity(*pOut);
    PSMTXTransApply(*pOut, *pOut, pos.x, pos.y, pos.z);
    PSMTXConcat(*pOut, rotMtx, *pOut);
    PSMTXConcat(handMtx, *pOut, *pOut);
}

extern "C" void fn_80315DB0(void* pSound, f32 volume);

// TODO(fork): 91% the logic follows retail; stack slots and register order
// still differ.
extern "C" void fn_8031F28C(Bowling::NpcLaneDataHolder* pObj, f32 scale,
                            s32 /* arg */) {
    switch (pObj->subData.field_0x0) {
    case 1:
        pObj->subData.field_0x10 += 1.0f / 180.0f;
        if (pObj->subData.field_0x10 > 1.0f) {
            pObj->subData.field_0x0 = 2;
            pObj->subData.counter_0x4 = -1;
        }
        break;
    }

    pObj->subData.counter_0x4++;

    f32 angle = pObj->subData.field_0x18;
    nw4r::math::VEC3 dir(sin(angle), 0.0f, -cos(angle));

    pObj->vec_0x0C =
        nw4r::math::VEC3(0.0f, 0.0f, pObj->subData.field_0x14) +
        dir * pObj->subData.field_0x10 * pObj->subData.field_0x14;
    pObj->vec_0x0C += nw4r::math::VEC3(pObj->subData.field_0x1C, 0.0f, 0.0f);
    pObj->vec_0x0C += pObj->vec_0xDC;

    nw4r::math::VEC3 right(dir.z, 0.0f, -dir.x);

    MTX34RotXYZFIdx(&pObj->subData.mtx, 0.0f, NW4R_MATH_RAD_TO_FIDX(-angle),
                    0.0f);

    fn_8031FEB8(pObj);

    if (pObj->anmPairs[0].anmIdx[0] == 0 && pObj->subData.field_0x58 < 4 &&
        pObj->anmPairs[0].frame[0] >
            pObj->soundFrame[pObj->subData.field_0x58]) {
        fn_80315DB0(pObj->unkPtr_0xF4,
                    pObj->soundVolume[pObj->subData.field_0x58]);
        pObj->subData.field_0x58++;
    }

    pObj->unkPtr_0xF4->set3DPosition(pObj->vec_0x0C);

    nw4r::math::MTX34 rotMtx;
    nw4r::math::MTX34 drawMtx;
    MTX34RotXYZFIdx(&rotMtx, 0.0f, NW4R_MATH_RAD_TO_FIDX(3.14159f), 0.0f);
    PSMTXIdentity(drawMtx);
    PSMTXConcat(rotMtx, drawMtx, drawMtx);
    PSMTXConcat(pObj->subData.mtx, drawMtx, drawMtx);

    f32 hand = pObj->flags[pObj->field_0x08] ? pObj->field_0x24
                                            : -pObj->field_0x24;
    if (pObj->subData.flag_0x55) {
        hand = 0.0f;
    }

    nw4r::math::VEC3 trans =
        nw4r::math::VEC3(
            pObj->subData.field_0x1C -
                nw4r::math::VEC3Dot(&pObj->vec_0xDC, &right),
            pObj->vec_0xDC.y,
            pObj->subData.field_0x14 +
                nw4r::math::VEC3Dot(&pObj->vec_0xDC, &dir)) +
        right * hand;
    PSMTXTransApply(drawMtx, drawMtx, trans.x, trans.y, trans.z);

    nw4r::math::MTX34 reflectMtx = drawMtx;
    reflectMtx.m[1][0] *= -1.0f;
    reflectMtx.m[1][1] *= -1.0f;
    reflectMtx.m[1][2] *= -1.0f;
    reflectMtx.m[1][3] *= -1.0f;

    nw4r::math::VEC3 baseScale(pObj->field_0x18, pObj->field_0x18,
                               pObj->field_0x18);

    for (int i = 0; i < 2; i++) {
        if (pObj->mpKokeshi[pObj->field_0x08][i]->GetBodyModel()->GetScnObj() !=
            NULL) {
            pObj->mpKokeshi[pObj->field_0x08][i]
                ->GetBodyModel()
                ->GetScnObj()
                ->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                         i == 0 ? &drawMtx : &reflectMtx);
        }

        pObj->mpKokeshi[pObj->field_0x08][i]->GetBodyModel()->SetBaseScale(
            pObj->field_0x18);
        pObj->mpKokeshi[pObj->field_0x08][i]->GetBodyModel()->UpdateFrame();
        pObj->mpKokeshi[pObj->field_0x08][i]->GetBodyModel()->Calc();

        EGG::Matrix34f headMtx;
        EGG::Matrix34f leftMtx;
        EGG::Matrix34f rightMtx;
        pObj->mpKokeshi[pObj->field_0x08][i]->GetHeadJointMtx(&headMtx);
        pObj->mpKokeshi[pObj->field_0x08][i]->GetLeftHandJointMtx(&leftMtx);
        pObj->mpKokeshi[pObj->field_0x08][i]->GetRightHandJointMtx(&rightMtx);

        if (i == 0) {
            int frameMax = lbl_804C5D50 - 2;
            f32 frame = (int)(pObj->vec_0xDC.z / pObj->subData.field_0x14 *
                              (f32)frameMax);

            nw4r::math::MTX34 shadowMtx = drawMtx;
            shadowMtx.m[0][3] = headMtx.m[0][3];
            shadowMtx.m[1][3] = pObj->field_0x11C;
            shadowMtx.m[2][3] = headMtx.m[2][3];

            if (pObj->unkModel_0x118->GetScnObj() != NULL) {
                pObj->unkModel_0x118->GetScnObj()->SetMtx(
                    nw4r::g3d::ScnObj::MTX_LOCAL, &shadowMtx);
            }

            pObj->unkModel_0x118->SetBaseScale(baseScale * 1.0f);
            pObj->unkModel_0x118->UpdateFrame();
            pObj->unkModel_0x118->Calc();
            pObj->unkModel_0x118->Entry();

            GXColor color;
            color.r = 0;
            color.g = 0;
            color.b = 0;
            f32 alpha = scale * pObj->field_0x2C;
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
            color.a = 60.0f * alpha;
            fn_801C37EC(pObj->unkModel_0x118, 0, 0, color);
        }

        nw4r::math::VEC3 rightRot(90.0f, 0.0f, 0.0f);
        nw4r::math::MTX34 rotRight;
        MTX34RotXYZFIdx(&rotRight, NW4R_MATH_DEG_TO_FIDX(rightRot.x),
                        NW4R_MATH_DEG_TO_FIDX(rightRot.y),
                        NW4R_MATH_DEG_TO_FIDX(rightRot.z));
        PSMTXConcat(rightMtx, rotRight, rightMtx);

        nw4r::math::VEC3 leftRot(-90.0f, 0.0f, 0.0f);
        nw4r::math::MTX34 rotLeft;
        MTX34RotXYZFIdx(&rotLeft, NW4R_MATH_DEG_TO_FIDX(leftRot.x),
                        NW4R_MATH_DEG_TO_FIDX(leftRot.y),
                        NW4R_MATH_DEG_TO_FIDX(leftRot.z));
        PSMTXConcat(leftMtx, rotLeft, leftMtx);

        if (!pObj->flags[pObj->field_0x08]) {
            nw4r::math::MTX34 mirrorMtx(1.0f, 0.0f, 0.0f, 0.0f,
                                       0.0f, 1.0f, 0.0f, 0.0f,
                                       0.0f, 0.0f, -1.0f, 0.0f);
            PSMTXConcat(headMtx, mirrorMtx, headMtx);
            PSMTXConcat(leftMtx, mirrorMtx, leftMtx);
            PSMTXConcat(rightMtx, mirrorMtx, rightMtx);
        }

        if (i != 0) {
            nw4r::math::MTX34 flipMtx(-1.0f, 0.0f, 0.0f, 0.0f,
                                     0.0f, 1.0f, 0.0f, 0.0f,
                                     0.0f, 0.0f, 1.0f, 0.0f);
            PSMTXConcat(headMtx, flipMtx, headMtx);
        }

        if (pObj->mpKokeshi[pObj->field_0x08][i]
                ->GetNigaoeModel()
                ->GetScnObj() != NULL) {
            pObj->mpKokeshi[pObj->field_0x08][i]
                ->GetNigaoeModel()
                ->GetScnObj()
                ->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &headMtx);
        }
        pObj->mpKokeshi[pObj->field_0x08][i]->GetNigaoeModel()->SetBaseScale(
            pObj->field_0x18);
        pObj->mpKokeshi[pObj->field_0x08][i]->GetNigaoeModel()->UpdateFrame();
        pObj->mpKokeshi[pObj->field_0x08][i]->GetNigaoeModel()->Calc();

        if (pObj->mpKokeshi[pObj->field_0x08][i]
                ->GetLeftHandModel()
                ->GetScnObj() != NULL) {
            pObj->mpKokeshi[pObj->field_0x08][i]
                ->GetLeftHandModel()
                ->GetScnObj()
                ->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &leftMtx);
        }
        pObj->mpKokeshi[pObj->field_0x08][i]->GetLeftHandModel()->SetBaseScale(
            pObj->field_0x18);
        pObj->mpKokeshi[pObj->field_0x08][i]->GetLeftHandModel()->UpdateFrame();
        pObj->mpKokeshi[pObj->field_0x08][i]->GetLeftHandModel()->Calc();

        if (pObj->mpKokeshi[pObj->field_0x08][i]
                ->GetRightHandModel()
                ->GetScnObj() != NULL) {
            pObj->mpKokeshi[pObj->field_0x08][i]
                ->GetRightHandModel()
                ->GetScnObj()
                ->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &rightMtx);
        }
        pObj->mpKokeshi[pObj->field_0x08][i]->GetRightHandModel()->SetBaseScale(
            pObj->field_0x18);
        pObj->mpKokeshi[pObj->field_0x08][i]->GetRightHandModel()->UpdateFrame();
        pObj->mpKokeshi[pObj->field_0x08][i]->GetRightHandModel()->Calc();

        pObj->mpKokeshi[pObj->field_0x08][i]->GetBodyModel()->Entry();
        pObj->mpKokeshi[pObj->field_0x08][i]->GetNigaoeModel()->Entry();
        pObj->mpKokeshi[pObj->field_0x08][i]->GetLeftHandModel()->Entry();
        pObj->mpKokeshi[pObj->field_0x08][i]->GetRightHandModel()->Entry();
    }
}

// TODO(fork): 96% the temporaries of the vector sum sit in other stack slots.
extern "C" nw4r::math::VEC3
fn_8031FCB4(Bowling::NpcLaneDataHolder* pObj) {
    nw4r::math::VEC3 dir(sin(pObj->subData.field_0x18), 0.0f,
                         -static_cast<f32>(cos(pObj->subData.field_0x18)));

    nw4r::math::VEC3 base(0.0f, 0.0f, pObj->subData.field_0x14);
    nw4r::math::VEC3 ofs(pObj->subData.field_0x1C, 0.0f, 0.0f);

    nw4r::math::VEC3 pos =
        base + dir * pObj->subData.field_0x10 * pObj->subData.field_0x14;
    pos += ofs;
    return pos;
}

extern "C" void fn_80320830(Bowling::NpcLaneDataHolder* pObj, u16 arg1, u16 arg2) {
    pObj->anmPairs[1].anmIdx[0] = pObj->anmPairs[0].anmIdx[0];
    pObj->anmPairs[1].anmIdx[1] = pObj->anmPairs[0].anmIdx[1];
    pObj->anmPairs[1].frame[0] = pObj->anmPairs[0].frame[0];
    pObj->anmPairs[1].frame[1] = pObj->anmPairs[0].frame[1];
    pObj->anmPairs[0].anmIdx[0] = arg1;
    pObj->anmPairs[0].anmIdx[1] = arg2;
    pObj->anmPairs[0].frame[0] = 0.0f;
    pObj->anmPairs[0].frame[1] = 0.0f;

    for (int i = 0; i < 2; i++) {
        pObj->mpKokeshi[pObj->field_0x08][i]
            ->GetBodyModel()
            ->GetModelAnm()
            ->Start(RPGrpModelAnm::Anm_Chr, arg1, 0.0f);
        pObj->mpKokeshi[pObj->field_0x08][i]
            ->GetBodyModel()
            ->GetModelAnm()
            ->Start(RPGrpModelAnm::Anm_Chr, arg2, 0.0f);
    }

    pObj->blendTimer[0] = 0.0f;
    pObj->blendTimer[1] = 0.0f;
}

// TODO(fork): 93% retail keeps the zero in r6 and loads the call arguments
// earlier.
extern "C" void fn_8031FDC4(Bowling::NpcLaneDataHolder* pObj, int arg0, int arg1) {
    memset(&pObj->subData, 0, sizeof(Bowling::SubNpcLaneData));
    pObj->vec_0x0C = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->subData.field_0x14 = 20.0f;
    int zero = 0;
    pObj->subData.field_0x0 = zero;
    pObj->subData.counter_0x4 = -1;
    pObj->anmPairs[0].anmIdx[0] = zero;
    pObj->anmPairs[0].anmIdx[1] = zero;
    pObj->anmPairs[0].frame[0] = 0.0f;
    pObj->anmPairs[0].frame[1] = 0.0f;
    pObj->anmPairs[1].anmIdx[0] = zero;
    pObj->anmPairs[1].anmIdx[1] = zero;
    pObj->anmPairs[1].frame[0] = 0.0f;
    pObj->anmPairs[1].frame[1] = 0.0f;
    pObj->blendTimer[1] = 0.0f;
    pObj->blendTimer[0] = 0.0f;
    int mode = 5;
    if (arg0 != 0) {
        mode = 4;
    }
    fn_80320830(pObj, 3, mode);
    pObj->blendTimer[1] = 1.0f;
    pObj->blendTimer[0] = 1.0f;
    pObj->vec_0xDC = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->subData.flag_0x55 = arg1;
}

// TODO(fork): 96% stack slots of the two position vectors and register order.
extern "C" void fn_8031FEB8(Bowling::NpcLaneDataHolder* pObj) {
    nw4r::math::VEC3 vec[2];
    for (int k = 0; k < 2; k++) {
        vec[k].x = 0.0f;
        vec[k].y = 0.0f;
        vec[k].z = 0.0f;
    }

    if (pObj->anmPairs[0].anmIdx[1] == 1 && pObj->subData.flag_0xC == 0) {
        pObj->anmPairs[0].anmIdx[1] = 2;
        pObj->anmPairs[1].anmIdx[1] = 1;

        for (int i = 0; i < 2; i++) {
            pObj->mpKokeshi[pObj->field_0x08][i]
                ->GetBodyModel()
                ->GetModelAnm()
                ->Start(RPGrpModelAnm::Anm_Chr, 2, 0.0f);
        }

        pObj->blendTimer[1] = 0.0f;
    }

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (pObj->anmPairs[i].anmIdx[j] == 5) {
                pObj->anmPairs[i].frame[j] += 1.0f;
                if (pObj->anmPairs[i].frame[j] >=
                    (f32)pObj->mpKokeshi[pObj->field_0x08][0]
                        ->GetBodyModel()
                        ->GetModelAnm()
                        ->GetNumFrame(RPGrpModelAnm::Anm_Chr, 5)) {
                    pObj->anmPairs[i].frame[j] -=
                        (f32)pObj->mpKokeshi[pObj->field_0x08][0]
                            ->GetBodyModel()
                            ->GetModelAnm()
                            ->GetNumFrame(RPGrpModelAnm::Anm_Chr, 5);
                }
            }

            if (pObj->anmPairs[i].anmIdx[j] == 3) {
                pObj->anmPairs[i].frame[j] += 1.0f;
                if (pObj->anmPairs[i].frame[j] >=
                    (f32)pObj->mpKokeshi[pObj->field_0x08][0]
                        ->GetBodyModel()
                        ->GetModelAnm()
                        ->GetNumFrame(RPGrpModelAnm::Anm_Chr, 3)) {
                    pObj->anmPairs[i].frame[j] -=
                        (f32)pObj->mpKokeshi[pObj->field_0x08][0]
                            ->GetBodyModel()
                            ->GetModelAnm()
                            ->GetNumFrame(RPGrpModelAnm::Anm_Chr, 3);
                }

                RPGrpModelResManager::GetCurrent()->GetResultTransform(
                    pObj->field_0xD6, pObj->field_0xD8,
                    pObj->anmPairs[i].frame[j], NULL,
                    reinterpret_cast<EGG::Vector3f*>(&vec[i]), NULL, NULL);
                vec[i].y -= 5.4f;
                vec[i] *= 0.7f;
            }

            if (pObj->anmPairs[i].anmIdx[j] == 0) {
                pObj->anmPairs[i].frame[j] += pObj->field_0xEC;

                RPGrpModelResManager::GetCurrent()->GetResultTransform(
                    pObj->field_0xD4, pObj->field_0xD8,
                    pObj->anmPairs[i].frame[j], NULL,
                    reinterpret_cast<EGG::Vector3f*>(&vec[i]), NULL, NULL);
                vec[i].y -= 5.4f;
                vec[i] *= 0.7f;
            }

            if (pObj->anmPairs[i].anmIdx[j] == 1 || pObj->anmPairs[i].anmIdx[j] == 4) {
                f32 angle = WrapDegrees(pObj->subData.field_0x8 * 180.0f /
                                        3.14159f);

                if (pObj->anmPairs[i].anmIdx[j] == 4) {
                    if (angle < -90.0f) {
                        angle = -90.0f + (-angle - 90.0f);
                    } else if (angle > 90.0f) {
                        angle = 90.0f - (angle - 90.0f);
                    }
                } else {
                    if (angle > 0.0f) {
                        pObj->subData.flag_0x54 = 1;
                    }

                    if (angle < -90.0f) {
                        if (pObj->subData.flag_0x54) {
                            angle += FullTurn(180.0f);
                        } else {
                            angle = -90.0f + (-angle - 90.0f);
                        }
                    }
                }

                const nw4r::math::VEC2* pTable =
                    reinterpret_cast<const nw4r::math::VEC2*>(
                        &lbl_804BF9A8->mpTable[0x35]);
                pObj->anmPairs[i].frame[j] +=
                    pObj->field_0x28 *
                    (LerpTableX(pTable, (90.0f + angle) / 6.0f) -
                     pObj->anmPairs[i].frame[j]);
            }

            if (pObj->anmPairs[i].anmIdx[j] == 2) {
                f32 angle = WrapDegrees(pObj->subData.field_0x8 * 180.0f /
                                        3.14159f);

                if (angle < -90.0f) {
                    angle += FullTurn(180.0f);
                }

                const nw4r::math::VEC2* pTable =
                    reinterpret_cast<const nw4r::math::VEC2*>(
                        &lbl_804BF9A8->mpTable[0x35]);
                pObj->anmPairs[i].frame[j] +=
                    pObj->field_0x28 *
                    (LerpTableY(pTable, (90.0f + angle) / 6.0f) -
                     pObj->anmPairs[i].frame[j]);
            }
        }
    }

    for (int i = 0; i < 2; i++) {
        pObj->blendTimer[i] += 1.0f / 30.0f;

        if (pObj->blendTimer[i] > 1.0f) {
            for (int j = 0; j < 2; j++) {
                pObj->mpKokeshi[pObj->field_0x08][j]
                    ->GetBodyModel()
                    ->GetModelAnm()
                    ->Cancel(RPGrpModelAnm::Anm_Chr,
                             pObj->anmPairs[1].anmIdx[i]);
            }

            pObj->blendTimer[i] = 1.0f;
        }
    }

    f32 weight = pObj->blendTimer[0];
    pObj->vec_0xDC =
        vec[0] * weight + vec[1] * (1.0f - weight);

    for (int i = 0; i < 2; i++) {
        RPGrpModelAnm* pAnm = pObj->mpKokeshi[pObj->field_0x08][i]
                                  ->GetBodyModel()
                                  ->GetModelAnm();

        pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 0, pObj->blendTimer[0], 0);
        pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 1, pObj->blendTimer[1], 0);
        pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 2,
                             1.0f - pObj->blendTimer[0], 0);
        pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 3,
                             1.0f - pObj->blendTimer[1], 0);

        pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 0, pObj->anmPairs[0].anmIdx[0]);
        pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 1, pObj->anmPairs[0].anmIdx[1]);
        pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 2, pObj->anmPairs[1].anmIdx[0]);
        pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 3, pObj->anmPairs[1].anmIdx[1]);

        pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, pObj->anmPairs[0].anmIdx[0],
                       pObj->anmPairs[0].frame[0]);
        pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, pObj->anmPairs[0].anmIdx[1],
                       pObj->anmPairs[0].frame[1]);
        pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, pObj->anmPairs[1].anmIdx[0],
                       pObj->anmPairs[1].frame[0]);
        pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, pObj->anmPairs[1].anmIdx[1],
                       pObj->anmPairs[1].frame[1]);

        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, pObj->anmPairs[0].anmIdx[0],
                            0.0f);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, pObj->anmPairs[1].anmIdx[1],
                            0.0f);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, pObj->anmPairs[0].anmIdx[0],
                            0.0f);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, pObj->anmPairs[1].anmIdx[1],
                            0.0f);
    }

    fn_801FFD00(pObj->mpExpressions[pObj->field_0x08]);
}

// Declarations of data defined in this unit
extern "C" Unk803CA570* lbl_804BF9A8;

// Declarations of data defined in other units

// Declarations of functions defined in other units
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pObj, int freeFlag);
extern "C" void* fn_801FFE90(Unk801FE230Expression* pObj,
                             RPGrpModel* pModel);
extern "C" Unk801FE230Expression* fn_801FFE98(Unk801FE230Expression* pObj);

extern "C" void* fn_80320C0C(Bowling::NpcLaneDataHolder* pObj, int freeFlag);

// More declarations of functions defined in other units
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle, int freeFlag);
extern "C" void __dt__Q23EGG8DisposerFv(void* pObj, int freeFlag);
extern "C" void __destroy_arr(void* pArray, void* pDtor, int count, int size);

// More declarations of data defined in other units
extern "C" u8 lbl_803C3E14[];
extern "C" u8 __vt__19RPSndAudioActorBase[];


/**
 * @brief Empty function
 */
extern "C" void fn_80320EF8() {}

/**
 * @brief Gets a file from the archive at offset 0x8 of the specified object
 *
 * @param pObj Object holding the archive
 * @param pName File name
 * @return File data
 */
extern "C" void* fn_80320D9C(Unk803CA570* pObj, const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(pObj->mpCommonArchive,
                                                    pName, NULL);
}


/**
 * @brief Adjusts the this pointer for the destructor at 0x80320C0C
 *
 * @param pObj Object to adjust
 */
extern "C" void fn_80320D8C(void* pObj, int freeFlag) {
    ((void (*)(void*, int))fn_80320C0C)((u8*)pObj - 0x4, freeFlag);
}

/**
 * @brief Sets the fields of the scene
 *
 * @param pObj Scene to set
 * @param a Value stored at 0xD4
 * @param b Value stored at 0xD6
 * @param c Value stored at 0xD8
 * @param d Value stored at 0x118
 */
extern "C" void fn_80320930(Bowling::NpcLaneDataHolder* pObj, u16 a, u16 b, u16 c,
                            RPGrpModel* d) {
    pObj->field_0xD4 = a;
    pObj->field_0xD8 = c;
    pObj->field_0xD6 = b;
    pObj->unkModel_0x118 = d;
}

/**
 * @brief Resets the state of the scene and starts it
 *
 * @param pObj Scene to operate on
 */
extern "C" void fn_8031FDA8(Bowling::NpcLaneDataHolder* pObj) {
    pObj->subData.field_0x0 = 1;
    pObj->subData.counter_0x4 = -1;

    fn_80320830(pObj, 0, 1);
}

/**
 * @brief Stores the two avatars of a lane and attaches its expression
 *
 * @param pObj Lane data
 * @param index Lane index
 * @param pKokeshi First avatar
 * @param pMirror Second avatar
 */
extern "C" void fn_80320944(Bowling::NpcLaneDataHolder* pObj, int index,
                            RPSysKokeshi* pKokeshi, RPSysKokeshi* pMirror) {
    pObj->mpKokeshi[index][0] = pKokeshi;
    pObj->mpKokeshi[index][1] = pMirror;

    fn_801FFE90(pObj->mpExpressions[index], pKokeshi->GetNigaoeModel());
}

/**
 * @brief Destructor
 */
Unk803CA570::~Unk803CA570() {}

/**
 * @brief Gets the first avatar of the current lane
 *
 * @param pObj Lane data
 */
static inline RPSysKokeshi*
GetCurrentKokeshi(Bowling::NpcLaneDataHolder* pObj) {
    // TODO(fork): raw offset kept (98.5% and 99.4% without it): retail adds the scaled lane index to the object and
    // puts the offset of mpKokeshi in the load; indexing the array adds the
    // operands in the other order.
    return *reinterpret_cast<RPSysKokeshi**>(static_cast<int>(pObj->field_0x08) * 8 + 0x8C +
                                             reinterpret_cast<u32>(pObj));
}

/**
 * @brief Sets the draw group of the current lane's models
 *
 * @param pObj Lane data
 * @param value Draw group
 */
extern "C" void fn_8031F114(Bowling::NpcLaneDataHolder* pObj, u8 value) {
    GetCurrentKokeshi(pObj)->GetBodyModel()->mDrawGroup = value;
    GetCurrentKokeshi(pObj)->GetNigaoeModel()->mDrawGroup = value;
    GetCurrentKokeshi(pObj)->GetLeftHandModel()->mDrawGroup =
        value;
    GetCurrentKokeshi(pObj)->GetRightHandModel()->mDrawGroup =
        value;

    pObj->unkModel_0x118->mDrawGroup = value;
}

/**
 * @brief Shows or hides the current lane's models
 *
 * @param pObj Lane data
 * @param enable Whether the models are visible
 */
extern "C" void fn_8031F180(Bowling::NpcLaneDataHolder* pObj, int enable) {
    GetCurrentKokeshi(pObj)->GetBodyModel()->SetVisible(enable);
    GetCurrentKokeshi(pObj)->GetNigaoeModel()->SetVisible(enable);
    GetCurrentKokeshi(pObj)->GetLeftHandModel()->SetVisible(
        enable);
    GetCurrentKokeshi(pObj)->GetRightHandModel()->SetVisible(
        enable);
    pObj->unkModel_0x118->SetVisible(enable);
}

/**
 * @brief Deletes the global object of this unit
 */
extern "C" void fn_80320E60() {
    delete lbl_804BF9A8;
    lbl_804BF9A8 = NULL;
}

/**
 * @brief Loads the archives and a file of this scene
 *
 * @param pObj Scene to load
 */
extern "C" void fn_80320E00(Unk803CA570* pObj) {
    pObj->mpCommonArchive = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    pObj->mpLocalArchive = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    pObj->mpTable = (f32*)RPSysResourceManager::GetFileFromArchive(
        pObj->mpCommonArchive, "BowExcelGlobal.bin", NULL);
}

extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

/**
 * @brief Destroys this object
 *
 * TODO(fork): R13/R4 kept: the real destructor is 92.86% (retail's second
 * null test needs an inlined intermediate base destructor, whose out-of-line
 * copy in RPBow_8031641C.cpp must keep its match) and `p->T::~T()` passes -1
 * where retail passes 0 (99.93%).
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_80320C0C(Bowling::NpcLaneDataHolder* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((void*)((u8*)pObj + 4), 0);

        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

extern "C" void __ct__18IRPSysHostIOSocketFv(void* pObj);
extern "C" u8 lbl_803CA570[];

/**
 * @brief Creates the global object of this unit
 */
extern "C" void fn_80320EA4() {
    lbl_804BF9A8 = new Unk803CA570();
}

// TODO(fork): draft: the sound object and the four expressions, typed.
extern "C" void fn_80320968(Bowling::NpcLaneDataHolder* pObj) {
    pObj->unkPtr_0xF4 = new RPBowBallSndObject();

    for (int i = 0; i < 4; i++) {
        Unk801FE230Expression* pExpr =
            (Unk801FE230Expression*)::operator new(sizeof(Unk801FE230Expression));
        if (pExpr != NULL) {
            pExpr = fn_801FFE98(pExpr);
        }
        pObj->mpExpressions[i] = pExpr;
    }
}

extern "C" void fn_80320B18(Bowling::NpcLaneDataHolder* pObj) {
    pObj->field_0x18 = 0.7f;
    pObj->field_0x1C = 5.0f;
    pObj->field_0x20 = 1.8f;
    pObj->field_0x24 = 2.0f;
    pObj->field_0xCC = 1.0f;
    pObj->field_0xD0 = 0.08f;
    pObj->field_0xE8 = -0.2f;
    pObj->field_0xEC = 1.0f;
    pObj->field_0x08 = 0;
    pObj->field_0x28 = 1.0f;
    pObj->soundFrame[0] = 52.0f;
    pObj->soundFrame[1] = 72.0f;
    pObj->soundFrame[2] = 89.0f;
    pObj->soundFrame[3] = 105.0f;
    pObj->soundVolume[0] = 0.5f;
    pObj->soundVolume[1] = 0.4f;
    pObj->soundVolume[2] = 0.4f;
    pObj->soundVolume[3] = 1.0f;
    pObj->field_0x11C = 0.01f;
    pObj->vec_0xDC = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x2C = 2.7f;
    fn_8031FDC4(pObj, 1, 0);
}
