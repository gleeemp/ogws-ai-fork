// Behaviour-equivalent tier: the title background's threshold test, as the unit's own C writes it.
#include <types.h>

// Data defined in other units
extern "C" f32 lbl_804C2258;

/**
 * @brief Inner layout object: only the table pointer is read
 */
struct Unk80209A58_Inner;

typedef f32 (*Unk80209A58_Fn)(Unk80209A58_Inner*, s32, s32);

struct Unk80209A58_Table {
    u8 pad_00[0x58];    // at 0x0
    Unk80209A58_Fn pFn; // at 0x58
};

struct Unk80209A58_Inner {
    u8 pad_00[0x68];           // at 0x0
    Unk80209A58_Table* pTable; // at 0x68
};

/**
 * @brief Middle object holding the inner layout object
 */
struct Unk80209A58_Mid {
    u8 pad_00[0x2C];           // at 0x0
    Unk80209A58_Inner* pInner; // at 0x2C
};

/**
 * @brief Object tested by fn_80209A58
 */
struct Unk80209A58_Outer {
    u8 pad_00[0x4];         // at 0x0
    Unk80209A58_Mid* pMid;  // at 0x4
    u8 pad_08[0x3C];        // at 0x8
    u32 field_0x44;         // at 0x44
};

/**
 * @brief Tests the callback result against a threshold
 *
 * @param pObj Object to test
 * @return true when the flag is set, else whether the callback's result
 * reaches the threshold
 */
extern "C" bool fn_80209A58(Unk80209A58_Outer* pObj) {
    if (pObj->field_0x44 != 0) {
        return true;
    }

    Unk80209A58_Inner* pInner = pObj->pMid->pInner;
    return pInner->pTable->pFn(pInner, 0, 0) >= lbl_804C2258;
}
