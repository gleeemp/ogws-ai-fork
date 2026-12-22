#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>

// Extern Functions

/** @todo Unknown class constructed at fn_801C9C8C */
extern "C" void* fn_801C9C8C(void* pMem);

// Declarations of functions defined in other units
extern "C" void fn_801F1770(void* pNode);
extern "C" void fn_801C9778(void* pCursor, u8 flag);
extern "C" void fn_801C970C(void* pCursor, u32 arg);
extern "C" void fn_801C8A08(void* pCursor, void* pBounding);

// Declarations of data defined in other units
extern "C" RPSysCursorDrawMgr* spInstance__18RPSysCursorDrawMgr;
extern "C" const char lbl_80387E38[]; // "SE_TR_Common_Sports_Cursol"

// Declarations of data defined in this unit
extern char lbl_803C29A0[]; // Virtual function table

/**
 * @brief Object operated on by this unit
 */
struct Unk801F18FC;

/**
 * @brief Interface of the object held at offset 0x14
 */
class Unk801F18FCIface {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
};

/**
 * @brief Node linked into the list operated on by this unit
 */
struct Unk801F18FCNode {
    // total size: 0x44
    u32 unk00;               // offset 0x0, size 0x4
    u8 pad_04[0x8];          // offset 0x4, size 0x8
    void* unk0C;             // offset 0xC, size 0x4
    Unk801F18FCNode* unk10;  // offset 0x10, size 0x4
    Unk801F18FCNode* unk14;  // offset 0x14, size 0x4
    Unk801F18FCNode* unk18;  // offset 0x18, size 0x4
    Unk801F18FCNode* unk1C;  // offset 0x1C, size 0x4
    Unk801F18FCNode* pNext;  // offset 0x20, size 0x4
    Unk801F18FCNode* pPrev;  // offset 0x24, size 0x4
    u8 pad_28[0x18];         // offset 0x28, size 0x18
    Unk801F18FC* pOwner;     // offset 0x40, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
class Unk801F18FC {
public:
    virtual void unk08(Unk801F18FCNode* pNode); // at 0x8

    Unk801F18FCNode* pHead;     // offset 0x4, size 0x4
    Unk801F18FCNode* pNode_0x8; // offset 0x8, size 0x4
    s32 field_0xC;              // offset 0xC, size 0x4
    s32 field_0x10;             // offset 0x10, size 0x4
    Unk801F18FCIface* pIface;   // offset 0x14, size 0x4
    s32 field_0x18;             // offset 0x18, size 0x4
    s32 field_0x1C;             // offset 0x1C, size 0x4
};

// Declarations of functions defined in other units, taking this unit's node
extern "C" s32 fn_801F125C(Unk801F18FCNode* pNode,
                           const nw4r::math::_VEC2* pPos, s32 flag);
extern "C" s32 fn_801F14F0(void* pNode, s32 select, u32 arg);

/**
 * @brief Constructs the object
 *
 * @param pList Object
 */
extern "C" Unk801F18FC* fn_801F1CF0(Unk801F18FC* pList) {
    void* pMem;

    pList->pHead = NULL;
    *(void**)pList = (void*)lbl_803C29A0;
    pList->pNode_0x8 = NULL;

    pMem = ::operator new(0x258);
    if (pMem != NULL) {
        pMem = fn_801C9C8C(pMem);
    }

    pList->pIface = (Unk801F18FCIface*)pMem;

    return pList;
}

/**
 * @brief Calls the first virtual function of the object at offset 0x14
 *
 * @param pList List
 */
extern "C" void fn_801F1CDC(Unk801F18FC* pList) {
    pList->pIface->unk08();
}

/**
 * @brief Prepends the specified node to the list
 *
 * @param pList List
 * @param pNode Node to prepend
 */
extern "C" void fn_801F1CB0(Unk801F18FC* pList, Unk801F18FCNode* pNode) {
    if (pList->pHead != NULL) {
        pList->pHead->pPrev = pNode;
        pNode->pNext = pList->pHead;
        pList->pHead = pNode;
    } else {
        pList->pHead = pNode;
    }

    pNode->pOwner = pList;
}

/**
 * @brief Releases every node of the list and resets its state
 *
 * @param pList List
 */
extern "C" void fn_801F1C2C(Unk801F18FC* pList) {
    Unk801F18FCNode* pNode;

    pList->pIface->unk0C();

    for (pNode = pList->pHead; pNode != NULL; pNode = pNode->pNext) {
        fn_801F1770(pNode);
    }

    pList->field_0xC = 0;
    pList->pNode_0x8 = pList->pHead;
    pList->field_0x10 = -1;
    pList->field_0x18 = 1;
    pList->field_0x1C = 1;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_801F1C28() {}

/**
 * @brief Updates the node list from the active cursor and the held buttons
 *
 * @param pObj Object
 * @param arg Argument handed to every node update
 */
// TODO(fork): the object's real class is only known by its vtable; unk08 and
// the interface's methods are declared to reach the slots.
extern "C" void fn_801F18FC(Unk801F18FC* pObj, const EGG::Vector2f*,
                            u32 arg) {
    s32 active = 0;

    pObj->field_0x10 = -1;
    if (pObj->field_0x18 != 0 && pObj->field_0x1C != 0) {
        active = 1;
    }

    nw4r::math::_VEC2 pos = spInstance__18RPSysCursorDrawMgr->getActiveCursorPos();

    s32 cursorType = spInstance__18RPSysCursorDrawMgr->getActiveCursorType();

    s32 flag = 0;
    if (cursorType != RPSysCursorDrawMgr::ECursorType_Invalid && active != 0) {
        flag = 1;
    }

    Unk801F18FCNode* pNode;
    s32 found = 0;
    for (pNode = pObj->pHead; pNode != NULL; pNode = pNode->pNext) {
        if (fn_801F125C(pNode, &pos, flag) != 0) {
            pObj->pNode_0x8 = pNode;
            found = 1;
        }
    }

    if (found != 0) {
        pObj->field_0xC = 1;
    } else if (active != 0) {
        u32 acted = 0;

        if ((RPSysCoreController::getActiveController()->getCursorHold() &
             (EGG::cCORE_BUTTON_RIGHT | EGG::cCORE_FSSTICK_RIGHT)) != 0) {
            if (pObj->field_0xC == 1) {
                pObj->field_0xC = 0;
                acted = 1;
            } else if (pObj->pNode_0x8->unk10 != NULL) {
                pObj->pNode_0x8 = pObj->pNode_0x8->unk10;
                acted = 1;
            }
        } else if ((RPSysCoreController::getActiveController()->getCursorHold() &
                    (EGG::cCORE_BUTTON_LEFT | EGG::cCORE_FSSTICK_LEFT)) != 0) {
            if (pObj->field_0xC == 1) {
                pObj->field_0xC = 0;
                acted = 1;
            } else if (pObj->pNode_0x8->unk14 != NULL) {
                pObj->pNode_0x8 = pObj->pNode_0x8->unk14;
                acted = 1;
            }
        }

        if ((RPSysCoreController::getActiveController()->getCursorHold() &
             (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) != 0) {
            if (pObj->field_0xC == 1) {
                pObj->field_0xC = 0;
                acted = 1;
            } else if (pObj->pNode_0x8->unk18 != NULL) {
                pObj->pNode_0x8 = pObj->pNode_0x8->unk18;
                acted = 1;
            }
        } else if ((RPSysCoreController::getActiveController()->getCursorHold() &
                    (EGG::cCORE_BUTTON_DOWN | EGG::cCORE_FSSTICK_DOWN)) != 0) {
            if (pObj->field_0xC == 1) {
                pObj->field_0xC = 0;
                acted = 1;
            } else if (pObj->pNode_0x8->unk1C != NULL) {
                pObj->pNode_0x8 = pObj->pNode_0x8->unk1C;
                acted = 1;
            }
        }

        if (acted != 0) {
            const char* pName = lbl_80387E38;
            RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(pName);
        }
    }

    for (pNode = pObj->pHead; pNode != NULL; pNode = pNode->pNext) {
        s32 select = 0;
        if (pObj->field_0xC == 0 && pNode == pObj->pNode_0x8) {
            select = 1;
        }

        if (fn_801F14F0(pNode, select, arg) != 0) {
            pObj->unk08(pNode);
            pObj->field_0x10 = pNode->unk00;
        }
    }

    if (pObj->field_0xC == 0 && active != 0) {
        fn_801C9778(pObj->pIface, 1);
        fn_801C970C(pObj->pIface, 0);
        fn_801C8A08(pObj->pIface, pObj->pNode_0x8->unk0C);
    } else {
        fn_801C9778(pObj->pIface, 0);
        fn_801C8A08(pObj->pIface, pObj->pNode_0x8->unk0C);
    }

    pObj->pIface->unk10();
}
