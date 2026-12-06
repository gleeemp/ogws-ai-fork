#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Data left in the retail binary, not yet reproduced from source
extern char lbl_803C4DC0[];       // Virtual function table
extern void* lbl_804BF768;        // Message holder

/**
 * @brief Message holder, as seen by this unit
 */
struct Unk804BF768 {
    u8 pad_00[0x34];        // offset 0x0, size 0x34
    RPSysMessage* pMessage; // offset 0x34, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8024792C {
    // total size: 0x34
    void** ppVtbl;              // offset 0x0, size 0x4
    u8 pad_04[0x4];             // offset 0x4, size 0x4
    RPSysLayout* pLayout;       // offset 0x8, size 0x4
    u8 pad_0C[0xC];             // offset 0xC, size 0xC
    u8* pNode_0x18;             // offset 0x18, size 0x4
    u8* pNode_0x1C;             // offset 0x1C, size 0x4
    RPSysLytTextBox* pText_0x20; // offset 0x20, size 0x4
    RPSysLytTextBox* pText_0x24; // offset 0x24, size 0x4
    u32 flags;                  // offset 0x28, size 0x4
    u8 pad_2C[0x4];             // offset 0x2C, size 0x4
    u32 field_0x30;             // offset 0x30, size 0x4
};

// Declarations of functions defined in other units
extern "C" void fn_802400A4(Unk8024792C* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub,
                                          int freeFlag);

extern "C" Unk8024792C* fn_8024792C(Unk8024792C* pObj) DECOMP_DONT_INLINE;
extern "C" Unk8024792C* fn_80247970(Unk8024792C* pObj, int freeFlag)
    DECOMP_DONT_INLINE;

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" Unk8024792C* fn_8024792C(Unk8024792C* pObj) {
    fn_802400A4(pObj);

    pObj->field_0x30 = 0;
    pObj->ppVtbl = (void**)lbl_803C4DC0;

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk8024792C* fn_80247970(Unk8024792C* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Tests the flags of this object
 *
 * @param pObj Object
 */
extern "C" u32 fn_802479CC(Unk8024792C* pObj) {
    u32 ret = 0;

    if (!(pObj->flags & 0x2)) {
        if (pObj->flags & 0x4) {
            ret = 1;
        }
    }

    return ret;
}

/**
 * @brief Clears a flag of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802479EC(Unk8024792C* pObj) {
    pObj->flags &= ~1;
}

/**
 * @brief Replaces the text of this object and restarts its sound
 *
 * @param pObj Object
 * @param type Text and sound to select
 */
extern "C" void fn_802479FC(Unk8024792C* pObj, u32 type) {
    RPSndAudioMgr* pMgr;
    RPSysMessage* pMessage;
    u32 group;
    u32 idx;

    switch (type) {
    case 0:
        group = 0x5295;
        idx = 0;
        break;
    case 1:
        pMgr = RPSndAudioMgr::instance();
        group = 0x5295;
        idx = 1;
        pMgr->startSystemSe((unsigned int)0x61);
        break;
    case 2:
        pMgr = RPSndAudioMgr::instance();
        group = 0x5295;
        idx = 2;
        pMgr->startSystemSe((unsigned int)0x60);
        break;
    case 3:
        pMgr = RPSndAudioMgr::instance();
        group = 0x5295;
        idx = 3;
        pMgr->startSystemSe((unsigned int)0x62);
        break;
    }

    pMessage = ((Unk804BF768*)lbl_804BF768)->pMessage;

    pObj->pText_0x20->setMessage(pMessage, group, idx, 0);
    pObj->pText_0x24->setMessage(pMessage, group, idx, 0);

    ((u8*)pObj->pNode_0x18)[0xB7] = (((u8*)pObj->pNode_0x18)[0xB7] & 0xFE) | 1;
    ((u8*)pObj->pNode_0x1C)[0xB7] &= 0xFE;

    pObj->flags |= 1;
}

/**
 * @brief Draws the layout of this object unless it is flagged
 *
 * @param pObj Object
 */
extern "C" void fn_80247C14(Unk8024792C* pObj) {
    if (fn_802479CC(pObj) != 0) {
        return;
    }

    pObj->pLayout->draw();
}
