#ifndef RP_SPORTS_BSB_80275710_H
#define RP_SPORTS_BSB_80275710_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlObject.h>

// Forward declarations
class Unk8027B9C0Obj;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Shows a speed on the layout for some time, vtable 803C66F8
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk803C66F8 : public Unk803C17F8 {
public:
    Unk803C66F8();

    virtual ~Unk803C66F8(); // at 0x8
    virtual void create();  // at 0xC
    virtual void init();    // at 0x10
    virtual void reset();   // at 0x14
    virtual int calc();     // at 0x18
    virtual int draw();     // at 0x1C
    virtual void VF_0x24(); // at 0x24

    //! Sets what to show and for how long
    void start(s32 index, s32 value, s32 duration, f32 time) {
        mUnk28 = index;
        mUnk18 = 0;
        mUnk24 = value;
        mUnk1C = duration;
        mUnk20 = time;
    }

public:
    Unk8027B9C0Obj* mpUnk14; // at 0x14
    s32 mUnk18;              // at 0x18
    s32 mUnk1C;              // at 0x1C
    f32 mUnk20;              // at 0x20
    s32 mUnk24;              // at 0x24
    s32 mUnk28;              // at 0x28
    u8 mUnk2C;               // at 0x2C
};

//! @}

#endif
