#include <Pack/RPSports/RPGolScene.h>

// Extern Data
//! @brief Zero value
extern f32 lbl_804C4814;
//! @brief Model name
extern char* lbl_804BE888;
//! @brief Model name
extern char* lbl_804BE890;
//! @brief Model name used when the check passes
extern char* lbl_804BE898;
//! @brief Model name used when the check fails
extern char* lbl_804BE894;
//! @brief Material name
extern void* lbl_804BE88C;
//! @brief Byte written to the sub-object
extern u8 lbl_804C3F7A;

/**
 * @brief Object operated on by this unit
 */
struct Unk802B4F2C {
    u8 pad_00[0x4];  // offset 0x0, size 0x4
    void** ppField04; // offset 0x4, size 0x4
    u8 pad_08[0x44]; // offset 0x8, size 0x44
    s32 field_0x4C;  // offset 0x4C, size 0x4
    f32 field_0x50;  // offset 0x50, size 0x4
};

// Declarations of functions defined in other units
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" u32 fn_8029D438();
extern "C" void fn_80290778(u32 a, u32 b, u32 c, RPGrpHandle model, void* pName, u32, u32,
                           u32, u32, u32);
extern "C" void fn_80290588(u32 a, RPGrpHandle model, u32, void* pName, u32);

/**
 * @brief Tests whether the counter has not exceeded its maximum
 *
 * @param pObj Object
 */
extern "C" s32 fn_802B5194(Unk802B4F2C* pObj) {
    return pObj->field_0x4C <= 0x28;
}

/**
 * @brief Resets the counter and the timer
 *
 * @param pObj Object
 */
extern "C" void fn_802B51B0(Unk802B4F2C* pObj) {
    f32 value = lbl_804C4814;
    pObj->field_0x4C = 0;
    pObj->field_0x50 = value;
}

/**
 * @brief Sets the counter to its maximum
 *
 * @param pObj Object
 */
extern "C" void fn_802B51C4(Unk802B4F2C* pObj) {
    pObj->field_0x4C = 0x28;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 */
extern "C" void* fn_802B55D8(void* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Creates and registers a model
 *
 * @param a First argument
 * @param b Second argument
 * @param c Third argument
 */
extern "C" void fn_802B5638(u32 a, u32 b, u32 c) {
    RPGrpHandle model = RPGolResourceManager::createModel(lbl_804BE888, RPGolResourceManager::EArchive_GameCommon);

    fn_80290778(a, b, c, model, lbl_804BE88C, 0, 0, 1, 0, 0);
}

/**
 * @brief Creates, registers and configures a model
 *
 * @param a First argument
 * @param b Second argument
 * @param c Third argument
 */
extern "C" void fn_802B56B8(u32 a, u32 b, u32 c) {
    void* pName = fn_8029D438() ? lbl_804BE898 : lbl_804BE894;
    RPGrpHandle model = RPGolResourceManager::createModel(lbl_804BE890, RPGolResourceManager::EArchive_GameCommon);

    fn_80290778(a, b, c, model, pName, 0, 0, 1, 0, 0);
    fn_80290588(a, model, 0, pName, 1);
    ((u8*)*(void**)(a + 4))[4] = lbl_804C3F7A;
}
