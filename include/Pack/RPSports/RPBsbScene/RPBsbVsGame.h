#ifndef RP_SPORTS_BSB_VS_GAME_H
#define RP_SPORTS_BSB_VS_GAME_H
#include <Pack/RPSports/RPBsbScene/RPBsb_8027B7A0.h>
#include <Pack/RPUtility/RPUtlLyt.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_bsb
//! @{

// Forward declarations
class RPSysKokeshiIcon;
class RPSysLayout;
class RPSysLytAnmObj;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

/**
 * @brief Layout of the hit marks of the ten balls
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk8027BE84Obj : public Unk803C19A8 {
public:
    Unk8027BE84Obj();

    virtual ~Unk8027BE84Obj();   // at 0x8
    virtual void create();    // at 0xC
    virtual void init();      // at 0x10
    virtual void reset();     // at 0x14
    virtual int calc();       // at 0x18
    virtual void VF_0x24();   // at 0x24
    virtual void findPanes(); // at 0x28

public:
    f32 mUnk2C; // at 0x2C
};

/**
 * @brief Layout of the vs-game scene: runners, arrows, count and scores
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk8027C2F0Obj : public Unk803C19A8 {
public:
    Unk8027C2F0Obj();

    virtual ~Unk8027C2F0Obj(); // at 0x8
    virtual void create();     // at 0xC
    virtual void init();       // at 0x10
    virtual void reset();      // at 0x14
    virtual int calc();        // at 0x18
    virtual int draw();        // at 0x1C
    virtual void VF_0x24();    // at 0x24
    virtual void findPanes();  // at 0x28
    virtual void VF_0x2C();    // at 0x2C

public:
    f32 mUnk2C;                   // at 0x2C
    u8 flags[4];                  // at 0x30
    s32 unk34;                    // at 0x34
    s32 unk38;                    // at 0x38
    s32 unk3C;                    // at 0x3C
    s32 unk40[2];                 // at 0x40
    s32 unk48[2];                 // at 0x48
    RPSysKokeshiIcon* mpIcons[2]; // at 0x50
};

//! @}

#endif
