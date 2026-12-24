#ifndef RP_SPORTS_BSB_8028BFD0_H
#define RP_SPORTS_BSB_8028BFD0_H
#include <Pack/RPUtility/RPUtlLyt.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Layout that introduces the batter: name, batting order and results
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk8028C39C : public Unk803C19A8 {
public:
    Unk8028C39C();

    virtual ~Unk8028C39C();   // at 0x8
    virtual void create();    // at 0xC
    virtual void init();      // at 0x10
    virtual void reset();     // at 0x14
    virtual int calc();       // at 0x18
    virtual int draw();       // at 0x1C
    virtual void VF_0x24();   // at 0x24
    virtual void findPanes(); // at 0x28

public:
    f32 mUnk2C;  // at 0x2C
    s32 mState;  // at 0x30
    s32 mPlayer; // at 0x34
    u8 mUnk38;   // at 0x38
    u8 mUnk39;   // at 0x39
};

//! @}

#endif
