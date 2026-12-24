#ifndef RP_SPORTS_BOX_SOUND_H
#define RP_SPORTS_BOX_SOUND_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_box
//! @{

struct Unk802EE1DCEntry {
    // total size: 0x34
    void* mpUnk0;              // at 0x0
    void* mpActors[2];         // at 0x4
    void* mpUnkC;              // at 0xC
    nw4r::math::VEC3 mVec10;   // at 0x10
    nw4r::math::VEC3 mVecs[2]; // at 0x1C

    Unk802EE1DCEntry() {}
};

/**
 * @brief Data part of the boxing scene's sound object
 */
class Unk802EE1DCBase {
public:
    Unk802EE1DCBase() : mpUnk0(NULL) {}

public:
    void* mpUnk0; // at 0x0
};

/**
 * @brief Boxing scene's sound object, with its vtable at 0x74
 */
class Unk802EE1DCObj : public Unk802EE1DCBase {
public:
    Unk802EE1DCObj();

public:
    Unk802EE1DCEntry mEntries[2]; // at 0x4
    void* mpActor;                // at 0x6C
    s32 mUnk70;                   // at 0x70

    virtual ~Unk802EE1DCObj() {}
};

//! @}

#endif
