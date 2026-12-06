#include <Pack/RPUtility.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C19F8[4];
extern "C" void* lbl_804BF6C0;

/**
 * @brief Object owned by the singleton instance of this unit
 */
struct Unk801C4828 {
    void** mpVtbl; // at 0x0
};

/**
 * @brief View of the singleton instance with its virtual interface
 */
class Unk801C4874 {
public:
    virtual void vfn_0x8(int flag) = 0; // at 0x8
};

/**
 * @brief Object operated on by fn_801C48F4
 */
struct Unk801C48F4 {
    void* mpVtbl; // at 0x0
    u32 unk4;     // at 0x4
};

/**
 * @brief Unused stub
 */
extern "C" void fn_801C4828() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_801C482C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_801C4830() {}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pBlock Object to destroy
 * @param size Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_801C4834(void* pBlock, int size) {
    if (pBlock != NULL) {
        if (size > 0) {
            ::operator delete(pBlock);
        }
    }

    return pBlock;
}

/**
 * @brief Destroys the singleton instance of this unit
 */
extern "C" void fn_801C4874() {
    Unk801C4874* pObj = (Unk801C4874*)lbl_804BF6C0;

    if (pObj != NULL) {
        pObj->vfn_0x8(1);
    }

    lbl_804BF6C0 = NULL;
}

/**
 * @brief Creates the singleton instance of this unit
 */
extern "C" void fn_801C48B8() {
    Unk801C4828* pObj = new Unk801C4828;

    if (pObj != NULL) {
        pObj->mpVtbl = (void**)lbl_803C19F8;
    }

    lbl_804BF6C0 = pObj;
}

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
