#include <Pack/types_pack.h>

#include <string.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

extern "C" {
// Extern Functions
void fn_80292678(void* pArg1, void* pArg2);
void fn_8029BD90(void* pThis, void* pParam);
void fn_8029C0A0(void* pObj);
void fn_80290B4C(void* pArg, f32* pVec);
void fn_80290D50(void* pArg);
void* fn_8029D978();
void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

// Extern Data
void* lbl_804BF868;
u32 lbl_803C8938[];

extern const f32 lbl_804C4C40;
extern const f32 lbl_804C4C44;
extern const f32 lbl_804C4C48;
extern const f32 lbl_804C4C4C;
extern const f32 lbl_804C4C50;
extern const f32 lbl_804C4C54;
extern const f32 lbl_804C4C58;
extern const f32 lbl_804C4C5C;
extern const f32 lbl_804C4C60;
extern const f32 lbl_804C4C64;
extern const f32 lbl_804C4C68;
extern const f32 lbl_804C4C6C;
extern const f32 lbl_804C4C70;
extern const f32 lbl_804C4C74;
extern const f32 lbl_804C4C78;
extern const f32 lbl_804C4C7C;
extern const f32 lbl_804C4C80;
extern const f32 lbl_804C4C84;
extern const f32 lbl_804C4C88;
extern const f32 lbl_804C4C8C;
extern const f32 lbl_804C4C90;
extern const f32 lbl_804C4C94;
extern const f32 lbl_804C4C98;
extern const f32 lbl_804C4C9C;
extern const f32 lbl_804C4CA0;
}

/**
 * @brief Camera the matrices are taken from
 */
struct Unk802C73Ctx {
    // total size: 0x60
    u8 pad_0x00[0x30];
    f32 field_0x30;  // at 0x30
    f32 field_0x34;  // at 0x34
    f32 field_0x38;  // at 0x38
    f32 field_0x3C;  // at 0x3C
    f32 field_0x40;  // at 0x40
    f32 field_0x44;  // at 0x44
    f32 field_0x48;  // at 0x48
    f32 field_0x4C;  // at 0x4C
    f32 field_0x50;  // at 0x50
    f32 field_0x54;  // at 0x54
    f32 field_0x58;  // at 0x58
    f32 field_0x5C;  // at 0x5C
    u8 pad_0x60[0x6C];          // at 0x60
    f32 field_0xCC;  // at 0xCC
    f32 field_0xD0;  // at 0xD0
    f32 field_0xD4;  // at 0xD4
    f32 field_0xD8;  // at 0xD8
    f32 field_0xDC;  // at 0xDC
    f32 field_0xE0;  // at 0xE0
    f32 field_0xE4;  // at 0xE4
    u8 pad_0xE8[0x24];          // at 0xE8
    s32 field_0x10C;  // at 0x10C
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802C7384 {
    // total size: 0x48
    u32 field_0x00;  // at 0x0
    u32 field_0x04;  // at 0x4
    f32 field_0x08;  // at 0x8
    f32 field_0x0C;  // at 0xC
    f32 field_0x10;  // at 0x10
    f32 field_0x14;  // at 0x14
    f32 field_0x18;  // at 0x18
    f32 field_0x1C;  // at 0x1C
    f32 field_0x20;  // at 0x20
    f32 field_0x24;  // at 0x24
    f32 field_0x28;  // at 0x28
    f32 field_0x2C;  // at 0x2C
    f32 field_0x30;  // at 0x30
    f32 field_0x34;  // at 0x34
    u8 pad_0x38[0xC];          // at 0x38
    Unk802C73Ctx* pCtx;        // at 0x44
    u8 pad_0x48[0x4];          // at 0x48
    void* pField_0x4C;         // at 0x4C
};

/**
 * @brief Object with a virtual table
 */
struct Unk802C738C {
    // The first two entries of the table are the destructor
    virtual void VF_0x08();  // vtable index 2 (offset 0x8)
    virtual void VF_0x0C();  // vtable index 3 (offset 0xC)
    virtual void VF_0x10();  // vtable index 4 (offset 0x10)
    virtual void VF_0x14();  // vtable index 5 (offset 0x14)
};

/**
 * @brief Passes the parameter of the second object to the first
 *
 * @param pObj Object
 * @param pArg Object holding the parameter
 */
extern "C" void fn_802C7384(Unk802C7384* pObj, Unk802C7384* pArg) {
    fn_8029BD90(pObj, pArg->pField_0x4C);
}

/**
 * @brief Calls the fifth virtual function of the specified object
 *
 * @param pObj Object
 */
extern "C" void fn_802C738C(Unk802C738C* pObj) {
    pObj->VF_0x14();
}

/**
 * @brief Stores one three-float row at the given destination
 * fabricated: the inlined helper is inferred from the call's argument order
 */
static inline void SetVec3(f32* pDst, f32 x, f32 y, f32 z) {
    pDst[0] = x;
    pDst[1] = y;
    pDst[2] = z;
}

/**
 * @brief Copies the transposed world matrix of the camera
 *
 * @param pObj Object
 */
extern "C" void fn_802C739C(Unk802C7384* pObj) {
    Unk802C73Ctx* pCtx = pObj->pCtx;

    SetVec3(&pObj->field_0x08, pCtx->field_0x30, pCtx->field_0x40, pCtx->field_0x50);
    SetVec3(&pObj->field_0x14, pCtx->field_0x34, pCtx->field_0x44, pCtx->field_0x54);
    SetVec3(&pObj->field_0x20, pCtx->field_0x38, pCtx->field_0x48, pCtx->field_0x58);
    SetVec3(&pObj->field_0x2C, pCtx->field_0x3C, pCtx->field_0x4C, pCtx->field_0x5C);

    fn_80292678(lbl_804BF868, pObj);
}

/**
 * @brief Sets the pattern of the object from the name of the current layout
 *
 * @param pObj Object
 */
extern "C" void fn_802C740C(Unk802C7384* pObj) {
    Unk802C73Ctx* pCtx = pObj->pCtx;
    const char* pName = (const char*)fn_8029D978();

    fn_80290D50(lbl_804BF868);

    if (strcmp(pName, "fc8") == 0) {
        pCtx->field_0xCC = lbl_804C4C40;
        pCtx->field_0xD0 = lbl_804C4C44;
        pCtx->field_0xD4 = lbl_804C4C48;
        pCtx->field_0xD8 = lbl_804C4C4C;
        pCtx->field_0xDC = lbl_804C4C50;
        pCtx->field_0xE0 = lbl_804C4C54;
        pCtx->field_0xE4 = lbl_804C4C58;

        f32 v[3];
        v[0] = lbl_804C4C5C;
        v[1] = lbl_804C4C60;
        v[2] = lbl_804C4C64;

        fn_80290B4C(lbl_804BF868, v);
    } else if (strcmp(pName, "fc16") == 0) {
        pCtx->field_0xCC = lbl_804C4C68;
        pCtx->field_0xD0 = lbl_804C4C6C;
        pCtx->field_0xD4 = lbl_804C4C70;
        pCtx->field_0xD8 = lbl_804C4C4C;
        pCtx->field_0xDC = lbl_804C4C74;
        pCtx->field_0xE0 = lbl_804C4C54;
        pCtx->field_0xE4 = lbl_804C4C58;

        f32 v[3];
        v[0] = lbl_804C4C78;
        v[1] = lbl_804C4C7C;
        v[2] = lbl_804C4C80;

        fn_80290B4C(lbl_804BF868, v);
    } else if (strcmp(pName, "fc13") == 0) {
        pCtx->field_0xCC = lbl_804C4C84;
        pCtx->field_0xD0 = lbl_804C4C88;
        pCtx->field_0xD4 = lbl_804C4C8C;
        pCtx->field_0xD8 = lbl_804C4C90;
        pCtx->field_0xDC = lbl_804C4C94;
        pCtx->field_0xE0 = lbl_804C4C54;
        pCtx->field_0xE4 = lbl_804C4C58;

        f32 v[3];
        v[0] = lbl_804C4C98;
        v[1] = lbl_804C4C9C;
        v[2] = lbl_804C4CA0;

        fn_80290B4C(lbl_804BF868, v);
    }
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
extern "C" Unk802C7384* fn_802C75B4(Unk802C7384* pObj) {
    fn_8029C0A0(pObj);

    pObj->field_0x04 = 3;
    pObj->field_0x00 = (u32)lbl_803C8938;
    pObj->pCtx->field_0x10C = 3;
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802C7600(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
