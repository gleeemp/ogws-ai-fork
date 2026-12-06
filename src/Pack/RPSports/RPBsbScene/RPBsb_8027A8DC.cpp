#include <types.h>

#include <revolution/MTX/vec.h>

#include <Pack/RPSystem.h>

// Declarations of data defined in other units
extern "C" u8 lbl_804A4830[];
extern "C" u8 lbl_804A8708[];
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801C1DCC(void* pObj, void* pData);
extern "C" void fn_801C2368(void* pObj);
extern "C" void fn_801C48F4(void* pObj, void* pUnk);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_80260084(void* pEntry);
extern "C" void fn_801C1D04(void* pObj);
extern "C" void* __nw__FUl(u32 size);
extern "C" void* fn_801C26D0(void* pObj, s32 arg);
extern "C" void fn_801C2510(void);

extern "C" f32 lbl_804C3C50;
extern "C" f32 lbl_804C3C54;
extern "C" f32 lbl_804C3C58;
extern "C" void fn_802600D8(void* pEntry);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);

extern "C" void* lbl_804BF730;

//! Function the objects' tables hold, taking their own object
typedef void (*VtblFunc)(void* pObj);

/**
 * @brief Tables reached through the objects at 0x28, 0x88 and 0x8C
 */
struct Vtbl {
    u8 pad_00[0x0C];  // at 0x0
    VtblFunc mFn0C;   // at 0xC
    u8 pad_10[0x20 - 0x10]; // at 0x10
    VtblFunc mFn20;   // at 0x20
    VtblFunc mFn24;   // at 0x24
    VtblFunc mFn28;   // at 0x28
    VtblFunc mFn2C;   // at 0x2C
    VtblFunc mFn30;   // at 0x30
    VtblFunc mFn34;   // at 0x34
    VtblFunc mFn38;   // at 0x38
    VtblFunc mFn3C;   // at 0x3C
    u8 pad_40[0x44 - 0x40]; // at 0x40
    VtblFunc mFn44;   // at 0x44
    VtblFunc mFn48;   // at 0x48
    u32 (*mFn4C)(void*); // at 0x4C
    VtblFunc mFn50;   // at 0x50
};

/**
 * @brief Base of the objects reached through the 0x28 pointer
 */
struct UnkBsbBase28 {
    u8 pad_00[0x28]; // at 0x0
};

/**
 * @brief Object reached through the 0x28 pointer
 */
class UnkBsbObj88 : public UnkBsbBase28 {
public:
    virtual void v08(); // at 0x8
    virtual void v0C(); // at 0xC
    virtual void v10(); // at 0x10
    virtual void v14(); // at 0x14
    virtual void v18(); // at 0x18
    virtual void v1C(); // at 0x1C
    virtual void v20(); // at 0x20
    virtual s32 v24(f32); // at 0x24
    virtual void v28(); // at 0x28
    virtual void v2C(); // at 0x2C
    virtual void v30(); // at 0x30
    virtual void v34(); // at 0x34
    virtual void v38(); // at 0x38
    virtual void v3C(); // at 0x3C
    virtual void v40(); // at 0x40
    virtual void v44(); // at 0x44
    virtual void v48(); // at 0x48
    virtual u32 v4C();  // at 0x4C
    virtual void v50(); // at 0x50
};

/**
 * @brief Object reached through the 0x8C pointer
 */
class UnkBsbObj8C {
public:
    virtual void w08(); // at 0x8
    virtual void w0C(); // at 0xC
    virtual void w10(); // at 0x10
    virtual void w14(); // at 0x14
    virtual void w18(); // at 0x18
    virtual void w1C(); // at 0x1C
    virtual void w20(); // at 0x20
    virtual void w24(); // at 0x24
    virtual void w28(); // at 0x28
    virtual void w2C(); // at 0x2C
    virtual void w30(); // at 0x30
};

/**
 * @brief Object driven by this unit
 */
struct Unk8027A8DC {
    u8 pad_00[0x2C];  // at 0x0
    void* mp2C;       // at 0x2C
    u8 pad_30[0x30];  // at 0x30
    u8 pad_60[0x20];  // at 0x60
    f32 field_80;     // at 0x80
    void* mp84;       // at 0x84
    void* mp88;       // at 0x88
    void* mp8C;       // at 0x8C
    void* mp90;       // at 0x90
};

/**
 * @brief System object used by this unit's scene switch
 */
struct UnkGolSys {
    u8 pad_00[0x8]; // at 0x0
    s32 field_08;   // at 0x8
};

extern "C" UnkGolSys* lbl_804BF708;

/**
 * @brief Advances this scene's state machine
 *
 * @param pObj Object to update
 */
extern "C" void fn_8027A93C(Unk8027A8DC* pObj) {
    UnkGolSys* pSys = lbl_804BF708;
    switch (pSys->field_08) {
    case 2:
        RPSysSceneCreator::instance()->changeSceneAfterFade(8, false);
        break;
    case 0:
        ((UnkBsbObj88*)pObj->mp88)->v50();
        fn_801EE838(lbl_804BF730);
        break;
    case 1: {
        u32 value = ((UnkBsbObj88*)pObj->mp88)->v4C();
        fn_801E746C(pSys, (u16)value);
        fn_801E7440(pSys);
        break;
    }
    }
}

/**
 * @brief Releases this unit's objects
 *
 * @param pObj Object to release
 */
extern "C" void fn_8027A8DC(Unk8027A8DC* pObj) {
    ((UnkBsbObj88*)pObj->mp88)->v28();
    ((UnkBsbObj8C*)pObj->mp8C)->w2C();
    fn_801C1DCC(pObj->mp90, lbl_804A8708);
}

/**
 * @brief Unused
 */
extern "C" void fn_8027AAD4() {}

/**
 * @brief Passes an object to another function
 *
 * @param pObj Object to pass
 */
extern "C" void fn_8027AAD8(void* pObj) {
    fn_801C48F4(pObj, (u8*)pObj + 0x40);
}

/**
 * @brief Hides this unit's objects
 *
 * @param pObj Object to hide
 */
extern "C" void fn_8027AAE0(Unk8027A8DC* pObj) {
    ((UnkBsbObj88*)pObj->mp88)->v48();
    fn_801BFD20((u8*)pObj + 0x2C);
}

/**
 * @brief Checks the controller and starts the sound of this scene
 *
 * @param pObj Object to update
 * @return Always 0
 */
extern "C" s32 fn_8027AB24(Unk8027A8DC* pObj) {
    u8 controller = lbl_804BF615;

    if (controller != lbl_804A4830[0x12] &&
        (controller == lbl_804A4830[0x10] ||
         controller == lbl_804A4830[0x11]) &&
        lbl_804BDC0C == 6) {
        ((UnkBsbObj88*)pObj->mp88)->v44();
    }

    return 0;
}

/**
 * @brief Calls a function of the object at 0x28
 *
 * @param pObj Object to use
 * @return Always 0
 */
extern "C" s32 fn_8027ACB0(Unk8027A8DC* pObj) {
    ((UnkBsbObj88*)pObj)->v0C();
    return 0;
}

/**
 * @brief Dispatches controller input to this unit's objects
 *
 * @param pObj Object to update
 * @return Always 0
 */
extern "C" s32 fn_8027AB94(Unk8027A8DC* pObj) {
    u8 controller = lbl_804BF615;

    if (controller == lbl_804A4830[0x10] || controller == lbl_804A4830[0x11]) {
        switch (lbl_804BDC0C) {
        case 1:
            ((UnkBsbObj88*)pObj->mp88)->v2C();
            break;
        case 2:
            ((UnkBsbObj88*)pObj->mp88)->v30();
            break;
        case 3:
            if (controller == lbl_804A4830[0x11]) {
                ((UnkBsbObj8C*)pObj->mp8C)->w30();
            }
            break;
        case 6:
            ((UnkBsbObj88*)pObj->mp88)->v34();
            break;
        case 7:
            ((UnkBsbObj88*)pObj->mp88)->v38();
            break;
        case 9:
            ((UnkBsbObj88*)pObj->mp88)->v3C();
            break;
        }
    }

    fn_801C1D04(pObj->mp90);
    return 0;
}

/**
 * @brief Updates this unit's objects
 *
 * @param pObj Object to update
 */
extern "C" void fn_8027A9E8(Unk8027A8DC* pObj) {
    f32 value = pObj->field_80;

    for (int i = 0, offset = 0; i < 2; i++, offset += 0x10) {
        fn_80260084((u8*)pObj->mp84 + offset);
    }

    s32 result = ((UnkBsbObj88*)pObj->mp88)->v24(value);
    ((UnkBsbObj8C*)pObj->mp8C)->w28();

    if (result != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x60);
    }

    ((UnkBsbObj88*)pObj->mp88)->v28();
    ((UnkBsbObj8C*)pObj->mp8C)->w2C();
    fn_801C1DCC(pObj->mp90, lbl_804A8708);
}

/**
 * @brief Sets up this unit's objects
 *
 * @param pObj Object to set up
 */
extern "C" void fn_8027AD74(Unk8027A8DC* pObj) {
    ((UnkBsbObj8C*)pObj->mp8C)->w20();
    ((UnkBsbObj88*)pObj->mp88)->v1C();

    u8* pNode = (u8*)__nw__FUl(0x54);
    if (pNode != NULL) {
        pNode = (u8*)fn_801C26D0(pNode, 2);
    }
    pObj->mp90 = pNode;
    fn_801C2510();

    *(u8*)(*(u32*)((u8*)pObj->mp90 + 0x8)) = 2;

    Vec out;
    Vec vec;
    vec.x = lbl_804C3C50;
    vec.y = lbl_804C3C54;
    vec.z = lbl_804C3C58;
    PSVECNormalize(&vec, &out);
}

/**
 * @brief Resets this unit's objects
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8027ACE0(Unk8027A8DC* pObj) {
    ((UnkBsbObj8C*)pObj->mp8C)->w24();
    ((UnkBsbObj88*)pObj->mp88)->v20();
    fn_801C2368(pObj->mp90);

    for (int i = 0; i < 2; i++) {
        fn_802600D8((u8*)pObj->mp84 + i * 0x10);
    }

    fn_801C4914(pObj);
}
