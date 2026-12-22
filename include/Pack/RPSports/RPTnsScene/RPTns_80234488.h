#ifndef RP_TNS_SCENE_80234488_H
#define RP_TNS_SCENE_80234488_H
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Tennis message node, vtable lbl_803C46C0
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor is fn_802336A0 and its only other virtual is fn_80233734,
 * both in RPTns_80232118, and the constructor is the one every node this
 * unit allocates starts with. The destructor is inline and empty, which is
 * what retail's run of two null checks around the base destructor shows
 * (the container destructors below guard each node twice).
 */
class Unk803C46C0 : public RP_DEBUG_STUB_2 {
public:
    Unk803C46C0();
    virtual ~Unk803C46C0() {} // at 0x8
    virtual void unk0C();     // at 0xC
};

/**
 * @brief The node interface the containers below hold, as seen by this unit
 *
 * TODO(fork): placeholder name. Its destructor is declared inline and empty
 * too, and it has no vtable of its own in the binary because no object is
 * ever made of it; it gives the container destructors the second null check
 * retail has around every node. The node classes that override the slot at
 * 0xC are the ones in the neighbouring units.
 */
class Unk803C46C0Node : public Unk803C46C0 {
public:
    virtual ~Unk803C46C0Node() {} // at 0x8
};

/**
 * @brief Message nodes whose destructor is this unit's, by the address of
 * their vtable
 */
class Unk803C4900 : public Unk803C46C0 {
public:
    virtual ~Unk803C4900(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4910 : public Unk803C46C0 {
public:
    virtual ~Unk803C4910(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4920 : public Unk803C46C0 {
public:
    virtual ~Unk803C4920(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4930 : public Unk803C46C0 {
public:
    virtual ~Unk803C4930(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4768 : public Unk803C46C0 {
public:
    virtual ~Unk803C4768(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4778 : public Unk803C46C0 {
public:
    virtual ~Unk803C4778(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4788 : public Unk803C46C0 {
public:
    virtual ~Unk803C4788(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4798 : public Unk803C46C0 {
public:
    virtual ~Unk803C4798(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C47A8 : public Unk803C46C0 {
public:
    virtual ~Unk803C47A8(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C47B8 : public Unk803C46C0 {
public:
    virtual ~Unk803C47B8(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C47C8 : public Unk803C46C0 {
public:
    virtual ~Unk803C47C8(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C47D8 : public Unk803C46C0 {
public:
    virtual ~Unk803C47D8(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C47E8 : public Unk803C46C0 {
public:
    virtual ~Unk803C47E8(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C47F8 : public Unk803C46C0 {
public:
    virtual ~Unk803C47F8(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4808 : public Unk803C46C0 {
public:
    virtual ~Unk803C4808(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4818 : public Unk803C46C0 {
public:
    virtual ~Unk803C4818(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4828 : public Unk803C46C0 {
public:
    virtual ~Unk803C4828(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4838 : public Unk803C46C0 {
public:
    virtual ~Unk803C4838(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4848 : public Unk803C46C0 {
public:
    virtual ~Unk803C4848(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4858 : public Unk803C46C0 {
public:
    virtual ~Unk803C4858(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4868 : public Unk803C46C0 {
public:
    virtual ~Unk803C4868(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4878 : public Unk803C46C0 {
public:
    virtual ~Unk803C4878(); // at 0x8
    virtual void unk0C(); // at 0xC
};

class Unk803C4888 : public Unk803C46C0 {
public:
    virtual ~Unk803C4888(); // at 0x8
    virtual void unk0C(); // at 0xC
};

/**
 * @brief Node containers, by the address of their vtable
 *
 * TODO(fork): placeholder names; the constructor in this unit allocates each
 * one and the number of nodes it builds (4 + 4 * the size it allocates) is
 * the only thing that tells them apart.
 */
class Unk803C4720 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C4720(); // at 0x8
    Unk803C46C0Node mUnk4; // at 0x4
    Unk803C46C0Node mUnk8; // at 0x8
    Unk803C46C0Node mUnkC; // at 0xC
    Unk803C46C0Node mUnk10; // at 0x10
    Unk803C46C0Node mUnk14; // at 0x14
};

class Unk803C472C : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C472C(); // at 0x8
    Unk803C46C0Node mUnk4; // at 0x4
    Unk803C46C0Node mUnk8; // at 0x8
    Unk803C46C0Node mUnkC; // at 0xC
    Unk803C46C0Node mUnk10; // at 0x10
    Unk803C46C0Node mUnk14; // at 0x14
};

class Unk803C4738 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C4738(); // at 0x8
    Unk803C46C0Node mUnk4; // at 0x4
    Unk803C46C0Node mUnk8; // at 0x8
    Unk803C46C0Node mUnkC; // at 0xC
    Unk803C46C0Node mUnk10; // at 0x10
    Unk803C46C0Node mUnk14; // at 0x14
};

class Unk803C4744 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C4744(); // at 0x8
    Unk803C46C0Node mUnk4; // at 0x4
    Unk803C46C0Node mUnk8; // at 0x8
    Unk803C46C0Node mUnkC; // at 0xC
    Unk803C46C0Node mUnk10; // at 0x10
    Unk803C46C0Node mUnk14; // at 0x14
    Unk803C46C0Node mUnk18; // at 0x18
    Unk803C46C0Node mUnk1C; // at 0x1C
    Unk803C46C0Node mUnk20; // at 0x20
};

class Unk803C4750 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C4750(); // at 0x8
    Unk803C46C0Node mUnk4; // at 0x4
    Unk803C46C0Node mUnk8; // at 0x8
    Unk803C46C0Node mUnkC; // at 0xC
    Unk803C46C0Node mUnk10; // at 0x10
    Unk803C46C0Node mUnk14; // at 0x14
    Unk803C46C0Node mUnk18; // at 0x18
};

class Unk803C475C : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C475C(); // at 0x8
};

/**
 * @brief Node whose destructor no vtable and no data object points at
 *
 * TODO(fork): placeholder name. Retail destroys it exactly like the nodes
 * above, so it derives from the node class here.
 */
class Unk802349DC : public Unk803C46C0 {
public:
    virtual ~Unk802349DC(); // at 0x8
};

//! @}

#endif
