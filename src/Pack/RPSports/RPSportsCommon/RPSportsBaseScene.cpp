#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>

// Extern Functions
extern "C" void fn_801F9484();
extern "C" void fn_802143E8();
extern "C" void fn_801EE848(RPSportsBaseScene* pScene);
extern "C" void fn_801EE974(RPSportsBaseScene* pScene);
extern "C" void fn_801EEA8C(RPSportsBaseScene* pScene);
extern "C" void fn_801EEB88(RPSportsBaseScene* pScene);
extern "C" void fn_801EEC88(RPSportsBaseScene* pScene);
extern "C" void* fn_801F9390(void* pMgr, u32 id);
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
 * @brief Sorts the scene's players
 */
// TODO(fork): 97.65% registers: i, j and the two entry pointers take r31, r28, r27, r29 in our build
// where retail has r29, r27, r31, r28; the same four registers, only coloured differently.
extern "C" void fn_801EF228(RPSportsBaseScene* pScene) {
    u8* pBase = (u8*)pScene;
    int i = *(int*)(pBase + 0x98) - 1;
    u8* pOuterEntry = pBase + i * 4;
    do {
        u8* pOuter = *(u8**)(pOuterEntry + 0x88);
        float fOuter = fn_801F8360(fn_801F9390(lbl_804BF740, *(u32*)(pOuter + 0x2C)), 0);
        int j = *(int*)(pBase + 0x98) - 1;
        u8* pInnerEntry = pBase + j * 4;
        do {
            if (i != j) {
                u8* pInner = *(u8**)(pInnerEntry + 0x88);
                float fInner = fn_801F8360(fn_801F9390(lbl_804BF740, *(u32*)(pInner + 0x2C)), 0);
                if (fOuter > fInner) {
                    int inner = *(int*)(pInner + 0x234);
                    int outer = *(int*)(pOuter + 0x234);
                    if (inner < outer) {
                        *(int*)(pOuter + 0x234) = inner;
                        *(int*)(pInner + 0x234) = outer;
                    }
                }
            }
            pInnerEntry -= 4;
        } while (--j >= 0);
        pOuterEntry -= 4;
    } while (--i >= 0);
}

/**
 * @brief Unknown
 */
extern "C" void fn_801EF2EC() {}
