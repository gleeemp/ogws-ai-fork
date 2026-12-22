#ifndef RP_SPORTS_BSB_8027A510_H
#define RP_SPORTS_BSB_8027A510_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8027A8DC.h>

//! @addtogroup rp_bsb
//! @{

/**
 * @brief State machine driven by the unit at 0x8027A510
 *
 * The 0x14-byte node base is Unk803C17F8: fn_801BFE4C is its constructor,
 * fn_801BFD20 steps its state and fn_801BFD48
 * flags it. The table lbl_803C6A20 replaces its slots 0x08, 0x0C, 0x10, 0x14,
 * 0x18, 0x20 and 0x24 with the functions of this unit and leaves slot 0x1C to
 * fn_801BFDF0, which no unit of this folder defines.
 *
 * fn_8027A87C stores that table at 0x0 of a 0x34-byte object; the scene holds
 * the object at RPBsbScene+0xA0 (RPBsbScene.cpp allocates it).
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk8027A510Obj : public Unk803C17F8 {
public:
    virtual ~Unk8027A510Obj(); // at 0x8
    u32 mUnk14;           // at 0x14 (step of fn_8027A5A4)
    RPBsbTimer* mpTimer;  // at 0x18 (fn_80273290 initializes it, fn_802731B4
                          // and fn_8027A3C4 update it)
    void* mpUnk1C;        // at 0x1C (only ever set to NULL, by fn_8027A87C)
    Unk8026E440* mpUnk20; // at 0x20 (a camera shot)
    Unk8026E440* mpUnk24; // at 0x24 (a camera shot)
    Unk803C65C0* mpUnk28; // at 0x28 (lbl_804BF818, the game text layout)
    Unk8027A8DC* mpUnk2C; // at 0x2C (fn_8027B020 builds it, fn_8027AE18 fills it)
    Unk803C65C0* mpUnk30; // at 0x30 (the second layout; no matched code sets it)
};

//! @}

#endif
