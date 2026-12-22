#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>
#include <string.h>

// Declarations of functions defined in other units
extern "C" void fn_801FFD00(Unk801FE230Expression* pExpression);
extern "C" void fn_801C37EC(RPGrpModel* pModel, int arg1, int arg2,
                            GXColor* pColor);

// Declarations of functions defined in this unit
extern "C" void fn_8031FEB8(Bowling::NpcLaneDataHolder* pObj);

/**
 * @brief Flags object pointed to by the entries of the scene below
 */
struct Unk8031EFE4Flags {
    u8 pad_00[0x8]; // at 0x0
    u16 mFlags;     // at 0x8
};

/**
 * @brief Entry of the scene below
 */
struct Unk8031EFE4Entry {
    u8 pad_00[0xA4];           // at 0x0
    Unk8031EFE4Flags* pFlagsA4; // at 0xA4
    Unk8031EFE4Flags* pFlagsA8; // at 0xA8
    Unk8031EFE4Flags* pFlagsAC; // at 0xAC
    Unk8031EFE4Flags* pFlagsB0; // at 0xB0
};

/**
 * @brief Slot of the entry array of the scene below
 */
struct Unk8031EFE4Slot {
    Unk8031EFE4Entry* pEntry; // at 0x0
    u32 unk4;                // at 0x4
};

/**
 * @brief Scene driven by this unit
 */
class Unk8031EFE4Scene {
public:
    u32 unk0;                // at 0x0
    void* unk4;              // at 0x4
    s32 index;               // at 0x8
    u8 pad_0C[0x24];         // at 0x8
    u32 unk30;               // at 0x30
    s32 unk34;               // at 0x34
    u8 pad_38[0x54];         // at 0x38
    Unk8031EFE4Slot slots[9]; // at 0x8C
    u16 unkD4;               // at 0xD4
    u16 unkD6;               // at 0xD6
    u16 unkD8;               // at 0xD8
    u8 pad_DA[0x3E];         // at 0xDA
    void* unk118;            // at 0x118
    u32 unk11C;              // at 0x11C
    void* ptrs120[4];        // at 0x120
};

// TODO(fork): 92% scheduling: the matrix math matches, the register order of
// the PSMTX calls does not.
extern "C" void fn_8031EFE4(nw4r::math::MTX34* pOut,
                            Bowling::NpcLaneDataHolder* pObj) {
    EGG::Matrix34f handMtx;
    Bowling::ModelGroupPair* pPair = &pObj->groups[pObj->field_0x08];
    ((RPSysKokeshi*)pPair->groupA)->GetRightHandJointMtx(&handMtx);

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

// TODO(fork): draft: the state machine, the model animation calls and the draw
// matrix are in place; the hand position math is reconstructed from the
// assembly.
extern "C" void fn_8031F28C(Bowling::NpcLaneDataHolder* pObj, f32 scale) {
    if (pObj->subData.field_0x0 == 1) {
        pObj->subData.field_0x10 += 1.0f / 180.0f;
        if (pObj->subData.field_0x10 > 1.0f) {
            pObj->subData.field_0x0 = 2;
            pObj->subData.counter_0x4 = -1;
        }
    }

    pObj->subData.counter_0x4++;

    f32 angle = pObj->subData.field_0x18;
    f32 cosA = cos(angle);
    f32 sinA = sin(angle);

    pObj->vec_0x0C.x = sinA * pObj->subData.field_0x10 * pObj->subData.field_0x14 +
                       pObj->subData.field_0x1C + pObj->vec_0xDC.x;
    pObj->vec_0x0C.y = pObj->vec_0xDC.y;
    pObj->vec_0x0C.z = pObj->subData.field_0x14 -
                       cosA * pObj->subData.field_0x10 * pObj->subData.field_0x14 +
                       pObj->vec_0xDC.z;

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

    RPBowBallSndObject* pSnd = (RPBowBallSndObject*)pObj->unkPtr_0xF4;
    pSnd->set3DPosition(pObj->vec_0x0C);

    nw4r::math::MTX34 rotMtx;
    nw4r::math::MTX34 drawMtx;
    MTX34RotXYZFIdx(&rotMtx, 0.0f, 127.99989f, 0.0f);
    PSMTXIdentity(drawMtx);
    PSMTXConcat(rotMtx, drawMtx, drawMtx);
    PSMTXConcat(pObj->subData.mtx, drawMtx, drawMtx);

    f32 hand = pObj->flags[pObj->field_0x08] ? pObj->field_0x24
                                            : -pObj->field_0x24;
    if (pObj->subData.flag_0x55) {
        hand = 0.0f;
    }

    PSMTXTransApply(drawMtx, drawMtx,
                    pObj->subData.field_0x1C + pObj->vec_0xDC.z * sinA + cosA * hand,
                    pObj->vec_0xDC.y,
                    pObj->subData.field_0x14 + pObj->vec_0xDC.x * sinA -
                        pObj->vec_0xDC.z * cosA - sinA * hand);

    for (int i = 0; i < 2; i++) {
        RPSysKokeshi* pKokeshi =
            ((RPSysKokeshi**)&pObj->groups[pObj->field_0x08])[i];
        RPGrpModel* pBody = pKokeshi->GetBodyModel();

        if (pBody->GetScnObj() != NULL) {
            pBody->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &drawMtx);
        }

        pBody->SetBaseScale(pObj->field_0x18);
        pBody->UpdateFrame();
        pBody->Calc();

        EGG::Matrix34f headMtx;
        EGG::Matrix34f leftMtx;
        EGG::Matrix34f rightMtx;
        pKokeshi->GetHeadJointMtx(&headMtx);
        pKokeshi->GetLeftHandJointMtx(&leftMtx);
        pKokeshi->GetRightHandJointMtx(&rightMtx);

        if (i == 0) {
            RPGrpModel* pModel = pObj->unkModel_0x118;

            if (pModel->GetScnObj() != NULL) {
                pModel->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                                           &drawMtx);
            }

            pModel->SetBaseScale(pObj->field_0x18);
            pModel->UpdateFrame();
            pModel->Calc();
            pModel->Entry();

            GXColor color;
            color.r = 0;
            color.g = 0;
            color.b = 0;
            f32 alpha = scale * pObj->field_0x2C;
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
            color.a = (u8)(s32)(alpha * 60.0f);
            fn_801C37EC(pModel, 0, 0, &color);
        }

        nw4r::math::MTX34 rotRight;
        MTX34RotXYZFIdx(&rotRight, NW4R_MATH_DEG_TO_FIDX(5.4f), 0.0f, 0.0f);
        PSMTXConcat(rightMtx, rotRight, rightMtx);

        nw4r::math::MTX34 rotLeft;
        MTX34RotXYZFIdx(&rotLeft, NW4R_MATH_DEG_TO_FIDX(-90.0f), 0.0f, 0.0f);
        PSMTXConcat(leftMtx, rotLeft, leftMtx);

        if (i == 0) {
            nw4r::math::MTX34 mirrorMtx(1.0f, 0.0f, 0.0f, 0.0f,
                                       0.0f, 1.0f, 0.0f, 0.0f,
                                       0.0f, 0.0f, -1.0f, 0.0f);
            PSMTXConcat(headMtx, mirrorMtx, headMtx);
            PSMTXConcat(leftMtx, mirrorMtx, leftMtx);
            PSMTXConcat(rightMtx, mirrorMtx, rightMtx);
        } else {
            nw4r::math::MTX34 flipMtx(-1.0f, 0.0f, 0.0f, 0.0f,
                                     0.0f, 1.0f, 0.0f, 0.0f,
                                     0.0f, 0.0f, 1.0f, 0.0f);
            PSMTXConcat(headMtx, flipMtx, headMtx);
        }

        RPGrpModel* pFace = pKokeshi->GetNigaoeModel();
        if (pFace->GetScnObj() != NULL) {
            pFace->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &headMtx);
        }
        pFace->SetBaseScale(pObj->field_0x18);
        pFace->UpdateFrame();
        pFace->Calc();

        RPGrpModel* pLeft = pKokeshi->GetLeftHandModel();
        if (pLeft->GetScnObj() != NULL) {
            pLeft->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &leftMtx);
        }
        pLeft->SetBaseScale(pObj->field_0x18);
        pLeft->UpdateFrame();
        pLeft->Calc();

        RPGrpModel* pRight = pKokeshi->GetRightHandModel();
        if (pRight->GetScnObj() != NULL) {
            pRight->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                                       &rightMtx);
        }
        pRight->SetBaseScale(pObj->field_0x18);
        pRight->UpdateFrame();
        pRight->Calc();

        pBody->Entry();
        pFace->Entry();
        pLeft->Entry();
        pRight->Entry();

        RPGrpModelAnm* pAnm = pBody->GetModelAnm();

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

    fn_801FFD00((Unk801FE230Expression*)pObj->field_0x120[pObj->field_0x08]);
}

// TODO(fork): 39% registers: the paired-single form of the rotation is not
// reproduced; the math reads the same but MWCC schedules it differently.
extern "C" void fn_8031FCB4(nw4r::math::VEC3* pOut,
                            Bowling::NpcLaneDataHolder* pObj) {
    f32 angle = pObj->subData.field_0x18;
    f32 s = sin(angle);
    f32 c = -cos(angle);
    f32 a = pObj->subData.field_0x10;
    f32 b = pObj->subData.field_0x14;
    f32 d = pObj->subData.field_0x1C;

    pOut->x = d + s * a * b;
    pOut->y = 0.0f;
    pOut->z = b + c * a * b;
}

// TODO(fork): registers: the field copies match; the two virtual calls go
// through RPGrpModel::mpModelAnm's vtable slot 0x40 and the loop's register
// allocation differs.
extern "C" void fn_80320830(Bowling::NpcLaneDataHolder* pObj, int arg1, int arg2) {
    pObj->anmPairs[1].anmIdx[0] = pObj->anmPairs[0].anmIdx[0];
    pObj->anmPairs[1].anmIdx[1] = pObj->anmPairs[0].anmIdx[1];
    pObj->anmPairs[1].frame[0] = pObj->anmPairs[0].frame[0];
    pObj->anmPairs[1].frame[1] = pObj->anmPairs[0].frame[1];
    pObj->anmPairs[0].anmIdx[0] = arg1;
    pObj->anmPairs[0].anmIdx[1] = arg2;
    pObj->anmPairs[0].frame[0] = 0.0f;
    pObj->anmPairs[0].frame[1] = 0.0f;

    for (int i = 0; i < 2; i++) {
        Bowling::NpcModelGroup* pGroup =
            ((Bowling::NpcModelGroup**) &pObj->groups[pObj->field_0x08])[i];
        void* pAnm = *(void**)((u8*)pGroup->mModelA8 + 0x2C);
        typedef void (*AnmStart)(void*, int, int, f32);
        ((AnmStart)(*(u8**)pAnm + 0x40))(pAnm, 0, arg1, 0.0f);
        ((AnmStart)(*(u8**)pAnm + 0x40))(pAnm, 0, arg2, 0.0f);
    }

    pObj->blendTimer[0] = 0.0f;
    pObj->blendTimer[1] = 0.0f;
}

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

extern "C" Unk803CA570* lbl_804BF9A8;

extern "C" void fn_8031FEB8(Bowling::NpcLaneDataHolder* pObj) {
    EGG::Vector3f vec[2];
    vec[0].set(0.0f, 0.0f, 0.0f);
    vec[1].set(0.0f, 0.0f, 0.0f);

    if (pObj->anmPairs[0].anmIdx[1] == 1 && pObj->subData.flag_0xC == 0) {
        pObj->anmPairs[0].anmIdx[1] = 2;
        pObj->anmPairs[1].anmIdx[1] = 1;

        for (int i = 0; i < 2; i++) {
            ((RPSysKokeshi**)&pObj->groups[pObj->field_0x08])[i]
                ->GetBodyModel()
                ->GetModelAnm()
                ->Start(RPGrpModelAnm::Anm_Chr, 2, 0.0f);
        }

        pObj->blendTimer[1] = 0.0f;
    }

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            u16 anmIdx = pObj->anmPairs[i].anmIdx[j];

            if (anmIdx == 5) {
                pObj->anmPairs[i].frame[j] += 1.0f;
                if (pObj->anmPairs[i].frame[j] >=
                    (f32)((RPSysKokeshi**)&pObj->groups[pObj->field_0x08])[i]
                        ->GetBodyModel()
                        ->GetModelAnm()
                        ->GetNumFrame(RPGrpModelAnm::Anm_Chr, 5)) {
                    pObj->anmPairs[i].frame[j] -=
                        (f32)((RPSysKokeshi**)&pObj->groups[pObj->field_0x08])[i]
                            ->GetBodyModel()
                            ->GetModelAnm()
                            ->GetNumFrame(RPGrpModelAnm::Anm_Chr, 5);
                }
            }

            if (anmIdx == 3) {
                pObj->anmPairs[i].frame[j] += 1.0f;
                if (pObj->anmPairs[i].frame[j] >=
                    (f32)((RPSysKokeshi**)&pObj->groups[pObj->field_0x08])[i]
                        ->GetBodyModel()
                        ->GetModelAnm()
                        ->GetNumFrame(RPGrpModelAnm::Anm_Chr, 3)) {
                    pObj->anmPairs[i].frame[j] -=
                        (f32)((RPSysKokeshi**)&pObj->groups[pObj->field_0x08])[i]
                            ->GetBodyModel()
                            ->GetModelAnm()
                            ->GetNumFrame(RPGrpModelAnm::Anm_Chr, 3);
                }

                RPGrpModelResManager::GetCurrent()->GetResultTransform(
                    pObj->field_0xD6, pObj->field_0xD8,
                    pObj->anmPairs[i].frame[j], NULL, &vec[i], NULL, NULL);
                vec[i].y -= 5.4f;
                vec[i] *= 0.7f;
            }

            if (anmIdx == 0) {
                pObj->anmPairs[i].frame[j] += pObj->field_0xEC;

                RPGrpModelResManager::GetCurrent()->GetResultTransform(
                    pObj->field_0xD4, pObj->field_0xD8,
                    pObj->anmPairs[i].frame[j], NULL, &vec[i], NULL, NULL);
                vec[i].y -= 5.4f;
                vec[i] *= 0.7f;
            }

            if (anmIdx == 1 || anmIdx == 4) {
                f32 angle = pObj->subData.field_0x8 * 180.0f / 3.14159f;

                while (angle > 180.0f) {
                    angle -= 360.0f;
                }
                while (angle < -180.0f) {
                    angle += 360.0f;
                }

                if (anmIdx == 4) {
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
                            angle += 360.0f;
                        } else {
                            angle = -90.0f + (-angle - 90.0f);
                        }
                    }
                }

                // Table of 8-byte pairs after a 0xD4-byte header
                nw4r::math::VEC2* pEntries =
                    (nw4r::math::VEC2*)((u8*)lbl_804BF9A8->mpTable + 0xD4);
                f32 t = (90.0f + angle) / 6.0f;
                int idx = (int)t;
                f32 frac = t - (f32)idx;
                f32 value =
                    frac * (pEntries[idx + 1].x - pEntries[idx].x) +
                    pEntries[idx].x;

                pObj->anmPairs[i].frame[j] +=
                    pObj->field_0x28 *
                    (value - pObj->anmPairs[i].frame[j]);
            }

            if (anmIdx == 2) {
                f32 angle = pObj->subData.field_0x8 * 180.0f / 3.14159f;

                while (angle > 180.0f) {
                    angle -= 360.0f;
                }
                while (angle < -180.0f) {
                    angle += 360.0f;
                }

                if (angle < -90.0f) {
                    angle += 360.0f;
                }

                nw4r::math::VEC2* pEntries =
                    (nw4r::math::VEC2*)((u8*)lbl_804BF9A8->mpTable + 0xD4);
                f32 t = (90.0f + angle) / 6.0f;
                int idx = (int)t;
                f32 frac = t - (f32)idx;
                f32 value =
                    frac * (pEntries[idx + 1].x - pEntries[idx].x) +
                    pEntries[idx].x;

                pObj->anmPairs[i].frame[j] +=
                    pObj->field_0x28 *
                    (value - pObj->anmPairs[i].frame[j]);
            }
        }
    }

    for (int i = 0; i < 2; i++) {
        pObj->blendTimer[i] += 1.0f / 30.0f;

        if (pObj->blendTimer[i] > 1.0f) {
            for (int j = 0; j < 2; j++) {
                ((RPSysKokeshi**)&pObj->groups[pObj->field_0x08])[j]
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
        RPGrpModelAnm* pAnm = ((RPSysKokeshi**)&pObj->groups[pObj->field_0x08])[i]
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

    fn_801FFD00((Unk801FE230Expression*)pObj->field_0x120[pObj->field_0x08]);
}

// Declarations of data defined in this unit
extern "C" Unk803CA570* lbl_804BF9A8;

// Declarations of data defined in other units
extern char lbl_803929C8[];

// Declarations of functions defined in other units
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pObj, int freeFlag);
extern "C" void* fn_801FFE90(void* pObj, void* pArg);
extern "C" Unk801FE230Expression* fn_801FFE98(Unk801FE230Expression* pObj);

extern "C" void* fn_80320C0C(Bowling::NpcLaneDataHolder* pObj, int freeFlag);
extern "C" void* fn_80320C7C(void* pObj, int freeFlag);

// More declarations of functions defined in other units
extern "C" void StopAllSound__Q34nw4r3snd11SoundPlayerFi(void* pPlayer, int mode);
extern "C" void* GetSoundPlayer__Q34nw4r3snd18SoundArchivePlayerFUl(
    void* pPlayer, u32 index);
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle, int freeFlag);
extern "C" void __dt__Q23EGG8DisposerFv(void* pObj, int freeFlag);
extern "C" void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList, void* pObj);
extern "C" void __destroy_arr(void* pArray, void* pDtor, int count, int size);

// More declarations of data defined in other units
extern "C" u8 lbl_803C3E14[];
extern "C" void* spSoundArchivePlayer__12RPSndUtility;
extern "C" u8 __vt__19RPSndAudioActorBase[];
extern "C" u8 sActorList__19RPSndAudioActorBase[];

/**
 * @brief Destroys this object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_80320C7C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            *(void**)((u8*)pObj + 0x78) = lbl_803C3E14;
            *(void**)((u8*)pObj + 0x10) = lbl_803C3E14 + 0x8;
            *(void**)((u8*)pObj + 0x4C) = lbl_803C3E14 + 0x2C;

            for (u32 i = 0; i < *(u32*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0x30);
                 i++) {
                StopAllSound__Q34nw4r3snd11SoundPlayerFi(
                    GetSoundPlayer__Q34nw4r3snd18SoundArchivePlayerFUl(
                        spSoundArchivePlayer__12RPSndUtility, i),
                    0);
            }

            if (pObj != NULL && (u8*)pObj + 0x10 != NULL) {
                if ((u8*)pObj + 0x4C != NULL) {
                    *(u32*)((u8*)pObj + 0x50) = 0;
                    *(u32*)((u8*)pObj + 0x54) = 0;

                    __destroy_arr((u8*)pObj + 0x58,
                                  (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 8);
                }

                if ((u8*)pObj + 0x10 != NULL) {
                    *(void**)((u8*)pObj + 0x10) = __vt__19RPSndAudioActorBase;
                    List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                        sActorList__19RPSndAudioActorBase, (u8*)pObj + 0x10);
                    __dt__Q23EGG8DisposerFv((u8*)pObj + 0x10, 0);
                }
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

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
 * @brief Adjusts the this pointer for the destructor at 0x80320C7C
 *
 * @param pObj Object to adjust
 */
extern "C" void fn_80320D94(void* pObj) {
    // The tail call leaves the caller's r4 untouched
    (*(void* (*)(void*))&fn_80320C7C)((u8*)pObj - 0x10);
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
extern "C" void fn_80320930(Unk8031EFE4Scene* pObj, u16 a, u16 b, u16 c,
                            void* d) {
    pObj->unkD4 = a;
    pObj->unkD8 = c;
    pObj->unkD6 = b;
    pObj->unk118 = d;
}

/**
 * @brief Resets the state of the scene and starts it
 *
 * @param pObj Scene to operate on
 */
extern "C" void fn_8031FDA8(Unk8031EFE4Scene* pObj) {
    pObj->unk30 = 1;
    pObj->unk34 = -1;

    fn_80320830((Bowling::NpcLaneDataHolder*)pObj, 0, 1);
}

/**
 * @brief Stores two values in the entry and calls the entry callback
 *
 * @param pObj Scene to operate on
 * @param index Entry index
 * @param pEntry Entry to store
 * @param value Value stored in the entry
 */
extern "C" void fn_80320944(Unk8031EFE4Scene* pObj, int index,
                            Unk8031EFE4Entry* pEntry, u32 value) {
    pObj->slots[index].pEntry = pEntry;
    pObj->slots[index].unk4 = value;

    fn_801FFE90(pObj->ptrs120[index], pEntry->pFlagsA4);
}

/**
 * @brief Destructor
 */
Unk803CA570::~Unk803CA570() {}

/**
 * @brief Gets the entry of the slot the scene currently selects
 *
 * Retail adds the scaled index to the scene pointer and folds the offset of
 * `slots` into the load of the entry, so the sum is written out here.
 *
 * @param pObj Scene to operate on
 */
static inline Unk8031EFE4Entry* GetCurrentEntry(Unk8031EFE4Scene* pObj) {
    return *(Unk8031EFE4Entry**)(pObj->index * 8 + 0x8C + (u32)pObj);
}

/**
 * @brief Sets the flag of the four panes of the current entry
 *
 * @param pObj Scene to operate on
 * @param value Value stored in the pane flags
 */
extern "C" void fn_8031F114(Unk8031EFE4Scene* pObj, u8 value) {
    GetCurrentEntry(pObj)->pFlagsA8->pad_00[2] = value;
    GetCurrentEntry(pObj)->pFlagsA4->pad_00[2] = value;
    GetCurrentEntry(pObj)->pFlagsAC->pad_00[2] = value;
    GetCurrentEntry(pObj)->pFlagsB0->pad_00[2] = value;

    ((Unk8031EFE4Flags*)pObj->unk118)->pad_00[2] = value;
}

/**
 * @brief Sets or clears the flag bits of the four panes of the current entry
 *
 * @param pObj Scene to operate on
 * @param enable Whether to set or clear the flags
 */
static inline void SetFlag(Unk8031EFE4Flags* pFlags, int enable) {
    if (enable) {
        pFlags->mFlags |= 1;
    } else {
        pFlags->mFlags &= ~1;
    }
}

extern "C" void fn_8031F180(Unk8031EFE4Scene* pObj, int enable) {
    SetFlag(GetCurrentEntry(pObj)->pFlagsA8, enable);
    SetFlag(GetCurrentEntry(pObj)->pFlagsA4, enable);
    SetFlag(GetCurrentEntry(pObj)->pFlagsAC, enable);
    SetFlag(GetCurrentEntry(pObj)->pFlagsB0, enable);
    SetFlag((Unk8031EFE4Flags*)pObj->unk118, enable);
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
        pObj->mpCommonArchive, lbl_803929C8, NULL);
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
        pObj->field_0x120[i] = pExpr;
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
