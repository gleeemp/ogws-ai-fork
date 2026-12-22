#ifndef RP_SPORTS_8020B340_H
#define RP_SPORTS_8020B340_H
#include <Pack/types_pack.h>

// Forward declarations
class RPSysLayout;
class RPSysLytTextBox;
class RPSysMessage;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Text and layout object of the sports common screens
 * @details 0x98 bytes. Unk803C36C8::create (fn_80211A80) allocates it and
 * stores it at 0x310, Unk803C3470 stores it at 0x314 and the score object at
 * 0x1978; fn_8020B900 is its empty constructor, fn_8020B89C creates its
 * message and fn_8020B6DC its text boxes. The 35 text box pointers are one
 * array: every function indexes it, and the loops walk it in order.
 * TODO(fork): placeholder name; the class is not named in the binary.
 */
class Unk8020B340 {
public:
    //! Text boxes of the two layouts, in the order lbl_803C3528 names them
    RPSysLytTextBox* mpTextBoxes[35]; // at 0x0
    //! Message holder created from sports_message.bmg
    RPSysMessage* mpMessage; // at 0x8C
    //! Layout the first 25 text boxes belong to
    RPSysLayout* mpLayout; // at 0x90
    //! Layout the last 10 text boxes belong to
    RPSysLayout* mpUnk94; // at 0x94
};

//! @}

#endif
