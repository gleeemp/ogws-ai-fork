#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolMain.h>
#include <Pack/RPSports/RPGolScene/RPGolScene.h>

// Declarations of functions defined in other units
extern "C" void fn_8028E0B0(void* pObj);
extern "C" void fn_8028E0E4(void* pObj);
extern "C" void fn_8028E158(void* pObj);
extern "C" void fn_8028E39C(void* pObj);
extern "C" void fn_8028E3A4(void* pObj);
extern "C" void fn_8028E40C(void* pObj);
extern "C" void fn_8028E584(void* pObj);
extern "C" void fn_8028E814();
extern "C" void fn_8028E858(void* pObj);
//! The golf main object the scene runs (RPGolMain.cpp)
UnkGolMainObj* lbl_804BF850;

/**
 * @brief Destructor
 */
RPGolScene::~RPGolScene() {}

/**
 * @brief Constructs the scene
 */
void RPGolScene::OnConfigure() {
    fn_8028E858(this);

    unk9C = lbl_804BF850;
    fn_8028E584(unk9C);

    unk9C->unk04 = this;
}

/**
 * @brief Forwards to the golf main object
 */
void RPGolScene::OnLoadResource() {
    fn_8028E40C(unk9C);
}

/**
 * @brief Runs both callbacks of the golf main object
 */
void RPGolScene::OnReset() {
    fn_8028E3A4(unk9C);
    fn_8028E39C(unk9C);
}

/**
 * @brief Forwards to the golf main object
 */
void RPGolScene::OnCalculate() {
    fn_8028E158(unk9C);
}

/**
 * @brief Updates this scene
 */
void RPGolScene::OnExit() {
    fn_8028E0E4(unk9C);
    fn_8028E814();
}

/**
 * @brief Forwards to the golf main object
 */
void RPGolScene::OnUserDraw() {
    fn_8028E0B0(unk9C);
}

/**
 * @brief Unused
 */
void RPGolScene::OnDebugDraw() {}
