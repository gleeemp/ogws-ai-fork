#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj, s32 freeFlag);

extern "C" void fn_80228540(void* pObj);

extern "C" void fn_8024AD18(void* pObj);

// Extern Data
extern void* lbl_803C4EA0[];
extern const f32 lbl_804C3120;
extern const f32 lbl_804C3128;
extern const f32 lbl_804C319C;
extern const f32 lbl_804C31A0;
extern u32 lbl_804A47AC[];
extern f32 lbl_804A4770[];

/**
 * @brief 12-byte block copied by word
 * @ fabricated
 */
union U12 {
    struct {
        f32 x, y, z;
    };
    f32 m[3];
    u32 w[3];
};

/**
 * @brief Object reset by this unit
 * @ fabricated
 */
struct Unk8024AB30 {
    void* pVtable;      // offset 0x0, size 0x4
    void* pOwner;       // offset 0x4, size 0x4
    f32 vec08[3];       // offset 0x8, size 0xC
    U12 block14[3];     // offset 0x14, size 0x24
    f32 field_0x38;     // offset 0x38, size 0x4
    f32 field_0x3C;     // offset 0x3C, size 0x4
    u8 pad_40[0x20];    // offset 0x40, size 0x20
    f32 field_0x60;     // offset 0x60, size 0x4
    f32 field_0x64;     // offset 0x64, size 0x4
    U12 block68[3];     // offset 0x68, size 0x24
    u8 pad_8C[0x8];     // offset 0x8C, size 0x8
    f32 field_0x94;     // offset 0x94, size 0x4
    f32 field_0x98;     // offset 0x98, size 0x4
    s32 field_0x9C;     // offset 0x9C, size 0x4
    f32 vecA0[3];       // offset 0xA0, size 0xC
    f32 vecAC[3];       // offset 0xAC, size 0xC
    f32 field_0xB8;     // offset 0xB8, size 0x4
};

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" void* fn_8024AFEC(void* pObj) {
    fn_80228540(pObj);

    *(void**)pObj = lbl_803C4EA0;

    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_2* fn_8024B028(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    // The destructive destructor rechecks the pointer it receives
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
 * @brief Resets the object and clears its two angles
 *
 * @param pObj Object
 */
extern "C" void fn_8024AEA4(void* pObj) {
    fn_8024AD18(pObj);

    *(f32*)((u8*)pObj + 0x94) = 0.0f;
    *(f32*)((u8*)pObj + 0x98) = 0.0f;
}

/**
 * @brief Resets the object to its initial vectors and values
 *
 * @param pObj Object
 */
extern "C" void fn_8024AEDC(Unk8024AB30* pObj) {
    pObj->vec08[0] = lbl_804A4770[0];
    pObj->vec08[1] = lbl_804A4770[1];
    pObj->vec08[2] = lbl_804A4770[2];

    pObj->block14[0] = *(U12*)&lbl_804A47AC[0];
    pObj->block14[1] = *(U12*)&lbl_804A47AC[3];
    pObj->block14[2] = *(U12*)&lbl_804A47AC[6];

    pObj->block68[0] = pObj->block14[0];
    pObj->block68[1] = pObj->block14[1];
    pObj->block68[2] = pObj->block14[2];

    pObj->field_0x38 = lbl_804C3128;

    pObj->field_0x9C = 1;

    pObj->field_0x60 = lbl_804C3120;
    pObj->field_0x64 = lbl_804C3120;

    pObj->vecA0[0] = lbl_804A4770[0];
    pObj->vecA0[1] = lbl_804A4770[1];
    pObj->vecA0[2] = lbl_804A4770[2];
    pObj->vecAC[0] = lbl_804A4770[0];
    pObj->vecAC[1] = lbl_804A4770[1];
    pObj->vecAC[2] = lbl_804A4770[2];

    pObj->field_0xB8 = lbl_804C319C;
    pObj->field_0x3C = lbl_804C31A0;

    pObj->field_0x94 = lbl_804C3120;
    pObj->field_0x98 = lbl_804C3120;
}
