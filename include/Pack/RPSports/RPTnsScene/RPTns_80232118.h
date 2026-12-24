#ifndef RP_TNS_SCENE_80232118_H
#define RP_TNS_SCENE_80232118_H
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
class RPGrpScreen;
class Unk803C42D0;
struct Unk8023C1C8Target;

/**
 * @brief Scene node with an owner word, vtable lbl_803C4668
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor runs the RP_DEBUG_STUB_2 constructor and clears the
 * word at 0x4, and the sixteen slots of its vtable are the ones this scene's
 * objects override; RPTns_8023A484, RPTns_8023A7D4, RPTns_80222B40,
 * RPTns_8023D650 and the other units of the directory run its constructor to
 * build their own node classes. The class's own empty destructor is emitted
 * in RPTns_80222B40 (fn_80225460); the inline copy its derived classes use so
 * their deleting destructors keep the base's check of this lives in
 * RPTns_80232118_inline.h.
 */
class Unk803C4668 : public RP_DEBUG_STUB_2 {
public:
    /**
     * @brief Constructor
     */
    Unk803C4668();

    virtual ~Unk803C4668(); // at 0x8
    virtual void unk0C();     // at 0xC
    virtual void unk10();     // at 0x10
    virtual void unk14();     // at 0x14
    virtual void unk18();     // at 0x18
    virtual void unk1C();     // at 0x1C
    virtual void unk20();     // at 0x20
    virtual void unk24();     // at 0x24
    virtual void unk28();     // at 0x28
    virtual void unk2C();     // at 0x2C
    virtual void unk30();     // at 0x30
    virtual void unk34(Unk8023C1C8Target* pTarget, s32 flag); // at 0x34
    virtual void unk38();     // at 0x38
    virtual void unk3C();     // at 0x3C
    virtual void unk40();     // at 0x40

public:
    void* mpUnk04; // at 0x4
};

/**
 * @brief Node whose destructor RPTns_80232118 emits, vtable lbl_803C4658
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * vtable (lbl_803C4658) holds this unit's `fn_8023289C` and nothing else, so
 * the class adds no virtual of its own over RP_DEBUG_STUB_2 and has no
 * subclass in the tree; the destructor body is empty in the binary (it calls
 * the base destructor with freeFlag 0 and frees on a positive flag alone).
 */
class Unk803C4658 : public RP_DEBUG_STUB_2 {
public:
    Unk803C4658();
    virtual ~Unk803C4658(); // at 0x8

public:
    RPGrpScreen* mpScreens[5]; // at 0x4
    Unk803C42D0* mpUnk18;      // at 0x18
    Unk803C42D0* mpUnk1C;      // at 0x1C
    s32 mUnk20;                // at 0x20
    char unk24[0x3C - 0x24];   // at 0x24
};

struct TListNodeList; // see RPTns_80232A84.h

/**
 * @brief Node whose destructor RPTns_80232118 emits, vtable lbl_803C46B0
 *
 * TODO(fork): placeholder name; same evidence as Unk803C4658. Its vtable
 * (lbl_803C46B0) holds this unit's `fn_80233648` and nothing else.
 */
class Unk803C46B0 : public RP_DEBUG_STUB_2 {
public:
    Unk803C46B0();
    virtual ~Unk803C46B0(); // at 0x8

public:
    void* mpEntries[9]; // at 0x4
    void* mpSlots[9];   // at 0x28
    TListNodeList* mpList; // at 0x4C
};

//! @}

#endif
