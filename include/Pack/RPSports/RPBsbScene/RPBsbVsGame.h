#ifndef RP_SPORTS_BSB_VS_GAME_H
#define RP_SPORTS_BSB_VS_GAME_H
#include <Pack/RPUtility/RPUtlObject.h>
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
 * @brief One layout entry of the vs-game layouts (0x14 bytes)
 *
 * TODO(fork): placeholder name. RPUtlLytEntry's constructor stores the entry's
 * vtable (__vt__13RPUtlLytEntry, RPUtlLyt.cpp) and clears its animation object
 * at 0x4; fn_801C43E4 stores the layout it came from at 0x8 and allocates the
 * data at 0xC. Only the animation object is read by RPBsbVsGame.cpp, which
 * reaches the members through fn_801C4538's index.
 */
struct Unk8027B9C0Entry {
    void* mpVtbl;             // at 0x0
    RPSysLytAnmObj* mpAnmObj; // at 0x4
    RPSysLayout* mpLayout;    // at 0x8
    char unk0C[0x14 - 0x0C];  // at 0xC
};

/**
 * @brief Layout wrapper the vs-game layouts are built on
 *
 * TODO(fork): placeholder name; the class is the one RPUtlLyt.cpp implements
 * (its vtable is lbl_803C19A8, its constructor fn_801C46AC and destructor
 * ~Unk803C19A8) and it in turn extends the utility object node fn_801BFD20
 * steps through. Its nine slots are the retail vtable's: 0x8 the deleting
 * destructor, 0x18 calculates the layout through fn_801C45A0 and 0x1C draws
 * it through fn_801C4548; the rest are named for what this unit's overrides
 * of them do. The layout it creates is RPSysLayout (fn_801C45D4).
 */
class Unk803C19A8 : public Unk803C17F8 {
public:
    virtual ~Unk803C19A8(); // at 0x8

    //! Allocates the entry and pane arrays (fn_801C446C)
    virtual void create(); // at 0xC
    //! Loads the layouts and creates their animation objects (fn_801C45D4)
    virtual void init(); // at 0x10
    //! Rewinds every entry's animation object
    virtual void reset(); // at 0x14
    //! Updates the layout (fn_801C45A0)
    virtual void calc(); // at 0x18
    //! Draws the layout (fn_801C4548)
    virtual void draw();    // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    //! Finds the layout's panes and stores them (fn_8027B7A0)
    virtual void findPanes(); // at 0x28

public:
    char unk14[0x18 - 0x14]; // at 0x14
    RPSysLayout* mpLayout;   // at 0x18
};

/**
 * @brief Message layout of the vs-game scene (vtable lbl_803C6B58)
 *
 * TODO(fork): placeholder name. fn_8027BDDC gives it two entries and ten
 * panes, fn_8027BD4C creates them from "N_ballSpeed_00" and "N_feet_00", and
 * the ten readers below are its message and number setters. Its vtable holds
 * this class's overrides plus one slot at 0x2C that retail leaves NULL.
 */
class Unk8027B9C0Obj : public Unk803C19A8 {
public:
    virtual ~Unk8027B9C0Obj(); // at 0x8
    virtual void VF_0x2C(); // at 0x2C

public:
    char unk1C[0x2C - 0x1C]; // at 0x1C
    f32 mUnk2C;              // at 0x2C
};

/**
 * @brief Layout of the vs-game scene's hit and dashes (vtable lbl_803C6B88)
 *
 * TODO(fork): placeholder name. fn_8027C248 gives it thirty entries and
 * twenty panes, fn_8027C1AC creates them from "bblHomerun_00_hit_00.brlan"
 * and "bblHomerun_00_bigHit_00.brlan", and fn_8027BE84 finds the ten pairs of
 * panes "P_hit_%02d" and "P_on_%02d".
 */
class Unk8027BE84Obj : public Unk803C19A8 {
public:
    virtual ~Unk8027BE84Obj(); // at 0x8
    virtual void VF_0x2C(); // at 0x2C

public:
    char unk1C[0x2C - 0x1C]; // at 0x1C
    f32 mUnk2C;              // at 0x2C
};

/**
 * @brief Layout of the vs-game scene's runners and arrows (vtable lbl_803C6BB8)
 *
 * TODO(fork): placeholder name. fn_8027D300 is its constructor (it stores
 * lbl_803C6BB8 and clears mUnk2C and the words at 0x34-0x4C; callers allocate
 * 0x58 bytes) and fn_8027C2F0, in RPBsb_8027C2F0.cpp, is
 * its findPanes override: it registers "P_runnerOn_01" to "P_arrow_01",
 * "N_3DL_00"/"N_3DR_00" and the "T_L_00"/"T_R_00"/"T_game_00" textboxes. Its
 * other overrides live in RPBsb_8027CBD8.cpp and RPBsb_8027D300.cpp; the slot
 * at 0x2C is the empty fn_8027C6C4. RPBsb_8027C6C8.cpp drives the members
 * from 0x30 on.
 */
class Unk8027C2F0Obj : public Unk803C19A8 {
public:
    virtual void VF_0x2C(); // at 0x2C

public:
    char unk1C[0x2C - 0x1C];      // at 0x1C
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
