#include <cmath>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

#include <Pack/RPUtility/RPUtlRandom.h>

extern u8 lbl_804BF9E0;
extern "C" nw4r::math::VEC3 lbl_804BD270[4];

namespace Bowling {

void fn_8034CFC4(NpcIdleState* pState, int arg1, int arg2);
NpcIdleStateSub* fn_8034C95C(NpcIdleState* pState);

/**
 * @brief Updates the models of the player lane NPC
 *
 * @param pNpc Player lane NPC
 */
extern "C" void fn_80346E60(RPBowPlayerLaneNpc* pNpc) {
    NpcIdleStateSub* pSub = fn_8034C95C(&pNpc->npcIdleState);

    pNpc->pos = lbl_804BD270[pNpc->index] + pSub->pos;

    f32 angle = pSub->targetRotation;
    f32 rate = pSub->rotationSpeed;

    if (std::fabs(angle - pNpc->rot.y) >
        std::fabs(angle + 360.0f - pNpc->rot.y)) {
        angle += 360.0f;
    }
    if (std::fabs(angle - pNpc->rot.y) >
        std::fabs(angle - 360.0f - pNpc->rot.y)) {
        angle -= 360.0f;
    }

    pNpc->rot.y = pNpc->rot.y + rate * (angle - pNpc->rot.y);

    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 rotMtx;

    nw4r::math::MTX34Identity(&mtx);
    nw4r::math::MTX34Trans(&mtx, &pNpc->pos, &mtx);
    nw4r::math::MTX34RotXYZDeg(&rotMtx, pNpc->rot.x, pNpc->rot.y,
                               pNpc->rot.z);
    nw4r::math::MTX34Mult(&mtx, &mtx, &rotMtx);

    nw4r::math::VEC3 scale(0.7f, 0.7f, 0.7f);

    nw4r::math::MTX34 flipMtx = mtx;
    flipMtx._10 *= -1.0f;
    flipMtx._11 *= -1.0f;
    flipMtx._12 *= -1.0f;
    flipMtx._13 *= -1.0f;

    for (int i = 0; i < 2; i++) {
        if (pNpc->mKokeshis[i]->GetBodyModel()->GetScnObj() != NULL) {
            pNpc->mKokeshis[i]->GetBodyModel()->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, i == 0 ? &mtx : &flipMtx);
        }
        pNpc->mKokeshis[i]->GetBodyModel()->SetBaseScale(scale);
        pNpc->mKokeshis[i]->GetBodyModel()->UpdateFrame();

        if (pNpc->isVisible) {
            pNpc->mKokeshis[i]->GetBodyModel()->Calc();

            nw4r::math::MTX34 leftMtx;
            nw4r::math::MTX34 rightMtx;
            nw4r::math::MTX34 headMtx;

            pNpc->mKokeshis[i]->GetHeadJointMtx((EGG::Matrix34f*)&headMtx);
            pNpc->mKokeshis[i]->GetLeftHandJointMtx((EGG::Matrix34f*)&leftMtx);
            pNpc->mKokeshis[i]->GetRightHandJointMtx(
                (EGG::Matrix34f*)&rightMtx);

            if (i != 0) {
                nw4r::math::MTX34 mirrorMtx(
                    -1.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 1.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 1.0f, 0.0f);
                nw4r::math::MTX34Mult(&headMtx, &headMtx, &mirrorMtx);
            }

            if (pNpc->mKokeshis[i]->GetNigaoeModel()->GetScnObj() != NULL) {
                pNpc->mKokeshis[i]->GetNigaoeModel()->GetScnObj()->SetMtx(
                    nw4r::g3d::ScnObj::MTX_LOCAL, &headMtx);
            }
            pNpc->mKokeshis[i]->GetNigaoeModel()->SetBaseScale(scale);
            pNpc->mKokeshis[i]->GetNigaoeModel()->UpdateFrame();
            pNpc->mKokeshis[i]->GetNigaoeModel()->Calc();

            if (pNpc->mKokeshis[i]->GetLeftHandModel()->GetScnObj() !=
                NULL) {
                pNpc->mKokeshis[i]->GetLeftHandModel()->GetScnObj()->SetMtx(
                    nw4r::g3d::ScnObj::MTX_LOCAL, &leftMtx);
            }
            pNpc->mKokeshis[i]->GetLeftHandModel()->SetBaseScale(scale);
            pNpc->mKokeshis[i]->GetLeftHandModel()->UpdateFrame();
            pNpc->mKokeshis[i]->GetLeftHandModel()->Calc();

            if (pNpc->mKokeshis[i]->GetRightHandModel()->GetScnObj() !=
                NULL) {
                pNpc->mKokeshis[i]->GetRightHandModel()->GetScnObj()->SetMtx(
                    nw4r::g3d::ScnObj::MTX_LOCAL, &rightMtx);
            }
            pNpc->mKokeshis[i]->GetRightHandModel()->SetBaseScale(scale);
            pNpc->mKokeshis[i]->GetRightHandModel()->UpdateFrame();
            pNpc->mKokeshis[i]->GetRightHandModel()->Calc();

            if (i != 1 || lbl_804BF9E0 != 0) {
                pNpc->mKokeshis[i]->GetBodyModel()->Entry();
                pNpc->mKokeshis[i]->GetNigaoeModel()->Entry();
                pNpc->mKokeshis[i]->GetLeftHandModel()->Entry();
                pNpc->mKokeshis[i]->GetRightHandModel()->Entry();
            }
        }
    }
}

/**
 * @brief Hides the active bowler and blends its model animations randomly
 *
 * @param pNpc Player lane NPC
 */
extern "C" void fn_803472EC(RPBowPlayerLaneNpc* pNpc) {
    RPGrpModelAnm* pAnm = pNpc->mKokeshis[0]->GetBodyModel()->GetModelAnm();

    f32 rnd = RPUtlRandom::getF32() *
              (f32)pAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, 0);

    for (int i = 0; i < 2; i++) {
        pAnm = pNpc->mKokeshis[i]->GetBodyModel()->GetModelAnm();
        pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, rnd);
    }

    pNpc->isVisible = 0;
    fn_8034CFC4(&pNpc->npcIdleState, 0, pNpc->index);
    lbl_804BF9E0 = 1;
}

/**
 * @brief Sets the models and index of the player lane NPC
 *
 * @param pNpc Player lane NPC
 * @param pKokeshi1 Left model
 * @param pKokeshi2 Right model
 * @param index Lane index
 */
extern "C" void fn_803474E4(RPBowPlayerLaneNpc* pNpc, RPSysKokeshi* pKokeshi1,
                            RPSysKokeshi* pKokeshi2, int index) {
    pNpc->mKokeshis[0] = pKokeshi1;
    pNpc->mKokeshis[1] = pKokeshi2;
    pNpc->index = index;
}

/**
 * @brief Destructor
 */
RPBowPlayerLaneNpc::~RPBowPlayerLaneNpc() {}

} // namespace Bowling

/**
 * @brief Seat position of one lane
 */
struct SeatPos {
    f32 x;
    f32 y;
};

/**
 * @brief Seat positions of the four lanes
 */
struct SeatTable {
    SeatPos seats[4];
};

extern "C" SeatTable lbl_80393180;

namespace Bowling {

/**
 * @brief Sets the NPC's seat position and rotation from its lane index
 *
 * @param pNpc Player lane NPC
 */
extern "C" void fn_8034742C(RPBowPlayerLaneNpc* pNpc) {
    SeatTable table = lbl_80393180;

    pNpc->pos = nw4r::math::VEC3(-table.seats[pNpc->index].x, 0.0f, table.seats[pNpc->index].y);
    pNpc->rot = nw4r::math::VEC3(0.0f, 180.0f, 0.0f);
}

} // namespace Bowling
