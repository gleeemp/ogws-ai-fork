#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802C4818(void* pObj);
extern "C" void* fn_80290A48(void* pObj);
// TODO(fork): mangled base-ctor kept: the derived class this constructor belongs to is not
// declared, so only its own constructor gives the base call plus retail's vtable store.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" void* fn_802A0CA8(u8* pObj);
extern "C" void stopRumbleMgr__Q23EGG14CoreControllerFv();
extern "C" void fn_802C7660(void* pObj, void* pArg);

// Extern Data
extern "C" u8* lbl_804BF890;
extern "C" u8* lbl_804BF8D0;
extern "C" u8* lbl_804BF900;
extern "C" u8 lbl_803C7E10[];

/**
 * @brief Gets one of the two objects owned by this object
 *
 * @param pObj Object
 * @return The object selected by the current context
 */
extern "C" u8* fn_802A7A40(u8* pObj) {
    if (*(u8*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x80) != 0) {
        return *(u8**)(pObj + 0x8);
    }

    return *(u8**)(pObj + 0xC);
}

/**
 * @brief Destroys an object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802A7B24(void* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @param arg Argument stored in the object
 */
extern "C" u8* fn_802A7B80(u8* pObj, u32 arg) {
    __ct__15RP_DEBUG_STUB_1Fv(pObj);
    *(u32*)(pObj + 0x4) = arg;
    *(u32*)pObj = (u32)lbl_803C7E10;

    u8* pItem = (u8*)::operator new(0x50);
    if (pItem != NULL) {
        pItem = (u8*)fn_80290A48(pItem);
    }
    *(u8**)(pObj + 0x8) = pItem;

    pItem = (u8*)::operator new(0x50);
    if (pItem != NULL) {
        pItem = (u8*)fn_80290A48(pItem);
    }
    *(u8**)(pObj + 0xC) = pItem;

    return pObj;
}

/**
 * @brief Calls a function through the current object's vtable
 */
struct Unk802A7C50Obj {
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    virtual void VF_0x28(); // at 0x28
    virtual void VF_0x2C(); // at 0x2C
    virtual void VF_0x30(); // at 0x30
    virtual void VF_0x34(); // at 0x34
    virtual void VF_0x38(); // at 0x38
    virtual void VF_0x3C(); // at 0x3C
};

extern "C" void fn_802A7C50() {
    u8* pMgr = lbl_804BF900;
    Unk802A7C50Obj* pObj =
        *(Unk802A7C50Obj**)(pMgr + 0xC + *(u32*)(pMgr + 0x1C) * 4);

    pObj->VF_0x3C();
}

/**
 * @brief Forwards an object to another function
 *
 * @param pObj Object
 * @param pArg Argument
 */
extern "C" void fn_802A79F8(void*, void* pArg) {
    fn_802C4818(pArg);
}

/**
 * @brief Stops the rumble and updates the scene's controller object
 *
 * @param pObj Object
 */
extern "C" void fn_802A7BFC(u8* pObj) {
    fn_802A0CA8(*(u8**)(lbl_804BF8D0 + 0x334));
    stopRumbleMgr__Q23EGG14CoreControllerFv();

    void* pArg = fn_802A0CA8(*(u8**)(lbl_804BF8D0 + 0x334));
    fn_802C7660(*(u8**)(pObj + 0x20) + 0x160, pArg);
}
