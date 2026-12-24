#ifndef RP_SPORTS_BSB_802739E0_H
#define RP_SPORTS_BSB_802739E0_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlLyt.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Forward declarations
class RPSysMessage;
class RPUtlLytEntry;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief One message of the game text layout
 *
 * TODO(fork): placeholder name; no symbol in the binary names the struct.
 */
struct RPBsbGameTextMsg {
    RPBsbGameTextMsg(s32 id, s32 type, s32 group, s32 index, f32 delay,
                     f32 time, bool lower)
        : mId(id),
          mType(type),
          mGroup(group),
          mIndex(index),
          mDelay(delay),
          mTime(time),
          mIsLower(lower) {}

    s32 mId;       // at 0x0
    s32 mType;     // at 0x4
    s32 mGroup;    // at 0x8
    s32 mIndex;    // at 0xC
    f32 mDelay;    // at 0x10
    f32 mTime;     // at 0x14
    bool mIsLower; // at 0x18
};

/**
 * @brief One of the texts the layout can show at the same time, vtable
 * 803C65F0
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbGameTextEntry : public Unk803C17F8 {
public:
    RPBsbGameTextEntry();

    virtual ~RPBsbGameTextEntry(); // at 0x8
    virtual void reset();          // at 0x14
    virtual int calc();            // at 0x18
    virtual int draw();            // at 0x1C
    virtual void VF_0x24();        // at 0x24

public:
    s32 mUnk14;               // at 0x14
    f32 mUnk18;               // at 0x18
    u8 mUnk1C;                // at 0x1C
    wchar_t mUnk1E[0x21];     // at 0x1E
    RPBsbGameTextMsg* mpMsg;  // at 0x60
    RPUtlLytEntry* mpAnm;     // at 0x64
    RPSysMessage* mpMessage;  // at 0x68
};

/**
 * @brief Layout with the texts of the game, vtable 803C65C0
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbGameTextLayout : public Unk803C19A8 {
public:
    RPBsbGameTextLayout();

    virtual ~RPBsbGameTextLayout(); // at 0x8
    virtual void create();          // at 0xC
    virtual void init();            // at 0x10
    virtual void reset();           // at 0x14
    virtual int calc();             // at 0x18
    virtual void VF_0x24();         // at 0x24
    virtual void findPanes();       // at 0x28

    //! Finds the text of a message
    const wchar_t* getText(s32 id);

public:
    RPSysMessage* mpMessage;           // at 0x2C
    RPBsbGameTextEntry* mpEntries[10]; // at 0x30
    s32 mUnk58;                        // at 0x58
};

//! @}

#endif
