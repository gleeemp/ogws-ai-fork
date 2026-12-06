#include <types.h>

/**
 * @brief Object reached through the pointers at 0x28 and 0x30
 */
class Unk8027A510Iface {
public:
    virtual void mUnk08(); // at 0x8
    virtual void mUnk0C(); // at 0xC
    virtual void mUnk10(); // at 0x10
    virtual void mUnk14(); // at 0x14
    virtual void mUnk18(); // at 0x18
    virtual void mUnk1C(); // at 0x1C
    virtual void mUnk20(); // at 0x20
    virtual void mUnk24(); // at 0x24
};

/**
 * @brief Object reached through the pointer at 0x2C
 * @details Its table sits at 0x28 of the object
 */
/**
 * @brief Polymorphic part of the object at 0x2C, its vtable pointer sits at 0x28
 */
struct Unk8027A510ObjVtBase {
    u8 pad_00[0x28]; // at 0x0
};

struct Unk8027A510ObjVt : public Unk8027A510ObjVtBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
};

struct Unk8027A510Obj2C {
    u8 pad_00[0x28]; // at 0x0
    void** mpVtbl;   // at 0x28
};

//! Function the table above holds, taking its own object
typedef void (*VtblFunc)(void* pThis);

/**
 * @brief Object reached through the pointers at 0x20 and 0x24
 */
struct Unk8027A510Icon {
    u8 pad_00[0x30]; // at 0x0
    u32 mUnk30;      // at 0x30
    u32 mUnk34;      // at 0x34
};

/**
 * @brief Object reached through the pointer at 0x18
 */
struct Unk8027A510List {
    u8 pad_00[0x8]; // at 0x0
    void* mpUnk8;   // at 0x8
    void* mpUnk0C;  // at 0xC
};

/**
 * @brief State machine driven by this unit
 */
struct Unk8027A510Obj {
    u8 pad_00[0x14];               // at 0x0
    u32 mState;                    // at 0x14
    void* mpUnk18;                 // at 0x18
    void* mpUnk1C;                 // at 0x1C
    Unk8027A510Icon* mp20;         // at 0x20
    Unk8027A510Icon* mp24;         // at 0x24
    Unk8027A510Iface* mp28;        // at 0x28
    Unk8027A510Obj2C* mp2C;        // at 0x2C
    Unk8027A510Iface* mp30;        // at 0x30
};

// Declarations of data defined in this unit
extern "C" u8 lbl_803C6A20[];

// Declarations of data defined in other units
extern u32 lbl_804A4830[];
extern Unk8027A510Iface* lbl_804BF818;

// Declarations of functions defined in other units
extern "C" void* __nw__FUl(u32 size);
extern "C" void __dl__FPv(void* pMem);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 mask, int value);
extern "C" void fn_801BFE0C(void* pObj, int freeFlag);
extern "C" void fn_801BFE4C(Unk8027A510Obj* pObj);
extern "C" void* fn_8026E5E0(Unk8027A510Icon* pIcon);
extern "C" void fn_802731B4();
extern "C" void* fn_80273290(void* pObj);
extern "C" void fn_802743D0();
extern "C" void fn_80274414();
extern "C" void fn_8027A3C4(Unk8027A510Obj* pObj, void* pUnk);
extern "C" void fn_8027AE18(Unk8027A510Obj2C* pObj, void* pUnk);
extern "C" void* fn_8027B020(Unk8027A510Obj2C* pObj);

/**
 * @brief Destroys this object
 *
 * @param pObj Object to destroy
 */
extern "C" void fn_8027A510(Unk8027A510Obj* pObj) {
    if (pObj->mp28 != NULL) {
        pObj->mp28->mUnk24();
    }

    fn_802743D0();

    if (pObj->mp2C != NULL) {
        ((Unk8027A510ObjVt*)pObj->mp2C)->v20();
    }

    if (pObj->mp30 != NULL) {
        pObj->mp30->mUnk24();
    }

    fn_801BFD20(pObj);
}

/**
 * @brief Unused
 */
extern "C" s32 fn_8027A59C() {
    return 0;
}

/**
 * @brief Starts the fade of this object
 *
 * @param pObj Object to fade
 * @return Always 0
 */
extern "C" s32 fn_8027A5A4(Unk8027A510Obj* pObj) {
    switch (pObj->mState) {
    case 0: {
        fn_801BFD48((u8*)pObj->mp2C + 0x2C, 0x4000, 0);
        fn_801BFD48(pObj->mp28, 0x3FFE, 0);
        pObj->mState++;
        break;
    }
    case 1: {
        break;
    }
    }

    return 0;
}

/**
 * @brief Shows the icons of this object
 *
 * @param pObj Object to show
 */
extern "C" void fn_8027A61C(Unk8027A510Obj* pObj) {
    pObj->mState = 0;

    Unk8027A510Icon* pIcon = pObj->mp20;

    pIcon->mUnk30 = lbl_804A4830[0];
    pIcon->mUnk34 = lbl_804A4830[2];

    pIcon = pObj->mp24;

    pIcon->mUnk30 = lbl_804A4830[1];
    pIcon->mUnk34 = lbl_804A4830[3];

    if (pObj->mp2C != NULL) {
        ((Unk8027A510ObjVt*)pObj->mp2C)->v16();
    }

    if (pObj->mp28 != NULL) {
        pObj->mp28->mUnk14();
    }

    if (pObj->mp30 != NULL) {
        pObj->mp30->mUnk14();
    }
}

/**
 * @brief Hides the icons of this object
 *
 * @param pObj Object to hide
 */
extern "C" void fn_8027A6D0(Unk8027A510Obj* pObj) {
    if (pObj->mp2C != NULL) {
        ((Unk8027A510ObjVt*)pObj->mp2C)->v15();
    }

    if (pObj->mp28 != NULL) {
        pObj->mp28->mUnk10();
    }

    if (pObj->mp30 != NULL) {
        pObj->mp30->mUnk10();
    }
}

/**
 * @brief Creates the objects of this unit
 *
 * @param pObj Object to set up
 */
extern "C" void fn_8027A750(Unk8027A510Obj* pObj) {
    void* pUnk18 = __nw__FUl(0x2C);

    if (pUnk18 != NULL) {
        pUnk18 = fn_80273290(pUnk18);
    }

    pObj->mpUnk18 = pUnk18;

    fn_802731B4();
    fn_8027A3C4(pObj, pObj->mpUnk18);

    Unk8027A510Icon* pIcon = (Unk8027A510Icon*)__nw__FUl(0x38);

    if (pIcon != NULL) {
        pIcon = (Unk8027A510Icon*)fn_8026E5E0(pIcon);
    }

    pObj->mp20 = pIcon;
    ((Unk8027A510List*)pObj->mpUnk18)->mpUnk8 = pIcon;

    pIcon = (Unk8027A510Icon*)__nw__FUl(0x38);

    if (pIcon != NULL) {
        pIcon = (Unk8027A510Icon*)fn_8026E5E0(pIcon);
    }

    pObj->mp24 = pIcon;
    ((Unk8027A510List*)pObj->mpUnk18)->mpUnk0C = pIcon;

    fn_80274414();

    pObj->mp28 = lbl_804BF818;
    pObj->mp28->mUnk0C();

    Unk8027A510Obj2C* pObj2C = (Unk8027A510Obj2C*)__nw__FUl(0x94);

    if (pObj2C != NULL) {
        pObj2C = (Unk8027A510Obj2C*)fn_8027B020(pObj2C);
    }

    pObj->mp2C = pObj2C;

    fn_8027AE18(pObj2C, pObj->mpUnk18);
}

/**
 * @brief Destroys the object at 0x18 of this one
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_8027A824(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructs this object
 *
 * @param pObj Object to construct
 */
extern "C" Unk8027A510Obj* fn_8027A87C(Unk8027A510Obj* pObj) {
    fn_801BFE4C(pObj);

    pObj->mState = 0;
    *(void**)pObj = lbl_803C6A20;
    pObj->mpUnk18 = NULL;
    pObj->mpUnk1C = NULL;
    pObj->mp28 = NULL;
    pObj->mp2C = NULL;
    pObj->mp30 = NULL;
    pObj->mp20 = NULL;
    pObj->mp24 = NULL;

    return pObj;
}
