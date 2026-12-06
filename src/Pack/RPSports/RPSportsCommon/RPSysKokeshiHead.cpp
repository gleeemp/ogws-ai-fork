#include <Pack/RPKernel/RPSysKokeshi.h>

#include <egg/math.h>

#include <revolution/MTX.h>

// Forward declarations
struct RPSysKokeshiHead;

// Extern Data
extern "C" void* lbl_803C20A0[];

// Extern Functions
extern "C" void __ct__12RPSysKokeshiFPC19RPSysKokeshiGenInfo(
    RPSysKokeshi* pKokeshi, const RPSysKokeshiGenInfo* pGenInfo);
extern "C" void __ct__18IRPSysHostIOSocketFPCce(void* pSocket,
                                                const char* pName, ...);
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pSocket, int freeFlag);
extern "C" void __dt__12RPSysKokeshiFv(RPSysKokeshi* pKokeshi, int freeFlag);
extern "C" void* fn_801D8FA8(RPSysKokeshiHead* pThis,
                             int freeFlag) DECOMP_DONT_INLINE;

/**
 * @brief Mii head model of a kokeshi avatar
 * @details Adds a host I/O socket, a joint offset and a joint matrix to the
 * avatar base.
 */
struct RPSysKokeshiHead {
    u8 pad0[0xB4];           // at 0x0
    u32 mSocketVtbl;         // at 0xB4
    u32 mFlags;              // at 0xB8
    EGG::Vector3f mOffset;   // at 0xBC
    EGG::Matrix34f mMtx;     // at 0xC8
};

/**
 * @brief Sets the joint matrix and the joint offset of this head
 *
 * @param pThis Mii head
 * @param pMtx Joint matrix
 * @param pOffset Joint offset
 */
extern "C" void fn_801D8DF0(RPSysKokeshiHead* pThis,
                            const EGG::Matrix34f* pMtx,
                            const EGG::Vector3f* pOffset) {
    pThis->mMtx.copyFrom(*pMtx);

    pThis->mOffset.x = pOffset->x;
    pThis->mOffset.y = pOffset->y;
    pThis->mOffset.z = pOffset->z;
}

/**
 * @brief Resets the joint matrix and the joint offset of this head
 *
 * @param pThis Mii head
 */
extern "C" void fn_801D8F84(RPSysKokeshiHead* pThis) {
    pThis->mFlags |= 1;

    pThis->mOffset.x = 1.0f;
    pThis->mOffset.y = 1.0f;
    pThis->mOffset.z = 1.0f;

    PSMTXIdentity(pThis->mMtx.m);
}

/**
 * @brief Destroys this head and optionally frees it
 *
 * @param pThis Mii head
 * @param freeFlag Whether the head should be freed
 * @return Destroyed head
 */
extern "C" void* fn_801D8FA8(RPSysKokeshiHead* pThis, int freeFlag) {
    if (pThis != NULL) {
        __dt__18IRPSysHostIOSocketFv(&pThis->mSocketVtbl, 0);
        __dt__12RPSysKokeshiFv((RPSysKokeshi*)pThis, 0);

        if (freeFlag > 0) {
            ::operator delete(pThis);
        }
    }

    return pThis;
}

/**
 * @brief Destroys this head from the address of its host I/O socket
 *
 * @param pSocket Host I/O socket of the head
 * @param freeFlag Whether the head should be freed
 */
extern "C" void* fn_801D9070(void* pSocket, int freeFlag) {
    return fn_801D8FA8((RPSysKokeshiHead*)((u8*)pSocket - 0xB4), freeFlag);
}

/**
 * @brief Creates a Mii head for the specified generation parameters
 *
 * @param pThis Mii head
 * @param pGenInfo Mii generation parameters
 * @return Created head
 */
extern "C" RPSysKokeshiHead*
fn_801D9010(RPSysKokeshiHead* pThis, const RPSysKokeshiGenInfo* pGenInfo) {
    __ct__12RPSysKokeshiFPC19RPSysKokeshiGenInfo((RPSysKokeshi*)pThis, pGenInfo);
    __ct__18IRPSysHostIOSocketFPCce(&pThis->mSocketVtbl, "Kokeshi Head");

    pThis->mFlags = 0;

    *(void**)pThis = (void*)lbl_803C20A0;
    *(void**)((u8*)pThis + 0xB4) = (u8*)lbl_803C20A0 + 0x14;

    return pThis;
}
