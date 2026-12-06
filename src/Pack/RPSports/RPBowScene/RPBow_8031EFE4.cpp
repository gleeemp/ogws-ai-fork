#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSports/RPBowScene/bowling.h>

/**
 * @brief Flags object pointed to by the entries of the scene below
 */
struct Unk8031EFE4Flags {
    u8 pad_00[0x8]; // at 0x0
    u16 mFlags;     // at 0x8
};

/**
 * @brief Entry of the scene below
 */
struct Unk8031EFE4Entry {
    u8 pad_00[0xA4];           // at 0x0
    Unk8031EFE4Flags* pFlagsA4; // at 0xA4
    Unk8031EFE4Flags* pFlagsA8; // at 0xA8
    Unk8031EFE4Flags* pFlagsAC; // at 0xAC
    Unk8031EFE4Flags* pFlagsB0; // at 0xB0
};

/**
 * @brief Slot of the entry array of the scene below
 */
struct Unk8031EFE4Slot {
    Unk8031EFE4Entry* pEntry; // at 0x0
    u32 unk4;                // at 0x4
};

/**
 * @brief Resource object loaded by this unit
 */
struct Unk80320E00Res {
    u32 unk0;          // at 0x0
    void* pFile;       // at 0x4
    EGG::Archive* pCommonArchive; // at 0x8
    EGG::Archive* pLocalArchive;  // at 0xC
};

/**
 * @brief Scene driven by this unit
 */
class Unk8031EFE4Scene {
public:
    u32 unk0;                // at 0x0
    void* unk4;              // at 0x4
    s32 index;               // at 0x8
    u8 pad_0C[0x24];         // at 0x8
    u32 unk30;               // at 0x30
    s32 unk34;               // at 0x34
    u8 pad_38[0x54];         // at 0x38
    Unk8031EFE4Slot slots[9]; // at 0x8C
    u16 unkD4;               // at 0xD4
    u16 unkD6;               // at 0xD6
    u16 unkD8;               // at 0xD8
    u8 pad_DA[0x3E];         // at 0xDA
    void* unk118;            // at 0x118
    u32 unk11C;              // at 0x11C
    void* ptrs120[4];        // at 0x120
};

// Declarations of data defined in this unit
extern "C" IRPSysHostIOSocket* lbl_804BF9A8;

// Declarations of data defined in other units
extern char lbl_803929C8[];

// Declarations of functions defined in other units
extern "C" void __dl__FPv(void* pMem);
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pObj, int freeFlag);
extern "C" void* fn_801FFE90(void* pObj, void* pArg);
extern "C" void fn_80320830(Unk8031EFE4Scene* pObj, int arg1, int arg2);
extern "C" void* fn_80320C0C(void* pObj, int freeFlag);
extern "C" void fn_80320C7C(void* pObj);

/**
 * @brief Empty function
 */
extern "C" void fn_80320EF8() {}

/**
 * @brief Gets a file from the archive at offset 0x8 of the specified object
 *
 * @param pObj Object holding the archive
 * @param pName File name
 * @return File data
 */
extern "C" void* fn_80320D9C(Unk80320E00Res* pObj, const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(pObj->pCommonArchive,
                                                    pName, NULL);
}

/**
 * @brief Adjusts the this pointer for the destructor at 0x80320C7C
 *
 * @param pObj Object to adjust
 */
extern "C" void fn_80320D94(void* pObj) {
    fn_80320C7C((u8*)pObj - 0x10);
}

/**
 * @brief Adjusts the this pointer for the destructor at 0x80320C0C
 *
 * @param pObj Object to adjust
 */
extern "C" void fn_80320D8C(void* pObj, int freeFlag) {
    ((void (*)(void*, int))fn_80320C0C)((u8*)pObj - 0x4, freeFlag);
}

/**
 * @brief Sets the fields of the scene
 *
 * @param pObj Scene to set
 * @param a Value stored at 0xD4
 * @param b Value stored at 0xD6
 * @param c Value stored at 0xD8
 * @param d Value stored at 0x118
 */
extern "C" void fn_80320930(Unk8031EFE4Scene* pObj, u16 a, u16 b, u16 c,
                            void* d) {
    pObj->unkD4 = a;
    pObj->unkD8 = c;
    pObj->unkD6 = b;
    pObj->unk118 = d;
}

/**
 * @brief Resets the state of the scene and starts it
 *
 * @param pObj Scene to operate on
 */
extern "C" void fn_8031FDA8(Unk8031EFE4Scene* pObj) {
    pObj->unk30 = 1;
    pObj->unk34 = -1;

    fn_80320830(pObj, 0, 1);
}

/**
 * @brief Stores two values in the entry and calls the entry callback
 *
 * @param pObj Scene to operate on
 * @param index Entry index
 * @param pEntry Entry to store
 * @param value Value stored in the entry
 */
extern "C" void fn_80320944(Unk8031EFE4Scene* pObj, int index,
                            Unk8031EFE4Entry* pEntry, u32 value) {
    pObj->slots[index].pEntry = pEntry;
    pObj->slots[index].unk4 = value;

    fn_801FFE90(pObj->ptrs120[index], pEntry->pFlagsA4);
}

/**
 * @brief Destroys this object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_80320DA8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Gets the entry of the slot the scene currently selects
 *
 * Retail adds the scaled index to the scene pointer and folds the offset of
 * `slots` into the load of the entry, so the sum is written out here.
 *
 * @param pObj Scene to operate on
 */
static inline Unk8031EFE4Entry* GetCurrentEntry(Unk8031EFE4Scene* pObj) {
    return *(Unk8031EFE4Entry**)(pObj->index * 8 + 0x8C + (u32)pObj);
}

/**
 * @brief Sets the flag of the four panes of the current entry
 *
 * @param pObj Scene to operate on
 * @param value Value stored in the pane flags
 */
extern "C" void fn_8031F114(Unk8031EFE4Scene* pObj, u8 value) {
    GetCurrentEntry(pObj)->pFlagsA8->pad_00[2] = value;
    GetCurrentEntry(pObj)->pFlagsA4->pad_00[2] = value;
    GetCurrentEntry(pObj)->pFlagsAC->pad_00[2] = value;
    GetCurrentEntry(pObj)->pFlagsB0->pad_00[2] = value;

    ((Unk8031EFE4Flags*)pObj->unk118)->pad_00[2] = value;
}

/**
 * @brief Sets or clears the flag bits of the four panes of the current entry
 *
 * @param pObj Scene to operate on
 * @param enable Whether to set or clear the flags
 */
static inline void SetFlag(Unk8031EFE4Flags* pFlags, int enable) {
    if (enable) {
        pFlags->mFlags |= 1;
    } else {
        pFlags->mFlags &= ~1;
    }
}

extern "C" void fn_8031F180(Unk8031EFE4Scene* pObj, int enable) {
    SetFlag(GetCurrentEntry(pObj)->pFlagsA8, enable);
    SetFlag(GetCurrentEntry(pObj)->pFlagsA4, enable);
    SetFlag(GetCurrentEntry(pObj)->pFlagsAC, enable);
    SetFlag(GetCurrentEntry(pObj)->pFlagsB0, enable);
    SetFlag((Unk8031EFE4Flags*)pObj->unk118, enable);
}

/**
 * @brief Deletes the global object of this unit
 */
extern "C" void fn_80320E60() {
    delete lbl_804BF9A8;
    lbl_804BF9A8 = NULL;
}

/**
 * @brief Loads the archives and a file of this scene
 *
 * @param pObj Scene to load
 */
extern "C" void fn_80320E00(Unk80320E00Res* pObj) {
    pObj->pCommonArchive = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    pObj->pLocalArchive = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    pObj->pFile = RPSysResourceManager::GetFileFromArchive(pObj->pCommonArchive,
                                                           lbl_803929C8, NULL);
}

extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

/**
 * @brief Destroys this object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_80320C0C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((void*)((u8*)pObj + 4), 0);

        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

extern "C" void* __nw__FUl(u32 size);
extern "C" void __ct__18IRPSysHostIOSocketFv(void* pObj);
extern "C" u8 lbl_803CA570[];

/**
 * @brief Creates the global object of this unit
 */
extern "C" void fn_80320EA4() {
    IRPSysHostIOSocket* pObj = (IRPSysHostIOSocket*)__nw__FUl(0x10);

    if (pObj != NULL) {
        __ct__18IRPSysHostIOSocketFv(pObj);
        *(void**)pObj = lbl_803CA570;
        *(u32*)((u8*)pObj + 0x4) = 0;
    }

    lbl_804BF9A8 = pObj;
}
