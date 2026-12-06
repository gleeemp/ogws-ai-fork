#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

// Forward declarations
struct UnkChild80242828;

/**
 * @brief Sub-object held at offset 0x4
 */
struct UnkSub80242828 {
    u8 pad_00[0x4]; // offset 0x0, size 0x4
    void* pObjs[4]; // offset 0x4, size 0x10
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80242828 {
    void** ppVtbl;      // offset 0x0, size 0x4
    UnkSub80242828 sub; // offset 0x4, size 0x14
    f32 field_0x18;     // offset 0x18, size 0x4
    f32 field_0x1C;     // offset 0x1C, size 0x4
    f32 field_0x20;     // offset 0x20, size 0x4
    u32 field_0x24;     // offset 0x24, size 0x4
    u32 field_0x28;     // offset 0x28, size 0x4
    void* pField2C;     // offset 0x2C, size 0x4
    s32 field_0x30;     // offset 0x30, size 0x4
    void* pField34;     // offset 0x34, size 0x4
};

/**
 * @brief Child object held through the sub-object above
 */
struct UnkChild80242828 {
    u8 pad_00[0x40]; // offset 0x0, size 0x40
    u32 flags;       // offset 0x40, size 0x4
};

// Extern Data
//! @brief Position shared by every instance
extern f32 lbl_804A4770[3];
//! @brief Virtual function table
extern char lbl_803C4C68[];
//! @brief Layout resource names
extern char lbl_8038BBD8[];

// Declarations of functions defined in other units
extern "C" void fn_802400A4(Unk80242828* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);

/**
 * @brief Initializes this object
 *
 * @param pObj Object
 */
extern "C" void fn_80242A50(Unk80242828* pObj) {
    pObj->field_0x18 = lbl_804A4770[0];
    pObj->field_0x1C = lbl_804A4770[1];
    pObj->field_0x20 = lbl_804A4770[2];
    pObj->field_0x30 = -1;
    pObj->field_0x28 = 4;
    pObj->pField34 = NULL;
}

/**
 * @brief Loads the layout of this object
 *
 * @param pObj Object
 */
extern "C" void fn_80242A8C(Unk80242828* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPUtlGameResourceMgr::instance()->getArchive(1), lbl_8038BBD8, NULL);

    pAccessor->mountArchive(pFile, NULL);
    pObj->sub.pObjs[0] = RPSysLayout::create(NULL, pAccessor, lbl_8038BBD8 + 9);
    pObj->sub.pObjs[1] = ((RPSysLayout*)pObj->sub.pObjs[0])->findPane(lbl_8038BBD8 + 0x17);
    pObj->sub.pObjs[2] = ((RPSysLayout*)pObj->sub.pObjs[0])->findTextBox(lbl_8038BBD8 + 0x27);
    pObj->sub.pObjs[3] = ((RPSysLayout*)pObj->sub.pObjs[0])->findTextBox(lbl_8038BBD8 + 0x31);
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" Unk80242828* fn_80242B3C(Unk80242828* pObj) {
    fn_802400A4(pObj);

    pObj->field_0x28 = 0;
    pObj->ppVtbl = (void**)lbl_803C4C68;

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 */
extern "C" void* fn_80242B80(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 */
extern "C" void* fn_80242BD8(void* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 */
extern "C" void* fn_80242C34(void* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Tests whether both child objects have the 0x8 flag clear
 *
 * @param pObj Object
 */
extern "C" u32 fn_80242C90(Unk80242828* pObj) {
    int i = 1;

    do {
        if (((UnkChild80242828*)pObj->sub.pObjs[i])->flags & 8) {
            return 0;
        }
    } while (--i >= 0);

    return 1;
}
