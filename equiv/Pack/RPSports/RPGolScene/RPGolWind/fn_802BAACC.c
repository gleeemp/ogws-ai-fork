// Behaviour-equivalent tier: walks the six-entry order table, deactivates the first
// active entry whose object reports ready and whose count is positive, and otherwise
// reports whether the requested (or current) entry is inactive.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" {

struct Order6 {
    s32 values[6];
};

extern Order6 lbl_8038F008;

/**
 * @brief Deactivates the first ready entry, or reports an inactive entry
 *
 * @param pThis Wind entry table, 12-byte entries
 * @param index Entry to test, or -1 for the current entry
 * @return Whether the tested entry is inactive
 */
bool fn_802BAACC(u8* pThis, s32 index) {
    Order6 order = lbl_8038F008;

    for (u32 i = 0; i < 6; i++) {
        u8* entry = pThis + order.values[i] * 0xC;
        if (entry[0xD] != 0) {
            RPGolWindEntryObj* obj = *(RPGolWindEntryObj**)(entry + 8);
            if (obj->V8() != 0 && *(s32*)(entry + 0x10) > 0) {
                entry[0xC] = 0;
                obj->V7(0);
                entry[0xD] = 0;
                return true;
            }
        }
    }

    if (index != -1) {
        return *(u8*)(pThis + index * 0xC + 0xD) == 0;
    }
    return *(u8*)(pThis + *(s32*)(pThis + 0xC0) * 0xC + 0xD) == 0;
}

}
