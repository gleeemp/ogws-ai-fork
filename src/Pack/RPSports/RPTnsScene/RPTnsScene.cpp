#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>

#include <revolution/WPAD.h>

// Declarations of functions defined in other units
extern "C" void fn_8021462C(Unk803C3870* pObj);
extern "C" void fn_80214634(Unk803C3870* pObj);
extern "C" void fn_8021463C(Unk803C3870* pObj);
extern "C" void fn_802147DC(Unk803C3870* pObj);
extern "C" void fn_80214838(Unk803C3870* pObj);
extern "C" void fn_80214884(Unk803C3870* pObj);
extern "C" void fn_80214978(Unk803C3870* pObj);
extern "C" void fn_80214A08(Unk803C3870* pObj);
extern "C" void fn_80214AC8(Unk803C3870* pObj);
extern "C" void fn_80214B64(Unk803C3870* pObj);
extern "C" void fn_80214FBC();
extern "C" void fn_80215000();

//! Sports context owned by the scene, the object at lbl_804BF768
extern Unk803C3870* lbl_804BF768;

/**
 * @brief Destructor
 */
RPTnsScene::~RPTnsScene() {}

/**
 * @brief Constructs the scene
 */
void RPTnsScene::OnConfigure() {
    fn_80215000();

    Unk803C3870* pContext = lbl_804BF768;
    mpContext = pContext;
    fn_80214B64(pContext);
}

/**
 * @brief Runs both callbacks of the object owned by this scene
 */
void RPTnsScene::OnLoadResource() {
    fn_80214AC8(mpContext);
    fn_80214A08(mpContext);
}

/**
 * @brief Forwards to the object owned by this scene
 */
void RPTnsScene::OnReset() {
    fn_80214978(mpContext);
}

/**
 * @brief Resets or tears down the object owned by this scene
 */
void RPTnsScene::OnCalculate() {
    if (mpContext->mUnk10 != 0) {
        fn_8021463C(mpContext);
    } else {
        fn_80214884(mpContext);

        for (s32 i = 3; i >= 0; i--) {
            fn_80214838(mpContext);
        }

        fn_802147DC(mpContext);
        fn_8021463C(mpContext);
    }
}

/**
 * @brief Stops the rumble of every controller
 */
void RPTnsScene::OnExit() {
    fn_80214FBC();

    for (s32 i = 3; i >= 0; i--) {
        WPADControlMotor(i, 0);
    }
}

/**
 * @brief Forwards to the object owned by this scene
 */
void RPTnsScene::OnUserDraw() {
    fn_80214634(mpContext);
}

/**
 * @brief Unused
 */
void RPTnsScene::OnDebugDraw() {}

/**
 * @brief Forwards to the object owned by this scene
 */
void RPTnsScene::pauseCallBack(bool /* enter */) {
    fn_8021462C(mpContext);
}
