#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>

#include <egg/core.h>

// Declarations of functions defined in other units
extern "C" {
void* __nw__FUl(u32 size);
void* __nw__FUlPQ23EGG4Heapi(u32 size, EGG::Heap* pHeap, int align);
void __ct__18IRPSysHostIOSocketFv(void* pSocket);
void __dt__18IRPSysHostIOSocketFv(void* pSocket, int freeFlag);
void __dl__FPv(void* pBlock);
void* fn_801CECD4(void* pObj, EGG::Heap* pHeap);
}

// Declarations of data defined in other units
extern "C" u32 lbl_803C3718[];

// Declarations of data defined in this unit
extern "C" IRPSysHostIOSocket* lbl_804BF760;

/**
 * @brief Object operated on by this unit
 */
struct Unk80213E14 {
    u8 pad_00[0x4];   // at 0x0
    void* pUnk_0x04;  // at 0x4
    void* pUnk_0x08;  // at 0x8
    u8 field_0x0C;    // at 0xC
};

/**
 * @brief Socket created by this unit
 */
struct Unk80213E14Socket {
    u32* pVtbl;      // at 0x0
    u32 field_0x04;  // at 0x4
    u8 pad_08[0x410]; // at 0x8
};

/**
 * @brief Empty function of the socket object
 */
extern "C" void fn_80214318() {}

/**
 * @brief Empty function of the update of the socket object
 */
extern "C" void fn_8021431C() {}

/**
 * @brief Creates the manager of the socket object
 *
 * @param pObj Object
 * @param pUnk Unknown argument
 * @param pHeap Heap to allocate from
 */
extern "C" void fn_80214320(Unk80213E14* pObj, void* pUnk, EGG::Heap* pHeap) {
    void* pMgr = __nw__FUlPQ23EGG4Heapi(0xC, pHeap, 4);

    if (pMgr != NULL) {
        pMgr = fn_801CECD4(pMgr, pHeap);
    }

    pObj->pUnk_0x04 = pMgr;
    pObj->pUnk_0x08 = pUnk;
    pObj->field_0x0C = 0;
}

/**
 * @brief Destroys and optionally frees the specified socket object
 *
 * @param pSocket Socket object
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80214390(void* pSocket, int freeFlag) {
    if (pSocket != NULL) {
        __dt__18IRPSysHostIOSocketFv(pSocket, 0);

        if (freeFlag > 0) {
            __dl__FPv(pSocket);
        }
    }

    return pSocket;
}

/**
 * @brief Destroys the socket object of this unit
 */
extern "C" void fn_802143E8() {
    delete lbl_804BF760;
    lbl_804BF760 = NULL;
}

/**
 * @brief Creates the socket object of this unit
 */
extern "C" void fn_8021442C() {
    Unk80213E14Socket* pSocket =
        (Unk80213E14Socket*)__nw__FUl(sizeof(Unk80213E14Socket));

    if (pSocket != NULL) {
        __ct__18IRPSysHostIOSocketFv(pSocket);
        pSocket->pVtbl = lbl_803C3718;
        pSocket->field_0x04 = 0;
    }

    lbl_804BF760 = (IRPSysHostIOSocket*)pSocket;
}
