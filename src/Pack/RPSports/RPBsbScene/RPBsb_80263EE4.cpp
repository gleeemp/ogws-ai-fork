#include <types.h>

//! Number of models the table below holds
static const int MODEL_COUNT = 9;

/**
 * @brief Model registered in the table below
 */
struct Unk80263EE4Model {
    u8 pad_00[0x114];  // at 0x0
    s32 mUnk114;       // at 0x114
    u8 pad_118[0x2EC]; // at 0x118
    s32 mUnk404;       // at 0x404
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

/**
 * @brief Finds the model that carries the specified value
 */
extern "C" Unk80263EE4Model* fn_802640B0(Unk80263EE4* pObj, s32 value) {
    for (int i = 0; i < MODEL_COUNT; i++) {
        Unk80263EE4Model* pModel = pObj->mpModels[i];
        if (value == pModel->mUnk114) {
            return pModel;
        }
    }
    return NULL;
}

/**
 * @brief Finds the model that carries the specified value
 */
static inline Unk80263EE4Model* FindModel(Unk80263EE4* pObj, s32 value) {
    for (int i = 0; i < MODEL_COUNT; i++) {
        Unk80263EE4Model* pModel = pObj->mpModels[i];
        if (value == pModel->mUnk114) {
            return pModel;
        }
    }
    return NULL;
}

/**
 * @brief Stores the position of every model in its slot table into the model
 */
extern "C" void fn_80263EEC(Unk80263EE4* pObj) {
    s32 n = 0;

    for (s32 i = 2; i <= 5; i++) {
        s32 value = pObj->m70[i];
        FindModel(pObj, value)->mUnk404 = n;
        n++;
    }

    n = 0;
    for (s32 i = 6; i <= 8; i++) {
        s32 value = pObj->m94[i];
        FindModel(pObj, value)->mUnk404 = n;
        n++;
    }
}

/**
 * @brief Adjusts the object pointer of the destructor below
 */
extern "C" void fn_80263EE4(void* pObj) {
    fn_80263878((u8*)pObj - 0x2C);
}
