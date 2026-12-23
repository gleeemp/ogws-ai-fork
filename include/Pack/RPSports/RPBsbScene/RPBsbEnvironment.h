#ifndef RP_SPORTS_BSB_ENVIRONMENT_H
#define RP_SPORTS_BSB_ENVIRONMENT_H
#include <Pack/types_pack.h>

// Forward declarations
class RPGrpCamera;
class RPGrpScreen;
class RPBsbEnvironment;
namespace EGG {
class Screen;
}

/**
 * @brief Callback block of the environment (0x20 bytes)
 *
 * TODO(fork): placeholder name; its vtable is lbl_803C7210 and it forwards the
 * two member function pointers to the object at 0x4.
 */
struct RPBsbCallbackBlock {
    void* mpVTable;                          // at 0x0
    RPBsbEnvironment* mpTarget;              // at 0x4
    void (RPBsbEnvironment::*mpCallback)();  // at 0x8
    void (RPBsbEnvironment::*mpUpdate)();    // at 0x14
};

/**
 * @brief Data members of the environment before 0xAC
 *
 * TODO(fork): placeholder names. The node at 0x2C is the 0x14-byte base
 * constructed by fn_801BFE4C and the three callback blocks start at 0x40.
 */
struct RPBsbEnvironmentParts {
    void* mpNodeVTable;               // at 0x2C
    void* mpNodePrev;                 // at 0x30
    void* mpNodeNext;                 // at 0x34
    s32 mNodeKey;                     // at 0x38
    s32 mNodeState;                   // at 0x3C
    RPBsbCallbackBlock mCallbacks[3]; // at 0x40
    u32 mUnkA0;                       // at 0xA0
    f32 mUnkA4;                       // at 0xA4
    u32 mUnkA8;                       // at 0xA8
};

/**
 * @brief Screen rectangle keyframe of the environment (8 bytes)
 *
 * TODO(fork): placeholder name; the fields hold the screen centre and size
 * that the environment interpolates between two keyframes.
 */
struct RPBsbScreenRect {
    s16 centerX; // at 0x0
    s16 centerY; // at 0x2
    u16 width;   // at 0x4
    u16 height;  // at 0x6
};

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Sports Pack baseball environment object
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class. The
 * vtable pointer sits at 0x28 (MWCC places it after the data declared before
 * the first virtual), the cameras are at 0xB0/0xB4 and the screens at
 * 0xB8/0xBC, as the constructor at fn_80285398 shows.
 */
class RPBsbEnvironment {
public:
    char unk00[0x28]; // at 0x0

    virtual ~RPBsbEnvironment(); // at 0x8
    virtual void unk0C();        // at 0xC
    virtual void unk10();        // at 0x10
    virtual void unk14();        // at 0x14
    virtual void unk18();        // at 0x18
    virtual void unk1C();        // at 0x1C
    virtual void unk20();        // at 0x20
    virtual void unk24();        // at 0x24
    virtual void unk28();        // at 0x28
    virtual void unk2C();        // at 0x2C
    virtual void unk30();        // at 0x30
    virtual void unk34();        // at 0x34
    virtual void unk38();        // at 0x38
    virtual void unk3C();        // at 0x3C
    virtual void unk40();        // at 0x40
    virtual void unk44();        // at 0x44
    virtual void unk48();        // at 0x48
    virtual void unk4C();        // at 0x4C
    virtual void unk50();        // at 0x50
    virtual void unk54();        // at 0x54
    virtual void unk58();        // at 0x58
    virtual void unk5C();        // at 0x5C
    virtual void unk60();        // at 0x60
    virtual void unk64();        // at 0x64
    virtual void unk68();        // at 0x68
    virtual void unk6C();        // at 0x6C

    union {
        char mUnk2C[0xAC - 0x2C]; // at 0x2C
        RPBsbEnvironmentParts mParts;
    };
    u8 mUnkAC;               // at 0xAC
    RPGrpCamera* mpCamera0;  // at 0xB0
    RPGrpCamera* mpCamera1;  // at 0xB4
    RPGrpScreen* mpScreens[3]; // at 0xB8
    union {
        u16 mUnkC4[8]; // at 0xC4
        struct {
            RPBsbScreenRect mCurrent;  // at 0xC4
            RPBsbScreenRect mPrevious; // at 0xCC
        } mRects;
    };
};

//! @}

#endif
