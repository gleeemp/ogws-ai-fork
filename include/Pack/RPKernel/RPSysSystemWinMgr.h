#ifndef RP_KERNEL_SYSTEM_WINDOW_MGR_H
#define RP_KERNEL_SYSTEM_WINDOW_MGR_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPSingleton.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytBounding;
class RPSysLytResAccessor;
class RPSysLytTextBox;
class RPSysMessage;
class RPUtlLytBase;

/**
 * @brief System window manager
 */
class RPSysSystemWinMgr {
    RP_SINGLETON_DECL_EX(RPSysSystemWinMgr);

public:
    enum E_ALIGN {};

    enum E_BUTTON {
        E_BUTTON_YES,
        E_BUTTON_NO,
    };

    enum E_WINDOW_TYPE {
        E_WINDOW_TYPE_TEXT,
        E_WINDOW_TYPE_ERROR,
    };

    enum E_RESULT {
        RESULT_NONE,
        RESULT_WAIT,
        RESULT_YES,
        RESULT_NO,
        RESULT_4,
        RESULT_5,
        RESULT_CONTINUE,
    };

    enum ESound {};

    /**
     * @brief Panes and animations of one window type
     */
    struct Window {
        //! Pane holding the window contents
        nw4r::lyt::Pane* mpPane; // at 0x0
        //! Bounding pane used for the button hit test
        RPSysLytBounding* mpBounding; // at 0x4
        //! Textbox showing the window text
        RPSysLytTextBox* mpTextBox; // at 0x8
        //! Animations of the window
        RPSysLytAnmObj* mAnmObj[3]; // at 0xC
        u8 mUnk18; // at 0x18
        u8 mUnk19; // at 0x19
    };

    /**
     * @brief Player cursor slot
     */
    struct Cursor {
        //! Player the cursor belongs to
        RPSysCursorDrawMgr::EPlayer mPlayer; // at 0x0
        //! DPD channel the cursor reads, -1 while unset
        s32 mChannel; // at 0x4
    };

public:
    void setSystemWindow(E_WINDOW_TYPE type, u32 group, RPSysMessage* pMessage,
                         int argc, ...);

    bool setCursors();

    void setDefaultCursor(E_BUTTON button) {
        mUnkAF = 0;
        mUnkB0 = button;
        mUnkAB[0] = 0;
        mUnkAB[1] = 0;
        mUnkAB[2] = 0;
        mUnkAB[3] = 0;
    }

    E_RESULT getResult() {
        return mResult;
    }

public:
    //! Layout resource accessor, created together with the layout
    RPSysLytResAccessor* mpResAccessor; // at 0x8
    //! Layout holding the window panes
    RPSysLayout* mpLayout; // at 0xC
    //! Windows indexed by E_WINDOW_TYPE
    Window mWindow[2]; // at 0x10
    //! Pane the extra window animations are bound to
    nw4r::lyt::Pane* mpUnk48; // at 0x48
    s32 mUnk4C; // at 0x4C
    s32 mUnk50; // at 0x50
    //! Animations bound to mpUnk48
    RPSysLytAnmObj* mUnkAnmObj[2]; // at 0x54
    s32 mUnk5C; // at 0x5C
    char unk60[0x64 - 0x60]; // at 0x60
    //! Pane the button animation is bound to
    nw4r::lyt::Pane* mpPane; // at 0x64
    RPSysLytTextBox* mpUnk68; // at 0x68
    RPSysLytTextBox* mpUnk6C; // at 0x6C
    RPSysLytTextBox* mpUnk70; // at 0x70
    RPSysLytTextBox* mpUnk74; // at 0x74
    RPSysLytAnmObj* mpUnk78; // at 0x78
    //! Animation of the button bound to mpPane
    RPSysLytAnmObj* mpAnmObj; // at 0x7C
    //! Length of mpAnmObj in frames, 0 while no window is open
    s32 mFrameNum; // at 0x80
    u16 mUnk84; // at 0x84
    //! Frames left before the window closes on its own
    s32 mTimer; // at 0x88
    //! Update state of the window
    s32 mState; // at 0x8C
    //! Button the player pressed
    E_RESULT mResult; // at 0x90
    u16 mUnk94; // at 0x94
    //! ID of the message shown in the window
    u16 mUnk96; // at 0x96
    u32 mUnk98; // at 0x98
    //! Message shown in the window
    RPSysMessage* mpMessage; // at 0x9C
    u32 mUnkA0; // at 0xA0
    //! Frame cursor of the window
    RPUtlLytBase* mpUtlCursor; // at 0xA4
    u8 mUnkA8; // at 0xA8
    u8 mUnkA9; // at 0xA9
    u8 mUnkAA; // at 0xAA
    //! Per-cursor state, one entry per cursor
    u8 mUnkAB[4]; // at 0xAB
    //! Highlighted button
    u8 mUnkAF; // at 0xAF
    //! Number of selectable buttons
    u8 mUnkB0; // at 0xB0
    u8 mUnkB1; // at 0xB1
    u8 mUnkB2; // at 0xB2
    //! Number of entries used in mCursor
    u8 mNumCursors; // at 0xB3
    //! Cursors whose position this window drives
    Cursor mCursor[RPSysCursorDrawMgr::EPlayer_Max]; // at 0xB4
    //! Per-window flag, indexed by the window index in mUnkB0
    u8 mUnkD4[3]; // at 0xD4
    f32 mUnkD8; // at 0xD8
    f32 mUnkDC; // at 0xDC
};

//! @}

#endif
