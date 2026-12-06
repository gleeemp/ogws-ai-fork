#include <Pack/RPSports/RPBsbScene.h>

// Extern Functions
extern "C" void __dl__FPv(void* pObj);
extern "C" void fn_801C18B0(void* pObj, int flag);
extern "C" void fn_8027384C(void* pObj, f32 value);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_801C1794(void* pObj, void* p1, void* p2);
extern "C" void fn_801C1784(void* pObj);
extern "C" void* fn_80264E68(void* pObj, int index);
extern "C" void fn_802566C8(void* pObj, void* pArg);
extern "C" void Capture__19RPGrpCaptureTextureFi(void* pObj, int arg);

/**
 * @brief Interface of the virtual objects at offset 0x60
 */
class Unk80256A30Iface {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80256A30 {
    u8 pad_00[0x8];             // offset 0x0, size 0x8
    u8 sub_08[0x44];            // offset 0x8, size 0x44
    void* field_0x4C;           // offset 0x4C, size 0x4
    u8 pad_50[0x8];             // offset 0x50, size 0x8
    f32 field_0x58;             // offset 0x58, size 0x4
    u8 field_0x5C;              // offset 0x5C, size 0x1
    u8 pad_5D[0x3];             // offset 0x5D, size 0x3
    Unk80256A30Iface* p60;      // offset 0x60, size 0x4
    Unk80256A30Iface* p64;      // offset 0x64, size 0x4
};

/**
 * @brief Copies the position from the source object
 *
 * @param pDst Destination vector
 * @param pSrc Source object
 */
extern "C" void fn_80256834(f32* pDst, void* pSrc) {
    pDst[0] = *(f32*)((char*)pSrc + 0x164);
    pDst[1] = *(f32*)((char*)pSrc + 0x168);
    pDst[2] = *(f32*)((char*)pSrc + 0x16C);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_80256850(void* pObj, int flags) {
    if (pObj && flags > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Captures the texture at offset 0x68
 *
 * @param pObj Object
 */
extern "C" void fn_80256A18(void* pObj) {
    void* pTexture = *(void**)((char*)pObj + 0x68);
    if (pTexture) {
        Capture__19RPGrpCaptureTextureFi(pTexture, -1);
    }
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_80256670(void* pObj, int flags) {
    if (pObj) {
        fn_801C18B0(pObj, 0);
        if (flags > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Updates this object
 *
 * @param pObj Object
 */
extern "C" void fn_80256A30(Unk80256A30* pObj) {
    if (pObj->field_0x5C) {
        fn_8027384C(pObj->field_0x4C, pObj->field_0x58);
    }
    fn_801C178C(pObj->sub_08);
    fn_801C177C(pObj->sub_08);
    pObj->p60->unk1C();
    pObj->p64->unk1C();
}

/**
 * @brief Updates the sub object and both virtual objects at offset 0x60
 *
 * @param pObj Object
 */
extern "C" void fn_80256AA8(Unk80256A30* pObj) {
    fn_801C1794(pObj->sub_08, (char*)pObj + 0x10, (char*)pObj + 0x1C);
    fn_801C1784(pObj->sub_08);
    pObj->p60->unk18();
    pObj->p64->unk18();
}

/**
 * @brief Attaches the nine child objects
 *
 * @param pObj Object
 * @param pSource Source object
 */
extern "C" void fn_80256B10(void* pObj, void* pSource) {
    for (int i = 0; i < 9; i++) {
        void* pChild = fn_80264E68(pSource, i);
        if (pChild) {
            fn_802566C8(pObj, pChild);
        }
    }
}
