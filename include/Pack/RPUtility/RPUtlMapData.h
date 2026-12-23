#ifndef RP_UTILITY_MAP_DATA_H
#define RP_UTILITY_MAP_DATA_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Single entry of a map data chunk
 */
struct RPUtlMapDataEntry {
    u32 unk0;                // at 0x0
    u8 mField4;              // at 0x4
    u8 unk5[0x8 - 0x5];      // at 0x5
    nw4r::math::VEC3 mPos;   // at 0x8
    nw4r::math::VEC3 mScale; // at 0x14
    u8 unk20[0x44 - 0x20];   // at 0x20
    u32 unk44;               // at 0x44
    s16 unk48;            // at 0x48
    s16 unk4A;            // at 0x4A
    u8 unk4C[0xC];        // at 0x4C
};

/**
 * @brief Map data sub-resource referenced by an entry
 */
struct RPUtlMapDataSub {
    u8 unk0[0x18]; // at 0x0
    u32 unk18;     // at 0x18
    u8 unk1C[0x4]; // at 0x1C
};

/**
 * @brief Map data sub-resource referenced by a sub
 */
struct RPUtlMapDataSub2 {
    u8 unk0[0x14]; // at 0x0
};

/**
 * @brief Map data resource
 */
class RPUtlMapData {
public:
    //! Header of a map data chunk
    struct Chunk {
        u8 unk0[0x8];                 // at 0x0
        u16 unk8;                     // at 0x8
        u8 unkA[0x6];                 // at 0xA
        u16 mNumEntries;              // at 0x10
        u16 unk12;                    // at 0x12
        u16 unk14;                    // at 0x14
        u8 unk16[0x2A];               // at 0x16
        RPUtlMapDataEntry* mpEntries; // at 0x40
        RPUtlMapDataSub* mpSubs;      // at 0x44
        RPUtlMapDataSub2* mpSubs2;    // at 0x48
    };

public:
    RPUtlMapDataEntry* find(u32 idx);
    u16 count();

    Chunk* mpChunk; // at 0x0
    u16 mField4;    // at 0x4
};

//! @}

#endif
