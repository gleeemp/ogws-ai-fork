#ifndef RP_KERNEL_PAUSE_MENU_H
#define RP_KERNEL_PAUSE_MENU_H

#include <nw4r/lyt.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSysLayout;
class RPSysLytBounding;
class RPSysLytAnmObj;
class RPSysLytTextBox;
class RPSysPauseMgr;

/**
 * @brief Library that handles pause menu layout.
 */

extern "C" void fn_801A0CE0(RPSysPauseMenu* pMenu);
extern "C" void fn_801A0E30(RPSysPauseMenu* pMenu);
extern "C" void fn_801A1130(RPSysPauseMenu* pMenu);
extern "C" u8 fn_801A16BC(RPSysPauseMenu* pMenu);
extern "C" void fn_801A1A5C(RPSysPauseMenu* pMenu);
extern "C" void fn_801A1DAC(RPSysPauseMenu* pMenu);
extern "C" void fn_8018CCD4(RPSysPauseMgr* pMgr);

class RPSysPauseMenu {
    friend void fn_801A0CE0(RPSysPauseMenu* pMenu);
    friend void fn_801A0E30(RPSysPauseMenu* pMenu);
    friend void fn_801A1130(RPSysPauseMenu* pMenu);
    friend u8 fn_801A16BC(RPSysPauseMenu* pMenu);
    friend void fn_801A1A5C(RPSysPauseMenu* pMenu);
    friend void fn_801A1DAC(RPSysPauseMenu* pMenu);
    friend void fn_8018CCD4(RPSysPauseMgr* pMgr);

public:
    /**
     * @brief Animation entry of the pause menu
     */
    struct Anm {
        u8 mUNK_0x00;   // at 0x0
        u8 mUNK_0x01;   // at 0x1
        u8 mPAD_0x02[2];
        nw4r::lyt::Pane* mPane;          // at 0x4
        RPSysLytBounding* mBounding;    // at 0x8
        RPSysLytTextBox* mTextBox;       // at 0xC
        RPSysLytAnmObj* mAnmObj[3];      // at 0x10
    };

public:
    /**
     * @brief Constructor
     */
    RPSysPauseMenu();

    /**
     * @brief Destructor
     */
    ~RPSysPauseMenu();

    void draw();

private:
    bool isPointing();
    void updateInput();
    void resetAnmObjs(); // fabricated: the row loop of open()

private:
    RPSysLytResAccessor* mUNK_0x00; // at 0x0
    RPSysLayout* mLayout;       // at 0x4
    RPSysLytAnmObj* mUNK_0x08;  // at 0x8
    RPSysLytAnmObj* mUNK_0x0C;  // at 0xC
    s32 mUNK_0x10;              // at 0x10
    nw4r::lyt::Pane* mUNK_0x14; // at 0x14
    nw4r::lyt::Pane* mUNK_0x18; // at 0x18
    Anm mAnm[3];                // at 0x1C
    void* mUtlCursor;           //! At 0x70. RPUtlLytFrameCursor is not defined yet.
    s32 mUNK_0x74;              // at 0x74
    bool mUNK_0x78;             // at 0x78
    u8 mUNK_0x79;               // at 0x79
    u8 mUNK_0x7A;               // at 0x7A
    u8 mUNK_0x7B;               // at 0x7B
    u8 mUNK_0x7C;               // at 0x7C
    u8 mUNK_0x7D;               // at 0x7D
    u8 mUNK_0x7E;                 // at 0x7E
    u8 mUNK_0x7F;                 // at 0x7F
    u8 mUNK_0x80;                 // at 0x80
    u8 mPAD_0x81[3];
    s32 mUNK_0x84; // at 0x84
};

//! @}

#endif
