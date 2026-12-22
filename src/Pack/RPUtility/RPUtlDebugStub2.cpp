#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPUtility/RPUtlDebugStub1Obj.h>
#include <Pack/RPUtility/RPUtlDebugStub2Obj.h>

// Declarations of data defined in this and other units
extern "C" Unk803C18A0* lbl_804BF6A0;
extern "C" Unk803C18A0* lbl_804BF6A8;
extern "C" Unk803C18A0* lbl_804BF6AC;
f32 lbl_804BF6B0;
u8 lbl_804BF6B4;
u32 lbl_804BDC28 = 1;
f32 lbl_804BDC2C = 1.0f;
f32 lbl_804BDC30 = 1.0f;
f32 lbl_804BDC34 = 1.0f;
extern "C" Unk803C18C8* lbl_804BF6B8;
extern "C" u32 lbl_803C18C8[14];

// Declarations of functions defined in other units
extern "C" void fn_801C29B4();

/**
 * @brief Destroys and optionally frees the specified manager object
 *
 * @param pObj Manager object
 * @param freeFlag Whether the manager object should be freed
 * @return The manager object
 */
extern "C" Unk803C18C8* fn_801C2E74(Unk803C18C8* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Configures the specified manager object
 *
 * @param pObj Manager object
 * @return The manager object
 */
extern "C" Unk803C18C8* fn_801C2E04(Unk803C18C8* pObj) {
    f32 one = 1.0f;

    pObj->mpVtbl = (void**)lbl_803C18C8;
    pObj->unk00 = 0;
    pObj->mCount = 0;

    lbl_804BF6B8 = pObj;
    lbl_804BDC28 = 1;
    lbl_804BDC2C = one;
    lbl_804BDC30 = one;
    lbl_804BDC34 = one / one;
    lbl_804BF6AC = NULL;
    lbl_804BF6A8 = NULL;
    fn_801C29B4();

    return pObj;
}

/**
 * @brief Unused
 */
extern "C" void fn_801C2E00() {}

/**
 * @brief Resets the managers of the list of this unit
 *
 * @param pObj Manager object
 */
extern "C" void fn_801C2DA4(Unk803C18C8Iface* pObj) {
    pObj->unk2C();

    Unk803C18A0* pStub = lbl_804BF6A8;

    while (pStub != NULL) {
        pStub->unk0C();
        pStub = pStub->mpNextUnk;
    }
}

/**
 * @brief Prepares the managers of the list of this unit
 */
extern "C" void fn_801C2D58() {
    Unk803C18A0* pStub = lbl_804BF6A8;

    while (pStub != NULL) {
        pStub->unk10();
        pStub = pStub->mpNextUnk;
    }
}

/**
 * @brief Unused
 */
extern "C" void fn_801C2D54() {}

/**
 * @brief Destroys the managers of this unit and resets its state
 *
 * @param pObj Manager object
 */
extern "C" void fn_801C2CD0(Unk803C18C8Iface* pObj) {
    fn_801C29B4();

    pObj->unk30();

    Unk803C18A0* pStub = lbl_804BF6A0;

    while (pStub != NULL) {
        pStub->unk14();
        pStub = pStub->mpNext;
    }

    pObj->mCount = 0;
    lbl_804BF6B0 = 0.0f;
    lbl_804BF6B4 = 0;
}

/**
 * @brief Clears the models of the specified manager
 *
 * @param pObj Manager object
 */
extern "C" void fn_801C2CC4(Unk803C18C8* pObj) {
    pObj->mCount = 0;
}

/**
 * @brief Calculates the managers of the list of this unit
 */
extern "C" void fn_801C2C38() {
    f32 cur = lbl_804BF6B0;

    lbl_804BF6B4 = (s32)cur < (s32)(cur + lbl_804BDC30);
    lbl_804BF6B0 = cur + lbl_804BDC30;

    Unk803C18A0* pStub = lbl_804BF6A0;

    while (pStub != NULL) {
        pStub->unk18();
        pStub = pStub->mpNext;
    }
}

/**
 * @brief Draws the managers of the list of this unit
 */
extern "C" void fn_801C2BEC() {
    Unk803C18A0* pStub = lbl_804BF6A0;

    while (pStub != NULL) {
        pStub->unk1C();
        pStub = pStub->mpNext;
    }
}

/**
 * @brief Enters the models of the specified manager
 *
 * @param pObj Manager object
 */
extern "C" void fn_801C2B64(Unk803C18C8* pObj) {
    Unk803C18A0* pStub = lbl_804BF6A0;

    while (pStub != NULL) {
        pStub->unk20();
        pStub = pStub->mpNext;
    }

    for (int i = 0; i < pObj->mCount; i++) {
        pObj->mpModels[i]->Entry();
    }
}

/**
 * @brief Releases the managers of the list of this unit
 */
extern "C" void fn_801C2B04() {
    Unk803C18A0* pStub = lbl_804BF6A8;

    while (pStub != NULL) {
        pStub->unk24();
        pStub = pStub->mpNextUnk;
    }

    lbl_804BF6AC = NULL;
    lbl_804BF6A8 = NULL;
    fn_801C29B4();
    lbl_804BF6B8 = NULL;
}

/**
 * @brief Unused
 */
extern "C" void fn_801C2B00() {}
