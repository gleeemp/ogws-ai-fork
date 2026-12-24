#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801D1408.h>

/**
 * @brief 2D vector
 */
struct Vec2f {
    f32 x; // at 0x0
    f32 y; // at 0x4
};

/**
 * @brief Entry used by the interpolation object
 */
struct Unk801D14ACEntry {
    u8 active;     // at 0x0
    u8 pad_01[3];  // at 0x1
    s32 field_04;  // at 0x4
    Vec2f pos;     // at 0x8
};

/**
 * @brief Interpolation object
 */
struct Unk801D14AC {
    s32 count;                  // at 0x0
    s32 field_04;               // at 0x4
    s32 field_08;               // at 0x8
    Unk801D14ACEntry* entries[2]; // at 0xC
};

/**
 * @brief Interpolates the 2D position of the current entry
 *
 * @param pObj Unknown object
 * @return Interpolated position
 */
extern "C" Vec2f fn_801D14AC(Unk801D14AC* pObj) {
    Vec2f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;

    if (pObj->count <= 1) {
        return pObj->entries[0]->pos;
    }

    s32 i = 1;
    for (; i < pObj->count; i++) {
        Unk801D14ACEntry* pEntry = pObj->entries[i];
        if (pEntry == NULL) {
            return pos;
        }
        if (pEntry->field_04 > pObj->field_08) {
            break;
        }
    }

    s32 prevIndex = i - 1;
    Unk801D14ACEntry* pPrev = pObj->entries[prevIndex];
    Unk801D14ACEntry* pCur = pObj->entries[i];

    Vec2f prevPos = pPrev->pos;
    Vec2f curPos = pCur->pos;
    f32 range = (f32)(pCur->field_04 - pPrev->field_04);
    f32 t = (f32)(pObj->field_08 - pPrev->field_04);

    pos.x = prevPos.x + t * (curPos.x - prevPos.x) / range;
    pos.y = prevPos.y + t * (curPos.y - prevPos.y) / range;

    return pos;
}

/**
 * @brief Registers an entry in the object list
 *
 * @param pObj Unknown object
 * @param value Value stored in the entry
 * @param pPos Position stored in the entry
 */
extern "C" void fn_801D1428(Unk801D1428* pObj, s32 value, const f32* pPos) {
    s32 i;

    for (i = 0; i < pObj->field_1A4; i++) {
        if (!pObj->mpEntries[i]->active) {
            break;
        }
    }

    pObj->mpEntries[i]->active = true;
    pObj->mpEntries[i]->field_04 = value;

    Unk801D1428Entry* pEntry = pObj->mpEntries[i];
    pEntry->x = pPos[0];
    pEntry->y = pPos[1];

    pObj->field_000++;
    if (value > pObj->field_004) {
        pObj->field_004 = value;
    }
}

/**
 * @brief Sets the state field to 1
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D141C(Unk801D1408* pObj) {
    pObj->field_19C = 1;
}

/**
 * @brief Tests whether the state field is 1
 *
 * @param pObj Unknown object
 */
extern "C" bool fn_801D1408(Unk801D1408* pObj) {
    return pObj->field_19C == 1;
}
