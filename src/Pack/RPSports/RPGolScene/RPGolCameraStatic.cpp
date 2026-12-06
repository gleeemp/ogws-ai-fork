#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <nw4r/math.h>

extern "C" {
// Extern Functions
void fn_80290CFC(void* pArg);
void* fn_80292294(void* pArg);
void fn_80292678(void* pArg1, void* pArg2);
void fn_80294584(void* pArg);
void fn_80296E30(void* pDst, void* pArg1, void* pArg2);
void fn_8029C0A0(void* pObj);
void fn_8029C2F8(void* pObj);
void fn_8029C5FC(void* pObj, int flag);
f32 fn_802A3560(const nw4r::math::VEC2* pVecA,
                const nw4r::math::VEC2* pVecB);
void fn_802A36E0(const nw4r::math::VEC2* pIn, nw4r::math::VEC2* pOut, f32 rad);
void fn_802A37C8(void* pDst, void* pSrc);
void fn_802957E4(f32* pMtx, const nw4r::math::VEC2* pVec, f32 angle);
void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

// Extern Data
void* lbl_804BF868;
void* lbl_804BF870;
f32 lbl_804BF8B8;
f32 lbl_804BF8BC;
f32 lbl_804C4110;
f32 lbl_804C416C;
f32 lbl_804C4178;
f32 lbl_804C417C;
f32 lbl_804C4180;
f32 lbl_804C4184;
f32 lbl_804C4188;
f32 lbl_804C418C;
f32 lbl_804C4190;
f32 lbl_804C4194;
f32 lbl_804C4198;
f32 lbl_804C419C;
u32 lbl_803C7A80[];
}

/**
 * @brief Context of the camera manager
 */
struct UnkGolCameraContext {
    // total size: 0x70
    u8 pad_0x00[0x40];    // offset 0x0, size 0x40
    f32 field_0x40;       // offset 0x40, size 0x4
    f32 field_0x44;       // offset 0x44, size 0x4
    u8 pad_0x48[0x54 - 0x48];  // offset 0x48, size 0xC
    f32 field_0x54;       // offset 0x54, size 0x4
    f32 field_0x58;       // offset 0x58, size 0x4
    f32 field_0x5C;       // offset 0x5C, size 0x4
    u8 pad_0x60[0x6C - 0x60];  // offset 0x60, size 0xC
    u16 field_0x6C;       // offset 0x6C, size 0x2
};

/**
 * @brief Root of the camera manager
 */
struct UnkGolCameraRoot {
    // total size: 0x338
    u8 pad_0x00[0x334];              // offset 0x0, size 0x334
    UnkGolCameraContext* pContext;   // offset 0x334, size 0x4
};

/**
 * @brief Object with the mode of the camera
 */
struct UnkGolCameraMode {
    // total size: 0x98
    u8 pad_0x00[0x94];  // offset 0x0, size 0x94
    s32 field_0x94;     // offset 0x94, size 0x4
};

extern "C" {
UnkGolCameraRoot* lbl_804BF8D0;
UnkGolCameraMode* lbl_804BF8C4;
}

/**
 * @brief Object operated on by this unit
 */
struct Unk8029C8BC {
    // total size: 0x60
    u32 field_0x00;                // offset 0x0, size 0x4
    u32 field_0x04;                // offset 0x4, size 0x4
    u8 pad_0x08[0x38 - 0x8];       // offset 0x8, size 0x30
    f32 field_0x38;               // offset 0x38, size 0x4
    void* pField_0x3C;             // offset 0x3C, size 0x4
    void* pField_0x40;             // offset 0x40, size 0x4
    u8 pad_0x44[0x48 - 0x44];      // offset 0x44, size 0x4
    f32 field_0x48;                // offset 0x48, size 0x4
    f32 field_0x4C;                // offset 0x4C, size 0x4
    f32 field_0x50;                // offset 0x50, size 0x4
    u8 field_0x54;                 // offset 0x54, size 0x1
    u8 field_0x55;                 // offset 0x55, size 0x1
};

/**
 * @brief Object with a virtual table
 */
struct Unk8029C8AC {
    virtual void VF_0x00();  // vtable index 0 (offset 0x0)
    virtual void VF_0x04();  // vtable index 1 (offset 0x4)
    virtual void VF_0x08();  // vtable index 2 (offset 0x8)
    virtual void VF_0x0C();  // vtable index 3 (offset 0xC)
    virtual void VF_0x10();  // vtable index 4 (offset 0x10)
    virtual void VF_0x14();  // vtable index 5 (offset 0x14)
};

/**
 * @brief Sets up the camera without an argument
 *
 * @param pObj Object
 */
extern "C" void fn_8029C8A4(Unk8029C8BC* pObj) {
    fn_8029C5FC(pObj, 0);
}

/**
 * @brief Calls the fourth virtual function of the specified object
 *
 * @param pObj Object
 */
extern "C" void fn_8029C8AC(Unk8029C8AC* pObj) {
    pObj->VF_0x0C();
}

/**
 * @brief Starts the camera of this unit
 *
 * @param pObj Object
 */
extern "C" void fn_8029C8BC(Unk8029C8BC* pObj) {
    pObj->field_0x54 = 0;
    pObj->field_0x50 = lbl_804C4180;
    pObj->field_0x55 = 0;

    s32 mode = lbl_804BF8C4->field_0x94;
    bool useEntry = mode == 3 || mode == 6;

    if (useEntry) {
        UnkGolCameraContext* pContext = lbl_804BF8D0->pContext;
        nw4r::math::VEC3 pos;

        void* pArg = &pContext->field_0x54;
        fn_80296E30(&pos, fn_80292294(lbl_804BF868), pArg);
        fn_802A37C8(&pObj->field_0x48, &pos);
    } else {
        UnkGolCameraContext* pContext = lbl_804BF8D0->pContext;

        pObj->field_0x48 = pContext->field_0x40;
        pObj->field_0x4C = pContext->field_0x44;
    }

    fn_8029C5FC(pObj, 1);
    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, pObj);
    fn_80290CFC(lbl_804BF868);
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
extern "C" Unk8029C8BC* fn_8029C998(Unk8029C8BC* pObj) {
    fn_8029C0A0(pObj);
    pObj->field_0x04 = 1;
    pObj->field_0x00 = (u32)lbl_803C7A80;
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_8029C9DC(void* pObj, int freeFlag) {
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

/**
 * @brief Resets the two static camera values
 */
extern "C" void fn_8029CA3C() {
    lbl_804BF8B8 = lbl_804C4110;
    lbl_804BF8BC = lbl_804C4110;
}
