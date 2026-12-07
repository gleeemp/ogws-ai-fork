#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>

// Declarations of functions defined in other units
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" s32 fn_801EA678(void* pObj, s32 id);
extern "C" void fn_801EB5E0(void* pObj, s32 id);
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" void bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(void* pLayout, void* pAnmObj);

//! Object operated on by this unit
struct Unk801EAB9C {
    u8 pad_00[0x8];
    void* pUnk_0x8;   // offset 0x8
    u8 pad_0C[0x4];
    void* pUnk_0x10;  // offset 0x10
    u8 pad_14[0x8];
    void* pUnk_0x1C;  // offset 0x1C
    void* pUnk_0x20;  // offset 0x20
    s32 field_0x24;   // offset 0x24
};

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_801EAB9C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Activates the advice layout when it is available
 *
 * @param pObj Object
 * @param value Value to store
 *
 * @return Whether the layout was activated
 */
extern "C" s32 fn_801EABF4(Unk801EAB9C* pObj, s32 value) {
    if (!fn_801EA678(pObj->pUnk_0x8, 3)) {
        return 0;
    }

    pObj->field_0x24 = value;
    fn_801EB5E0(pObj->pUnk_0x8, 4);

    return 1;
}

/**
 * @brief Object operated on by fn_801EAC58
 */
struct Unk801EAC58 {
    u8 pad_00[0x8];
    void* pUnk_0x8;        // offset 0x8
    u8 field_0xC;          // offset 0xC
    u8 pad_0D[0x3];
    RPSysLayout* pLayout;  // offset 0x10
};

/**
 * @brief Holder of the message object, as seen by fn_801EAC58
 */
struct Unk801EAC58MsgHolder {
    u8 pad_00[0x74];
    RPSysMessage* pMessage;  // offset 0x74
};

extern "C" const char lbl_80387510[];
extern "C" void* lbl_804BF710;

/**
 * @brief Shows the advice message for the given state
 *
 * @param pObj Object
 * @param value Value selecting the message
 * @param field_0xC Value stored at offset 0xC
 */
extern "C" void fn_801EAC58(Unk801EAC58* pObj, s32 value, u8 field_0xC) {
    if (!fn_801EA678(pObj->pUnk_0x8, 0)) {
        return;
    }

    RPSysMessage* pMessage = ((Unk801EAC58MsgHolder*)lbl_804BF710)->pMessage;
    RPSysLytTextBox* pTextBox = pObj->pLayout->findTextBox(lbl_80387510 + 0x7A);
    RPSysLytPicture* pPicture1 = pObj->pLayout->findPicture(lbl_80387510 + 0x86);
    RPSysLytPicture* pPicture2 = pObj->pLayout->findPicture(lbl_80387510 + 0x91);

    if (value == 0) {
        pTextBox->setMessage(pMessage, 0x385, 0, 0);
        pPicture1->SetVisible(true);
        pPicture2->SetVisible(false);
    } else {
        pTextBox->setMessage(pMessage, 0x384, 0, 0);
        pPicture1->SetVisible(false);
        pPicture2->SetVisible(true);
    }

    pObj->field_0xC = field_0xC;
    fn_801EB5E0(pObj->pUnk_0x8, 1);
}

/**
 * @brief Draws the layout when it is visible
 *
 * @param pObj Object
 */
extern "C" void fn_801EAD68(Unk801EAB9C* pObj) {
    if (*(s32*)pObj->pUnk_0x8 == 0) {
        return;
    }

    draw__11RPSysLayoutFv(pObj->pUnk_0x10);
}

/**
 * @brief Starts the layout's exit animation when it is active
 *
 * @param pObj Object
 */
extern "C" void fn_801EAD84(Unk801EAB9C* pObj) {
    if (!(*(u8*)((u8*)pObj->pUnk_0x20 + 0x5) & 1)) {
        return;
    }

    fn_801EB5E0(pObj->pUnk_0x8, 6);
}

/**
 * @brief Starts the layout's transition when it is active
 *
 * @param pObj Object
 */
extern "C" void fn_801EAE18(Unk801EAB9C* pObj) {
    if (!(*(u8*)((u8*)pObj->pUnk_0x1C + 0x5) & 1)) {
        return;
    }

    if (*(u8*)((u8*)pObj + 0xC) != 0) {
        fn_801EB5E0(pObj->pUnk_0x8, 5);
    } else {
        fn_801EB5E0(pObj->pUnk_0x8, 6);
    }
}

/**
 * @brief Rebinds the layout's animation object
 *
 * @param pObj Object
 */
extern "C" void fn_801EADA4(Unk801EAB9C* pObj) {
    unbindAllAnmObj__11RPSysLayoutFv(pObj->pUnk_0x10);
    bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->pUnk_0x10, pObj->pUnk_0x20);

    u8* pAnm = (u8*)pObj->pUnk_0x20;
    *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
    *(u8*)(pAnm + 0x5) = 0;
    *(u16*)(pAnm + 0x6) = 1;
}

/**
 * @brief Unused
 */
extern "C" void fn_801EAF84() {}
