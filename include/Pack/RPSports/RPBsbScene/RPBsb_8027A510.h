#ifndef RP_SPORTS_BSB_8027A510_H
#define RP_SPORTS_BSB_8027A510_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_802739E0.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8027A8DC.h>

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Main object of the scene: owns the game, its text layout and two
 * camera shots (0x34 bytes, vtable 803C6A20)
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk8027A510Obj : public Unk803C17F8 {
public:
    Unk8027A510Obj();

    virtual ~Unk8027A510Obj(); // at 0x8
    virtual void create();     // at 0xC
    virtual void init();       // at 0x10
    virtual void reset();      // at 0x14
    virtual int calc();        // at 0x18
    virtual int VF_0x20();     // at 0x20
    virtual void VF_0x24();    // at 0x24

public:
    u32 mStep;                    // at 0x14
    RPBsbTimer* mpTimer;          // at 0x18
    void* mpUnk1C;                // at 0x1C (only ever set to NULL)
    Unk8026E440* mpShots[2];      // at 0x20
    RPBsbGameTextLayout* mpText;  // at 0x28
    Unk8027A8DC* mpGame;          // at 0x2C
    RPBsbGameTextLayout* mpText2; // at 0x30 (no matched code sets it)
};

//! @}

#endif
