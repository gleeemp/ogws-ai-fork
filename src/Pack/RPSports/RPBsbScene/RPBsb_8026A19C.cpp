#include <Pack/RPSports/RPBsbScene.h>
extern "C" s32 fn_8026B250(s32, int, int);             /* static */

extern "C" void fn_8026B790(u8 *arg0, s32 arg1) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;

    (*(f32 *)((u8*)(arg0) + (0))) = 0.0f;
    (*(s32 *)((u8*)(arg0) + (4))) = 0;
    (*(s32 *)((u8*)(arg0) + (8))) = 1;
    (*(s8 *)((u8*)(arg0) + (0xC))) = 0;
    (*(s8 *)((u8*)(arg0) + (0xD))) = 0;
    (*(s8 *)((u8*)(arg0) + (0xE))) = 0;
    (*(f32 *)((u8*)(arg0) + (0x10))) = 0.0f;
    temp_r3 = fn_8026B250(arg1, 0, 3);
    switch (temp_r3) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        (*(s32 *)((u8*)(arg0) + (8))) = 2;
        break;
    case 1:                                         /* switch 1 */
        (*(s32 *)((u8*)(arg0) + (8))) = 1;
        break;
    case 2:                                         /* switch 1 */
        (*(s32 *)((u8*)(arg0) + (8))) = 0;
        break;
    }
    temp_r3_2 = fn_8026B250(arg1, 3, 3);
    switch (temp_r3_2) {                            /* switch 2; irregular */
    case 3:                                         /* switch 2 */
        (*(f32 *)((u8*)(arg0) + (0))) = 0.0f;
        break;
    case 4:                                         /* switch 2 */
        (*(f32 *)((u8*)(arg0) + (0))) = 0.5f;
        break;
    case 5:                                         /* switch 2 */
        (*(f32 *)((u8*)(arg0) + (0))) = 1.0f;
        break;
    }
    temp_r3_3 = fn_8026B250(arg1, 6, 4);
    switch (temp_r3_3) {                            /* switch 3; irregular */
    case 6:                                         /* switch 3 */
        (*(s32 *)((u8*)(arg0) + (4))) = 0;
        return;
    case 7:                                         /* switch 3 */
        (*(s32 *)((u8*)(arg0) + (4))) = 1;
        return;
    case 8:                                         /* switch 3 */
        (*(s32 *)((u8*)(arg0) + (4))) = 2;
        return;
    case 9:                                         /* switch 3 */
        (*(s32 *)((u8*)(arg0) + (4))) = 3;
        return;
    }
}
extern "C" s32 fn_8026C4D4(void) {
    return 1;
}