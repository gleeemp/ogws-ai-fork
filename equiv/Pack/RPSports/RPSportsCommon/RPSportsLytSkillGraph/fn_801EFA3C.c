// Behaviour-equivalent tier: assigns display delays to the skill entries that
// match each index.
#include <types.h>

/**
 * @brief Entry of the skill graph menu list
 */
struct RPSportsSkillEntry {
    u8 mPad00[0x2C];        // at 0x0
    void* mObj;             // at 0x2C
    s32 field_0x30;         // at 0x30
    u8 mPad34[0x200];       // at 0x34
    s32 field_0x234;        // at 0x234
    s32 field_0x238;        // at 0x238
    s32 field_0x23C;        // at 0x23C
};

/**
 * @brief Skill graph layout object
 */
struct RPSportsLytSkillGraph {
    u8 mPad00[0x18];                // at 0x0
    s32 field_0x18;                 // at 0x18
    u8 mPad1C[0x68];                // at 0x1C
    s32 field_0x84;                 // at 0x84
    RPSportsSkillEntry* mEntries[4]; // at 0x88
    s32 field_0x98;                 // at 0x98
    s32 field_0x9C;                 // at 0x9C
    s32 field_0xA0;                 // at 0xA0
};

extern "C" void* lbl_804BF740;
extern "C" void* fn_801F9390(void* pArg0, void* pArg1);
extern "C" f32 fn_801F8360(void* pArg0, s32 arg1);
extern "C" void fn_801EF228(RPSportsLytSkillGraph* pScene);

/**
 * @brief Assigns display delays to the entries matching each index
 *
 * @param pThis Skill graph layout object
 */
extern "C" void fn_801EFA3C(RPSportsLytSkillGraph* pThis) {
    pThis->field_0x18 = 0;
    pThis->field_0x84 |= 1;
    pThis->field_0xA0 = 0x3C;

    fn_801EF228(pThis);

    s32 delay = 0x3C;
    s32 i = 0;
    do {
        s32 j = 0;
        do {
            RPSportsSkillEntry* pEntry = pThis->mEntries[j];
            if (i == pEntry->field_0x234) {
                fn_801F9390(lbl_804BF740, pEntry->mObj);
                s32 current = (s32)fn_801F8360(
                    fn_801F9390(lbl_804BF740, pEntry->mObj), 0);
                s32 diff = (s32)fn_801F8360(
                               fn_801F9390(lbl_804BF740, pEntry->mObj), 0) -
                           pEntry->field_0x30;
                bool updated;

                if ((current >= 1000) != (diff >= 1000)) {
                    pEntry->field_0x238 = delay;
                    if (current >= 1000) {
                        pEntry->field_0x23C = 1;
                    }
                    updated = true;
                } else {
                    pEntry->field_0x238 = 0;
                    updated = false;
                }

                if (updated) {
                    delay += 0x3C;
                }
            }
        } while (++j < pThis->field_0x98);
    } while (++i < pThis->field_0x98);
}
