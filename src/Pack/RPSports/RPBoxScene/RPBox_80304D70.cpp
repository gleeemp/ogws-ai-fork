#include <Pack/RPSports/RPBoxScene.h>

// Declarations of functions defined in other units
extern "C" void fn_801C2A20(void* pObj);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);

//! Vtable of the object handled by this unit
extern u32 lbl_803C9C90[];

/**
 * @brief Kokeshi manager as seen by this unit
 * @details The manager keeps five slot groups of two pointers, each group
 * starting 0x10 bytes after the previous one, and its vtable at 0x0.
 */
struct Unk80305350 {
    void* vtable;          // at 0x0
    u8 pad_04[0xC];        // at 0x4
    void* field_0x10;      // at 0x10
    void* field_0x14;      // at 0x14
    void* field_0x18;      // at 0x18
    u8 pad_1C[0x8];        // at 0x1C
    void* field_0x24;      // at 0x24
    void* field_0x28;      // at 0x28
    u8 pad_2C[0x8];        // at 0x2C
    void* field_0x34;      // at 0x34
    void* field_0x38;      // at 0x38
    u8 pad_3C[0x8];        // at 0x3C
    void* field_0x44;      // at 0x44
    void* field_0x48;      // at 0x48
    u8 pad_4C[0x8];        // at 0x4C
    void* field_0x54;      // at 0x54
    void* field_0x58;      // at 0x58
    u8 pad_5C[0x8];        // at 0x5C
    void* field_0x64;      // at 0x64
    void* field_0x68;      // at 0x68
};

/**
 * @brief Unused
 */
extern "C" void fn_803053C4() {}

/**
 * @brief Destructor of the Kokeshi manager
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_803052F4(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructs the Kokeshi manager
 *
 * @param pObj Object
 */
extern "C" Unk80305350* fn_80305350(Unk80305350* pObj) {
    fn_801C2A20(pObj);

    pObj->field_0x10 = NULL;
    pObj->vtable = lbl_803C9C90;
    pObj->field_0x14 = NULL;
    pObj->field_0x18 = NULL;
    pObj->field_0x24 = NULL;
    pObj->field_0x28 = NULL;
    pObj->field_0x34 = NULL;
    pObj->field_0x38 = NULL;
    pObj->field_0x44 = NULL;
    pObj->field_0x48 = NULL;
    pObj->field_0x54 = NULL;
    pObj->field_0x58 = NULL;
    pObj->field_0x64 = NULL;
    pObj->field_0x68 = NULL;

    return pObj;
}
