#ifndef RP_SPORTS_BSB_80274934_H
#define RP_SPORTS_BSB_80274934_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlObject.h>

// Forward declarations
class Unk8027BE84Obj;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Drives the layout of one kind of request, vtable 803C6630
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbState : public Unk803C17F8 {
public:
    RPBsbState();

    virtual ~RPBsbState();  // at 0x8
    virtual void create();  // at 0xC
    virtual void init();    // at 0x10
    virtual void reset();   // at 0x14
    virtual int calc();     // at 0x18
    virtual int draw();     // at 0x1C
    virtual void VF_0x24(); // at 0x24

public:
    Unk8027BE84Obj* mpUnk14; // at 0x14
    s32 mMode;               // at 0x18
    f32 mFrame;              // at 0x1C
    s32 mRequest;            // at 0x20
};

//! @}

#endif
