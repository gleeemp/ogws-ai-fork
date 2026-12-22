// Behaviour-equivalent tier: links each of the six NPC managers to its lane, its three NPC
// contexts, its ball return rack and its ball. The rack index comes from a fixed six-entry mapping.
#include <Pack/RPSports/RPBowScene/bowling.h>

namespace Bowling {

void RPBowManagerContext::LinkNpcLanes(RPBowGlobalLaneManager* pLaneManager, SceneObjectManager* pSceneObjectManager) {
    for (int i = 0; i < 6; i++) {
        const int sBallReturnMapping[] = { 0, 1, 0, 3, 2, 3 };

        mpManagers[i]->Setup(
            pLaneManager->pLanes[i + 1],
            pSceneObjectManager->entities.npcs[i * 3 + 0],
            pSceneObjectManager->entities.npcs[i * 3 + 1],
            pSceneObjectManager->entities.npcs[i * 3 + 2],
            i,
            pSceneObjectManager->entities.ballReturns[sBallReturnMapping[i]],
            pSceneObjectManager->entities.balls[i + 1]
        );
    }
}

}  // namespace Bowling
