#ifndef RP_BOX_803073D0_H
#define RP_BOX_803073D0_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802CB9F4.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysLytTextBox;
class RPSysMessage;
class Unk803CA028;
class Unk803C9FA0;
class Unk803C9EC8;
class Unk803CA120;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

// Extern Functions
extern "C" void fn_80306A48(Unk80306A48* pObj);

//! @addtogroup rp_box
//! @{

/**
 * @brief Boxing HUD singleton, at lbl_804BF990
 *
 * The 0x8C-byte object fn_803075A4 creates (vtable __vt__11Unk803075A4) and
 * RPBoxLytMessage.cpp views as Unk80306C74: it owns the four layout screens
 * drawn as the boxing HUD. Its primary base is RP_DEBUG_STUB_1 and its
 * second base is IRPSysHostIOSocket at 0x4 (both constructors are called
 * before the vtable stores, and the deleting destructor destroys the socket
 * first).
 *
 * The six vtable slots at 0x20..0x34 are filled by fn_803073D0,
 * fn_803072C0, fn_80307240, fn_803071C8, fn_80307150 and fn_803070D8 (all in
 * RPBoxLytMessage.cpp); they are not declared here yet (open naming work,
 * R7), so the vtable symbol keeps the retail size.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk803075A4 : public RP_DEBUG_STUB_1, public IRPSysHostIOSocket {
public:
    /**
     * @brief Constructor
     */
    Unk803075A4() {
        fn_80306A48(&mMsg);
    }

    /**
     * @brief Destructor
     */
    virtual ~Unk803075A4(); // at 0x8

    RPSysLytResAccessor* mp08;   // at 0x8 (layout resource accessor)
    RPSysMessage* mp0C;          // at 0xC (message resource)
    Unk80306A48 mMsg;            // at 0x10 (last message, copied by the message functions)
    Unk803CA028* mp58;           // at 0x58 (boxGauge_00.brlyt)
    u8 unk5C[0x60 - 0x5C];        // at 0x5C
    Unk803C9FA0* mp60;           // at 0x60 (boxJudge_00.brlyt)
    Unk803C9EC8* mp64;           // at 0x64 (boxFTest_00.brlyt)
    Unk803CA120* mp68;           // at 0x68 (boxEx_00.brlyt)
    f32 m6C;                     // at 0x6C
    u8 unk70[0x8C - 0x70];        // at 0x70
};

/**
 * @brief Layout screen of the boxing HUD at Unk803075A4::mp58
 *
 * 0x34 bytes, vtable __vt__11Unk803CA028 (owned by RPBoxLytGauge.cpp, whose
 * Unk8030A198 view is this object). The slot at 0xC is fn_8030A640, which
 * allocates this part's buffers.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk803CA028 : public RP_DEBUG_STUB_1 {
public:
    virtual void unk0C(); // at 0xC

private:
    u8 unk04[0x34 - 0x4]; // at 0x4
};

/**
 * @brief Layout screen of the boxing HUD at Unk803075A4::mp60
 *
 * 0xFC bytes, vtable __vt__11Unk803C9FA0. The slot at 0xC is fn_802734AC.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk803C9FA0 : public RP_DEBUG_STUB_1 {
public:
    Unk803C9FA0() {
        fn_80306A48(&mMsg);
    }

    /**
     * @brief Destructor
     */
    virtual ~Unk803C9FA0() {} // at 0x8

    virtual void unk0C(); // at 0xC

    RPSysLayout* mpLayout;           // at 0x4 (boxJudge_00.brlyt)
    RPSysLytAnmObj** mppAnmObjs;     // at 0x8 (16 animation objects)
    nw4r::lyt::Pane** mppPanes;      // at 0xC (9 panes)
    RPSysLytTextBox** mppTextBoxes;  // at 0x10 (4 text boxes)
    u8 unk14[0x18 - 0x14];           // at 0x14
    s32 unk18;                      // at 0x18
    wchar_t unk1C[0x40];            // at 0x1C (number text buffer)
    Unk80306A48 mMsg;               // at 0x9C
    u8 unkE4;                       // at 0xE4
    u8 unkE5;                       // at 0xE5
    u16 unkE6;                      // at 0xE6
    s32 unkE8;                      // at 0xE8
    s32 unkEC;                      // at 0xEC
    s32 unkF0;                      // at 0xF0
    s32 unkF4;                      // at 0xF4
    u8 unkF8;                       // at 0xF8
    u8 unkF9[0xFC - 0xF9];          // at 0xF9
};

/**
 * @brief Layout screen of the boxing HUD at Unk803075A4::mp64
 *
 * 0xB8 bytes, vtable __vt__11Unk803C9EC8. The slot at 0xC is fn_802734AC.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk803C9EC8 : public RP_DEBUG_STUB_1 {
public:
    virtual void unk0C(); // at 0xC

private:
    u8 unk04[0xB8 - 0x4]; // at 0x4
};

/**
 * @brief Layout screen of the boxing HUD at Unk803075A4::mp68
 *
 * 0x2C bytes, vtable __vt__11Unk803CA120 (owned by RPBoxLytEx.cpp). The slot
 * at 0xC is fn_8030BF6C, which allocates the three tables the screen keeps.
 * fn_8030BE64 (same vtable) fills them from the layout, so the member types
 * are the ones its calls return.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk803CA120 : public RP_DEBUG_STUB_1 {
public:
    virtual ~Unk803CA120() {} // at 0x8
    virtual void unk0C();     // at 0xC

    void SetState(s32 state, f32 time) {
        unk20 = state;
        unk28 = time;
    }

    RPSysLayout* mpLayout;           // at 0x4 (boxEx_00.brlyt)
    RPSysLytAnmObj** mppAnmObjs;     // at 0x8 (8 animation objects)
    nw4r::lyt::Pane** mppPanes;      // at 0xC (8 panes)
    RPSysLytTextBox** mppTextBoxes;  // at 0x10 (2 text boxes)
    u8 unk14[0x18 - 0x14];           // at 0x14
    s32 unk18;                       // at 0x18 (frame count of the animation)
    s32 unk1C;                       // at 0x1C (animation id)
    s32 unk20;                       // at 0x20 (display state)
    u8 unk24;                        // at 0x24
    u8 unk25;                        // at 0x25
    u8 unk26[0x28 - 0x26];           // at 0x26
    f32 unk28;                       // at 0x28 (timer)
};

//! @}

#endif
