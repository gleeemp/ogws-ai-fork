#include <Pack/types_pack.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>

/**
 * @brief Game state object at lbl_804BF708, as seen by this function
 *
 * fabricated: the struct is unnamed in the binary; the unit gives it the
 * same name and the same offsets.
 */
struct GolSys {
    u8 pad_00[0x8];
    s32 field_08;  // at 0x8
    s32 field_0C;  // at 0xC
    s32 field_10;  // at 0x10
    u8 pad_14[0xAC - 0x14];
    s32 field_AC;  // at 0xAC
};

extern "C" {
void fn_8029CEA8(RPGolConfig* pObj);
u32 fn_801E7480(void* pObj, s32 row, s32 col);
extern GolSys* lbl_804BF708;
extern u8 lbl_804BF8C0;
extern void* spActiveController__19RPSysCoreController;
}

/**
 * @brief Bit 8 of the active controller's word at 0x14, as a flag byte
 */
static inline u8 ActiveControllerBit() {
    u32 buttons = *(u32*)((u8*)spActiveController__19RPSysCoreController + 0x14);
    return (u8)((buttons >> 8) & 1);
}

/**
 * @brief Refreshes the golf configuration from the game state: the mode
 *        step (field_98 and field_94) and, when the state is idle, the
 *        clear-and-reset path; otherwise the 9x4 table is filled from the
 *        state's accessor
 */
extern "C" void fn_8029D4BC(RPGolConfig* pObj) {
    GolSys* pSys = lbl_804BF708;
    pObj->field_98 = pSys->field_10 - 4;

    switch (pSys->field_AC) {
    case 0:
        if (pSys->field_10 == 0) {
            lbl_804BF8C0 = ActiveControllerBit();
            pObj->field_98 = 0;
        }
        pObj->field_94 = 9;
        break;
    case 1:
        if (pSys->field_10 == 0) {
            lbl_804BF8C0 = ActiveControllerBit();
            pObj->field_98 = 0;
        }
        pObj->field_94 = 10;
        break;
    case 2:
        if (pSys->field_10 == 0) {
            lbl_804BF8C0 = ActiveControllerBit();
            pObj->field_98 = 3;
        }
        pObj->field_94 = 11;
        break;
    case 3:
        if (pSys->field_10 == 0) {
            lbl_804BF8C0 = ActiveControllerBit();
            pObj->field_98 = 6;
        }
        pObj->field_94 = 12;
        break;
    default:
        lbl_804BF8C0 = 0;
        break;
    }

    if (pSys->field_10 == 0) {
        for (s32 row = 0; row < 9; row++) {
            for (s32 col = 0; col < 4; col++) {
                pObj->field_04[row][col] = 0;
            }
        }
        fn_8029CEA8(pObj);
    } else {
        for (s32 row = 0; row < 9; row++) {
            for (s32 col = 0; col < 4; col++) {
                pObj->field_04[row][col] = fn_801E7480(pSys, row, col);
            }
        }
    }
}
