#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

namespace Bowling {

// Declarations of functions defined in other units
extern "C" void fn_80335CE4(BvhEntryHeader* pEntry, void* pArg);
extern "C" s32 fn_8033554C(void* pData, void* pBuffer, s32 count);
extern "C" s32 fn_803358B4(void* pData, void* pBuffer, s32 count);

/**
 * @brief One 0x24-byte source record of the lane data
 */
struct LaneRecord {
    f32 field_0x00;  // offset 0x0
    f32 field_0x04;  // offset 0x4
    f32 field_0x08;  // offset 0x8
    f32 field_0x0C;  // offset 0xC
    f32 field_0x10;  // offset 0x10
    f32 field_0x14;  // offset 0x14
    f32 field_0x18;  // offset 0x18
    u16 field_0x1C;  // offset 0x1C
    u8 pad_1E[0x6];  // offset 0x1E
};

/**
 * @brief One 0x20-byte packed record of the lane data
 */
struct LaneRecordPacked {
    f32 field_0x00;  // offset 0x0
    f32 field_0x04;  // offset 0x4
    f32 field_0x08;  // offset 0x8
    f32 field_0x0C;  // offset 0xC
    u32 field_0x10;  // offset 0x10
    f32 field_0x14;  // offset 0x14
    f32 field_0x18;  // offset 0x18
    f32 field_0x1C;  // offset 0x1C
};

/**
 * @brief Object the lane records are read from
 */
struct Unk80329480 {
    u8 pad_00[0x1C];
    void* pData;  // offset 0x1C
};


/**
 * @brief Creates the two BVH entries of the lane data
 *
 * @param pBvhData Lane BVH data
 * @param pArg1 Build argument for the first entry
 * @param pArg2 Build argument for the second entry
 */
void fn_803295D0(LaneBvhData* pBvhData, void* pArg1, void* pArg2) {
    pBvhData->pObj1 = new BvhEntryHeader;
    fn_80335CE4(pBvhData->pObj1, pArg1);

    pBvhData->pObj2 = new BvhEntryHeader;
    fn_80335CE4(pBvhData->pObj2, pArg2);
}

/**
 * @brief Packs the lane records into the output buffer
 *
 * @param pObj Unknown object
 * @param pOut Output records
 * @param count Maximum number of records to pack
 * @return Number of records packed
 */
extern "C" s32 fn_80329480(Unk80329480* pObj, LaneRecordPacked* pOut,
                           s32 count) {
    LaneRecord buffer[0x40];

    s32 n = fn_8033554C(pObj->pData, buffer, 0x40);

    if (n > count) {
        n = count;
    }

    for (s32 i = 0; i < n; i++) {
        pOut[i].field_0x10 = buffer[i].field_0x1C;
        pOut[i].field_0x00 = buffer[i].field_0x0C;
        pOut[i].field_0x04 = buffer[i].field_0x10;
        pOut[i].field_0x08 = buffer[i].field_0x14;
        pOut[i].field_0x0C = buffer[i].field_0x18;
        pOut[i].field_0x14 = buffer[i].field_0x00;
        pOut[i].field_0x18 = buffer[i].field_0x04;
        pOut[i].field_0x1C = buffer[i].field_0x08;
    }

    return n;
}

/**
 * @brief Object the lane records are read from
 */
struct Unk80329354 {
    u8 pad_00[0x14];
    f32 field_0x14;  // offset 0x14
    void* pData;     // offset 0x18
};

/**
 * @brief Object that provides the time of the records
 */
struct Unk80329354Time {
    u8 pad_00[0x4];
    f32 field_0x04;  // offset 0x4
};

/**
 * @brief One 0x20-byte output record of the lane records
 */
struct LaneRecordOut {
    f32 field_0x00;  // offset 0x0
    f32 field_0x04;  // offset 0x4
    f32 field_0x08;  // offset 0x8
    f32 field_0x0C;  // offset 0xC
    u32 field_0x10;  // offset 0x10
    f32 field_0x14;  // offset 0x14
    f32 field_0x18;  // offset 0x18
    f32 field_0x1C;  // offset 0x1C
};

/**
 * @brief Packs the lane records that are still active into the output buffer
 *
 * @param pObj Unknown object
 * @param pOut Output records
 * @param max Maximum number of records to pack
 * @param pTime Object that provides the time of the records
 * @param flag Whether records of type 3 are kept
 * @param delta Time delta added to the record time
 * @param mode Which record source is read
 * @return Number of records packed
 */
extern "C" s32 fn_80329354(Unk80329354* pObj, LaneRecordOut* pOut, s32 max,
                           Unk80329354Time* pTime, s32 flag, f32 delta,
                           s32 mode) {
    LaneRecord buffer[0x40];

    s32 n = mode ? fn_803358B4(pObj->pData, buffer, 0x40)
                 : fn_8033554C(pObj->pData, buffer, 0x40);

    if (n > max) {
        n = max;
    }

    s32 skipped = 0;

    for (s32 i = 0; i < n; i++) {
        s32 type = buffer[i].field_0x1C;

        pOut->field_0x10 = type;

        if (type == 3) {
            if (pTime->field_0x04 + delta < pObj->field_0x14 || flag == 0) {
                skipped++;
                continue;
            }
        }

        if (type == 6) {
            skipped++;
            continue;
        }

        pOut->field_0x00 = buffer[i].field_0x0C;
        pOut->field_0x04 = buffer[i].field_0x10;
        pOut->field_0x08 = buffer[i].field_0x14;
        pOut->field_0x0C = buffer[i].field_0x18;
        pOut->field_0x14 = buffer[i].field_0x00;
        pOut->field_0x18 = buffer[i].field_0x04;
        pOut->field_0x1C = buffer[i].field_0x08;
        pOut++;
    }

    return n - skipped;
}

/**
 * @brief Unused
 */
extern "C" void fn_80329350() {}

} // namespace Bowling
