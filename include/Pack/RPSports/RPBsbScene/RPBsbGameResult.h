#ifndef RP_SPORTS_BSB_GAME_RESULT_H
#define RP_SPORTS_BSB_GAME_RESULT_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlLyt.h>

// Forward declarations
struct RPBsbAnmEntry;
class RPBsbGameResultLyt;
class RPSysLytTextBox;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Animation row of the batting layout (vtable lbl_803C75D0, 0x30 bytes)
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk803C75D0 : public Unk803C17F8 {
public:
    /**
     * @brief Constructor
     */
    Unk803C75D0()
        : mUnk14(0), mUnk18(0.0f), mUnk1C(0), mUnk20(0), mpEntry(NULL),
          mpTextBox(NULL), mpOwner(NULL) {}

    virtual ~Unk803C75D0(); // at 0x8
    virtual int calc();     // at 0x18

public:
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
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk803C75A8 : public Unk803C17F8 {
public:
    /**
     * @brief Constructor
     */
    Unk803C75A8()
        : mUnk14(0), mpEntry0(NULL), mpEntry1(NULL), mpPane0(NULL),
          mpPane1(NULL) {}

    virtual ~Unk803C75A8(); // at 0x8
    virtual int calc();     // at 0x18

public:
    s32 mUnk14;                  // at 0x14
    RPBsbAnmEntry* mpEntry0;     // at 0x18
    RPBsbAnmEntry* mpEntry1;     // at 0x1C
    nw4r::lyt::Pane* mpPane0;    // at 0x20
    nw4r::lyt::Pane* mpPane1;    // at 0x24
};

/**
 * @brief Layout wrapper of the batting count and hit display (vtable
 * lbl_803C7578, 0x3C bytes)
 *
 * It adds the three rows this unit drives and the frame timer at 0x38.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbGameResultLyt : public Unk803C19A8 {
public:
    RPBsbGameResultLyt();

    virtual ~RPBsbGameResultLyt(); // at 0x8
    virtual void create();         // at 0xC
    virtual void init();           // at 0x10
    virtual void reset();          // at 0x14
    virtual int calc();            // at 0x18
    virtual void VF_0x24();        // at 0x24
    virtual void findPanes();      // at 0x28

public:
    Unk803C75D0* mpUnk2C;    // at 0x2C
    Unk803C75D0* mpUnk30;    // at 0x30
    Unk803C75A8* mpUnk34;    // at 0x34
    f32 mUnk38;              // at 0x38
};

//! @}

#endif
