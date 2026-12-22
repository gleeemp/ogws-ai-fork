#include <Pack/types_pack.h>

extern "C" void fn_802DFEDC(s32 arg0, void* pObj);

/**
 * @brief Entry of the array at 0x20 of the object walked by fn_802F9354
 *
 * fabricated: the class has no symbol; only the fields this function reads are named.
 */
struct Unk802F9404Entry {
    u8 pad00[0x2C]; // at 0x00
    s32 unk2C;      // at 0x2C
    s32 unk30;      // at 0x30
    u8 pad34[0x54]; // at 0x34
    void* unk88;    // at 0x88
};

/**
 * @brief Object whose four entries at 0x20 are walked by fn_802F9354
 *
 * fabricated: the class has no symbol; only the fields this function reads are named.
 */
struct Unk802F9404 {
    u8 pad00[0x20];              // at 0x00
    Unk802F9404Entry* unk20[4];  // at 0x20
};

/**
 * @brief Calls fn_802DFEDC with each entry whose state at 0x2C is neither 0 nor 1, and whose
 *        state is 3 or 4, or whose 0x30 field is 4
 */
extern "C" void fn_802F9354(Unk802F9404* pObj, s32 arg1) {
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        if (pEntry->unk2C != 0 && pEntry->unk2C != 1) {
            if (pEntry->unk2C == 4 || pEntry->unk30 == 4 || pEntry->unk2C == 3) {
                fn_802DFEDC(arg1, pEntry->unk88);
            }
        }
    }
}
