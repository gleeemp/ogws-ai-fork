#ifndef RP_SPORTS_BSB_80275104_H
#define RP_SPORTS_BSB_80275104_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlObject.h>
#include <Pack/RPUtility/RPUtlVec3.h>

// Forward declarations
class Unk8026F128;
class Unk8027B9C0Obj;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Counter of the distance to a moving point, vtable 803C66A8
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk803C66A8 : public Unk803C17F8 {
public:
    /**
     * @brief Constructor
     *
     * @param pMotion Owner of the moving point
     * @param rPos Start of the measured distance
     * @param scale Count per unit of distance
     */
    Unk803C66A8(Unk8026F128* pMotion, const RPUtlVec3& rPos, f32 scale);

    virtual ~Unk803C66A8(); // at 0x8
    virtual void create();  // at 0xC
    virtual void init();    // at 0x10
    virtual void reset();   // at 0x14
    virtual int calc();     // at 0x18
    virtual int draw();     // at 0x1C
    virtual void VF_0x24(); // at 0x24

public:
    Unk8027B9C0Obj* mpUnk14; // at 0x14
    s32 mUnk18;              // at 0x18
    f32 mUnk1C;              // at 0x1C
    f32 mUnk20;              // at 0x20
    s32 mUnk24;              // at 0x24
    Unk8026F128* mpUnk28;    // at 0x28
    RPUtlVec3 mUnk2C;        // at 0x2C
};

//! @}

#endif
