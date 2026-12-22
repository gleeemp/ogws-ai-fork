#ifndef RP_SPORTS_BSB_GAME_RESULT_H
#define RP_SPORTS_BSB_GAME_RESULT_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>

// Forward declarations
class RPBsbAnmEntry;
class RPBsbGameResultLyt;
class RPSysLytTextBox;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Animation row of the batting layout (vtable lbl_803C75D0, 0x30 bytes)
 *
 * The constructor is the unit's own: it calls the object node's constructor
 * and then stores this row's vtable, which the original class hierarchy made
 * the compiler do.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 * RPBsb_80287E04.cpp views the same objects as its RPBsbCountTextObj, whose
 * 0x18 slot is the state machine fn_8028A424.
 */
class Unk803C75D0 {
public:
    /**
     * @brief Constructor
     */
    Unk803C75D0();

public:
    void* mpVTable;             // at 0x0
    char unk04[0x14 - 0x04];    // at 0x4
    s32 mUnk14;                 // at 0x14
    f32 mUnk18;                 // at 0x18
    s32 mUnk1C;                 // at 0x1C
    s32 mUnk20;                 // at 0x20
    RPBsbAnmEntry* mpEntry;     // at 0x24
    RPSysLytTextBox* mpTextBox; // at 0x28
    RPBsbGameResultLyt* mpOwner; // at 0x2C
};

/**
 * @brief Hit text pair of the batting layout (vtable lbl_803C75A8, 0x28 bytes)
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class. Its
 * deleting destructor is fn_8028A3CC and its 0x18 slot is the state machine
 * fn_8028A2E8, which RPBsb_80287E04.cpp views as its RPBsbLytSeqObj.
 */
class Unk803C75A8 {
public:
    /**
     * @brief Constructor
     */
    Unk803C75A8();

public:
    void* mpVTable;              // at 0x0
    char unk04[0x14 - 0x04];     // at 0x4
    s32 mUnk14;                  // at 0x14
    RPBsbAnmEntry* mpEntry0;     // at 0x18
    RPBsbAnmEntry* mpEntry1;     // at 0x1C
    RPSysLytTextBox* mpTextBox0; // at 0x20
    RPSysLytTextBox* mpTextBox1; // at 0x24
};

/**
 * @brief Layout wrapper of the batting count and hit display (vtable
 * lbl_803C7578, 0x3C bytes)
 *
 * It extends the layout wrapper RPUtlLyt.cpp implements (Unk803C19A8 is its
 * view: constructor fn_801C46AC, layout at 0x18) and adds the three rows this
 * unit drives and the frame timer at 0x38.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbGameResultLyt : public Unk803C19A8 {
public:
    virtual ~RPBsbGameResultLyt(); // at 0x8
    //! Retail's tenth slot, left NULL
    virtual void VF_0x2C(); // at 0x2C

public:
    //! RPUtlLyt's entry and pane arrays (RPUtlLyt.cpp), not used here
    char unk1C[0x2C - 0x1C]; // at 0x1C
    Unk803C75D0* mpUnk2C;    // at 0x2C
    Unk803C75D0* mpUnk30;    // at 0x30
    Unk803C75A8* mpUnk34;    // at 0x34
    f32 mUnk38;              // at 0x38
};

//! @}

#endif
