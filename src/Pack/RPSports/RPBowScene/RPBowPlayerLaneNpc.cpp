#include <Pack/RPSports/RPBowScene/bowling.h>

#include <Pack/RPUtility/RPUtlRandom.h>

#define nullptr 0

extern "C" void* __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);
extern "C" void* __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub,
                                          int freeFlag);

extern u8 lbl_804BF9E0;

namespace Bowling {

void fn_8034CFC4(NpcIdleState* pState, int arg1, int arg2);



/**
 * @brief Object reached through the avatar's body model
 */
struct Unk803472ECBodyModel {
    u8 pad_00[0x2C];          // offset 0x0
    RPGrpModelAnm* mpModelAnm;  // offset 0x2C
};

struct Unk803472ECKokeshi {
    u8 pad_00[0xA8];          // offset 0x0
    RPGrpModel* mpBodyModel;  // offset 0xA8
};

/**
 * @brief Hides the active bowler and blends its model animations randomly
 *
 * @param pNpc Player lane NPC
 */
extern "C" void fn_803472EC(RPBowPlayerLaneNpc* pNpc) {
    RPGrpModelAnm* pAnm =
        ((Unk803472ECBodyModel*)((Unk803472ECKokeshi*)pNpc->mKokeshis[0])
             ->mpBodyModel)
            ->mpModelAnm;

    f32 rnd = RPUtlRandom::getF32() *
              (f32)pAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, 0);

    for (int i = 0; i < 2; i++) {
        pAnm = ((Unk803472ECBodyModel*)((Unk803472ECKokeshi*)pNpc
                                            ->mKokeshis[i])
                    ->mpBodyModel)
                   ->mpModelAnm;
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
 * @brief Destroys and optionally frees the specified player lane NPC
 *
 * @param pNpc Player lane NPC to destroy
 * @param freeFlag Whether the NPC should be freed
 * @return Destroyed NPC
 */
extern "C" void* fn_803474F4(RPBowPlayerLaneNpc* pNpc, int freeFlag) {
    if (pNpc != nullptr) {
        IRPSysHostIOSocket* pIdleStateSocket =
            (IRPSysHostIOSocket*)&pNpc->npcIdleState;

        if (pIdleStateSocket != nullptr) {
            __dt__18IRPSysHostIOSocketFv(pIdleStateSocket, 0);
        }

        __dt__18IRPSysHostIOSocketFv((IRPSysHostIOSocket*)&pNpc->unkPtr_0x4, 0);

        RP_DEBUG_STUB_1* pStub = (RP_DEBUG_STUB_1*)pNpc;

        if (pStub != nullptr) {
            __dt__15RP_DEBUG_STUB_1Fv(pStub, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pNpc);
        }
    }

    return pNpc;
}

} // namespace Bowling

extern "C" {
struct SeatPos {
    f32 x;
    f32 y;
};
struct SeatTable {
    SeatPos seats[4];
};
extern SeatTable lbl_80393180;
}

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
