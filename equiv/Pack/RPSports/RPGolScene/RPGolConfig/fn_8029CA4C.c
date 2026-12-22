#include <Pack/types_pack.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>

/**
 * @brief Entry of the golf configuration table, as seen by this function
 *
 * fabricated: the table's element type is unnamed in the binary; the unit
 * gives it the same name and the same offsets.
 */
struct GolCfgEntry {
    char* name;   // at 0x0
    s32 field_04; // at 0x4
    s32 field_08; // at 0x8
    f32 field_0C; // at 0xC
    f32 field_10; // at 0x10
    f32 field_14; // at 0x14
    f32 field_18; // at 0x18
    f32 field_1C; // at 0x1C
    f32 field_20; // at 0x20
};

extern "C" {
void* fn_80292294(void* pArg);
extern GolCfgEntry lbl_803C7AA0[];
extern RPGolConfig* lbl_804BF8C4;
extern void* lbl_804BF868;
}

extern "C" void fn_8029CA4C(void) {
    GolCfgEntry* pEntry = &lbl_803C7AA0[lbl_804BF8C4->field_98];
    if (pEntry->field_18 == 0.0f && pEntry->field_1C == 0.0f && pEntry->field_20 == 0.0f) {
        fn_80292294(lbl_804BF868);
    }
}
