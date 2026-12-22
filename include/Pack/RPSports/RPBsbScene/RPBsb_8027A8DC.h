#ifndef RP_SPORTS_BSB_8027A8DC_H
#define RP_SPORTS_BSB_8027A8DC_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlDohGraphSun.h>

#include <Pack/RPSports/RPBsbScene/RPBsbMotion.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

// Forward declarations
struct RPUtlObjectData;
class Unk8027A8DC;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Callback sub-object the scene object holds at 0x40 and 0x60 (0x20
 * bytes)
 *
 * Its table is lbl_803C6B0C: slot 0 is the deleting destructor fn_8027B1CC and
 * slots 1 and 2 are fn_8027B20C and fn_8027B23C, which call the member
 * function stored here on the object stored here. The Unk8027A8DC constructor
 * (fn_8027B020) stores the scene object at 0x4 and two pmfs onto its virtual
 * functions (vtable offsets 0x5C..0x68) in the two member pointers.
 *
 * TODO(fork): placeholder name. The table pointer is a plain member because
 * the constructor writes it by hand; only the slots this unit implements are
 * described, and the deleting destructor is still a free function.
 */
struct Unk8027B20C {
    void* mpVTable;                   // at 0x0
    Unk8027A8DC* mpObj;               // at 0x4
    void (Unk8027A8DC::*mpCallback)(); // at 0x8
    void (Unk8027A8DC::*mpUpdate)();   // at 0x14
};

/**
 * @brief Common interface of the four game objects the factory at RPBsb_8027AE18.cpp builds
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class. The
 * four game classes (0x2C0, 0x238, 0x1E8 and 0x290 bytes) have different
 * tables but share the entries at 0x0C, 0x10, 0x2C, 0x30, 0x40, 0x54..0x70 and
 * 0x84..0x90, so a common base declares the slots. Only the slots this unit
 * calls carry a signature (0x18 takes the setup argument the factory hands
 * over, 0x24 returns an int and takes the frame delta, 0x4C returns the
 * controller value); the rest are numbered by their offset. The word at 0x140
 * is the one the factory stores the scene root lbl_804BF694 into; the member
 * stands for the shared prefix of the four objects, which each of them
 * otherwise declares in its own header.
 */
class Unk8027A8DCGame {
public:
    char unk00[0x28]; // at 0x0

    virtual void unk08();      // at 0x08
    virtual void unk0C();      // at 0x0C
    virtual void unk10();      // at 0x10
    virtual void unk14();      // at 0x14
    virtual void unk18(RPBsbTimer* pArg); // at 0x18
    virtual void unk1C();      // at 0x1C
    virtual void unk20();      // at 0x20
    virtual s32 unk24(f32 value); // at 0x24
    virtual void unk28();      // at 0x28
    virtual void unk2C();      // at 0x2C
    virtual void unk30();      // at 0x30
    virtual void unk34();      // at 0x34
    virtual void unk38();      // at 0x38
    virtual void unk3C();      // at 0x3C
    virtual void unk40();      // at 0x40
    virtual void unk44();      // at 0x44
    virtual void unk48();      // at 0x48
    virtual u32 unk4C();       // at 0x4C
    virtual void unk50();      // at 0x50

    //! Members the four game objects hold at the same offsets
    char unkGap2C[0x140 - 0x2C]; // at 0x2C
    //! Scene root the factory stores (lbl_804BF694); the sibling unit
    //! RPBsb_8024F1FC.cpp passes the same word to the RPSysScene fade methods
    RPUtlObjectData* mpUnk140; // at 0x140
};

/**
 * @brief Object at the scene object's 0x8C (the factory allocates 0x84 bytes)
 *
 * TODO(fork): placeholder name; the constructor fn_80258134 has no decompiled
 * owner. Only the five slots this unit calls are declared.
 */
class Unk8027A8DCController {
public:
    virtual void unk08(); // at 0x08
    virtual void unk0C(); // at 0x0C
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
    virtual void unk28(); // at 0x28
    virtual void unk2C(); // at 0x2C
    virtual void unk30(); // at 0x30
};

/**
 * @brief Scene object this unit drives (0x94 bytes)
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class. The
 * constructor fn_8027B020 (RPBsb_8027B020.cpp) stores three tables: the one at
 * 0x28 (lbl_803C6AA0) whose slot 0x0C this unit calls, a secondary section at
 * 0x2C, and lbl_803C6B0C at 0x40. The 0x28-byte prefix is the base the
 * constructor builds first (fn_801C4994); the slots below are lbl_803C6AA0's
 * entries 0x08..0x68 in order, and the ones this unit implements are the
 * functions of RPBsb_8027A8DC.cpp. The object at 0x2C is the object node
 * fn_801BFD20 steps (RPUtlObjectData shape), the 0x40 pointer belongs to
 * another node (fn_801C48F4 keeps the pointer at 0x4), and the members from
 * 0x80 are the ones the unit drives.
 */
class Unk8027A8DC {
public:
    char unk00[0x28]; // at 0x0

    virtual ~Unk8027A8DC();    // at 0x08
    virtual void unk0C();      // at 0x0C
    virtual void unk10();      // at 0x10
    virtual void unk14();      // at 0x14
    virtual void unk18();      // at 0x18
    virtual void unk1C();      // at 0x1C
    virtual void unk20();      // at 0x20
    virtual void unk24();      // at 0x24
    virtual void unk28();      // at 0x28
    virtual void unk2C();      // at 0x2C
    virtual void unk30();      // at 0x30
    virtual void unk34();      // at 0x34
    virtual void unk38();      // at 0x38
    virtual void unk3C();      // at 0x3C
    virtual void unk40();      // at 0x40
    virtual void unk44();      // at 0x44
    virtual void unk48();      // at 0x48
    virtual void unk4C();      // at 0x4C
    virtual void unk50();      // at 0x50
    virtual void unk54();      // at 0x54
    virtual void unk58();      // at 0x58
    virtual void unk5C();      // at 0x5C
    virtual void unk60();      // at 0x60
    virtual void unk64();      // at 0x64
    virtual void unk68();      // at 0x68

    //! Object node fn_801BFD20 steps and fn_801BFD48 flags; its table is the
    //! thunk group the constructor stores at 0x2C (fn_8027B294.. subtract 0x2C)
    Unk803C17F8 mNode;      // at 0x2C
    Unk8027B20C mCallback0; // at 0x40
    Unk8027B20C mCallback1; // at 0x60
    f32 mUnk80;             // at 0x80
    MotionObj* mp84;         // at 0x84 (two entries)
    Unk8027A8DCGame* mp88;   // at 0x88
    Unk8027A8DCController* mp8C; // at 0x8C
    RPUtlDohGraphSun* mp90;  // at 0x90
};

//! @}

#endif
