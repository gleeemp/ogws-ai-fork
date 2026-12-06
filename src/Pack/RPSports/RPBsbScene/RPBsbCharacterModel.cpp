#include <types.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>

/**
 * @brief Object handled by this unit
 */
struct Unk802631B0 {
    u8 pad_00[0x40];          // at 0x0
    void* mpUnk40;            // at 0x40
    u8 pad_44[0x48 - 0x44];    // at 0x44
    u8* mpUnk48;              // at 0x48
    u8 pad_4C[0x100 - 0x4C];   // at 0x4C
    u32 mUnk100;              // at 0x100
    u8 pad_104[0x114 - 0x104]; // at 0x104
    s32 mUnk114;              // at 0x114
    u8 pad_118[0x170 - 0x118]; // at 0x118
    f32 mUnk170;              // at 0x170
    f32 mUnk174;              // at 0x174
    f32 mUnk178;              // at 0x178
    u8 pad_17C[0x224 - 0x17C]; // at 0x17C
    f32 mUnk224;              // at 0x224
};

// Declarations of data defined in lbl_804C3664 units
extern f32 lbl_804BE118;
extern f32 lbl_804BE11C;
extern const f32 lbl_804C3660;

// Extern Data
extern "C" char lbl_8038CC08[];
extern "C" u32 lbl_803C5AC0[];

// Extern Functions
extern "C" void fn_802587FC(void* pSelf, u16* pOut);
extern "C" void fn_801C14EC(RPSysKokeshi* pObj, const RPSysKokeshiOverloadInfo* pOverloadInfo);
extern "C" void fn_801C144C(RPSysKokeshi* pObj);
extern "C" void fn_80263548(u8* pObj) __attribute__((never_inline));
extern "C" u32 fn_8026EC18(void* pObj, const void* pName);
extern "C" u16 fn_802597B0(void* pObj);
extern "C" void fn_80259784(void* pObj, u32 arg0, u32 arg1, u16 arg2);

/**
 * @brief Accessor for the protected animation member of the model
 */
class RPGrpModelAccessor : public RPGrpModel {
public:
    static RPGrpModelAnm* GetModelAnm(RPGrpModel* pModel) {
        return pModel->*(&RPGrpModelAccessor::mpModelAnm);
    }
};

/**
 * @brief Resets the scale of the specified model
 */
extern "C" void fn_802631B0(Unk802631B0* pObj) {
    pObj->mUnk174 = lbl_804BE11C;
    pObj->mUnk170 = lbl_804C3660;
    pObj->mUnk178 = lbl_804C3660;
}

/**
 * @brief Sets the scale of the specified model
 *
 * @param pObj Object to update
 * @param scale Scale to apply
 * @param factor Factor to apply to the scale
 */
extern "C" void fn_802631C8(Unk802631B0* pObj, f32 scale, f32 factor) {
    pObj->mUnk224 = scale;
    *(f32*)(pObj->mpUnk48 + 0xC) = lbl_804BE118 * (scale * factor);
}

/**
 * @brief Sets up the body model and its animation buffers
 *
 * @param pObj Object
 */
extern "C" void fn_8026340C(Unk802631B0* pObj) {
    u8* pSelf = (u8*)pObj;

    RPSysKokeshiOverloadInfo info;
    fn_802587FC(pSelf, (u16*)&info);
    fn_801C14EC(*(RPSysKokeshi**)(pSelf + 0x40), &info);
    fn_801C144C(*(RPSysKokeshi**)(pSelf + 0x40));
    fn_80263548(pSelf);
    *(u32*)(pSelf + 0x100) = fn_8026EC18(*(void**)(pSelf + 0x48), lbl_8038CC08 + 0xEE);

    RPGrpModel* pModel = *(RPGrpModel**)(*(u8**)(pSelf + 0x40) + 0xA8);
    RPGrpModelAccessor::GetModelAnm(pModel)->CreateBuffer(RPGrpModelAnm::Anm_Chr, 6);

    u16 num = fn_802597B0(pSelf);
    fn_80259784(pSelf, 0, lbl_803C5AC0[0], num);
    fn_80259784(pSelf, 1, lbl_803C5AC0[1], num);
    fn_80259784(pSelf, 2, lbl_803C5AC0[2], num);
    fn_80259784(pSelf, 3, lbl_803C5AC0[3], num);
    if (*(s32*)(pSelf + 0x114) == 2) {
        fn_80259784(pSelf, 4, lbl_803C5AC0[4], num);
        fn_80259784(pSelf, 5, lbl_803C5AC0[5], num);
    }
}

// Extern Functions
extern "C" void fn_80259688(void* pObj);
extern "C" void fn_801BEB18(void* pObj);
extern "C" void fn_8026EC4C(void* pObj, void* pModel);
extern "C" void fn_802597F4(void* pObj, void* pArg);
extern "C" void* fn_801C1588(void* pObj, void* pArg);
extern "C" void fn_80258838(void* pObj);
extern "C" void fn_801C1908(void* pObj);
extern "C" void* __ct__11RPSysEffectFPCcUlUl(void* pObj, const char* pName, u32 arg0, u32 arg1);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void* fn_80288E90(void* pObj);

// Extern Data
extern u32 lbl_804BE0E8;
extern u32 lbl_804BE0EC;
extern u32 lbl_804BE0F0;
extern u32 lbl_804BE0F4;
extern u32 lbl_804BE0F8[2];
extern u32 lbl_804BE100;
extern u32 lbl_804BE108[2];
extern u32 lbl_804BE110;
extern u32 lbl_804BE114;
extern u32 lbl_803C5BE8[];
extern u32 lbl_803C5C10[];

/**
 * @brief Object whose vtable pointer sits at offset 0, three virtual functions
 */
class UnkVirt258 {
public:
    virtual void V0();
    virtual void V1(u32 arg0, u32 arg1, const char* pName);
    virtual void V2(u32 arg0, u32 arg1, const char* pName, u32 arg3);
};

// Extern Data
extern "C" f32 lbl_804C3664;
extern "C" f32 lbl_804C366C;

/**
 * @brief Object with four virtual functions (slot 0x14)
 */
class UnkVirt14 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
};

/**
 * @brief Object with five virtual functions (slot 0x18)
 */
class UnkVirt18 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
};

/**
 * @brief Non-polymorphic base of the object at 0x230
 */
struct UnkVirt28Base {
    u8 pad_00[0x28]; // at 0x0
};

/**
 * @brief Object whose vptr sits at 0x28 (slot 0x1C)
 */
class UnkVirt28 : public UnkVirt28Base {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4(void* pObj);
    virtual void V5();
};

/**
 * @brief Resets the object's state and destroys its sub-objects
 *
 * @param pObj Object
 */
extern "C" void fn_802631E4(u8* pObj) {
    fn_80259688(pObj);

    *(f32*)(pObj + 0x16C) = lbl_804C3660;
    *(f32*)(pObj + 0x168) = lbl_804C3660;
    *(f32*)(pObj + 0x164) = lbl_804C3660;
    *(f32*)(pObj + 0x178) = lbl_804C3660;
    *(f32*)(pObj + 0x174) = lbl_804C3660;
    *(f32*)(pObj + 0x170) = lbl_804C3660;
    *(f32*)(pObj + 0x184) = lbl_804C3660;
    *(f32*)(pObj + 0x180) = lbl_804C3660;
    *(f32*)(pObj + 0x17C) = lbl_804C3660;
    *(f32*)(pObj + 0x190) = lbl_804C3660;
    *(f32*)(pObj + 0x18C) = lbl_804C3660;
    *(f32*)(pObj + 0x188) = lbl_804C3660;
    *(f32*)(pObj + 0x194) = lbl_804C366C;
    *(f32*)(pObj + 0x198) = lbl_804C3660;
    *(f32*)(pObj + 0x19C) = lbl_804C366C;
    *(f32*)(pObj + 0x1A0) = lbl_804C3660;
    *(f32*)(pObj + 0x1A4) = lbl_804C3664;
    *(f32*)(pObj + 0x1A8) = lbl_804C3660;
    *(f32*)(pObj + 0x1AC) = lbl_804C3660;
    *(f32*)(pObj + 0x1B0) = lbl_804C3664;
    *(f32*)(pObj + 0x1B4) = lbl_804C3660;
    *(f32*)(pObj + 0x1CC) = lbl_804C3660;
    *(f32*)(pObj + 0x1C8) = lbl_804C3660;
    *(f32*)(pObj + 0x1C4) = lbl_804C3660;
    *(f32*)(pObj + 0x1D8) = lbl_804C3660;
    *(f32*)(pObj + 0x1D4) = lbl_804C3660;
    *(f32*)(pObj + 0x1D0) = lbl_804C3660;

    fn_801BEB18(pObj + 0x1DC);

    *(u8*)(pObj + 0x3FD) = 0;
    *(f32*)(pObj + 0x224) = lbl_804C3660;
    *(f32*)(pObj + 0x228) = lbl_804C3660;
    *(f32*)(pObj + 0x22C) = lbl_804C3660;
    *(u8*)(pObj + 0x3FE) = 0;
    *(u8*)(pObj + 0x3FF) = 0;
    *(s32*)(pObj + 0x400) = -1;
    *(s32*)(pObj + 0x404) = -1;
    *(u8*)(pObj + 0x248) = 0;
    *(s32*)(pObj + 0x24C) = -1;

    fn_801BEB18(pObj + 0x25C);
    fn_801BEB18(pObj + 0x294);
    fn_801BEB18(pObj + 0x2C4);
    fn_801BEB18(pObj + 0x2F4);
    fn_801BEB18(pObj + 0x324);
    fn_801BEB18(pObj + 0x354);
    fn_801BEB18(pObj + 0x384);

    *(u8*)(pObj + 0x3E0) = 0;
    *(f32*)(pObj + 0x3C8) = lbl_804C3660;
    *(f32*)(pObj + 0x3C4) = lbl_804C3660;
    *(f32*)(pObj + 0x3C0) = lbl_804C3660;
    *(f32*)(pObj + 0x3D4) = lbl_804C3660;
    *(f32*)(pObj + 0x3D0) = lbl_804C3660;
    *(f32*)(pObj + 0x3CC) = lbl_804C3660;
    *(f32*)(pObj + 0x3BC) = lbl_804C3660;
    *(f32*)(pObj + 0x3B8) = lbl_804C3660;
    *(f32*)(pObj + 0x3B4) = lbl_804C3660;
    *(f32*)(pObj + 0x220) = lbl_804C3660;
    *(f32*)(pObj + 0x21C) = lbl_804C3660;
    *(f32*)(pObj + 0x218) = lbl_804C3660;
    *(u8*)(pObj + 0x3E1) = 0;
    *(u8*)(pObj + 0x408) = 0;
    *(u8*)(pObj + 0x409) = 0;
    *(f32*)(pObj + 0x3E4) = lbl_804C3660;
    *(f32*)(pObj + 0x3E8) = lbl_804C3660;
    *(f32*)(pObj + 0x3F8) = lbl_804C3660;
    *(s32*)(pObj + 0x3F0) = 0;
    *(s32*)(pObj + 0x3F4) = 0;
    *(s32*)(pObj + 0x40C) = 0;
    *(s32*)(pObj + 0x410) = 0;

    if (*(void**)(pObj + 0x258) != NULL) {
        ((UnkVirt14*)*(void**)(pObj + 0x258))->V3();
    }
    if (*(void**)(pObj + 0x28C) != NULL) {
        ((UnkVirt14*)*(void**)(pObj + 0x28C))->V3();
    }
    if (*(void**)(pObj + 0x290) != NULL) {
        ((UnkVirt14*)*(void**)(pObj + 0x290))->V3();
    }
    if (*(void**)(pObj + 0x238) != NULL) {
        ((UnkVirt18*)*(void**)(pObj + 0x238))->V4();
    }
    if (*(void**)(pObj + 0x23C) != NULL) {
        ((UnkVirt18*)*(void**)(pObj + 0x23C))->V4();
    }
    if (*(void**)(pObj + 0x230) != NULL) {
        ((UnkVirt28*)*(void**)(pObj + 0x230))->V5();
    }
}

/**
 * @brief Updates the animation objects from the object's state
 *
 * @param pObj Object
 */
extern "C" void fn_80263548(u8* pObj) {
    if (*(s32*)(pObj + 0x114) == 2) {
        ((UnkVirt258*)*(void**)(pObj + 0x258))
            ->V1(lbl_804BE110, lbl_804BE114, lbl_8038CC08 + 0xF7);
        ((UnkVirt258*)*(void**)(pObj + 0x290))
            ->V2(lbl_804BE100, lbl_804BE108[*(u32*)(pObj + 0x104)],
                 lbl_8038CC08 + 0x10A, *(u32*)(pObj + 0x110));
        ((UnkVirt258*)*(void**)(pObj + 0x28C))
            ->V2(lbl_804BE0F4, lbl_804BE0F8[*(u32*)(pObj + 0x104)],
                 lbl_8038CC08 + 0x117, *(u32*)(pObj + 0x110));
    } else if (*(u8*)(pObj + 0xF5) != 0) {
        ((UnkVirt258*)*(void**)(pObj + 0x258))
            ->V1(lbl_804BE0E8, lbl_804BE0F0, lbl_8038CC08 + 0x11E);
    } else {
        ((UnkVirt258*)*(void**)(pObj + 0x258))
            ->V1(lbl_804BE0E8, lbl_804BE0EC, lbl_8038CC08 + 0x11E);
    }

    fn_8026EC4C(*(void**)(pObj + 0x48), *(void**)(*(u8**)(pObj + 0x40) + 0xA8));
}

/**
 * @brief Creates the object's animation objects and effects
 *
 * @param pObj Object
 * @param pArg Argument object
 */
extern "C" void fn_80263680(u8* pObj, u8* pArg) {
    fn_802597F4(pObj, pArg);

    *(u32*)(pArg + 0x00) = 2;
    *(u16*)(pArg + 0x18) = 1;
    *(u32*)(pArg + 0x30) = 0xE0;
    *(u32*)(pArg + 0x34) = 0x21;

    void* pAlloc = ::operator new(0xB4);
    if (pAlloc != NULL) {
        pAlloc = fn_801C1588(pAlloc, pArg);
    }
    *(void**)(pObj + 0x40) = pAlloc;

    fn_80258838(pObj);

    void* pObj38 = ::operator new(0x38);
    if (pObj38 != NULL) {
        fn_801C1908(pObj38);
        *(u32*)pObj38 = (u32)lbl_803C5C10;
    }

    s32 state = *(s32*)(pObj + 0x114);
    *(void**)(pObj + 0x258) = pObj38;

    if (state == 2) {
        pObj38 = ::operator new(0x38);
        if (pObj38 != NULL) {
            fn_801C1908(pObj38);
            *(u32*)pObj38 = (u32)lbl_803C5C10;
        }
        *(void**)(pObj + 0x28C) = pObj38;

        pObj38 = ::operator new(0x38);
        if (pObj38 != NULL) {
            fn_801C1908(pObj38);
            *(u32*)pObj38 = (u32)lbl_803C5C10;
        }
        *(void**)(pObj + 0x290) = pObj38;
    }

    void* pEffect = ::operator new(0x80);
    if (pEffect != NULL) {
        pEffect = __ct__11RPSysEffectFPCcUlUl(pEffect, lbl_8038CC08 + 0x127, 0, 0);
    }
    *(void**)(pObj + 0x238) = pEffect;

    pEffect = ::operator new(0x80);
    if (pEffect != NULL) {
        pEffect = __ct__11RPSysEffectFPCcUlUl(pEffect, lbl_8038CC08 + 0x137, 0, 0);
    }
    *(void**)(pObj + 0x23C) = pEffect;

    pEffect = ::operator new(0x80);
    if (pEffect != NULL) {
        pEffect = __ct__11RPSysEffectFPCcUlUl(pEffect, lbl_8038CC08 + 0x147, 0, 0);
    }
    *(void**)(pObj + 0x240) = pEffect;

    void* pMove = ::operator new(0x20);
    if (pMove != NULL) {
        void* pEffect240 = *(void**)(pObj + 0x240);
        fn_801BFE4C(pMove);
        *(u32*)pMove = (u32)lbl_803C5BE8;
        *(u32*)((u8*)pMove + 0x14) = 0;
        *(f32*)((u8*)pMove + 0x18) = lbl_804C3660;
        *(void**)((u8*)pMove + 0x1C) = pEffect240;
    }
    *(void**)(pObj + 0x250) = pMove;

    void* pBig = ::operator new(0x25C);
    if (pBig != NULL) {
        pBig = fn_80288E90(pBig);
    }
    *(void**)(pObj + 0x230) = pBig;

    ((UnkVirt28*)*(void**)(pObj + 0x230))->V4(pObj);
}
