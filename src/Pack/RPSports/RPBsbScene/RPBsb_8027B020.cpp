#include <types.h>

// Declarations of data defined in other units
extern "C" f32 lbl_804A8708[3];
extern "C" f32 lbl_804C3C50;
extern "C" f32 lbl_804C3C54;
extern "C" f32 lbl_804C3C58;

// Declarations of functions defined in other units
extern "C" void __dl__FPv(void* pObj);

/**
 * @brief Initializes the object's terrain vectors
 */
extern "C" void fn_8027B270() {
    lbl_804A8708[0] = lbl_804C3C50;
    lbl_804A8708[1] = lbl_804C3C54;
    lbl_804A8708[2] = lbl_804C3C58;
}

//! Inner object reached through the pointer at 0x4
struct Unk8027B20CInner {
    virtual void mUnk00();
};

//! Object whose member function pointers the calls below run
struct Unk8027B20COuter {
    u8 pad_00[0x4];                     // at 0x0
    Unk8027B20CInner* mpObj;            // at 0x4
    void (Unk8027B20CInner::*mpPmf)();  // at 0x8
    void (Unk8027B20CInner::*mpPmf2)(); // at 0x14
};

/**
 * @brief Runs the first member function pointer
 */
extern "C" void fn_8027B20C(Unk8027B20COuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf)();
}

/**
 * @brief Runs the second member function pointer
 */
extern "C" void fn_8027B23C(Unk8027B20COuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf2)();
}

//! Fields reached through the object at 0x2C
struct Unk8027B2D4 {
    u8 pad_00[0x8]; // at 0x0
    u32 unk8;       // at 0x8
    u8 pad_0C[0x4]; // at 0xC
    u16* mp10;      // at 0x10
    u16* mp14;      // at 0x14
    u16* mp18;      // at 0x18
    u16* mp1C;      // at 0x1C
    u16* mp20;      // at 0x20
};

/**
 * @brief Clears the object's handles
 */
extern "C" void fn_8027B2D4(Unk8027B2D4* pObj) {
    *(u16*)((u8*)pObj->mp10 + 0x6) = 0;
    *(u16*)((u8*)pObj->mp14 + 0x6) = 0;
    *(u16*)((u8*)pObj->mp18 + 0x6) = 0;
    *(u16*)((u8*)pObj->mp20 + 0x6) = 0;
    pObj->unk8 = 0;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_8027B1CC(void* pObj, int flags) {
    if (pObj != NULL && flags > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Unused
 */
extern "C" void fn_8027B26C() {}

// Adjustor thunks into the virtual table of the object at -0x2C
extern "C" void fn_8027AAE0(u8* pObj);
extern "C" void fn_8027AB24(u8* pObj);
extern "C" void fn_8027AB94(u8* pObj);
extern "C" void fn_8027ACB0(u8* pObj);
extern "C" void fn_8027ACE0(u8* pObj);
extern "C" void fn_8027AD74(u8* pObj);
extern "C" void* fn_8027AFC4(void* pObj, s32 freeFlag);

extern "C" void fn_8027B294(u8* pObj) { fn_8027AAE0(pObj - 0x2C); }
extern "C" void fn_8027B29C(u8* pObj) { fn_8027AB24(pObj - 0x2C); }
extern "C" void fn_8027B2A4(u8* pObj) { fn_8027AB94(pObj - 0x2C); }
extern "C" void fn_8027B2AC(u8* pObj) { fn_8027ACB0(pObj - 0x2C); }
extern "C" void fn_8027B2B4(u8* pObj) { fn_8027ACE0(pObj - 0x2C); }
extern "C" void fn_8027B2BC(u8* pObj) { fn_8027AD74(pObj - 0x2C); }
extern "C" void fn_8027B2C4(u8* pObj) {
    void (*fn)(u8*) = (void (*)(u8*))fn_8027B26C;
    fn(pObj - 0x2C);
}
extern "C" void fn_8027B2CC(u8* pObj, s32 freeFlag) {
    fn_8027AFC4(pObj - 0x2C, freeFlag);
}
