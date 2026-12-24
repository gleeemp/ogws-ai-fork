#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801D1408.h>

/**
 * @brief Entry of the object list at 0xC (integer variant)
 */
struct Unk801D16D4Entry {
    u8 active;     // at 0x0
    u8 pad_01[3];  // at 0x1
    u32 field_04;  // at 0x4
    u32 field_08;  // at 0x8
};

/**
 * @brief Entry used by the value interpolation object
 */
struct Unk801D174CEntry {
    u8 active;     // at 0x0
    u8 pad_01[3];  // at 0x1
    s32 field_04;  // at 0x4
    s32 field_08;  // at 0x8
};

/**
 * @brief Value interpolation object
 */
struct Unk801D174C {
    s32 count;                     // at 0x0
    s32 field_04;                  // at 0x4
    s32 field_08;                  // at 0x8
    Unk801D174CEntry* entries[2];  // at 0xC
};

/**
 * @brief Interpolates the value of the current entry
 *
 * @param pObj Unknown object
 * @return Interpolated value
 */
extern "C" s32 fn_801D174C(Unk801D174C* pObj) {
    if (pObj->count == 0) {
        return 0xFF;
    }
    if (pObj->count == 1) {
        return pObj->entries[0]->field_08;
    }

    s32 i = 1;
    for (; i < pObj->count; i++) {
        Unk801D174CEntry* pEntry = pObj->entries[i];
        if (pEntry == NULL) {
            return 0;
        }
        if (pEntry->field_04 > pObj->field_08) {
            break;
        }
    }

    s32 prevIndex = i - 1;
    Unk801D174CEntry* pPrev = pObj->entries[prevIndex];
    Unk801D174CEntry* pCur = pObj->entries[i];

    f32 prevValue = (f32)pPrev->field_08;
    f32 curValue = (f32)pCur->field_08;
    f32 range = (f32)(pCur->field_04 - pPrev->field_04);
    f32 t = (f32)(pObj->field_08 - pPrev->field_04);

    return (s32)(prevValue + t * (curValue - prevValue) / range);
}

/**
 * @brief Registers an entry with an integer value in the object list
 *
 * @param pObj Unknown object
 * @param arg1 Value stored at 0x4
 * @param arg2 Value stored at 0x8
 */
extern "C" void fn_801D16D4(Unk801D1428* pObj, s32 arg1, s32 arg2) {
    s32 i;

    for (i = 0; i < pObj->field_1A4; i++) {
        if (!((Unk801D16D4Entry*)pObj->mpEntries[i])->active) {
            break;
        }
    }

    ((Unk801D16D4Entry*)pObj->mpEntries[i])->active = true;
    ((Unk801D16D4Entry*)pObj->mpEntries[i])->field_04 = arg1;
    ((Unk801D16D4Entry*)pObj->mpEntries[i])->field_08 = arg2;

    pObj->field_000++;
    if (arg1 > pObj->field_004) {
        pObj->field_004 = arg1;
    }
}

/**
 * @brief Sets the state field to 1
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D16C8(Unk801D1408* pObj) {
    pObj->field_19C = 1;
}

/**
 * @brief Constructs the object with 0x10-byte entries
 *
 * @param pObj Unknown object
 * @param count Number of entries
 */
extern "C" Unk801D1428* fn_801D1648(Unk801D1428* pObj, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        pObj->mpEntries[i] = (Unk801D1428Entry*)::operator new(0x10);
        pObj->mpEntries[i]->active = 0;
    }

    pObj->field_1A4 = count;
    pObj->field_000 = 0;
    pObj->field_008 = 0;
    pObj->field_004 = 0;
    pObj->field_19C = 0;
    pObj->field_1A0 = 1;
    return pObj;
}

/**
 * @brief Advances the entry index
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D15E8(Unk801D1408* pObj) {
    if (pObj->field_19C == 0 || pObj->field_000 == 0) {
        return;
    }
    if (pObj->field_008 >= pObj->field_004 - 1) {
        if (pObj->field_1A0 == 0) {
            pObj->field_008 = 0;
        } else if (pObj->field_1A0 == 1) {
            return;
        }
    }

    pObj->field_008++;
}
