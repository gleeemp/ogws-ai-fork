#ifndef RP_SPORTS_BOW_SCENE_H
#define RP_SPORTS_BOW_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon.h>

//! @addtogroup rp_bow
//! @{

namespace Bowling {
class RPBowGlobalLaneManager;
struct LaneContext;
struct Unk80341390;
} // namespace Bowling

/**
 * @brief Sports Pack Bowling scene
 *
 * The size and the base offsets come from the two places that build one: `createSportsScene`
 * (0x80184068 in RPSysSceneCreator) allocates 0x13C bytes, runs `__ct__10RPSysSceneFv`, stores
 * the RPSportsBaseScene vtable at 0x0 and its second group at 0x28, constructs the
 * IRPSysHostIOSocket base at 0x9C and then stores this class's vtable groups at 0x0, 0x28 and
 * 0x9C. The deleting destructor at 0x80315828 confirms 0x9C: it destroys the socket base at
 * `this + 0x9C`, then the EGG::Scene base, and frees. The vtable is 0x94 bytes, 5 slots longer
 * than RPSportsBaseScene's 0x80.
 *
 * Offsets below are from the constructor at 0x803144E0 and the rest of the unit
 * (0x80313028-0x80315990, `RPBow_80313028.cpp`); object sizes are the `li r3, <size>`
 * operands of the `__nw__FUl` calls next to each store. Nothing in the unit has been written
 * yet, so the member names are placeholders until a batch proves what each one holds.
 */
class RPBowScene : public RPSportsBaseScene, public IRPSysHostIOSocket {
public:
    virtual ~RPBowScene(); // at 0x80315828, vtable offset 0x08

    // 0x9C is the IRPSysHostIOSocket base, 4 bytes (its own vtable group).

    void* unkPtr_0xA0;                           // offset 0xA0, 0x538-byte object, vtable lbl_803CA260, set up by fn_80323228
    Bowling::RPBowGlobalLaneManager* mpLanes;    // offset 0xA4, 0x24-byte object, vtable lbl_803CA230, set up by fn_80330EBC
    Bowling::LaneContext* unkLaneCtx_0xA8;       // offset 0xA8, 0x29DC-byte object, set up by fn_8033AC68
    Bowling::LaneContext* unkLaneCtx_0xAC;       // offset 0xAC, 0x2104-byte LaneContext, vtable __vt__Q27Bowling11LaneContext
    void* unkPtr_0xB0;                           // offset 0xB0, object with vtable lbl_803CA21C
    void* unkPtr_0xB4;                           // offset 0xB4
    void* unkPtr_0xB8;                           // offset 0xB8
    void* unkPtr_0xBC;                           // offset 0xBC
    void* unkPtr_0xC0;                           // offset 0xC0
    void* unkPtr_0xC4;                           // offset 0xC4, cleared by the constructor
    Bowling::Unk80341390* unkPtr_0xC8;           // offset 0xC8, lane resource table
    Bowling::Unk80341390* unkPtr_0xCC;           // offset 0xCC, lane resource table
    void* unkPtr_0xD0;                           // offset 0xD0
    void* unkPtr_0xD4;                           // offset 0xD4
    u8 unk_0xD8;                                 // offset 0xD8
    u8 unk_0xD9;                                 // offset 0xD9
    u8 pad_0xDA[0x2];                            // offset 0xDA
    void* unkPtr_0xDC;                           // offset 0xDC
    void* unkPtr_0xE0;                           // offset 0xE0
    void* unkPtr_0xE4;                           // offset 0xE4, object with vtable lbl_803CA2D0
    f32 unk_0xE8;                               // offset 0xE8
    void* unkPtr_0xEC;                           // offset 0xEC
    void* unkPtr_0xF0;                           // offset 0xF0, passed to fn_80348810
    void* unkPtr_0xF4;                           // offset 0xF4, passed to fn_80316A7C
    void* unkPtr_0xF8;                           // offset 0xF8, 0x84-byte object from fn_8033082C
    void* unkPtr_0xFC;                           // offset 0xFC
    void* unkPtr_0x100;                          // offset 0x100
    void* unkPtr_0x104;                          // offset 0x104, 0xE4-byte object
    void* unkPtr_0x108;                          // offset 0x108, 0xE4-byte object
    u8 unk_0x10C[4];                             // offset 0x10C
    bool unk_0x110;                                // offset 0x110
    bool unk_0x111;                                // offset 0x111
    bool unk_0x112;                                // offset 0x112
    u8 pad_0x113;                                // offset 0x113
    void* unkPtr_0x114;                          // offset 0x114, 0x1C-byte object
    int unk_0x118;                              // offset 0x118, mode, -1 when none
    int unk_0x11C;                               // offset 0x11C, stepped +/-1 by the menu buttons
    void* unkPtr_0x120;                          // offset 0x120
    int unk_0x124;                              // offset 0x124
    bool unk_0x128;                                // offset 0x128
    u8 pad_0x129[0x3];                           // offset 0x129
    int unk_0x12C;                               // offset 0x12C, -1 in the constructor
    int unk_0x130;                               // offset 0x130, -1 in the constructor
    int unk_0x134;                               // offset 0x134
    bool unk_0x138;                                // offset 0x138
    u8 pad_0x139[0x3];                           // offset 0x139
};

//! @}

#endif
