#ifndef RP_TNS_SCENE_8024B734_H
#define RP_TNS_SCENE_8024B734_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Forward declarations
namespace nw4r {
namespace lyt {
class Pane;
}
}
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysKokeshiIcon;
class Unk803C4230;
struct Unk8024846C;

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Layout object of the tennis scene, vtable lbl_803C4F20
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. It
 * derives from Unk8023F968 (its constructor fn_8024C3B0 calls the base
 * constructor) and its vtable slots are fn_8024C2D0 at 0xC (builds the
 * layout, the animation object and the two panes), fn_8024C230 at 0x10
 * (resets the animation), fn_8024C1CC at 0x18 (keeps the flags and the
 * visibility in step with the layout) and fn_8024C1B4 at 0x1C (draws it).
 */
class Unk803C4F20 : public Unk8023F968 {
public:
    virtual ~Unk803C4F20(); // at 0x8

public:
    RPSysLayout* mpLayout;           // at 0x8
    RPSysLytAnmObj* mpAnmObj[1];     // at 0xC
    nw4r::lyt::Pane* mpPanes[2];     // at 0x10 (the one toggled, and the one mpAnmObj is bound to)
    u32 mFlags;                      // at 0x18
};

/**
 * @brief Owner of the effect objects of the tennis scene, vtable lbl_803C4F48
 *
 * TODO(fork): placeholder names; nothing in the binary names the class. Its
 * constructor fn_8024DC50 clears the pointer tables the getters of this unit
 * index, four tables of nine entries (at 0x54, 0x8C, 0xC4 and 0xFC) and the
 * three short ones after them (at 0x78, 0xB0 and 0xE8). The ninth entry of
 * each long table is the fallback the getters return.
 */
class Unk803C4F48 : public RP_DEBUG_STUB_2 {
public:
    Unk803C4F48();
    virtual ~Unk803C4F48(); // at 0x8

public:
    Unk803C4230* mpGrid[5][4];       // at 0x4
    Unk803C4230* mpUnk54[9];         // at 0x54
    RPSysKokeshiIcon* mpUnk78[5];    // at 0x78
    RPSysKokeshiIcon* mpUnk8C[9];    // at 0x8C
    RPSysKokeshiIcon* mpUnkB0[5];    // at 0xB0
    RPSysKokeshiIcon* mpUnkC4[9];    // at 0xC4
    Unk8024846C* mpUnkE8[5];         // at 0xE8
    Unk8024846C* mpUnkFC[9];         // at 0xFC
};

/**
 * @brief Tennis scene actor that owns an effect slot, vtable lbl_803C4F58
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. It
 * derives from Unk803C42A8 (its constructor fn_8024DF34 calls fn_80228540 and
 * then installs lbl_803C4F58) and overrides the destructor and the slots at
 * 0xC (fn_8024DEA0), 0x14 (fn_8024DD80) and 0x1C (fn_8024DD74, empty); the
 * slots at 0x10 and 0x20 stay the base's. fn_8024DEA0 writes the effect
 * index at 0x60 and copies it to 0x64.
 */
class Unk803C4F58 : public Unk803C42A8 {
public:
    virtual ~Unk803C4F58(); // at 0x8

public:
    s32 mUnk60; // at 0x60
    s32 mUnk64; // at 0x64
};

//! @}

#endif
