#include <Pack/types_pack.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C18C8[14];
extern "C" void* lbl_804BF6A0;
extern "C" void* lbl_804BF6A8;
extern "C" void* lbl_804BF6AC;
extern "C" f32 lbl_804BF6B0;
extern "C" u8 lbl_804BF6B4;
extern "C" void* lbl_804BF6B8;
extern "C" u32 lbl_804BDC28;
extern "C" f32 lbl_804BDC2C;
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804BDC34;

// Declarations of functions defined in other units
extern "C" void fn_801C29B4();
extern "C" void Entry__10RPGrpModelFv(void* pModel);

/**
 * @brief Debug stub kept in the lists of this unit
 */
class Unk801C2B04 {
public:
    virtual void vfn_0x08(); // at 0x08
    virtual void vfn_0x0C(); // at 0x0C
    virtual void vfn_0x10(); // at 0x10
    virtual void vfn_0x14(); // at 0x14
    virtual void vfn_0x18(); // at 0x18
    virtual void vfn_0x1C(); // at 0x1C
    virtual void vfn_0x20(); // at 0x20
    virtual void vfn_0x24(); // at 0x24
    virtual void vfn_0x28(); // at 0x28
    virtual void vfn_0x2C(); // at 0x2C
    virtual void vfn_0x30(); // at 0x30
    virtual void vfn_0x34(); // at 0x34

public:
    Unk801C2B04* mpNext04; // at 0x04
    Unk801C2B04* mpNext08; // at 0x08
};

//! Signature of the virtual functions of Unk801C2B64
typedef void (*Unk801C2B64_VFn)(struct Unk801C2B64* pObj);

/**
 * @brief Manager object of this unit
 */
struct Unk801C2B64_Data {
    u32 unk00;           // at 0x000
    u16 mCount;          // at 0x004
    u8 pad_0x006[0x2];   // at 0x006
    void* mpModels[256]; // at 0x008
};

/**
 * @brief Manager object of this unit
 */
struct Unk801C2B64 : Unk801C2B64_Data {
    Unk801C2B64_VFn* mpVtbl; // at 0x408
};

/**
 * @brief Interface whose vtable is embedded at 0x408 of Unk801C2B64
 */
class Unk801C2B64_Iface : public Unk801C2B64_Data {
public:
    virtual void vfn_0x08(); // at 0x08
    virtual void vfn_0x0C(); // at 0x0C
    virtual void vfn_0x10(); // at 0x10
    virtual void vfn_0x14(); // at 0x14
    virtual void vfn_0x18(); // at 0x18
    virtual void vfn_0x1C(); // at 0x1C
    virtual void vfn_0x20(); // at 0x20
    virtual void vfn_0x24(); // at 0x24
    virtual void vfn_0x28(); // at 0x28
    virtual void vfn_0x2C(); // at 0x2C
    virtual void vfn_0x30(); // at 0x30
    virtual void vfn_0x34(); // at 0x34
};

/**
 * @brief Unused
 */
extern "C" void fn_801C2B00() {}

/**
 * @brief Releases the managers of the list of this unit
 */
extern "C" void fn_801C2B04() {
    Unk801C2B04* pStub = (Unk801C2B04*)lbl_804BF6A8;

    while (pStub != NULL) {
        pStub->vfn_0x24();
        pStub = (Unk801C2B04*)pStub->mpNext08;
    }

    lbl_804BF6AC = NULL;
    lbl_804BF6A8 = NULL;
    fn_801C29B4();
    lbl_804BF6B8 = NULL;
}

/**
 * @brief Enters the models of the specified manager
 *
 * @param pObj Manager object
 */
extern "C" void fn_801C2B64(Unk801C2B64* pObj) {
    Unk801C2B04* pStub = (Unk801C2B04*)lbl_804BF6A0;

    while (pStub != NULL) {
        pStub->vfn_0x20();
        pStub = (Unk801C2B04*)pStub->mpNext04;
    }

    for (int i = 0; i < pObj->mCount; i++) {
        Entry__10RPGrpModelFv(pObj->mpModels[i]);
    }
}

/**
 * @brief Draws the managers of the list of this unit
 */
extern "C" void fn_801C2BEC() {
    Unk801C2B04* pStub = (Unk801C2B04*)lbl_804BF6A0;

    while (pStub != NULL) {
        pStub->vfn_0x1C();
        pStub = (Unk801C2B04*)pStub->mpNext04;
    }
}

/**
 * @brief Calculates the managers of the list of this unit
 */
extern "C" void fn_801C2C38() {
    f32 cur = lbl_804BF6B0;
    f32 next = cur + lbl_804BDC30;

    lbl_804BF6B0 = next;
    lbl_804BF6B4 = (s32)cur < (s32)next;

    Unk801C2B04* pStub = (Unk801C2B04*)lbl_804BF6A0;

    while (pStub != NULL) {
        pStub->vfn_0x18();
        pStub = (Unk801C2B04*)pStub->mpNext04;
    }
}

/**
 * @brief Clears the models of the specified manager
 *
 * @param pObj Manager object
 */
extern "C" void fn_801C2CC4(Unk801C2B64* pObj) {
    pObj->mCount = 0;
}

/**
 * @brief Destroys the managers of this unit and resets its state
 *
 * @param pObj Manager object
 */
extern "C" void fn_801C2CD0(Unk801C2B64* pObj) {
    fn_801C29B4();

    ((Unk801C2B64_Iface*)pObj)->vfn_0x30();

    Unk801C2B04* pStub = (Unk801C2B04*)lbl_804BF6A0;

    while (pStub != NULL) {
        pStub->vfn_0x14();
        pStub = (Unk801C2B04*)pStub->mpNext04;
    }

    pObj->mCount = 0;
    lbl_804BF6B0 = 0.0f;
    lbl_804BF6B4 = 0;
}

/**
 * @brief Unused
 */
extern "C" void fn_801C2D54() {}

/**
 * @brief Prepares the managers of the list of this unit
 */
extern "C" void fn_801C2D58() {
    Unk801C2B04* pStub = (Unk801C2B04*)lbl_804BF6A8;

    while (pStub != NULL) {
        pStub->vfn_0x10();
        pStub = (Unk801C2B04*)pStub->mpNext08;
    }
}

/**
 * @brief Resets the managers of the list of this unit
 *
 * @param pObj Manager object
 */
extern "C" void fn_801C2DA4(Unk801C2B64* pObj) {
    ((Unk801C2B64_Iface*)pObj)->vfn_0x2C();

    Unk801C2B04* pStub = (Unk801C2B04*)lbl_804BF6A8;

    while (pStub != NULL) {
        pStub->vfn_0x0C();
        pStub = (Unk801C2B04*)pStub->mpNext08;
    }
}

/**
 * @brief Unused
 */
extern "C" void fn_801C2E00() {}

/**
 * @brief Configures the specified manager object
 *
 * @param pObj Manager object
 * @return The manager object
 */
extern "C" Unk801C2B64* fn_801C2E04(Unk801C2B64* pObj) {
    f32 one = 1.0f;

    pObj->mpVtbl = (Unk801C2B64_VFn*)lbl_803C18C8;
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
 * @brief Destroys and optionally frees the specified manager object
 *
 * @param pObj Manager object
 * @param freeFlag Whether the manager object should be freed
 * @return The manager object
 */
extern "C" Unk801C2B64* fn_801C2E74(Unk801C2B64* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
