#include <Pack/RPSports/RPBsbScene.h>

/**
 * @brief Object with a vtable as its first member
 */
class UnkBsbVtObj {
public:
    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
    virtual void vf05(); // at 0x1C
    virtual void vf06(); // at 0x20
    virtual void vf07(); // at 0x24
    virtual void vf08(); // at 0x28
    virtual void vf09(); // at 0x2C
    virtual void vf10(); // at 0x30
    virtual void vf11(); // at 0x34
};

/**
 * @brief Object whose vtable pointer is at 0x28
 */
struct UnkBsbVtObj28 {
    u8 pad_00[0x28]; // offset 0x0, size 0x28

    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
    virtual void vf05(); // at 0x1C
    virtual void vf06(); // at 0x20
    virtual void vf07(); // at 0x24
    virtual void vf08(); // at 0x28
    virtual void vf09(); // at 0x2C
    virtual void vf10(); // at 0x30
    virtual void vf11(); // at 0x34

    u8 pad_2C[0x256];   // offset 0x2C, size 0x256
    u8 field_0x282;     // offset 0x282, size 0x1
    u8 pad_283[0x25];   // offset 0x283, size 0x25
    void* field_0x2A8;  // offset 0x2A8, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8026F6AC {
    u8 pad_00[0x28];        // offset 0x0, size 0x28

    virtual void vf00();   // at 0x8
    virtual void vf01();   // at 0xC

    u8 pad_2C[0xC4];        // offset 0x2C, size 0xC4
    f32 field_0xF0;         // offset 0xF0, size 0x4
    u8 pad_F4[0xC];         // offset 0xF4, size 0xC
    void** ppField100;      // offset 0x100, size 0x4
    u8 pad_104[0x14];       // offset 0x104, size 0x14
    void* pObj118;          // offset 0x118, size 0x4
    UnkBsbVtObj28* pObj11C; // offset 0x11C, size 0x4
    UnkBsbVtObj28* pObj120; // offset 0x120, size 0x4
    u8 pad_124[0x4];        // offset 0x124, size 0x4
    UnkBsbVtObj* pObj128;   // offset 0x128, size 0x4
    u8 pad_12C[0xD8];       // offset 0x12C, size 0xD8
    UnkBsbVtObj* pObj204;   // offset 0x204, size 0x4
    UnkBsbVtObj* pObj208;   // offset 0x208, size 0x4
    UnkBsbVtObj* pObj20C;   // offset 0x20C, size 0x4
    UnkBsbVtObj* pObj210;   // offset 0x210, size 0x4
    UnkBsbVtObj* pObj214;   // offset 0x214, size 0x4
    u8 pad_218[0x4];        // offset 0x218, size 0x4
    u32 field_0x21C;        // offset 0x21C, size 0x4
    u32 field_0x220;        // offset 0x220, size 0x4
    u32 field_0x224;        // offset 0x224, size 0x4
    u32 field_0x228;        // offset 0x228, size 0x4
    u32 field_0x22C;        // offset 0x22C, size 0x4
    f32 field_0x230;        // offset 0x230, size 0x4
    f32 field_0x234;        // offset 0x234, size 0x4
};

// Declarations of functions defined in other units
extern "C" void fn_801C48F4(void* pObj, void* pSub);
extern "C" void fn_802718C8(Unk8026F6AC* pObj, f32 value);
extern "C" void fn_801C4900(void* pObj, void* pSub);
extern "C" void fn_80272884(Unk8026F6AC* pObj);
extern "C" void fn_802728FC(Unk8026F6AC* pObj);
extern "C" void fn_80268750(void* pObj);
extern "C" void fn_80274A74(UnkBsbVtObj* pObj, void* pData);
extern "C" void fn_80206AE8(void* pObj);
extern "C" void fn_80206A10(void* pObj, int index, u32 value);
extern "C" void fn_801F9150(void* pMgr, void* pObj, int value);
extern "C" void fn_80206A30(void* pObj, int value);
extern "C" void fn_80271ADC(Unk8026F6AC* pObj);
extern "C" void fn_801BFD48(UnkBsbVtObj* pObj, int a, int b);
extern "C" void fn_802717CC(Unk8026F6AC* pObj, UnkBsbVtObj28* pSub);
extern "C" void fn_8027169C(Unk8026F6AC* pObj, UnkBsbVtObj28* pSub);
extern "C" void fn_8025F390(void* pObj, int value);
extern "C" void fn_80257568(void* pObj, UnkBsbVtObj28* pSub);
extern "C" void fn_802574C0(void* pObj, UnkBsbVtObj28* pSub);

// Extern Data
//! @brief Zero value
extern const f32 lbl_804C3808;
//! @brief Data passed to fn_80274A74 when 0x21C is clear
extern void* lbl_804BE2F0;
//! @brief Data passed to fn_80274A74 when 0x21C is set
extern void* lbl_804BE2F4;
//! @brief Manager passed to fn_801F9150
extern void* lbl_804BF740;

/**
 * @brief Sets a value and updates the objects held by this unit
 *
 * @param pObj Object
 * @param value Value
 */
extern "C" void fn_8026F9CC(Unk8026F6AC* pObj, f32 value) {
    pObj->field_0xF0 = value;
    pObj->vf01();
    fn_802718C8(pObj, value);
    fn_801C4900(pObj, (u8*)pObj + 0xCC);
}

/**
 * @brief Releases the objects held by this unit
 *
 * @param pObj Object
 */
extern "C" void fn_8026F95C(Unk8026F6AC* pObj) {
    fn_802728FC(pObj);

    pObj->pObj11C->vf11();
    pObj->pObj120->vf11();

    fn_80268750(pObj->pObj118);

    pObj->pObj128->vf05();
}

/**
 * @brief Calls a virtual function on each object held by this unit
 *
 * @param pObj Object
 */
extern "C" void fn_8026F8CC(Unk8026F6AC* pObj) {
    fn_80272884(pObj);

    pObj->pObj20C->vf07();
    pObj->pObj208->vf07();
    pObj->pObj204->vf07();
    pObj->pObj210->vf07();
    pObj->pObj214->vf07();
}

/**
 * @brief Gets the 0x230 value as an integer
 *
 * @param pObj Object
 */
extern "C" s32 fn_8026F8B0(Unk8026F6AC* pObj) {
    return (s32)pObj->field_0x230;
}

/**
 * @brief Builds a stack request object and submits it
 *
 * @param pObj Object
 */
extern "C" void fn_8026F838(Unk8026F6AC* pObj) {
    u8 obj[0x30];
    void* pMgr = lbl_804BF740;

    fn_80206AE8(obj);
    fn_80206A10(obj, 0, pObj->field_0x224);
    fn_80206A10(obj, 1, pObj->field_0x22C);
    fn_801F9150(pMgr, obj, -1);
    fn_80206A30(obj, -1);
}

/**
 * @brief Passes the sub-object at 0x144 to fn_801C48F4
 *
 * @param pObj Object
 */
extern "C" void fn_8026F830(Unk8026F6AC* pObj) {
    fn_801C48F4(pObj, (u8*)pObj + 0x144);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8026F82C() {}

/**
 * @brief Sets up the sub-objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_8026F734(Unk8026F6AC* pObj) {
    void* pEntry;

    fn_80271ADC(pObj);

    pObj->pObj210->vf03();
    fn_801BFD48(pObj->pObj210, 0x3FFE, 0);
    pObj->pObj214->vf03();
    fn_801BFD48(pObj->pObj214, 0x3FFE, 0);

    fn_802717CC(pObj, pObj->pObj11C);
    fn_8027169C(pObj, pObj->pObj120);
    fn_8025F390(pObj->pObj120->field_0x2A8, 1);

    pEntry = *pObj->ppField100;
    fn_80257568(pEntry, pObj->pObj120);
    fn_802574C0(pEntry, pObj->pObj11C);

    f32 zero = lbl_804C3808;
    pObj->field_0x220 = 0;
    pObj->field_0x224 = 0;
    pObj->field_0x230 = zero;
    pObj->field_0x234 = zero;
    pObj->field_0x228 = 0;
    pObj->field_0x22C = 0;
    pObj->field_0x21C = 1;

    fn_801C48F4(pObj, (u8*)pObj + 0x2C);
}

/**
 * @brief Resets this object and starts its layout animation
 *
 * @param pObj Object
 */
extern "C" void fn_8026F6AC(Unk8026F6AC* pObj) {
    f32 zero = lbl_804C3808;
    void* pData;

    pObj->field_0x220 = 0;
    pObj->field_0x224 = 0;
    pObj->field_0x230 = zero;
    pObj->field_0x234 = zero;
    pObj->field_0x228 = 0;
    pObj->field_0x22C = 0;

    if (pObj->field_0x21C == 0) {
        pData = lbl_804BE2F0;
    } else {
        pData = lbl_804BE2F4;
    }

    fn_80274A74(pObj->pObj20C, pData);

    pObj->pObj120->field_0x282 = 1;
    pObj->pObj128->vf03();
}
