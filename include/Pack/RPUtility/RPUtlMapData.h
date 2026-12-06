#ifndef RP_UTILITY_MAP_DATA_H
#define RP_UTILITY_MAP_DATA_H
#include <Pack/types_pack.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Single entry of a map data chunk
 */
struct RPUtlMapDataEntry {
    u8 unk0;              // at 0x0
    u8 unk1[3];           // at 0x1
    u8 mField4;           // at 0x4
    u8 unk5[0x53];        // at 0x5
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
        u8 unk12[0x2E];               // at 0x12
        RPUtlMapDataEntry* mpEntries; // at 0x40
    };

public:
    RPUtlMapDataEntry* find(u32 idx);
    u16 count();

private:
    Chunk* mpChunk; // at 0x0
    u16 mField4;    // at 0x4
};

//! @}

#endif
