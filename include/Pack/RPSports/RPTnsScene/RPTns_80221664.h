#ifndef RP_TNS_SCENE_80221664_H
#define RP_TNS_SCENE_80221664_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
class RPTnsSndObject;
class Unk803C3CA8;
class Unk803C3D08;
class Unk803C40B8;
class Unk803C4390;
class Unk803C4438;
class Unk803C4478;
class Unk803C49A0;
class Unk803C4F48;
class Unk8023EF24;
class Unk8024DFCC;
struct Unk8022EEB4;

/**
 * @brief First group of per-player objects, built by fn_80221664 (fabricated)
 */
struct Unk803C40A8SlotA {
    Unk803C3D08* mp3D08; // at 0x0
    Unk803C3CA8* mp3CA8; // at 0x4
    Unk803C4438* mp4438; // at 0x8
};

/**
 * @brief Second group of per-player objects, built by fn_80221664 (fabricated)
 */
struct Unk803C40A8SlotB {
    Unk803C4478* mp4478; // at 0x0
    Unk8022EEB4* mpEEB4; // at 0x4
    Unk803C4390* mp4390; // at 0x8
    Unk803C49A0* mp49A0; // at 0xC
    Unk8023EF24* mpEF24; // at 0x10
    Unk8024DFCC* mpDFCC; // at 0x14
};

/**
 * @brief Tennis scene object whose constructor is fn_80221664 (fabricated name)
 *
 * TODO(fork): placeholder name (R7), from its vtable lbl_803C40A8. The
 * constructor fn_80221664 stores that vtable at 0x0 (after the
 * RP_DEBUG_STUB_2 base constructor), builds the per-player objects into the
 * arrays below for players 3 down to 0, and builds the effect owner at 0x14.
 * The members are the offsets the constructor and the sibling unit
 * RPTns_80220994 use; the block at 0x18 is the 4x18 pointer table that unit
 * fills from the scene resource.
 */
class Unk803C40A8 : public RP_DEBUG_STUB_2 {
public:
    /**
     * @brief Constructor
     */
    Unk803C40A8();

    /**
     * @brief Destructor
     */
    virtual ~Unk803C40A8(); // at 0x8

public:
    RPTnsSndObject* mpSndObjects[4]; // at 0x4
    Unk803C4F48* mpEffectOwner;      // at 0x14
    char unk18[0x138 - 0x18];        // at 0x18
    Unk803C40A8SlotA mSlotsA[4];     // at 0x138
    Unk803C40A8SlotB mSlotsB[4];     // at 0x168
    Unk803C40B8* mpTrails[4];        // at 0x1C8
    Unk803C4438* mp4438[4];          // at 0x1D8
    Unk8023EF24* mpEF24[4];          // at 0x1E8
    Unk8022EEB4* mpEEB4[4];          // at 0x1F8
    char unk208[0x304 - 0x208];      // at 0x208
};

//! @}

#endif
