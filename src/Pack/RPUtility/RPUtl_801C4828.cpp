#include <Pack/RPUtility.h>
#include <Pack/RPUtility/RPUtl_801C4828Obj.h>

// Declarations of data defined in this unit
Unk803C19F8* lbl_804BF6C0;

/**
 * @brief Object operated on by fn_801C48F4
 */
struct Unk801C48F4 {
    void* mpVtbl; // at 0x0
    u32 unk4;     // at 0x4
};

/**
 * @brief Stores the specified value in an object
 *
 * @param pObj Target object
 * @param value Value to store
 * @return Whether the value was stored
 */
extern "C" int fn_801C48F4(Unk801C48F4* pObj, u32 value) {
    pObj->unk4 = value;
    return 1;
}

/**
 * @brief Creates the singleton instance of this unit
 */
extern "C" void fn_801C48B8() {
    lbl_804BF6C0 = new Unk803C19F8;
}

/**
 * @brief Destroys the singleton instance of this unit
 */
extern "C" void fn_801C4874() {
    delete lbl_804BF6C0;
    lbl_804BF6C0 = NULL;
}

/**
 * @brief Destroys the object
 */
Unk803C19F8::~Unk803C19F8() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_801C4830() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_801C482C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_801C4828() {}
