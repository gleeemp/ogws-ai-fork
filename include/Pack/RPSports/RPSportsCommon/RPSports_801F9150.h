#ifndef RP_SPORTS_COMMON_801F9150_H
#define RP_SPORTS_COMMON_801F9150_H
#include <Pack/types_pack.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>

// Forward declarations
class RPGrpScreen;
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysLytTextBox;
class RPSysMessage;
struct Unk801CBB00;
class RPSysLytMenuFrame;

namespace EGG {
class Archive;
} // namespace EGG

//! @addtogroup rp_sports
//! @{

/**
 * @brief Object with a virtual table at 0x0
 */
class Unk801FA5B8Vt {
public:
    virtual void mUnk08(s32 arg); // at 0x8
    virtual void mUnk0C();       // at 0xC
    virtual void mUnk10();       // at 0x10
    virtual void mUnk14();       // at 0x14
};

/**
 * @brief Common object created by fn_801FABB0 and held by lbl_804BF748
 * @details The object is 0x5CC bytes long and owns the layouts on the menu
 * scenes. Only its vtable and the members below are recovered so far.
 */
class Unk801F9150Obj {
public:
    virtual ~Unk801F9150Obj(); // at 0x8
    virtual void VF_0x0C();    // at 0xC

    /**
     * @brief Loads this object's resources
     *
     * @param pLocal Local archive of the current pack
     * @param pStaticLocal Static locale archive
     */
    virtual void VF_0x10(EGG::Archive* pLocal,
                         EGG::Archive* pStaticLocal); // at 0x10

    /**
     * @brief Hands this object the menu frame it animates
     *
     * @param pFrame Menu frame
     */
    virtual void VF_0x14(RPSysLytMenuFrame* pFrame); // at 0x14

    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20

public:
    //! State fn_801F96FC tests against 2
    s32 mUnk04; // at 0x4
    u8 pad_08[0x40 - 0x8];           // at 0x8
    // fabricated: the alpha stores at 0xB4 name the type
    nw4r::lyt::Pane* mpPanes[4];     // at 0x40
    RPSysLytTextBox* mpTextBoxes[7]; // at 0x50
    RPSysLytAnmObj* mpAnims[4];      // at 0x6C
    s32 mState;                      // at 0x7C
    s32 mUnk80[3];                   // at 0x80
    s32 mUnk8C[3];                   // at 0x8C
    void* mpUnk98;                   // at 0x98
    Unk801CBB00* mpUnk9C[7];         // at 0x9C
    u8 pad_B8[0xC0 - 0xB8];          // at 0xB8
    s32 mUnkC0;                      // at 0xC0
    //! Last index the cursor settled on
    s32 mUnkC4; // at 0xC4
    s32 mUnkC8;                      // at 0xC8
    s32 mUnkCC;                      // at 0xCC
    //! Index into the scene table lbl_80388608
    s32 mUnkD0; // at 0xD0
    u8 mUnkD4;                       // at 0xD4
    u8 mUnkD5;                       // at 0xD5
    //! Set once the cursor sound has played
    u8 mUnkD6; // at 0xD6
    u8 pad_D7[0xD8 - 0xD7];          // at 0xD7
    s32 mUnkD8;                      // at 0xD8
    void* mpUnkDC;                   // at 0xDC
    nw4r::math::VEC2 mCursorPos;     // at 0xE0
    nw4r::math::VEC2 mScreenPos;     // at 0xE8
    RPSysLayout* mpLayout;           // at 0xF0
    RPSysLytAnmObj* mpAnm;           // at 0xF4
    Unk801FA5B8Vt mUnkF8;            // at 0xF8
    u8 pad_FC[0x5A0 - 0xFC];         // at 0xFC
    //! Screen the main scene hands this object in fn_801F96B4
    RPGrpScreen* mpUnk5A0;           // at 0x5A0
    RPSysMessage* mpMessageA;        // at 0x5A4
    RPSysMessage* mpMessageB;        // at 0x5A8
    RPSysLytResAccessor* mpAccessor; // at 0x5AC
    Unk801FA5B8Vt* mpUnk5B0;         // at 0x5B0
    char unk5B4[0x18];               // at 0x5B4
};

//! @}

#endif
