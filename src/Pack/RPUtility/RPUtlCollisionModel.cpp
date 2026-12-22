#include <Pack/RPUtility.h>

/**
 * @brief Three-component vector
 */
struct Unk801BB9B8_Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Plane test entry of fn_801BB9B8
 */
struct Unk801BB9B8_Entry {
    f32 unk0;  // at 0x0
    u16 unk4;  // at 0x4
    u16 unk6;  // at 0x6
    u16 unk8;  // at 0x8
    u16 unkA;  // at 0xA
    u16 unkC;  // at 0xC
    u16 unkE;  // at 0xE
};

/**
 * @brief Octree data used by fn_801BB9B8
 */
struct Unk801BB9B8_Data {
    Unk801BB9B8_Vec* unk0;  // at 0x0
    Unk801BB9B8_Vec* unk4;  // at 0x4
    Unk801BB9B8_Entry* unk8; // at 0x8
    u8 pad0C[0x4];         // at 0xC
    f32 unk10;             // at 0x10
};

/**
 * @brief Output written by fn_801BB9B8
 */
struct Unk801BB9B8_Out {
    f32 unk0;   // at 0x0
    f32 unk4;   // at 0x4
    f32 unk8;   // at 0x8
    f32 unkC;   // at 0xC
    u16 unk10;  // at 0x10
    u16 pad12;  // at 0x12
    f32 unk14;  // at 0x14
    f32 unk18;  // at 0x18
    f32 unk1C;  // at 0x1C
};

/**
 * @brief Collision element
 */
struct Unk801BB9B8 {
    Unk801BB9B8_Data* unk0; // at 0x0
    u8 pad04[0x18];        // at 0x4
    u16* unk1C;            // at 0x1C
    u32 unk20;             // at 0x20
    f32 unk24;             // at 0x24
    f32 unk28;             // at 0x28
    f32 unk2C;             // at 0x2C
    f32 unk30;             // at 0x30
    f32 unk34;             // at 0x34
};

/**
 * @brief Data copied into the collision model
 */
struct Unk801BC2B8_Data {
    u32 unk00; // at 0x00
    u32 unk04; // at 0x04
    u32 unk08; // at 0x08
    u32 unk0C; // at 0x0C
    f32 unk10; // at 0x10
    struct {
        u32 unk00; // at 0x14
        u32 unk04; // at 0x18
    } unk14;       // at 0x14
    u32 unk1C; // at 0x1C
    u32 unk20; // at 0x20
    u32 unk24; // at 0x24
    u32 unk28; // at 0x28
    u32 unk2C; // at 0x2C
    u32 unk30; // at 0x30
    u32 unk34; // at 0x34
    f32 unk38; // at 0x38
};

/**
 * @brief Collision model
 */
struct Unk801BC2B8 {
    Unk801BC2B8_Data* mpData; // at 0x0
    Unk801BC2B8_Data mData;   // at 0x4
};

/**
 * @brief Copies the data into the collision model and rebases its offsets
 *
 * @param pSelf Collision model
 * @param pData Data to copy
 */
// TODO(fork): 99.61% registers: retail keeps &mData in r5 across the copy, mine uses r6; the permuter found no better form
extern "C" void fn_801BC2B8(Unk801BC2B8* pSelf, Unk801BC2B8_Data* pData) {
    if (pData == NULL) {
        return;
    }

    if (pSelf->mpData != NULL) {
        return;
    }

    pSelf->mpData = pData;

    Unk801BC2B8_Data* pDst = &pSelf->mData;
    *pDst = *pData;
    pSelf->mpData = pDst;

    pDst->unk00 = (u32)pData + pData->unk00;
    pDst->unk04 = (u32)pData + pData->unk04;
    pDst->unk08 = (u32)pData + pData->unk08;
    pDst->unk0C = (u32)pData + pData->unk0C;
}

/**
 * @brief Tests a sphere against the planes of the current octree entry
 *
 * @param pSelf Collision element
 * @param p1 First test vector
 * @param p2 Second test vector
 * @param p3 Third test vector
 * @param pEntry Entry list
 * @param pPos Position
 * @param radius Sphere radius
 * @return Whether the sphere was accepted
 */
extern "C" int fn_801BB9B8(Unk801BB9B8* pSelf, Unk801BB9B8_Vec* p1, Unk801BB9B8_Vec* p2, Unk801BB9B8_Vec* p3,
                           Unk801BB9B8_Entry* pEntryList, Unk801BB9B8_Vec* pPos, f32 radius) {
    (void)p1;
    (void)p2;
    (void)p3;

    Unk801BB9B8_Data* pData = pSelf->unk0;
    Unk801BB9B8_Entry* pEntry = &pEntryList[*pSelf->unk1C];
    Unk801BB9B8_Vec* pPoint = &pData->unk0[pEntry->unk4];
    Unk801BB9B8_Vec* pPlane = &pData->unk4[pEntry->unk8];

    Unk801BB9B8_Vec delta;
    delta.x = pPos->x - pPoint->x;
    delta.y = pPos->y - pPoint->y;
    delta.z = pPos->z - pPoint->z;

    f32 d1 = delta.x * pPlane->x + delta.y * pPlane->y + delta.z * pPlane->z;
    if (d1 > radius) {
        return 0;
    }

    pPlane = &pData->unk4[pEntry->unkA];
    f32 d2 = delta.x * pPlane->x + delta.y * pPlane->y + delta.z * pPlane->z;
    if (d2 > radius) {
        return 0;
    }

    pPlane = &pData->unk4[pEntry->unkC];
    f32 d3 = delta.x * pPlane->x + delta.y * pPlane->y + delta.z * pPlane->z - pEntry->unk0;
    if (d3 > radius) {
        return 0;
    }

    pPlane = &pData->unk4[pEntry->unk6];
    f32 d4 = delta.x * pPlane->x + delta.y * pPlane->y + delta.z * pPlane->z;
    f32 t = radius - d4;
    if (t < 0.0f || t > pData->unk10) {
        return 0;
    }

    return 0;
}
