#ifndef RP_SPORTS_BSB_8027A8DC_H
#define RP_SPORTS_BSB_8027A8DC_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlBaseSequence.h>
#include <Pack/RPUtility/RPUtlDohGraphSun.h>
#include <Pack/RPUtility/RPUtlObject.h>

#include <Pack/RPSports/RPBsbScene/RPBsbMotion.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

// Forward declarations
struct RPUtlObjectData;

//! @addtogroup rp_bsb
//! @{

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
 * @brief Sequence that drives the game of the scene (0x94 bytes, vtable
 * 803C6AA0)
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk8027A8DC : public RPUtlBaseSequence, public Unk803C17F8 {
public:
    Unk8027A8DC();

    virtual ~Unk8027A8DC();   // at 0x8
    virtual void calcStart(); // at 0x14
    virtual void create() {}  // at 0x40
    virtual void init();      // at 0x44
    virtual void reset();     // at 0x48
    virtual int calc();       // at 0x4C
    virtual int draw();       // at 0x50
    virtual int VF_0x20();    // at 0x54
    virtual void VF_0x24();   // at 0x58

    virtual void enterGame(); // at 0x5C
    virtual void calcGame();  // at 0x60
    virtual void enterEnd();  // at 0x64
    virtual void calcEnd();   // at 0x68

    inline void updateMotions();

public:
    RPUtlSequenceState<Unk8027A8DC> mGameState; // at 0x40
    RPUtlSequenceState<Unk8027A8DC> mEndState;  // at 0x60
    f32 mUnk80;                                 // at 0x80
    MotionObj* mp84;                            // at 0x84 (two entries)
    Unk8027A8DCGame* mp88;                      // at 0x88
    Unk8027A8DCController* mp8C;                // at 0x8C
    RPUtlDohGraphSun* mp90;                     // at 0x90
};

//! @}

#endif
