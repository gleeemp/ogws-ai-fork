#ifndef RP_TNS_SCENE_80225530_H
#define RP_TNS_SCENE_80225530_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>

// Forward declarations
class RPGrpModel;
class RPSysEffect;
class RPSysKokeshi;
class RPSysKokeshiGenInfo;

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief One of the three objects at 0x4C, 0x50 and 0x54 of Unk803C4230
 *
 * TODO(fork): placeholder; the constructor allocates each of them with
 * operator new(0x44) and calls fn_801BE444, and the binary names neither the
 * class nor fn_801BE444. The word at 0x4 holds a model: fn_8022775C stores one
 * there and fn_8022750C calls RPGrpModel methods on it.
 */
struct Unk803C4230Node {
    char unk00[0x4];          // at 0x0
    RPGrpModel* mpModel;      // at 0x4
    char unk08[0x44 - 0x8];   // at 0x8
};

/**
 * @brief Object the scene object takes as its third constructor argument
 *
 * TODO(fork): placeholder; RPTns_8024B734 hands its constructor the pointer at
 * 0xE8 of the object it builds, which the constructor keeps at 0xAC.
 * fn_80225C60 is the only reader: it tests the word at 0x14. Nothing in the
 * binary names the class.
 */
struct Unk803C4230Owner {
    char unk00[0x14]; // at 0x0
    s32 mUnk14;       // at 0x14
};

/**
 * @brief One pose the trial keeps in its four-entry history
 */
struct UnkTns80225A00Entry {
    s32 field_00; // at 0x0
    s32 field_04; // at 0x4
    f32 field_08; // at 0x8
    Unk8022C11C anm; // at 0xC
    f32 field_1C; // at 0x1C
    f32 field_20; // at 0x20
};

/**
 * @brief Scene object with the kokeshi and the four trial nodes, vtable
 * lbl_803C4230
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_80227778 runs the Unk803C3998 constructor, stores this
 * vtable, allocates the object at 0x48 (0xB4 bytes, RPSysKokeshi), the three
 * 0x44-byte objects at 0x4C, 0x50 and 0x54 (fn_801BE444) and the four
 * 0x24-byte nodes from 0xD4 to 0x164 (fn_8022C11C), and keeps its third
 * argument at 0xAC. The vtable gives the overridden slots: fn_802273AC at
 * 0xC, fn_80226DA0 at 0x18, fn_80226D58 at 0x1C, fn_80226D4C at 0x20,
 * fn_80226D00 at 0x24 and fn_80226BCC at 0x28; 0x10 and 0x14 stay
 * Unk803C3998's.
 */
class Unk803C4230 : public Unk803C3998 {
public:
    /**
     * @brief Constructor
     *
     * @param pGenInfo Mii generation parameters
     * @param pOwner Owner handed in by the caller
     */
    Unk803C4230(const RPSysKokeshiGenInfo* pGenInfo, Unk803C4230Owner* pOwner);

    virtual ~Unk803C4230(); // at 0x8

    virtual void unk0C(); // at 0xC
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(int mode); // at 0x24
    virtual void unk28(); // at 0x28

public:
    RPSysKokeshi* mpKokeshi;       // at 0x48
    Unk803C4230Node* mpUnk4C;      // at 0x4C
    Unk803C4230Node* mpUnk50;      // at 0x50
    Unk803C4230Node* mpUnk54;      // at 0x54
    char unk58[0xAC - 0x58];       // at 0x58
    Unk803C4230Owner* mpUnkAC;     // at 0xAC
    s32 mUnkB0;                   // at 0xB0
    f32 mUnkB4;                   // at 0xB4
    s32 mUnkB8;                   // at 0xB8
    s32 mUnkBC;                   // at 0xBC
    u16 mJointIndex0;             // at 0xC0
    u16 mJointIndex1;             // at 0xC2
    char unkC4[0xC8 - 0xC4];       // at 0xC4
    RPSysEffect* mpEffects[2];     // at 0xC8
    char unkD0[0xD4 - 0xD0];       // at 0xD0
    UnkTns80225A00Entry mHistory[4]; // at 0xD4
};

//! @}

#endif
