#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytSkillGraph.h>

// Extern Functions
extern "C" void fn_801F9484();
extern "C" void fn_802143E8();
extern "C" void fn_801EE848(RPSportsBaseScene* pScene);
extern "C" void fn_801EE974(RPSportsBaseScene* pScene);
extern "C" void fn_801EEA8C(RPSportsBaseScene* pScene);
extern "C" void fn_801EEB88(RPSportsBaseScene* pScene);
extern "C" void fn_801EEC88(RPSportsBaseScene* pScene);
extern "C" void* fn_801F9390(void* pLayout, s32 index);
extern "C" float fn_801F8360(void* pObj, int index);

// Extern Data
extern "C" void* lbl_804BF730;
extern "C" void* lbl_804BF740;

/**
 * @brief Exits this scene
 */
void RPSportsBaseScene::Exit() {
    OnExit();
    fn_801F9484();
    fn_802143E8();
    lbl_804BF730 = NULL;
}

/**
 * @brief Called when this scene exits
 */
void RPSportsBaseScene::OnExit() {}

/**
 * @brief Renders this scene
 */
void RPSportsBaseScene::DebugDraw() {
    OnDebugDraw();
}

/**
 * @brief Called when this scene is drawn for debugging
 */
void RPSportsBaseScene::OnDebugDraw() {}

/**
 * @brief Draws this scene
 */
void RPSportsBaseScene::UserDraw() {
    OnUserDraw();
    fn_801EE848(this);
}

/**
 * @brief Called when this scene is drawn
 */
void RPSportsBaseScene::OnUserDraw() {}

/**
 * @brief Updates this scene
 */
void RPSportsBaseScene::Calculate() {
    OnCalculate();
    fn_801EE974(this);
}

/**
 * @brief Called when this scene is updated
 */
void RPSportsBaseScene::OnCalculate() {}

/**
 * @brief Re-initializes this scene
 */
void RPSportsBaseScene::Reset() {
    fn_801EEA8C(this);
    OnReset();
}

/**
 * @brief Called when this scene is re-initialized
 */
void RPSportsBaseScene::OnReset() {}

/**
 * @brief Loads this scene's resources
 */
void RPSportsBaseScene::LoadResource() {
    fn_801EEB88(this);
    OnLoadResource();
}

/**
 * @brief Called when this scene's resources are loaded
 */
void RPSportsBaseScene::OnLoadResource() {}

/**
 * @brief Configures this scene
 */
void RPSportsBaseScene::Configure() {
    lbl_804BF730 = this;
    fn_801EEC88(this);
    OnConfigure();
}

/**
 * @brief Called when this scene is configured
 */
void RPSportsBaseScene::OnConfigure() {}

/**
 * @brief Sorts the skill graph's entries by their scores
 *
 * @param pThis Skill graph layout object
 */
extern "C" void fn_801EF228(RPSportsLytSkillGraph* pThis) {
    s32 outer, inner;
    s32 i = pThis->field_0x98 - 1;
    do {
        RPSportsSkillEntry* pOuter = pThis->mEntries[i];
        f32 rateOuter =
            fn_801F8360(fn_801F9390(lbl_804BF740, (s32)pOuter->mObj), 0);

        s32 j = pThis->field_0x98 - 1;
        do {
            if (i != j) {
                RPSportsSkillEntry* pInner = pThis->mEntries[j];
                f32 rateInner =
                    fn_801F8360(fn_801F9390(lbl_804BF740, (s32)pInner->mObj), 0);

                if (rateOuter > rateInner) {
                    inner = pInner->field_0x234;
                    outer = pOuter->field_0x234;
                    if (outer > inner) {
                        pOuter->field_0x234 = inner;
                        pInner->field_0x234 = outer;
                    }
                }
            }
        } while (--j >= 0);
    } while (--i >= 0);
}

/**
 * @brief Unknown
 */
extern "C" void fn_801EF2EC() {}
