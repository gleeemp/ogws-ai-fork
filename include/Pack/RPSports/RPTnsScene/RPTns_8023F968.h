#ifndef RP_SPORTS_TNS_8023F968_H
#define RP_SPORTS_TNS_8023F968_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

//! @addtogroup rp_tns_scene
//! @{

struct Unk8023F968Ring;

/**
 * @brief Object prefix of the tennis scene widgets, vtable __vt__11Unk8023F968
 *
 * Its constructor runs RP_DEBUG_STUB_2's constructor and then stores this
 * class's vtable. Its deleting destructor calls RP_DEBUG_STUB_2's destructor
 * with freeFlag 0, so it is the class between the widgets and
 * RP_DEBUG_STUB_2.
 *
 * TODO(fork): v0..v5 are placeholder names; nothing in the binary names the
 * virtual functions yet.
 */
class Unk8023F968 : public RP_DEBUG_STUB_2 {
public:
    Unk8023F968();
    virtual ~Unk8023F968() {} // at 0x8

    virtual void v0(); // at 0x0C
    virtual void v1(); // at 0x10
    virtual void v2(); // at 0x14
    virtual void v3(); // at 0x18
    virtual void v4(); // at 0x1C
    //! Takes one argument: RPTns_8023F660 forwards its own through this slot.
    virtual void v5(void* pArg); // at 0x20

public:
    s32 mState; // at 0x4
};

/**
 * @brief Object built by its constructor, vtable __vt__11Unk803C4B30
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. The
 * caller in RPTns_80214B64 allocates 0x30 bytes and stores it at 0x30 of its
 * context.
 */
class Unk803C4B30 : public RP_DEBUG_STUB_2 {
public:
    Unk803C4B30();
    virtual ~Unk803C4B30(); // at 0x8

public:
    Unk8023F968Ring* mpRing; // at 0x4
    void* mUnk8;             // at 0x8
    void* mUnkC;             // at 0xC
    void* mUnk10;            // at 0x10
    void* mUnk14;            // at 0x14
    void* mUnk18;            // at 0x18
    void* mUnk1C;            // at 0x1C
    void* mUnk20;            // at 0x20
    void* mUnk24;            // at 0x24
    void* mUnk28;            // at 0x28
    void* mUnk2C;            // at 0x2C
};

//! @}

#endif
