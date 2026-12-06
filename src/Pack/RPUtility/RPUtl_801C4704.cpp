#include <Pack/RPKernel/IRPSysHostIOSocket.h>

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);

// Vtable of the class implemented by this unit
extern void* lbl_803C19E0[];

/**
 * @brief Socket data operated on by this unit
 */
struct Unk801C4704Data {
    u8 pad_00[0x5];   // offset 0x0, size 0x5
    u8 field_0x05;    // offset 0x5, size 0x1
    u16 field_0x06;   // offset 0x6, size 0x2
    s16 field_0x08;   // offset 0x8, size 0x2
    u8 pad_0A[0xA];   // offset 0xA, size 0xA
    f32 field_0x14;   // offset 0x14, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801C4704 : public IRPSysHostIOSocket {
    u32 field_0x04;               // offset 0x4, size 0x4
    u32 field_0x08;               // offset 0x8, size 0x4
    u32 field_0x0C;               // offset 0xC, size 0x4
    Unk801C4704Data* field_0x10;  // offset 0x10, size 0x4
};

/**
 * @brief Starts the socket data timer, once
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801C4704(Unk801C4704* pObj) {
    if (pObj->field_0x08 != 0) {
        return;
    }

    pObj->ListenPropertyEvent();

    Unk801C4704Data* pData = pObj->field_0x10;
    pData->field_0x14 = pData->field_0x08;
    pData->field_0x05 = 0;
    pData->field_0x06 = 1;
    pObj->field_0x08 = 1;
}

/**
 * @brief Returns zero
 */
extern "C" u32 fn_801C4784() {
    return 0;
}

/**
 * @brief Unused
 */
extern "C" void fn_801C478C() {}

/**
 * @brief Constructor
 *
 * @param pObj Unknown object
 */
extern "C" Unk801C4704* fn_801C4790(Unk801C4704* pObj) {
    __ct__18IRPSysHostIOSocketFv((IRPSysHostIOSocket*)pObj);
    *(void***)pObj = lbl_803C19E0;
    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Unknown object
 * @param freeFlag Whether to free the object
 */
extern "C" Unk801C4704* fn_801C47CC(Unk801C4704* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__18IRPSysHostIOSocketFv((IRPSysHostIOSocket*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
