#ifndef RP_SPORTS_COMMON_UNK_803C34B8_H
#define RP_SPORTS_COMMON_UNK_803C34B8_H
#include <Pack/types_pack.h>

// Forward declarations
namespace EGG {
class Archive;
}
namespace nw4r {
namespace lyt {
class Pane;
}
}
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysLytTextBox;
class RPSysMessage;
struct Unk801CBB00;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Layout menu object held at 0x48 of RPSportsPhysicalPreviewScene
 * @details 0x78 bytes, vtable __vt__11Unk803C34B8 (defined in RPSportsLytReplay's
 * data). The six virtuals are vtable slots 0x8..0x1C: fn_80206318 creates the
 * resource accessor, fn_80206190 loads the layout, table, scene, animation
 * objects and messages, fn_802060A4 binds the panes, fn_80205C7C calculates
 * the layout and cursor, fn_80205C74 draws the layout and fn_80205C70 is
 * empty. RPSportsLytReplay.cpp declares the same object as Unk80206190.
 * TODO(fork): placeholder name; the class is not named in the binary.
 */
class Unk803C34B8 {
public:
    virtual void createAccessor();                              // at 0x8
    virtual void create(EGG::Archive* pArchive, EGG::Archive*); // at 0xC
    virtual void init();                                        // at 0x10
    virtual void calc();                                        // at 0x14
    virtual void draw();                                        // at 0x18
    virtual void unk1C();                                       // at 0x1C

    s32 mUnk04;                          // at 0x4
    s32 mUnk08;                          // at 0x8
    nw4r::lyt::Pane* mpUnk0C;             // at 0xC
    RPSysLytAnmObj* mpUnk10;              // at 0x10
    RPSysLytTextBox* mpUnk14;             // at 0x14
    RPSysLytTextBox* mpUnk18;             // at 0x18
    RPSysLytTextBox* mpUnk1C;             // at 0x1C
    RPSysLytTextBox* mpUnk20;             // at 0x20
    s32 mUnk24;                           // at 0x24
    s32 mUnk28;                           // at 0x28
    char unk2C[0x30 - 0x2C];              // at 0x2C
    void* mpUnk30;                        // at 0x30
    Unk801CBB00* mpUnk34;                 // at 0x34
    s32 mUnk38;                           // at 0x38
    char unk3C[0x4C - 0x3C];              // at 0x3C
    u8 mUnk4C;                           // at 0x4C
    u8 mUnk4D;                           // at 0x4D
    char unk4E[0x54 - 0x4E];              // at 0x4E
    nw4r::lyt::Pane* mpUnk54;             // at 0x54
    f32 mUnk58;                          // at 0x58
    f32 mUnk5C;                          // at 0x5C
    char unk60[0x64 - 0x60];              // at 0x60
    RPSysLayout* mpLayout;               // at 0x64
    RPSysLytAnmObj* mpAnmObj;             // at 0x68
    RPSysLytResAccessor* mpAccessor;      // at 0x6C
    RPSysMessage* mpMessage70;            // at 0x70
    RPSysMessage* mpMessage74;            // at 0x74
};

//! @}

#endif
