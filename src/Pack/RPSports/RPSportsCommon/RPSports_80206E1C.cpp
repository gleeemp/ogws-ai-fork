#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

// Declarations of functions defined in other units
extern "C" void fn_80206A30(void* pObj, int freeFlag);
extern "C" void fn_80206AE8(Unk80206A70* pObj);
extern "C" void fn_80206CA8(Unk80206A70* pOut, void* pSrc, s32 index);
extern "C" s32 fn_80206670(Unk80206A70* pA, Unk80206A70* pB,
                           Unk80206A70* pOut);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);

// Extern Data
/**
 * @brief Key-frame table read by fn_80206CA8, 15 entries of 0xBC bytes
 *
 * TODO(fork): placeholder name; RPSportsLytReplay.cpp declares the same
 * object locally as Unk80206CA8Src with one entry, the size fn_802086DC
 * destroys here is five. It belongs in one header.
 */
struct Unk80206CA8Src {
    s32 field_0x0;          // at 0x0
    s32 field_0x4;          // at 0x4
    Unk80206A70 entries[5]; // at 0x8
};

extern "C" Unk80206CA8Src lbl_804A54FC[15];

/**
 * @brief Destroys the array at offset 0x8 and optionally frees the object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802086DC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __destroy_arr(static_cast<u8*>(pObj) + 0x8, (void*)fn_80206A30, 0x24, 5);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

// TODO(fork): 96.15% scheduling: the result init is scheduled before the first
// key load where retail keeps it between the two.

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

    s32 i = 0;
    Unk80206CA8Src* pSrc = lbl_804A54FC;
    for (; i < 15; i++, pSrc++) {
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
