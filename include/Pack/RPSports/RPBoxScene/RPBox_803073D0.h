#ifndef RP_BOX_803073D0_H
#define RP_BOX_803073D0_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802CB9F4.h>
#include <Pack/RPUtility/RPUtl_803C6300.h>

// Forward declarations
class RPSysKokeshiIcon;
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
 * The 0x8C-byte object fn_803075A4 creates: it keeps the layout accessor, the
 * message resource and a copy of the last message, and owns the four layout
 * screens drawn as the boxing HUD. Its primary base is RP_DEBUG_STUB_1 and its
 * second base is IRPSysHostIOSocket at 0x4 (both constructors are called
 * before the vtable stores, and the deleting destructor destroys the socket
 * first).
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

    virtual void VF_0x20(); // at 0x20 (creates the screens)
    virtual void VF_0x24(); // at 0x24 (loads the resources)
    virtual void VF_0x28(); // at 0x28 (resets the screens)
    virtual void VF_0x2C(); // at 0x2C (draws the screens)
    virtual void VF_0x30(); // at 0x30 (updates the screens)
    virtual void VF_0x34(); // at 0x34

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
 * 0x34 bytes, defined in RPBoxLytGauge.cpp.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk803CA028 : public Unk803C6300 {
public:
    virtual ~Unk803CA028() {} // at 0x8

    virtual void unk0C();                    // at 0xC (allocates the tables)
    virtual void VF_0x14(const char* pName); // at 0x14 (loads the layout)
    virtual void unk18();                    // at 0x18 (resets the screen)
    virtual void unk1C();                    // at 0x1C (draws the screen)
    virtual void unk20();                    // at 0x20 (updates the screen)
    virtual void unk24();                    // at 0x24

    inline void startAnm(u16 anm, u16 pane);
    inline void startRounds();
    inline void startMode(s32 mode);
    inline void setDigit(u16 anm, u16 pane, u16 frame);

    RPSysLayout* mpLayout;           // at 0x4 (boxGauge_00.brlyt)
    RPSysLytAnmObj** mppAnmObjs;     // at 0x8 (13 animation objects)
    nw4r::lyt::Pane** mppPanes;      // at 0xC (10 panes)
    RPSysLytTextBox** mppTextBoxes;  // at 0x10 (2 text boxes)
    u8 mUnk14;                    // at 0x14
    char mUnk15[0x18 - 0x15];     // at 0x15
    s32 mUnk18;                   // at 0x18
    RPSysKokeshiIcon* mUnk1C;     // at 0x1C
    RPSysKokeshiIcon* mUnk20;     // at 0x20
    s32 mUnk24;                   // at 0x24
    u8 mUnk28;                    // at 0x28
    char mUnk29;                  // at 0x29
    u16 mUnk2A;                   // at 0x2A
    u16 mUnk2C;                   // at 0x2C
    u16 mUnk2E;                   // at 0x2E
    f32 mUnk30;                   // at 0x30
};

/**
 * @brief Layout screen of the boxing HUD at Unk803075A4::mp60
 *
 * 0xFC bytes, defined in RPBoxLytPoint.cpp.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk803C9FA0 : public Unk803C6300 {
public:
    Unk803C9FA0() {
        fn_80306A48(&mMsg);
    }

    /**
     * @brief Destructor
     */
    virtual ~Unk803C9FA0() {} // at 0x8

    virtual void unk0C();                    // at 0xC (allocates the tables)
    virtual void VF_0x14(const char* pName); // at 0x14 (loads the layout)
    virtual void unk18();                    // at 0x18 (resets the screen)
    virtual void unk1C();                    // at 0x1C (draws the screen)
    virtual void unk20();                    // at 0x20 (updates the screen)
    virtual void unk24();                    // at 0x24

    RPSysLayout* mpLayout;           // at 0x4 (boxJudge_00.brlyt)
    RPSysLytAnmObj** mppAnmObjs;     // at 0x8 (16 animation objects)
    nw4r::lyt::Pane** mppPanes;      // at 0xC (9 panes)
    RPSysLytTextBox** mppTextBoxes;  // at 0x10 (4 text boxes)
    u8 mUnk14[0x18 - 0x14];           // at 0x14
    s32 mUnk18;                      // at 0x18
    wchar_t mUnk1C[0x40];            // at 0x1C (number text buffer)
    Unk80306A48 mMsg;               // at 0x9C
    u8 mUnkE4;                       // at 0xE4
    u8 mUnkE5;                       // at 0xE5
    u16 mUnkE6;                      // at 0xE6
    s32 mUnkE8;                      // at 0xE8
    s32 mUnkEC;                      // at 0xEC
    s32 mUnkF0;                      // at 0xF0
    s32 mUnkF4;                      // at 0xF4
    u8 mUnkF8;                       // at 0xF8
    u8 mUnkF9[0xFC - 0xF9];          // at 0xF9
};

/**
 * @brief Layout screen of the boxing HUD at Unk803075A4::mp64
 *
 * 0xB8 bytes, defined in RPBoxLytFTest.cpp.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk803C9EC8 : public Unk803C6300 {
public:
    virtual ~Unk803C9EC8() {} // at 0x8

    virtual void unk0C();                    // at 0xC (allocates the tables)
    virtual void VF_0x14(const char* pName); // at 0x14 (loads the layout)
    virtual void unk18();                    // at 0x18 (resets the screen)
    virtual void unk1C();                    // at 0x1C (draws the screen)
    virtual void unk20();                    // at 0x20 (updates the screen)
    virtual void unk24();                    // at 0x24

    RPSysLayout* mpLayout;           // at 0x4 (boxFTest_00.brlyt)
    RPSysLytAnmObj** mppAnmObjs;     // at 0x8 (7 animation objects)
    nw4r::lyt::Pane** mppPanes;      // at 0xC (16 panes)
    RPSysLytTextBox** mppTextBoxes;  // at 0x10 (10 text boxes)
    u8 mUnk14;                   // at 0x14
    char mUnk15[0x18 - 0x15];    // at 0x15
    s32 mUnk18;                  // at 0x18
    f32 mUnk1C;                  // at 0x1C
    u8 mUnk20;                   // at 0x20
    char mUnk21[0x24 - 0x21];    // at 0x21
    RPSysKokeshiIcon* mUnk24;    // at 0x24
    s32 mUnk28;                  // at 0x28
    wchar_t mUnk2C[0x40];        // at 0x2C
    s32 mUnkAC;                  // at 0xAC
    s32 mUnkB0;                  // at 0xB0
    s32 mUnkB4;                  // at 0xB4
};

/**
 * @brief Layout screen of the boxing HUD at Unk803075A4::mp68
 *
 * 0x2C bytes, defined in RPBoxLytEx.cpp.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk803CA120 : public Unk803C6300 {
public:
    virtual ~Unk803CA120() {} // at 0x8

    virtual void unk0C();                    // at 0xC (allocates the tables)
    virtual void VF_0x14(const char* pName); // at 0x14 (loads the layout)
    virtual void unk18();                    // at 0x18 (resets the screen)
    virtual void unk1C();                    // at 0x1C (draws the screen)
    virtual void unk20();                    // at 0x20 (updates the screen)
    virtual void unk24();                    // at 0x24

    void SetState(s32 state, f32 time) {
        mUnk20 = state;
        mUnk28 = time;
    }

    RPSysLayout* mpLayout;           // at 0x4 (boxEx_00.brlyt)
    RPSysLytAnmObj** mppAnmObjs;     // at 0x8 (8 animation objects)
    nw4r::lyt::Pane** mppPanes;      // at 0xC (8 panes)
    RPSysLytTextBox** mppTextBoxes;  // at 0x10 (2 text boxes)
    u8 mUnk14[0x18 - 0x14];           // at 0x14
    s32 mUnk18;                       // at 0x18 (frame count of the animation)
    s32 mUnk1C;                       // at 0x1C (animation id)
    s32 mUnk20;                       // at 0x20 (display state)
    u8 mUnk24;                        // at 0x24
    u8 mUnk25;                        // at 0x25
    u8 mUnk26[0x28 - 0x26];           // at 0x26
    f32 mUnk28;                       // at 0x28 (timer)
};

// RPBoxLytFTest.cpp
extern "C" void fn_80307C6C(Unk803C9EC8* pObj, s32 index, bool flag);
extern "C" void fn_80307F54(Unk803C9EC8* pObj, int type);
extern "C" void fn_80308024(Unk803C9EC8* pObj, int type);
extern "C" void fn_80307610(Unk803C9EC8* pObj, f32 frame);
// RPBoxLytPoint.cpp
extern "C" void fn_80308A14(Unk803C9FA0* pPoint);
extern "C" void fn_80308938(Unk803C9FA0* pPoint, const Unk80306A48* pSrc);
extern "C" void fn_80308810(Unk803C9FA0* pPoint);
extern "C" void fn_80308778(Unk803C9FA0* pPoint, u16 anmIdx, u16 paneIdx);
extern "C" void fn_803085EC(Unk803C9FA0* pPoint, s32 paneIdx, s32 value);
// RPBoxLytGauge.cpp
extern "C" void fn_80309B84(Unk803CA028* pObj, s32 reset);
extern "C" void fn_803099C8(Unk803CA028* pObj, s32 mode);
extern "C" void fn_80309884(Unk803CA028* pObj, const Unk80306A48* pArg);
extern "C" void fn_803095AC(Unk803CA028* pObj, s32 time);
// RPBoxLytEx.cpp
extern "C" void fn_8030A6E8(Unk803CA120* pObj, int arg);
extern "C" void fn_8030AA6C(Unk803CA120* pObj, int id);
extern "C" void fn_8030AADC(Unk803CA120* pObj, int anm, int a2, int a3, int a4);

//! @}

#endif
