#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPGraphics.h>

extern "C" {
// Extern Functions
void fn_80290D50(void* pArg);
void fn_80292678(void* pArg1, void* pArg2);
void fn_80294584(void* pArg);
void fn_8029C0A0(void* pObj);
void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

// Extern Data
void* lbl_804BF868;
void* lbl_804BF870;
u32 lbl_803C81B8[];
}

/**
 * @brief Camera the matrices are taken from
 */
struct Unk802B697CCtx {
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
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802B697C {
    // total size: 0x54
    u32 field_0x00;             // at 0x0
    u32 field_0x04;             // at 0x4
    f32 field_0x08;             // at 0x8
    f32 field_0x0C;             // at 0xC
    f32 field_0x10;             // at 0x10
    f32 field_0x14;             // at 0x14
    f32 field_0x18;             // at 0x18
    f32 field_0x1C;             // at 0x1C
    f32 field_0x20;             // at 0x20
    f32 field_0x24;             // at 0x24
    f32 field_0x28;             // at 0x28
    f32 field_0x2C;             // at 0x2C
    f32 field_0x30;             // at 0x30
    f32 field_0x34;             // at 0x34
    u8 pad_0x38[0xC];           // at 0x38
    RPGrpCamera* pCamera;       // at 0x44
    nw4r::g3d::ResAnmScn mAnmScn;  // at 0x48
    s32 field_0x4C;             // at 0x4C
    s32 field_0x50;             // at 0x50
};

/**
 * @brief Object with a virtual table
 */
struct Unk802B6A58 {
    // The first two entries of the table are the destructor
    virtual void VF_0x08();  // vtable index 2 (offset 0x8)
    virtual void VF_0x0C();  // vtable index 3 (offset 0xC)
    virtual void VF_0x10();  // vtable index 4 (offset 0x10)
    virtual void VF_0x14();  // vtable index 5 (offset 0x14)
};

/**
 * @brief Object with a virtual table at the start of the object
 */
struct Unk802B6AC4 {
    // The first two entries of the table are the destructor
    virtual void VF_0x08();  // vtable index 2 (offset 0x8)
    virtual void VF_0x0C();  // vtable index 3 (offset 0xC)
    virtual void VF_0x10();  // vtable index 4 (offset 0x10)
    virtual void VF_0x14();  // vtable index 5 (offset 0x14)
    virtual void VF_0x18();  // vtable index 6 (offset 0x18)
    virtual void VF_0x1C();  // vtable index 7 (offset 0x1C)

    // Re-declare access specifier
public:
    u8 pad_0x04[0x48]; // at 0x4
    s32 field_0x4C;    // at 0x4C
};

/**
 * @brief Loads the specified frame of the camera animation
 *
 * @param pObj Object
 */
extern "C" void fn_802B697C(Unk802B697C* pObj) {
    if (pObj->field_0x4C < pObj->field_0x50) {
        pObj->pCamera->LoadScnCameraMatrix(pObj->mAnmScn, 0,
                                           (f32)pObj->field_0x4C);
        pObj->field_0x4C++;

        Unk802B697CCtx* pCam = (Unk802B697CCtx*)pObj->pCamera;

        pObj->field_0x08 = pCam->field_0x30;
        pObj->field_0x0C = pCam->field_0x40;
        pObj->field_0x10 = pCam->field_0x50;
        pObj->field_0x14 = pCam->field_0x34;
        pObj->field_0x18 = pCam->field_0x44;
        pObj->field_0x1C = pCam->field_0x54;
        pObj->field_0x20 = pCam->field_0x38;
        pObj->field_0x24 = pCam->field_0x48;
        pObj->field_0x28 = pCam->field_0x58;
        pObj->field_0x2C = pCam->field_0x3C;
        pObj->field_0x30 = pCam->field_0x4C;
        pObj->field_0x34 = pCam->field_0x5C;
    }
}

/**
 * @brief Calls the fifth virtual function of the specified object
 *
 * @param pObj Object
 */
extern "C" void fn_802B6A58(Unk802B6A58* pObj) {
    pObj->VF_0x14();
}

/**
 * @brief Sets up the camera animation of this object
 *
 * @param pObj Object
 * @param handle Handle of the file resource
 * @param pName Name of the camera animation
 * @param frameEnd Last frame of the animation
 */
extern "C" void fn_802B6A68(Unk802B697C* pObj, RPGrpHandle handle,
                            const char* pName, s32 frameEnd) {

    pObj->field_0x50 = frameEnd;
    pObj->mAnmScn = RPGrpModelResManager::GetCurrent()
                        ->GetData<RPGrpModelResManager::Type_ResAnmScn>(handle,
                                                                      pName);
}

/**
 * @brief Resets the camera animation of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802B6AC4(Unk802B6AC4* pObj) {
    pObj->field_0x4C = 0;
    pObj->VF_0x1C();
    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, pObj);
    fn_80290D50(lbl_804BF868);
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
extern "C" Unk802B697C* fn_802B6B20(Unk802B697C* pObj) {
    fn_8029C0A0(pObj);

    pObj->field_0x00 = (u32)lbl_803C81B8;
    pObj->mAnmScn = nw4r::g3d::ResAnmScn(NULL);
    pObj->field_0x04 = 9;
    pObj->field_0x50 = 0;
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802B6B70(void* pObj, int freeFlag) {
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
