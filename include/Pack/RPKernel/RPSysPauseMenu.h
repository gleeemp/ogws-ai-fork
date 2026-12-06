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

/**
 * @brief Library that handles pause menu layout.
 */

class RPSysPauseMenu {
public:
    /**
     * @brief Animation entry of the pause menu
     */
    struct Anm {
        bool mUNK_0x00; // at 0x0
        bool mUNK_0x01; // at 0x1
        u8 mPAD_0x02[2];
        nw4r::lyt::Pane* mPane;          // at 0x4
        RPSysLytBounding* mBounding;    // at 0x8
        RPSysLytTextBox* mTextBox;       // at 0xC
        RPSysLytAnmObj* mAnmObj[2];      // at 0x10
        void* mUNK_0x18;                // at 0x18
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
    u32 mUNK_0x00;        // at 0x0
    RPSysLayout* mLayout; // at 0x4
    u32 mUNK_0x08;        // at 0x8
    u32 mUNK_0x0C;        // at 0xC
    u32 mUNK_0x10;        // at 0x10
    u32 mUNK_0x14;        // at 0x14
    u32 mUNK_0x18;        // at 0x18
    Anm mAnm[3];          // at 0x1C
    void* mUtlCursor;     //! At 0x70. RPUtlLytFrameCursor is not defined yet.
    u32 mUNK_0x74;        // at 0x74
    bool mUNK_0x78;       // at 0x78
    u8 mPAD_0x79[4];
    bool mUNK_0x7D; // at 0x7D
    bool mUNK_0x7E; // at 0x7E
    bool mUNK_0x7F; // at 0x7F
    u8 mPAD_0x80[8];
};

//! @}

#endif
