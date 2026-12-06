#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>

// Extern Functions
extern "C" void* __nw__FUl(u32 size);

/** @todo Unknown class constructed at fn_8020B900 */
extern "C" void* fn_8020B900(void* pMem);

/** @todo Unknown class constructed at fn_8020F530 */
extern "C" void* fn_8020F530(void* pMem, int arg);

/** @todo Unknown class constructed at fn_801D13BC */
extern "C" void* fn_801D13BC(void* pMem, int arg);

/** @todo Unknown class constructed at fn_801CE024 */
extern "C" void* fn_801CE024(void* pMem);

// Extern Functions
extern "C" void* __ct__16RPSysKokeshiIconFPC19RPSysKokeshiGenInfo(
    void* pMem, const RPSysKokeshiGenInfo* pGenInfo);
extern "C" const f32* getActiveCursorPos__18RPSysCursorDrawMgrCFv(void* pMgr);

// Extern Data
extern "C" void* spActiveController__19RPSysCoreController;
extern "C" void* spInstance__18RPSysCursorDrawMgr;

/**
 * @brief Controller status copied by fn_80205C7C
 */
struct Unk802059D4CoreStatus {
    // total size: 0x84
    u32 pad_00[0x17];       // offset 0x0, size 0x5C
    u16 pad_5C;             // offset 0x5C, size 0x2
    s8 field_0x5E;          // offset 0x5E, size 0x1
    u8 pad_5F[0x84 - 0x5F]; // offset 0x5F, size 0x25
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802059D4 {
    // total size: 0x340
    u8 pad_00[0x4C];             // offset 0x0, size 0x4C
    bool field_0x4C;             // offset 0x4C, size 0x1
    u8 pad_4D[0x58 - 0x4D];      // offset 0x4D, size 0xB
    f32 field_0x58;              // offset 0x58, size 0x4
    f32 field_0x5C;              // offset 0x5C, size 0x4
    u8 pad_60[0x64 - 0x60];      // offset 0x60, size 0x4
    RPSysLayout* pLayout;        // offset 0x64, size 0x4
    u8 pad_68[0x300 - 0x68];     // offset 0x68, size 0x298
    RPSysLytResAccessor* pAcc;   // offset 0x300, size 0x4
    u8 pad_304[0x310 - 0x304];   // offset 0x304, size 0xC
    RPSysKokeshiIcon* pIcon;     // offset 0x310, size 0x4
    void* pUnk314;               // offset 0x314, size 0x4
    void* pUnk318;               // offset 0x318, size 0x4
    u8 pad_31C[0x338 - 0x31C];   // offset 0x31C, size 0x1C
    void* pUnk338;               // offset 0x338, size 0x4
    void* pUnk33C;               // offset 0x33C, size 0x4
};

/**
 * @brief Does nothing
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80205C70(Unk802059D4*) {}

/**
 * @brief Draws the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80205C74(Unk802059D4* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Creates the objects owned by this sports scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80205B84(Unk802059D4* pObj) {
    pObj->pAcc = RPSysLytResAccessor::create();

    void* pMem = __nw__FUl(0x98);
    if (pMem != NULL) {
        pMem = fn_8020B900(pMem);
    }
    pObj->pUnk314 = pMem;

    pMem = __nw__FUl(0x19F8);
    if (pMem != NULL) {
        pMem = fn_8020F530(pMem, 0);
    }
    pObj->pUnk318 = pMem;

    pMem = __nw__FUl(0x30);
    if (pMem != NULL) {
        pMem = fn_801D13BC(pMem, 1);
    }
    pObj->pUnk338 = pMem;

    pMem = __nw__FUl(0x18);
    if (pMem != NULL) {
        pMem = fn_801CE024(pMem);
    }
    pObj->pUnk33C = pMem;

    RPSysKokeshiGenInfo info;
    info.SetGenType(static_cast<RPSysKokeshiManager::GenType>(0));
    info.SetPlayerNo(0);
    info.SetIconView(static_cast<RPSysKokeshiManager::IconView>(2));
    info.SetIconWidth(0x60);
    info.SetIconHeight(0x60);

    pMem = __nw__FUl(0xA8);
    if (pMem != NULL) {
        pMem = __ct__16RPSysKokeshiIconFPC19RPSysKokeshiGenInfo(pMem, &info);
    }
    pObj->pIcon = static_cast<RPSysKokeshiIcon*>(pMem);
}

/**
 * @brief Updates the layout and the cursor position of this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80205C7C(Unk802059D4* pObj) {
    pObj->pLayout->calc();

    Unk802059D4CoreStatus status =
        *reinterpret_cast<const Unk802059D4CoreStatus*>(
            static_cast<const u8*>(spActiveController__19RPSysCoreController) +
            0x14);

    bool hasCursor;

    if (status.field_0x5E > 0) {
        const f32* pCursorPos = getActiveCursorPos__18RPSysCursorDrawMgrCFv(
            spInstance__18RPSysCursorDrawMgr);

        pObj->field_0x58 = pCursorPos[0];
        pObj->field_0x5C = pCursorPos[1];
        hasCursor = true;
    } else {
        hasCursor = false;
    }

    pObj->field_0x4C = hasCursor;
}
