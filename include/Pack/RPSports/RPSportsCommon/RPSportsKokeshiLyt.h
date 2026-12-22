#ifndef RP_SPORTS_COMMON_KOKESHI_LYT_H
#define RP_SPORTS_COMMON_KOKESHI_LYT_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>

// Forward declarations
class RPSysEffect;
class RPSysKokeshiIcon;
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysLytTextBox;
class RPSysLytWindow;
class RPSysMessage;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

//! @addtogroup rp_sports
//! @{

/**
 * @brief One Kokeshi column of RPSportsKokeshiLyt (0x38 bytes)
 * @details Its pane and animation pointers are created by fn_801CF808;
 * fn_801CEE80 and fn_801CED20 save and restore the pane visibility through
 * them.
 */
struct RPSportsKokeshiLytEntry {
    nw4r::lyt::Pane* mpPane00;  // at 0x0
    RPSysLytWindow* mpWindow04; // at 0x4
    nw4r::lyt::Pane* mpPane08;  // at 0x8
    RPSysLytTextBox* mpText0C;  // at 0xC
    RPSysLytTextBox* mpText10;  // at 0x10
    nw4r::lyt::Pane* mpPane14;  // at 0x14
    nw4r::lyt::Pane* mpPane18;  // at 0x18
    RPSysKokeshiIcon* mpIcon1C; // at 0x1C
    RPSysLytAnmObj* mpAnm20;    // at 0x20
    RPSysEffect* mpEffect24;    // at 0x24
    RPSysLytTextBox* mpText28;  // at 0x28
    RPSysLytTextBox* mpText2C;  // at 0x2C
    nw4r::lyt::Pane* mpPane30;  // at 0x30
    RPSysLytAnmObj* mpAnm34;    // at 0x34
};

/**
 * @brief Common polymorphic base of the Sports Pack layout objects (0xC bytes)
 * @details Its vtable is lbl_803C8430. RPSports_801CCB70.cpp implements its
 * slots as fn_801CD368 and fn_801CD36C (empty), fn_801CD370 (empty),
 * fn_801CD374 (stores the byte at 0x4) and fn_801CD37C (returns true); the
 * other slots are null in the binary. RPSportsKokeshiLyt overrides nine of
 * them with its own vtable lbl_803C1CD0.
 * TODO(fork): placeholder name and slot names; the base has no symbol.
 */
class Unk803C8430 {
public:
    virtual void createIcons();  // at 0x8
    virtual void createLayout(RPSysLytResAccessor* pAccessor,
                              RPSysMessage* pMessage); // at 0xC
    virtual void resetLayout();                      // at 0x10
    virtual void unk14();                            // at 0x14
    virtual void drawIcons();                        // at 0x18
    virtual void unk1C();                            // at 0x1C
    virtual void drawPanes();                        // at 0x20
    virtual void setUnk04(u8 value);                  // at 0x24
    virtual bool isIdle();                           // at 0x28
    virtual void unk2C();                            // at 0x2C

public:
    u8 unk04;           // at 0x4
    u8 unk05[0x8 - 0x5]; // at 0x5
    u32 unk08;          // at 0x8
};

/**
 * @brief Kokeshi score layout (0x144 bytes)
 * @details Constructed by the scene units as a 0x144-byte object whose
 * primary vtable is lbl_803C1CD0 (RPSportsKokeshiLyt.cpp) and whose
 * IRPSysHostIOSocket base at 0xC has vtable lbl_803C1D00
 * (RPSportsKokeshiLytDebug.cpp). fn_801CFBAC creates its four icons,
 * fn_801CF808 its layout, panes, animations and effects, fn_801CF7BC resets
 * it, fn_801CEE80 and fn_801CED20 save, restore and draw its panes.
 * TODO(fork): placeholder name taken from the unit; the class has no symbol.
 */
class RPSportsKokeshiLyt : public Unk803C8430, public IRPSysHostIOSocket {
public:
    // The overrides of the Unk803C8430 slots are the fn_801CF... functions of
    // RPSportsKokeshiLyt.cpp; only the destructor is defined here.
    virtual ~RPSportsKokeshiLyt(); // socket vtable lbl_803C1D00

public:
    RPSysLayout* mpLayout;              // at 0x10
    nw4r::lyt::Pane* mpPane14;           // at 0x14
    RPSportsKokeshiLytEntry mEntries[4]; // at 0x18
    RPSysKokeshiIcon* mpIcons[4];        // at 0xF8
    bool mSaved108[4];                  // at 0x108
    bool mSaved10C[4];                  // at 0x10C
    s32 mCount;                         // at 0x110
    u32 mState;                         // at 0x114
    u32 unk118;                         // at 0x118
    bool mSaved11C[4];                  // at 0x11C
    RPSysLytAnmObj* mpAnm120[3];         // at 0x120
    RPSysLytAnmObj* mpAnm12C[3];         // at 0x12C
    nw4r::lyt::Pane* mpPane138;          // at 0x138
    nw4r::lyt::Pane* mpPane13C;          // at 0x13C
    nw4r::lyt::Pane* mpPane140;          // at 0x140
};

//! @}

#endif
