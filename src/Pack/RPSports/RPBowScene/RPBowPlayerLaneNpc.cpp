#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

#include <Pack/RPUtility/RPUtlRandom.h>

extern u8 lbl_804BF9E0;

namespace Bowling {

void fn_8034CFC4(NpcIdleState* pState, int arg1, int arg2);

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
