// Behaviour-equivalent tier: looks the entry's key up in the key-frame table and returns the index of the first
// key-frame entry whose comparison matches, or 4 when none does.
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

// Declarations of functions defined in other units
extern "C" void fn_80206A30(void* pObj, int freeFlag);
extern "C" void fn_80206AE8(Unk80206A70* pObj);
extern "C" void fn_80206CA8(Unk80206A70* pOut, void* pSrc, s32 index);
extern "C" s32 fn_80206670(Unk80206A70* pA, Unk80206A70* pB, Unk80206A70* pOut);

// Extern Data
struct Unk80206CA8Src {
    s32 field_0x0;          // at 0x0
    s32 field_0x4;          // at 0x4
    Unk80206A70 entries[5]; // at 0x8
};

extern "C" Unk80206CA8Src lbl_804A54FC[15];

/**
 * @brief Looks up this entry in the key-frame table and builds its key
 *
 * @param pObj Entry with the key to look up
 * @return Index of the matching key-frame entry, or 4 when none matched
 */
extern "C" s32 fn_80206E1C(Unk80206A70* pObj) {
    s32 key0 = pObj->mKey.mUnk0;
    s32 key8 = pObj->mKey.mUnk8;
    s32 result = 4;

    Unk80206A70 local;
    fn_80206AE8(&local);

    for (s32 i = 0; i < 15; i++) {
        Unk80206CA8Src* pSrc = &lbl_804A54FC[i];
        if (pSrc->field_0x0 == key0 && pSrc->field_0x4 == key8) {
            for (s32 j = 1; j <= 4; j++) {
                Unk80206A70 entry;
                fn_80206CA8(&entry, pSrc, j);
                s32 found = fn_80206670(pObj, &entry, &local);
                fn_80206A30(&entry, -1);
                if (found != 0) {
                    result = j - 1;
                    break;
                }
            }
        }
    }

    fn_80206A30(&local, -1);
    return result;
}
