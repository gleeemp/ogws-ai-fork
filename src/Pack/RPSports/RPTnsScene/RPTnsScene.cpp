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
 * @brief Unused
 */
extern "C" void fn_80214488() {}

/**
 * @brief Forwards to the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80214480(RPTnsScene* pObj) {
    fn_8021462C(pObj->mpContext);
}

/**
 * @brief Forwards to the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8021448C(RPTnsScene* pObj) {
    fn_80214634(pObj->mpContext);
}

/**
 * @brief Stops the rumble of every controller
 */
extern "C" void fn_80214494() {
    fn_80214FBC();

    for (s32 i = 3; i >= 0; i--) {
        WPADControlMotor(i, 0);
    }
}

/**
 * @brief Resets or tears down the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802144D4(RPTnsScene* pObj) {
    if (pObj->mpContext->mUnk10 != 0) {
        fn_8021463C(pObj->mpContext);
    } else {
        fn_80214884(pObj->mpContext);

        for (s32 i = 3; i >= 0; i--) {
            fn_80214838(pObj->mpContext);
        }

        fn_802147DC(pObj->mpContext);
        fn_8021463C(pObj->mpContext);
    }
}

/**
 * @brief Forwards to the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8021454C(RPTnsScene* pObj) {
    fn_80214978(pObj->mpContext);
}

/**
 * @brief Runs both callbacks of the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80214554(RPTnsScene* pObj) {
    fn_80214AC8(pObj->mpContext);
    fn_80214A08(pObj->mpContext);
}

/**
 * @brief Constructs the scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8021458C(RPTnsScene* pObj) {
    fn_80215000();

    Unk803C3870* pContext = lbl_804BF768;
    pObj->mpContext = pContext;
    fn_80214B64(pContext);
}
