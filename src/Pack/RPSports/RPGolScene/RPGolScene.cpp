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
extern UnkGolMainObj* lbl_804BF850;

/**
 * @brief Unused
 */
extern "C" void fn_8028DF74() {}

/**
 * @brief Forwards to the golf main object
 *
 * @param pObj Scene
 */
extern "C" void fn_8028DF78(RPGolScene* pObj) {
    fn_8028E0B0(pObj->unk9C);
}

/**
 * @brief Updates this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_8028DF80(RPGolScene* pObj) {
    fn_8028E0E4(pObj->unk9C);
    fn_8028E814();
}

/**
 * @brief Forwards to the golf main object
 *
 * @param pObj Scene
 */
extern "C" void fn_8028DFA8(RPGolScene* pObj) {
    fn_8028E158(pObj->unk9C);
}

/**
 * @brief Forwards to the golf main object
 *
 * @param pObj Scene
 */
extern "C" void fn_8028DFE8(RPGolScene* pObj) {
    fn_8028E40C(pObj->unk9C);
}

/**
 * @brief Runs both callbacks of the golf main object
 *
 * @param pObj Scene
 */
extern "C" void fn_8028DFB0(RPGolScene* pObj) {
    fn_8028E3A4(pObj->unk9C);
    fn_8028E39C(pObj->unk9C);
}

/**
 * @brief Destructor
 */
RPGolScene::~RPGolScene() {}

/**
 * @brief Constructs the scene
 *
 * @param pObj Scene
 */
extern "C" void fn_8028DFF0(RPGolScene* pObj) {
    fn_8028E858(pObj);

    pObj->unk9C = lbl_804BF850;
    fn_8028E584(pObj->unk9C);

    pObj->unk9C->unk04 = pObj;
}
