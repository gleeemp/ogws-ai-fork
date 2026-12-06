#include <types.h>

// Extern Functions
extern "C" void __dl__FPv(void* pMem);
extern "C" void fn_801BFE0C(void* pObj, s32 freeFlag);
extern "C" void* __nwa__FUl(u32 size);
extern "C" void* __nw__FUl(u32 size);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" void* fn_801F93C4(void* pObj, s32 index);
extern "C" void fn_80260150(void* pObj);
extern "C" void fn_80260110(void* pObj);
extern "C" u8* fn_80258134(u8* pObj);
extern "C" u8* fn_8025291C(u8* pObj);
extern "C" u8* fn_8026FF28(u8* pObj);
extern "C" u8* fn_80281424(u8* pObj);
extern "C" u8* fn_80283210(u8* pObj);

// Extern Data
extern void* lbl_804BF740;
extern u32 lbl_804BF694;

/**
 * @brief Destroys this object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_8027AFC4(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C((u8*)pObj + 0x2C, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

//! @brief Object built by the factory below
struct Unk8027AE18 {
    u8 pad_00[0x84]; // at 0x0
    u8* mp84;        // at 0x84
    u8* mp88;        // at 0x88
    u8* mp8C;        // at 0x8C
};

//! @brief Virtual interface of the object at 0x8C
class Unk8027AE18Virtual {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
};

//! @brief Data part of the object at 0x88
struct Unk8027AE18Data {
    u8 pad_00[0x28]; // at 0x0
};

//! @brief Object whose vtable pointer sits after its data at 0x28
class Unk8027AE18Obj : public Unk8027AE18Data {
public:
    virtual void i00();
    virtual void i04();
    virtual void i08();
    virtual void i0C();
    virtual void i10(void* pArg);
};

//! @brief Argument of the factory below
struct Unk8027AE18Arg {
    u8* mp00;       // at 0x0
    u8* mp04;       // at 0x4
    u8 pad_08[0x8]; // at 0x8
    s32 m10;        // at 0x10
};

static inline u8* New80258134() {
    u8* pObj = (u8*)__nw__FUl(0x84);
    if (pObj != NULL) {
        pObj = fn_80258134(pObj);
    }
    return pObj;
}

static inline u8* New8025291C() {
    u8* pObj = (u8*)__nw__FUl(0x2C0);
    if (pObj != NULL) {
        pObj = fn_8025291C(pObj);
    }
    return pObj;
}

static inline u8* New8026FF28() {
    u8* pObj = (u8*)__nw__FUl(0x238);
    if (pObj != NULL) {
        pObj = fn_8026FF28(pObj);
    }
    return pObj;
}

static inline u8* New80281424() {
    u8* pObj = (u8*)__nw__FUl(0x1E8);
    if (pObj != NULL) {
        pObj = fn_80281424(pObj);
    }
    return pObj;
}

static inline u8* New80283210() {
    u8* pObj = (u8*)__nw__FUl(0x290);
    if (pObj != NULL) {
        pObj = fn_80283210(pObj);
    }
    return pObj;
}

/**
 * @brief Builds the scene object from the given argument
 *
 * @param pThis Object to build
 * @param pArg Argument
 */
extern "C" void fn_8027AE18(Unk8027AE18* pThis, Unk8027AE18Arg* pArg) {
    pThis->mp84 = (u8*)__construct_new_array(new u8[0x30], (void*)fn_80260150,
                                            (void*)fn_80260110, 0x10, 2);

    for (s32 i = 0; i < 2; i++) {
        *(void**)(pThis->mp84 + i * 0x10 + 0x4) = fn_801F93C4(lbl_804BF740, i);
    }

    pThis->mp8C = New80258134();
    ((Unk8027AE18Virtual*)pThis->mp8C)->v08();

    pArg->mp04 = pThis->mp84;
    pArg->mp00 = pThis->mp8C;

    switch (pArg->m10) {
    case 0:
        pThis->mp88 = New8025291C();
        break;
    case 1:
        pThis->mp88 = New8026FF28();
        break;
    case 2:
        pThis->mp88 = New80281424();
        break;
    case 3:
        pThis->mp88 = New80283210();
        break;
    default:
        pThis->mp88 = New8026FF28();
        break;
    }

    ((Unk8027AE18Obj*)pThis->mp88)->i10(pArg);
    *(u32*)(pThis->mp88 + 0x140) = lbl_804BF694;
}
