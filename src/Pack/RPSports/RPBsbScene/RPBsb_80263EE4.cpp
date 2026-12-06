#include <types.h>

//! Number of models the table below holds
static const int MODEL_COUNT = 9;

//! Number of values the first set below holds
static const int VALUE_COUNT_A = 4;

//! Number of values the second set below holds
static const int VALUE_COUNT_B = 3;

/**
 * @brief Model registered in the table below
 */
struct Unk80263EE4Model {
    u8 pad_00[0x114]; // at 0x0
    s32 mUnk114;      // at 0x114
    u8 pad_118[0x2EC]; // at 0x118
    s32 mUnk404;      // at 0x404
};

/**
 * @brief Object holding the models looked up by the values below
 */
struct Unk80263EE4 {
    u8 pad_00[0x20];                      // at 0x0
    Unk80263EE4Model* mpModels[MODEL_COUNT]; // at 0x20
    u8 pad_44[0x34];                      // at 0x44
    s32 mValuesA[VALUE_COUNT_A];          // at 0x78
    u8 pad_88[0x24];                      // at 0x88
    s32 mValuesB[VALUE_COUNT_B];          // at 0xAC
};

// Extern Functions
extern "C" void fn_80263878(void* pObj);

/**
 * @brief Adjusts the object pointer of the destructor below
 */
extern "C" void fn_80263EE4(void* pObj) {
    fn_80263878((u8*)pObj - 0x2C);
}

/**
 * @brief Stores the index of every value into the model that carries it
 */
extern "C" void fn_80263EEC(Unk80263EE4* pObj) {
    for (s32 i = 0; i < VALUE_COUNT_A; i++) {
        Unk80263EE4Model* pModel = NULL;

        for (s32 j = 0; j < MODEL_COUNT; j++) {
            if (pObj->mpModels[j]->mUnk114 == pObj->mValuesA[i]) {
                pModel = pObj->mpModels[j];
                break;
            }
        }

        pModel->mUnk404 = i;
    }

    for (s32 i = 0; i < VALUE_COUNT_B; i++) {
        Unk80263EE4Model* pModel = NULL;

        for (s32 j = 0; j < MODEL_COUNT; j++) {
            if (pObj->mpModels[j]->mUnk114 == pObj->mValuesB[i]) {
                pModel = pObj->mpModels[j];
                break;
            }
        }

        pModel->mUnk404 = i;
    }
}

// TODO(fork): 94.35% registers: retail re-bases the object pointer at +0x8 for the last seven checks
// (lwz 0x20..0x38(r3) after `addi r3, r3, 8`); no plain spelling of the chain makes MWCC do that.
/**
 * @brief Finds the model that carries the specified value
 * @note Written out because MWCC does not unroll the nine-step search itself.
 */
extern "C" Unk80263EE4Model* fn_802640B0(Unk80263EE4* pObj, s32 value) {
    if (value == pObj->mpModels[0]->mUnk114) {
        return pObj->mpModels[0];
    }
    if (value == pObj->mpModels[1]->mUnk114) {
        return pObj->mpModels[1];
    }
    if (value == pObj->mpModels[2]->mUnk114) {
        return pObj->mpModels[2];
    }
    if (value == pObj->mpModels[3]->mUnk114) {
        return pObj->mpModels[3];
    }
    if (value == pObj->mpModels[4]->mUnk114) {
        return pObj->mpModels[4];
    }
    if (value == pObj->mpModels[5]->mUnk114) {
        return pObj->mpModels[5];
    }
    if (value == pObj->mpModels[6]->mUnk114) {
        return pObj->mpModels[6];
    }
    if (value == pObj->mpModels[7]->mUnk114) {
        return pObj->mpModels[7];
    }
    if (value == pObj->mpModels[8]->mUnk114) {
        return pObj->mpModels[8];
    }

    return NULL;
}
