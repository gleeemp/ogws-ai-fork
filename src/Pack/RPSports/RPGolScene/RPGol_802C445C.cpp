#include <Pack/types_pack.h>

// Extern Functions
extern "C" f32 fn_8029BD90(void* pObj, void* pArg);
extern "C" void fn_8029C0A0(void* pObj);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);

// Extern Data
extern "C" u8 lbl_803C88B8[];
extern "C" u8* lbl_804BF890;
extern "C" u8* lbl_804BF900;
extern "C" u8* lbl_804BF8D0;
extern "C" f32 lbl_804C4B5C;

/**
 * @brief Gets the larger of two values
 *
 * @param pObj Object
 * @param pArg Argument
 * @return The larger value
 */
extern "C" f32 fn_802C445C(void* pObj, u8* pArg) {
    f32 a = fn_8029BD90(pObj, pArg + 0xE4);
    f32 b = fn_8029BD90(pObj, (u8*)pObj + 0x48);

    return (b > a) ? b : a;
}

extern "C" s32 fn_802C4818(void) {
    u8* pMgr = *(u8**)(lbl_804BF890 + 0x6B4);
    s32 flag = 0;

    if (*(s32*)(pMgr + 0x138) == 0 && *(s32*)(pMgr + 0x114) >= 0) {
        flag = 1;
    }
    if (!flag) {
        return 0;
    }
    if (*(s32*)(pMgr + 0x124) == 2) {
        return 0;
    }

    s32 pos = *(s32*)(pMgr + 0x58);
    s32 center = *(s32*)(pMgr + 0x10C);
    s32 limit = *(s32*)(pMgr + 0x114);
    s32 minPos = 0x2D;
    s32 margin = 0x14;

    if (*(u8*)(pMgr + 0x128) != 0 && *(s32*)(lbl_804BF900 + 0x1C) == 0) {
        minPos = 0x1E;
        margin = 0x1C;
    }

    if (pos < minPos) {
        return 0;
    }
    if (pos > center - margin && pos < center + 0x14) {
        return 0;
    }
    if (pos > limit - 0x3C) {
        return 0;
    }
    if (pos < center - 0x78) {
        return 0;
    }
    if (pos > center && pos < center + 0x1E && pos < limit - 0x15) {
        return 0;
    }

    struct Vec2 {
        f32 x, y;
    };

    u8* pWorld = *(u8**)(lbl_804BF8D0 + 0x334);
    Vec2 v;

    v.y = *(f32*)(pWorld + 0x5C) - *(f32*)(pMgr + 0xEC);
    v.x = *(f32*)(pWorld + 0x54) - *(f32*)(pMgr + 0xE4);

    return !(v.x * v.x + v.y * v.y < lbl_804C4B5C);
}

/**
 * @brief Object whose virtual functions this unit calls
 */
struct UnkC530C {
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
};

/**
 * @brief Calls a function through this object's vtable
 *
 * @param pObj Object
 */
extern "C" void fn_802C530C(UnkC530C* pObj) {
    pObj->VF_0x14();
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" u8* fn_802C5830(u8* pObj) {
    fn_8029C0A0(pObj);

    *(u32*)(pObj + 0x4) = 4;
    *(u32*)pObj = (u32)lbl_803C88B8;

    return pObj;
}

/**
 * @brief Destroys an object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802C5874(void* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

