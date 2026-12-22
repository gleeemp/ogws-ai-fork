// Behaviour-equivalent tier: sets up the sub-objects of the scene object and resets its layout
// state; written from the disassembly, certified by equiv_test, not by bytes.
#include <types.h>

// Object with a vtable pointer at 0x0. vf03 is the entry at vtable offset 0x14.
struct UnkBsbVtObj {
    void** mpVtbl;
};

typedef void (*UnkBsbVfFn)(UnkBsbVtObj* pObj);

// Calls vf03 of the object: the entry at vtable offset 0x14
static inline void callVf03(UnkBsbVtObj* pObj) {
    UnkBsbVfFn* pVt = reinterpret_cast<UnkBsbVfFn*>(pObj->mpVtbl);
    pVt[0x14 / sizeof(void*)](pObj);
}

// Object whose vtable pointer is at 0x28
struct UnkBsbVtObj28 {
    u8 pad_00[0x28];

    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();

    u8 pad_2C[0x256];
    u8 field_0x282;
    u8 pad_283[0x25];
    void* field_0x2A8;
};

// Object operated on by the unit
struct Unk8026F6AC {
    u8 pad_00[0x28];

    virtual void vf00();
    virtual void vf01();

    u8 pad_2C[0xC4];
    f32 field_0xF0;
    u8 pad_F4[0xC];
    void** ppField100;
    u8 pad_104[0x14];
    void* pObj118;
    UnkBsbVtObj28* pObj11C;
    UnkBsbVtObj28* pObj120;
    u8 pad_124[0x4];
    UnkBsbVtObj* pObj128;
    u8 pad_12C[0xD8];
    UnkBsbVtObj* pObj204;
    UnkBsbVtObj* pObj208;
    UnkBsbVtObj* pObj20C;
    UnkBsbVtObj* pObj210;
    UnkBsbVtObj* pObj214;
    u8 pad_218[0x4];
    u32 field_0x21C;
    u32 field_0x220;
    u32 field_0x224;
    u32 field_0x228;
    u32 field_0x22C;
    f32 field_0x230;
    f32 field_0x234;
};

extern "C" void fn_80271ADC(Unk8026F6AC* pObj);
extern "C" void fn_801BFD48(UnkBsbVtObj* pObj, int a, int b);
extern "C" void fn_802717CC(Unk8026F6AC* pObj, UnkBsbVtObj28* pSub);
extern "C" void fn_8027169C(Unk8026F6AC* pObj, UnkBsbVtObj28* pSub);
extern "C" void fn_8025F390(void* pObj, int value);
extern "C" void fn_80257568(void* pObj, UnkBsbVtObj28* pSub);
extern "C" void fn_802574C0(void* pObj, UnkBsbVtObj28* pSub);
extern "C" void fn_801C48F4(void* pObj, void* pSub);

// Extern data
extern f32 lbl_804C3808; // zero

/**
 * @brief Sets up the sub-objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_8026F734(Unk8026F6AC* pObj) {
    fn_80271ADC(pObj);

    callVf03(pObj->pObj210);
    fn_801BFD48(pObj->pObj210, 0x3FFE, 0);
    callVf03(pObj->pObj214);
    fn_801BFD48(pObj->pObj214, 0x3FFE, 0);

    fn_802717CC(pObj, pObj->pObj11C);
    fn_8027169C(pObj, pObj->pObj120);
    fn_8025F390(pObj->pObj120->field_0x2A8, 1);

    void* pEntry = *pObj->ppField100;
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

    fn_801C48F4(pObj, pObj->pad_2C);
}
