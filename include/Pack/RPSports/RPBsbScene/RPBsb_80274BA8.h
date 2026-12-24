#ifndef RP_SPORTS_BSB_80274BA8_H
#define RP_SPORTS_BSB_80274BA8_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlObject.h>

// Forward declarations
struct Unk8027C2F0Obj;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Object whose words the timer group follows
 *
 * The words at 0x4, 0x8 and 0xC are the values its update compares with the
 * three timers, and the word at 0x60 goes to the layout.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
struct RPBsbTimerGroupMgr {
    char unk00[0x4];         // at 0x0
    s32 mUnk04;              // at 0x4
    s32 mUnk08;              // at 0x8
    s32 mUnk0C;              // at 0xC
    char unk10[0x60 - 0x10]; // at 0x10
    u32 mUnk60;              // at 0x60
};

/**
 * @brief Timer that writes one number to the layout when it runs out, vtable
 * 803C6680
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbTimerState : public Unk803C17F8 {
public:
    RPBsbTimerState()
        : mState(0),
          mMode(0),
          mIndex(-1),
          mTimer(0.0f),
          mLimit(0.0f),
          mpDispatch(NULL) {}

    virtual ~RPBsbTimerState(); // at 0x8
    virtual void reset();       // at 0x14
    virtual int calc();         // at 0x18

    //! Starts the timer when the number changed
    void setIndex(s32 index) {
        if (mIndex != index) {
            mState = 1;
            mTimer = 0.0f;
            mIndex = index;
        }
    }

public:
    s32 mState;                 // at 0x14
    s32 mMode;                  // at 0x18
    s32 mIndex;                 // at 0x1C
    f32 mTimer;                 // at 0x20
    f32 mLimit;                 // at 0x24
    Unk8027C2F0Obj* mpDispatch; // at 0x28
};

/**
 * @brief Owner of three RPBsbTimerState, vtable 803C6658
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbTimerGroup : public Unk803C17F8 {
public:
    /**
     * @brief Constructor
     *
     * @param pMgr Object whose words the timers follow
     */
    RPBsbTimerGroup(RPBsbTimerGroupMgr* pMgr);

    virtual ~RPBsbTimerGroup(); // at 0x8
    virtual void create();      // at 0xC
    virtual void init();        // at 0x10
    virtual void reset();       // at 0x14
    virtual int calc();         // at 0x18
    virtual int draw();         // at 0x1C
    virtual void VF_0x24();     // at 0x24

public:
    s32 mUnk14;                // at 0x14
    s32 mUnk18;                // at 0x18
    u32 mUnk1C;                // at 0x1C
    u32 mUnk20;                // at 0x20
    f32 mUnk24;                // at 0x24
    RPBsbTimerGroupMgr* mpMgr; // at 0x28
    Unk8027C2F0Obj* mpUnk2C;   // at 0x2C
    RPBsbTimerState* mpObjs[3]; // at 0x30
};

//! @}

#endif
