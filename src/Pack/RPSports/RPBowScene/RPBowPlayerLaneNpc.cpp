#include <cmath>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

#include <Pack/RPUtility/RPUtlRandom.h>

extern u8 lbl_804BF9E0;

/**
 * @brief Seat position of one lane
 */
struct SeatPos {
    f32 x;
    f32 y;
};

//! Offset of each lane's NPC from its idle position
nw4r::math::VEC3 lbl_804BD270[4] = {
    nw4r::math::VEC3(-4.5f, 0.0f, 53.0f), nw4r::math::VEC3(-3.0f, -0.5f, 60.0f),
    nw4r::math::VEC3(-0.7f, -1.0f, 70.0f), nw4r::math::VEC3(6.0f, -1.0f, 72.0f)};

namespace Bowling {

void fn_8034CFC4(NpcIdleState* pState, int arg1, int arg2);
NpcIdleStateSub* fn_8034C95C(NpcIdleState* pState);

/**
 * @brief Destructor
 */
RPBowPlayerLaneNpc::~RPBowPlayerLaneNpc() {}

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
 * @brief Sets the NPC's seat position and rotation from its lane index
 */
void RPBowPlayerLaneNpc::VF_0x0C() {
    SeatPos seats[4] = {
        {0.0f, 55.0f}, {0.0f, 61.0f}, {0.0f, 68.0f}, {-4.0f, 74.0f}};

    pos = nw4r::math::VEC3(-seats[index].x, 0.0f, seats[index].y);
    rot = nw4r::math::VEC3(0.0f, 180.0f, 0.0f);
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
 * @brief Updates the models of the player lane NPC
 */
void RPBowPlayerLaneNpc::VF_0x10(void*) {
    NpcIdleStateSub* pSub = fn_8034C95C(&npcIdleState);

    pos = lbl_804BD270[index] + pSub->pos;

    f32 angle = pSub->targetRotation;
    f32 rate = pSub->rotationSpeed;

    if (std::fabs(angle - rot.y) >
        std::fabs(angle + 360.0f - rot.y)) {
        angle += 360.0f;
    }
    if (std::fabs(angle - rot.y) >
        std::fabs(angle - 360.0f - rot.y)) {
        angle -= 360.0f;
    }

    rot.y = rot.y + rate * (angle - rot.y);

    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 rotMtx;

    nw4r::math::MTX34Identity(&mtx);
    nw4r::math::MTX34Trans(&mtx, &pos, &mtx);
    nw4r::math::MTX34RotXYZDeg(&rotMtx, rot.x, rot.y,
                               rot.z);
    nw4r::math::MTX34Mult(&mtx, &mtx, &rotMtx);

    nw4r::math::VEC3 scale(0.7f, 0.7f, 0.7f);

    nw4r::math::MTX34 flipMtx = mtx;
    flipMtx._10 *= -1.0f;
    flipMtx._11 *= -1.0f;
    flipMtx._12 *= -1.0f;
    flipMtx._13 *= -1.0f;

    for (int i = 0; i < 2; i++) {
        if (mKokeshis[i]->GetBodyModel()->GetScnObj() != NULL) {
            mKokeshis[i]->GetBodyModel()->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, i == 0 ? &mtx : &flipMtx);
        }
        mKokeshis[i]->GetBodyModel()->SetBaseScale(scale);
        mKokeshis[i]->GetBodyModel()->UpdateFrame();

        if (isVisible) {
            mKokeshis[i]->GetBodyModel()->Calc();

            nw4r::math::MTX34 leftMtx;
            nw4r::math::MTX34 rightMtx;
            nw4r::math::MTX34 headMtx;

            mKokeshis[i]->GetHeadJointMtx((EGG::Matrix34f*)&headMtx);
            mKokeshis[i]->GetLeftHandJointMtx((EGG::Matrix34f*)&leftMtx);
            mKokeshis[i]->GetRightHandJointMtx(
                (EGG::Matrix34f*)&rightMtx);

            if (i != 0) {
                nw4r::math::MTX34 mirrorMtx(
                    -1.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 1.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 1.0f, 0.0f);
                nw4r::math::MTX34Mult(&headMtx, &headMtx, &mirrorMtx);
            }

            if (mKokeshis[i]->GetNigaoeModel()->GetScnObj() != NULL) {
                mKokeshis[i]->GetNigaoeModel()->GetScnObj()->SetMtx(
                    nw4r::g3d::ScnObj::MTX_LOCAL, &headMtx);
            }
            mKokeshis[i]->GetNigaoeModel()->SetBaseScale(scale);
            mKokeshis[i]->GetNigaoeModel()->UpdateFrame();
            mKokeshis[i]->GetNigaoeModel()->Calc();

            if (mKokeshis[i]->GetLeftHandModel()->GetScnObj() !=
                NULL) {
                mKokeshis[i]->GetLeftHandModel()->GetScnObj()->SetMtx(
                    nw4r::g3d::ScnObj::MTX_LOCAL, &leftMtx);
            }
            mKokeshis[i]->GetLeftHandModel()->SetBaseScale(scale);
            mKokeshis[i]->GetLeftHandModel()->UpdateFrame();
            mKokeshis[i]->GetLeftHandModel()->Calc();

            if (mKokeshis[i]->GetRightHandModel()->GetScnObj() !=
                NULL) {
                mKokeshis[i]->GetRightHandModel()->GetScnObj()->SetMtx(
                    nw4r::g3d::ScnObj::MTX_LOCAL, &rightMtx);
            }
            mKokeshis[i]->GetRightHandModel()->SetBaseScale(scale);
            mKokeshis[i]->GetRightHandModel()->UpdateFrame();
            mKokeshis[i]->GetRightHandModel()->Calc();

            if (i != 1 || lbl_804BF9E0 != 0) {
                mKokeshis[i]->GetBodyModel()->Entry();
                mKokeshis[i]->GetNigaoeModel()->Entry();
                mKokeshis[i]->GetLeftHandModel()->Entry();
                mKokeshis[i]->GetRightHandModel()->Entry();
            }
        }
    }
}

/**
 * @brief Does nothing
 */
void RPBowPlayerLaneNpc::VF_0x14() {}

} // namespace Bowling
