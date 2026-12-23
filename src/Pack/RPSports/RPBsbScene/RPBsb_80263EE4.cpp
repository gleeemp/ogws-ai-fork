#include <types.h>

//! Number of models the table below holds
static const int MODEL_COUNT = 9;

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
    u8 pad_00[0x20];                         // at 0x0
    Unk80263EE4Model* mpModels[MODEL_COUNT]; // at 0x20
    u8 pad_44[0x2C];                         // at 0x44
    s32 m70[MODEL_COUNT];                    // at 0x70, model slots 2..5
    s32 m94[MODEL_COUNT];                    // at 0x94, model slots 6..8
};

// Extern Functions
extern "C" void fn_80263878(void* pObj);

// TODO(fork): 94.35% registers: retail re-bases the object pointer at +0x8 for the last seven checks
// (lwz 0x20..0x38(r3) after `addi r3, r3, 8`); no plain spelling of the chain makes MWCC do that.
/**
 * @brief Finds the model that carries the specified value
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

/**
 * @brief Finds the model that carries the specified value
 */
static inline Unk80263EE4Model* FindModel(s32 value, Unk80263EE4* pObj) {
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

// TODO(fork): 94.94% registers: the nine-way search keeps its base in pObj and the
// value in r4 against retail's pObj+0x8 base and r8 value; no plain spelling makes
// MWCC peel the chain that way.
/**
 * @brief Stores the position of every model in its slot table into the model
 */
extern "C" void fn_80263EEC(Unk80263EE4* pObj) {
    s32 n = 0;

    for (s32 i = 2; i <= 5; i++) {
        FindModel(pObj->m70[i], pObj)->mUnk404 = n;
        n++;
    }

    n = 0;
    for (s32 i = 6; i <= 8; i++) {
        FindModel(pObj->m94[i], pObj)->mUnk404 = n;
        n++;
    }
}

/**
 * @brief Adjusts the object pointer of the destructor below
 */
extern "C" void fn_80263EE4(void* pObj) {
    fn_80263878((u8*)pObj - 0x2C);
}
