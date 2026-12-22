#include <Pack/RPSports/RPGolScene.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjTee.h>

// Declarations of functions defined in other units
extern "C" void fn_80290654(RPGolMapObjBase* pObj);
extern "C" f32 fn_8029792C();

/**
 * @brief Constructor
 */
RPGolMapObjTee::RPGolMapObjTee() : mUnk50(0) {}

/**
 * @brief Constructs the object and applies the current offset
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80296F54(RPGolMapObjTee* pObj) {
    fn_80290654(pObj);

    f32 ofs = fn_8029792C();

    pObj->mpUnk4C->y += ofs;
}

/**
 * @brief Unused
 */
extern "C" void fn_80296F50() {}
