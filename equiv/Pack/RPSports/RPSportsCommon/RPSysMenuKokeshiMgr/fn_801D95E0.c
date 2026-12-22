// Behaviour-equivalent tier: applies material types and colors to the Kokeshi models. Every model of
// the six sources gets the plain material type and the neutral tev color, then each used table entry
// gets the lit material type, the menu's brightness color and that color as its tev color.
#include <types.h>

/**
 * @brief Material of a Kokeshi avatar model
 */
struct KokeshiMaterial {
    u8 pad_0x0[0x8];  // at 0x0
    u16 mFlags;       // at 0x8
};

/**
 * @brief Kokeshi avatar model
 */
struct KokeshiModel {
    u8 pad_0x0[0x10];          // at 0x0
    u16 mID;                   // at 0x10
    u8 pad_0x12[0x8A];         // at 0x12
    u32 mFlags9C;              // at 0x9C
    u8 pad_0xA0[0x4];          // at 0xA0
    KokeshiMaterial* mpMatA4;  // at 0xA4
    KokeshiMaterial* mpMatA8;  // at 0xA8
};

/**
 * @brief One slot of the Kokeshi model table
 */
struct KokeshiEntry {
    u8* mpModel;  // at 0x0
    int mSource;  // at 0x4
    u16 mSlot;    // at 0x8
    u8 mType;     // at 0xA
    u8 pad_0xB;   // at 0xB
    u16 mID;      // at 0xC
};

/**
 * @brief Sports menu Kokeshi avatar manager
 */
struct RPSysMenuKokeshiMgr {
    u8 pad_0x0[0x8];        // at 0x0
    KokeshiEntry mEntries[4];  // at 0x8
    u8 pad_0x48[0xB];       // at 0x48
    u8 mCount[6];           // at 0x53
    u8 mColor[4];           // at 0x59
    u8 pad_0x5D[0x3F];      // at 0x5D
    u8** mModels[6];        // at 0x9C
};

extern "C" void* spInstance__19RPSysKokeshiManager;

extern "C" void SetMaterialType__19RPSysKokeshiManagerFP10RPGrpModelQ213RPGrpModelRfl12MaterialType(
    void* pMgr, void* pModel, int type);
extern "C" void SetMatTevColorEffect__19RPSysKokeshiManagerFP10RPGrpModelUcUcUcUc(
    void* pMgr, void* pModel, u8 a, u8 b, u8 c, u8 d);
extern "C" void SetBrightnessColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor(
    void* pMgr, void* pModel, u8* pColor);

/**
 * @brief Applies the material types and colors of every model
 *
 * @param pThis Menu
 * @param entryCount Number of used entries in the model table
 */
extern "C" void fn_801D95E0(RPSysMenuKokeshiMgr* pThis, int entryCount) {
    void* pMgr = spInstance__19RPSysKokeshiManager;

    for (int source = 0; source < 6; source++) {
        for (int i = 0; i < pThis->mCount[source]; i++) {
            KokeshiModel* pModel = (KokeshiModel*)pThis->mModels[source][i];

            SetMaterialType__19RPSysKokeshiManagerFP10RPGrpModelQ213RPGrpModelRfl12MaterialType(
                pMgr, pModel->mpMatA4, 0);
            SetMatTevColorEffect__19RPSysKokeshiManagerFP10RPGrpModelUcUcUcUc(
                pMgr, pModel->mpMatA8, 0xFF, 0, 0, 0);
        }
    }

    for (int i = 0; i < entryCount; i++) {
        KokeshiModel* pModel = (KokeshiModel*)pThis->mModels
            [pThis->mEntries[i].mSource][pThis->mEntries[i].mSlot];

        SetMaterialType__19RPSysKokeshiManagerFP10RPGrpModelQ213RPGrpModelRfl12MaterialType(
            pMgr, pModel->mpMatA4, 2);
        SetBrightnessColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor(
            pMgr, pModel->mpMatA4, pThis->mColor);
        SetMatTevColorEffect__19RPSysKokeshiManagerFP10RPGrpModelUcUcUcUc(
            pMgr, pModel->mpMatA8, pThis->mColor[3], pThis->mColor[0],
            pThis->mColor[1], pThis->mColor[2]);
    }
}
