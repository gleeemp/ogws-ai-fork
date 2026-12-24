#ifndef RP_SPORTS_BSB_8027B7A0_H
#define RP_SPORTS_BSB_8027B7A0_H
#include <Pack/RPUtility/RPUtlLyt.h>
#include <Pack/types_pack.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief One layout entry of the vs-game layouts (0x14 bytes)
 *
 * TODO(fork): placeholder name. RPUtlLytEntry's constructor stores the entry's
 * vtable (__vt__13RPUtlLytEntry, RPUtlLyt.cpp) and clears its animation object
 * at 0x4; fn_801C43E4 stores the layout it came from at 0x8 and allocates the
 * data at 0xC. Only the animation object is read by RPBsbVsGame.cpp, which
 * reaches the members through fn_801C4538's index.
 */
struct Unk8027B9C0Entry {
    void* mpVtbl;             // at 0x0
    RPSysLytAnmObj* mpAnmObj; // at 0x4
    RPSysLayout* mpLayout;    // at 0x8
    char unk0C[0x14 - 0x0C];  // at 0xC
};

/**
 * @brief Layout of the ball speed, its unit, the ball name and the distance
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk8027B9C0Obj : public Unk803C19A8 {
public:
    Unk8027B9C0Obj();

    virtual ~Unk8027B9C0Obj();   // at 0x8
    virtual void create();    // at 0xC
    virtual void init();      // at 0x10
    virtual void reset();     // at 0x14
    virtual int calc();       // at 0x18
    virtual void VF_0x24();   // at 0x24
    virtual void findPanes(); // at 0x28

public:
    f32 mUnk2C; // at 0x2C
};

//! @}

#endif
