#ifndef RP_SPORTS_COMMON_UNK_803C3470_H
#define RP_SPORTS_COMMON_UNK_803C3470_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>

// Forward declarations
namespace EGG {
class Archive;
}
class RPGrpScreen;
class RPSysKokeshiIcon;
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytMenuFrame;
class RPSysLytResAccessor;
class RPSysMessage;
class UnkButton;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Physical test menu object held at 0x44 of RPSportsPhysicalMenuScene
 * @details Allocated with a size of 0x340; its vtable is lbl_803C3470 (the
 * data of RPSports_802043B4.cpp). The six slots are vtable 0x8..0x1C:
 * fn_80205B84 creates the layout resource accessor and the sub-objects,
 * fn_802059D4 mounts "spFTest.arc" and creates the "spFTest_00.brlyt" and
 * "spFTest_01.brlyt" layouts, fn_8020582C prepares the object for the screen
 * the scene draws on, fn_8020431C calculates it, fn_80204284 draws it and
 * fn_80204250 is empty.
 * RPSports_8020489C.cpp and RPSports_802043B4.cpp still declare the same
 * object as their own local structs (Unk8020489C, Unk802043B4);
 * RPSports_802059D4.cpp uses this class for the slots it holds.
 * TODO(fork): placeholder name, taken from the vtable; the binary does not
 * name the class.
 */
class Unk803C3470 {
public:
    //! Creates the layout resource accessor and the objects it owns
    virtual void create(); // at 0x8
    //! Loads the menu's layouts and animations from the scene's archives
    virtual void loadResource(EGG::Archive* pCommon, EGG::Archive* pLocal,
                              EGG::Archive* pStaticLocal); // at 0xC
    //! Prepares the object for the screen the scene draws on
    virtual void reset(RPGrpScreen* pScreen); // at 0x10
    //! Updates the layouts, the cursor and the Mii icon
    virtual void calc(); // at 0x14
    //! Draws the layouts, the cursor and the Mii icon
    virtual void draw(); // at 0x18
    //! Does nothing
    virtual void unk1C(); // at 0x1C

    char unk04[0x30 - 0x4]; // at 0x4
    //! Pane LoadResource finds in the first layout
    nw4r::lyt::Pane* mpPane30; // at 0x30
    char unk34[0x60 - 0x34];   // at 0x34
    //! Difference of the first animation's end and start frames
    s32 mAnmFrameRange; // at 0x60
    char unk64[0x94 - 0x64]; // at 0x64
    //! Layouts LoadResource creates from the mounted archive
    RPSysLayout* mpLayout94; // at 0x94
    RPSysLayout* mpLayout98; // at 0x98
    //! Menu frame the scene hands it in Reset and LoadResource
    RPSysLytMenuFrame* mpMenuFrame; // at 0x9C
    //! Animation objects bound to the two layouts
    RPSysLytAnmObj* mpAnmA0; // at 0xA0
    RPSysLytAnmObj* mpAnmA4; // at 0xA4
    //! Layout frame cursor LoadResource and Reset drive
    Unk801FE230Cursor mCursor; // at 0xA8
    //! Layout resource accessor Create makes; LoadResource mounts the scene's
    //! archives onto it and builds the menu layouts through it
    RPSysLytResAccessor* mpAccessor; // at 0x300
    char unk304[0x308 - 0x304];      // at 0x304
    //! Message LoadResource builds from the archive's message resource
    RPSysMessage* mpMessage; // at 0x308
    char unk30C[0x310 - 0x30C]; // at 0x30C
    //! Mii icon Create builds from the player 0 gen info
    RPSysKokeshiIcon* mpIcon; // at 0x310
    //! Object Create allocates with 0x98 bytes and fn_8020B89C fills in
    void* mpUnk314; // at 0x314
    //! Object Create allocates with 0x19F8 bytes
    void* mpUnk318; // at 0x318
    char unk31C[0x334 - 0x31C]; // at 0x31C
    //! File LoadResource gets from the common archive
    void* mpCommonFile; // at 0x334
    //! Controller button Create allocates with 0x30 bytes for controller 1
    UnkButton* mpButton; // at 0x338
    //! Object Create allocates with 0x18 bytes
    void* mpUnk33C; // at 0x33C
};

//! @}

#endif
