// Behaviour-equivalent tier: the constructor of the golf map object base, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Base constructor and data of this unit
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern "C" u32 lbl_803C77E8[];
extern "C" const f32 lbl_804C3ED0;
extern "C" const f32 lbl_804C3ED4;

// The map object base, as RPGolMapObjBase.h lays it out (only the fields the constructor writes)
struct Unk80290A48Obj {
    void* pVtbl;      // at 0x0
    void* pUnk4;      // at 0x4
    void* pUnk8;      // at 0x8
    f32 mMtx[12];     // at 0xC (3x4 matrix, identity)
    f32 mScale[3];    // at 0x3C
    f32* mpUnk48;     // at 0x48 (mMtx)
    f32* mpUnk4C;     // at 0x4C (mMtx + 9)
};

/**
 * @brief Constructs the map object base: base constructor, vtable, identity matrix and unit scale
 *
 * @param pObj Object to construct
 * @return The object
 */
extern "C" void* fn_80290A48(void* pObj) {
    Unk80290A48Obj* pThis = (Unk80290A48Obj*)pObj;

    __ct__15RP_DEBUG_STUB_1Fv(pObj);

    pThis->pVtbl = (void*)lbl_803C77E8;
    pThis->mpUnk48 = pThis->mMtx;
    pThis->mpUnk4C = pThis->mMtx + 9;
    pThis->pUnk4 = NULL;
    pThis->pUnk8 = NULL;

    pThis->mMtx[0] = lbl_804C3ED4;
    pThis->mMtx[1] = lbl_804C3ED0;
    pThis->mMtx[2] = lbl_804C3ED0;
    pThis->mMtx[3] = lbl_804C3ED0;
    pThis->mMtx[4] = lbl_804C3ED4;
    pThis->mMtx[5] = lbl_804C3ED0;
    pThis->mMtx[6] = lbl_804C3ED0;
    pThis->mMtx[7] = lbl_804C3ED0;
    pThis->mMtx[8] = lbl_804C3ED4;
    pThis->mMtx[9] = lbl_804C3ED0;
    pThis->mMtx[10] = lbl_804C3ED0;
    pThis->mMtx[11] = lbl_804C3ED0;

    pThis->mScale[2] = lbl_804C3ED4;
    pThis->mScale[1] = lbl_804C3ED4;
    pThis->mScale[0] = lbl_804C3ED4;

    return pObj;
}
