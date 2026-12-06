#include <Pack/RPSports/RPTnsScene.h>

#include <nw4r/math.h>

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
extern "C" s32 fn_801BDDE0(void* pDst, void* pSrcMtx, nw4r::math::MTX34* pMtx);
extern "C" void fn_80218F34(void* pObj);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" s32 fn_8021CAF8(void* pObj);

// Extern Data
extern void* lbl_803C4F80[];
extern f32 lbl_8038C890[];
extern f32 lbl_804A6418[];
extern void* lbl_804A47AC[];
extern const f32 lbl_804C3290;
extern const f32 lbl_804C3294;
extern const f32 lbl_804C3298;
extern const f32 lbl_804C329C;
extern const f32 lbl_804C32A0;
extern const f32 lbl_804C32A4;

/**
 * @brief Object handled by this unit
 */
struct Unk8024DFCC {
    void* mVtable;  // at 0x0
    void* field_0x4; // at 0x4
    f32 field_0x8;  // at 0x8
    f32 field_0xC;  // at 0xC
    f32 field_0x10; // at 0x10
};

/**
 * @brief Places the object at the position the scene mode selects
 *
 * @param pObj Object to place
 */
extern "C" void fn_8024E180(Unk8024DFCC* pObj) {
    u32 flags = 0;

    if (fn_8021CAD4(pObj->field_0x4) != 0) {
        flags |= 2;
    }

    if (fn_8021CAF8(pObj->field_0x4) != 0) {
        flags |= 1;
    }

    f32* pEntry = &lbl_804A6418[flags * 3];

    pObj->field_0x8 = pEntry[0];
    pObj->field_0xC = pEntry[1];
    pObj->field_0x10 = pEntry[2];

    nw4r::math::MTX34 mtx;

    nw4r::math::MTX34RotXYZFIdx(
        &mtx, lbl_804C3294,
        lbl_804C3298 * (lbl_804C3290 + lbl_8038C890[flags]), lbl_804C3294);

    fn_801BDDE0((u8*)pObj + 0x20, lbl_804A47AC, &mtx);
}

/**
 * @brief Unused virtual stub of this unit
 */
extern "C" void fn_8024E248(void) {}

/**
 * @brief Unused virtual stub of this unit
 */
extern "C" void fn_8024E24C(void) {}

/**
 * @brief Constructs the object of this unit
 *
 * @param pObj Object to construct
 */
extern "C" void* fn_8024E250(Unk8024DFCC* pObj) {
    fn_80218F34(pObj);
    pObj->mVtable = lbl_803C4F80;
    return pObj;
}

/**
 * @brief Destructor of the object of this unit
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_8024E28C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Initializes the position table of the scene modes
 */
extern "C" void fn_8024E2E8(void) {
    lbl_804A6418[0] = lbl_804C329C;
    lbl_804A6418[1] = lbl_804C3294;
    lbl_804A6418[2] = lbl_804C32A0;
    lbl_804A6418[3] = lbl_804C32A4;
    lbl_804A6418[4] = lbl_804C3294;
    lbl_804A6418[5] = lbl_804C32A0;
    lbl_804A6418[6] = lbl_804C32A4;
    lbl_804A6418[7] = lbl_804C3294;
    lbl_804A6418[8] = lbl_804C32A4;
    lbl_804A6418[9] = lbl_804C329C;
    lbl_804A6418[10] = lbl_804C3294;
    lbl_804A6418[11] = lbl_804C32A4;
}
