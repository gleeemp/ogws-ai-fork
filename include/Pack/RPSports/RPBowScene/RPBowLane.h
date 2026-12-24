#ifndef RP_SPORTS_BOW_LANE_H
#define RP_SPORTS_BOW_LANE_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsKokeshiLyt.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysLytTextBox;
class RPSysMessage;
class RPGrpCaptureTexture;
class RPGrpModel;
class RPGrpScreen;
class RPGrpShadowTexture;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

//! @addtogroup rp_bow
//! @{

// The scorecard lanes: the object the bowling scene keeps in lbl_804BFA00 and the per-lane
// objects it draws. RPBow_8034E974.cpp builds the lane objects, RPBow_8034F710.cpp updates,
// resets, binds and draws them, so their declarations live here rather than in either unit.
// Class names follow RPBowSceneObjects.h: lbl_803CAA20 is the vtable the object's ctor stores.

/**
 * @brief Object one lane of the bowling scene draws
 *
 * Every lane object shares this vtable order (lbl_803CAB40, lbl_803CABA8 and lbl_803CAC10 in
 * RPBow_8031641C's data are three of them), and each lane class overrides the slots it needs.
 * Slot 0x08 is a plain slot in lbl_803CAB40 (fn_803512F8) and the destructor in the lane classes
 * that have one, so it keeps a slot name here.
 */
class IRPBowLaneObj {
public:
    virtual void VF_0x08(); // at 0x8

    /**
     * @brief Binds the lane's resources
     *
     * @param pAccessor Resource accessor holding the lane's archive
     * @param pMessage Message resource of the scorecard
     */
    virtual void VF_0x0C(RPSysLytResAccessor* pAccessor, RPSysMessage* pMessage); // at 0xC

    virtual void VF_0x10();                // at 0x10
    virtual void VF_0x14(void* pTexture);  // at 0x14
    virtual void VF_0x18();                // at 0x18
    virtual void VF_0x1C();                // at 0x1C
    virtual void VF_0x20();                // at 0x20
    virtual void VF_0x24(u8 state);        // at 0x24
    virtual bool VF_0x28();                // at 0x28
    virtual int VF_0x2C();                 // at 0x2C

    u8 unk_04;               // at 0x4
    char unk_05[0x3];        // at 0x5
    u32 unk08;               // at 0x8
    char unk_0C[0xBC8 - 0xC]; // at 0xC
    f32 mUnkBC8;             // at 0xBC8
};

/**
 * @brief State of one lane of the scorecard
 */
struct RPBowLaneEntry {
    IRPBowLaneObj* mpObj;      // at 0x0
    u8 mState;                 // at 0x4
    u8 mFlag;                  // at 0x5
    char unk_06[0x8 - 0x6];    // at 0x6
    s32 mFrame;                // at 0x8
};

/**
 * @brief Object holding the two lane models and their ten matrix pairs
 *
 * 0x3D8 bytes, vtable lbl_803CA9D8: the constructor in RPBow_8031641C allocates
 * 0x3D8 and stores lbl_803CA9D8 at 0x0 and lbl_803CA9D8 + 0x24 at 0x4. The
 * primary vtable continues with ISceneSubObject's slots (VF_0x18,
 * VF_0x1C, VF_0x20) after the three overrides this class adds, and the
 * second vtable is IRPGrpModelCallback's. RPBow_8034E974.cpp's fn_8034F070
 * copies the models' world matrices into mMtx, fn_8034F168 fits the shadow
 * texture to them, and fn_8034F4D0 is the deleting destructor.
 */
class Unk803CA9D8 : public ISceneSubObject, public IRPGrpModelCallback {
public:
    //! Gets the shadow texture of the pins
    RPGrpShadowTexture* GetShadowTexture() const {
        return mpShadowTexture;
    }

    virtual ~Unk803CA9D8(); // at 0x8

    //! ISceneSubObject overrides
    virtual void VF_0x0C();            // at 0xC
    virtual void VF_0x10(void* pArg);  // at 0x10
    virtual void VF_0x14();            // at 0x14

    //! IRPGrpModelCallback override at its vtable offset 0x14
    virtual void EditWorldMtx(RPGrpModel* pModel);

    //! New slot at IRPGrpModelCallback's vtable offset 0x1C
    virtual void VF_0x1C_Model(RPGrpModel* pModel);

    RPGrpModel* mpModels[2];             // at 0x8
    nw4r::math::MTX34 mMtx[10][2];        // at 0x10
    RPGrpShadowTexture* mpShadowTexture; // at 0x3D0
    u32 mUnk3D4;                         // at 0x3D4
};

/**
 * @brief Scorecard lanes of the bowling scene
 *
 * 0x104 bytes, vtable lbl_803CAA20 (RPBow_8031641C's data). fn_803500DC allocates it into
 * lbl_804BFA00, fn_8034FBE8 fills it, and fn_8034F984, fn_8034FA68 and fn_8034FAF4 operate on it.
 */
class Unk803CAA20 {
public:
    /**
     * @brief Constructor
     */
    Unk803CAA20() : mpUnkF0(NULL) {}

    /**
     * @brief Destructor
     */
    virtual ~Unk803CAA20(); // at 0x8

    //! Counts and mode the initialiser fn_8034FBE8 stores; fn_8034F710 compares them
    u8 unk_04;                // at 0x4
    u8 unk_05;                // at 0x5
    u8 unk_06;                // at 0x6
    u8 unk_07;                // at 0x7
    u8 unk_08;                // at 0x8
    char unk_09[0xC - 0x9];   // at 0x9

    //! Lanes the scorecard draws, one entry per lane
    RPBowLaneEntry mLanes[18]; // at 0xC

    //! One accessor per lane archive: bowling.arc, playerIntroduction.arc, BwgGlfScorecard.arc
    RPSysLytResAccessor* mpAccessors[3]; // at 0xE4

    void* mpUnkF0;                          // at 0xF0
    s32 mUnkF4;                             // at 0xF4
    RPGrpScreen* mpScreen;                  // at 0xF8
    RPGrpCaptureTexture* mpCaptureTexture;  // at 0xFC
    s32 mState;                             // at 0x100
};

/**
 * @brief One player's marked frames of a lane, as a bit set
 *
 * fn_80350278 reads 30 bits per word: word @c i/30 holds bit @c i%30.
 */
struct RPBowPlayerMarks {
    u32 mBits[4]; // at 0x0
    s32 mCount;   // at 0x10
};

/**
 * @brief The three players' marks of one lane and its score text box
 *
 * RPBowSceneState holds four lanes of ten of these (the rows a lane shows),
 * and fn_80350278 walks one lane's ten with the row index it displays.
 */
struct RPBowLaneMarks {
    RPBowPlayerMarks mPlayers[3]; // at 0x0
    u8 mFlags[3];                // at 0x3C
    char unk3F[0x44 - 0x3F];      // at 0x3F
    u8 mHasSplit;                // at 0x44
    char unk45[0x48 - 0x45];      // at 0x45
    s32 mScore;                  // at 0x48
};

/**
 * @brief Scene state the bowling lane layouts read
 *
 * A flat view of the bowling scene state: its only known instance is the
 * 0xC68-byte global lbl_804BC218 (symbols.txt), which RPBow_8032EA58.cpp fills
 * at these offsets. Only the fields this unit reads are named; the ranges
 * between them are untouched by it.
 */
struct RPBowSceneState {
    //! Gets the value at unkC50
    s32 GetUnkC50() const {
        return unkC50;
    }

    u8 unk00[0x4];                  // at 0x0
    s32 unk04;                      // at 0x4
    u8 unk08[0x34 - 0x8];            // at 0x8
    u8 unk34;                       // at 0x34
    u8 unk35[0x38 - 0x35];           // at 0x35
    s32 unk38;                      // at 0x38
    RPBowLaneMarks mMarks[4][10];    // at 0x3C
    u8 unkC1C;                      // at 0xC1C
    u8 unkC1D[0xC34 - 0xC1D];        // at 0xC1D
    u8 unkC34;                      // at 0xC34
    u8 unkC35[0xC38 - 0xC35];        // at 0xC35
    s32 unkC38;                     // at 0xC38
    s32 unkC3C;                     // at 0xC3C
    s32 unkC40;                     // at 0xC40
    u8 unkC44;                      // at 0xC44
    u8 unkC45[10];                  // at 0xC45
    u8 unkC4F;                      // at 0xC4F
    s32 unkC50;                     // at 0xC50
    u8 unkC54;                      // at 0xC54
    u8 unkC55;                      // at 0xC55
    u8 unkC56[0xC58 - 0xC56];        // at 0xC56
    s32 unkC58;                     // at 0xC58
    u8 unkC5C;                      // at 0xC5C
    u8 unkC5D[0xC60 - 0xC5D];        // at 0xC5D
    s32 unkC60;                     // at 0xC60
    bool unkC64;                    // at 0xC64
    u8 unkC65[0xC68 - 0xC65];        // at 0xC65
};

/**
 * @brief Count layout of the bowling scene (bwgCount_00)
 *
 * 0xE4 bytes, vtable lbl_803CADC8 (RPBow_8031641C's data): the primary base
 * Unk803C8430 at 0x0 and the IRPSysHostIOSocket base at 0xC. fn_8034FBE8
 * allocates it, and RPBow_80353214.cpp sets it up, resets it and updates it.
 * Its vtable slots are the Unk803C8430 ones; the overrides are still free
 * functions there.
 */
class Unk803CADC8 : public Unk803C8430,
                    public IRPSysHostIOSocket {
public:
    /**
     * @brief Animations and panes of one lane
     */
    struct Lane {
        RPSysLytAnmObj* mpAnmObjs[2];       // at 0x0
        s32 mAnmIndex;                     // at 0x8
        RPSysLytAnmObj* mpColorAnmObjs[5];  // at 0xC
        s32 mColorIndex;                   // at 0x20
        nw4r::lyt::Pane* mpPane;            // at 0x24
    };

public:
    RPSysLayout* mpLayout;       // at 0x10
    s32 mState;                  // at 0x14
    nw4r::lyt::Pane* mpRootPane;  // at 0x18
    Lane mLanes[5];              // at 0x1C
};

/**
 * @brief Lane layout of the bowling scene, 0xBD0 bytes, vtable lbl_803CAB40
 * @details Constructed by fn_8034FBE8 and updated by RPBow_80350F78.cpp.
 */
class Unk803CAB40 : public Unk803C8430, public IRPSysHostIOSocket {
public:
    char unk_10[0xBD0 - 0x10]; // at 0x10
};

/**
 * @brief Lane layout of the bowling scene, 0x44 bytes, vtable lbl_803CABA8
 */
class Unk803CABA8 : public Unk803C8430, public IRPSysHostIOSocket {
public:
    char unk_10[0x44 - 0x10]; // at 0x10
};

/**
 * @brief Lane layout of the bowling scene, 0x78 bytes, vtable lbl_803C1BF0
 */
class Unk803C1BF0 : public Unk803C8430 {
public:
    char unk_0C[0x78 - 0xC]; // at 0xC
};

/**
 * @brief Lane layout of the bowling scene, 0xF8 bytes, vtable lbl_803C1C20
 */
class Unk803C1C20 : public Unk803C8430 {
public:
    char unk_0C[0xF8 - 0xC]; // at 0xC
};

/**
 * @brief Lane layout of the bowling scene, 0x200 bytes, vtable lbl_803CAC10
 */
class Unk803CAC10 : public Unk803C8430, public IRPSysHostIOSocket {
public:
    char unk_10[0x200 - 0x10]; // at 0x10
};

/**
 * @brief Lane layout of the bowling scene, 0x2C bytes, vtable lbl_803CAD78
 */
class Unk803CAD78 : public Unk803C8430 {
public:
    char unk_0C[0x2C - 0xC]; // at 0xC
};

/**
 * @brief Lane layout of the bowling scene, 0x4C bytes, vtable lbl_803CAD48
 */
class Unk803CAD48 : public Unk803C8430 {
public:
    char unk_0C[0x4C - 0xC]; // at 0xC
};

/**
 * @brief Count layout of the bowling scene (bwgCount_01), 0x144 bytes, vtable lbl_803CAE10
 */
class Unk803CAE10 : public Unk803C8430 {
public:
    /**
     * @brief Animations and panes of one lane
     */
    struct Lane {
        RPSysLytAnmObj* mpAnmObjs[4]; // at 0x0
        s32 mColorIndex;              // at 0x10
        nw4r::lyt::Pane* mpBallPane;  // at 0x14
        nw4r::lyt::Pane* mpCheckPane; // at 0x18
    };

public:
    RPSysLayout* mpLayout;       // at 0xC
    s32 mState;                  // at 0x10
    nw4r::lyt::Pane* mpRootPane; // at 0x14
    Lane mLanes[10];             // at 0x18
    RPSysLytTextBox* mpTexts[4]; // at 0x130
    RPSysMessage* mpMessage;     // at 0x140
};

/**
 * @brief Lane layout of the bowling scene, 0x74 bytes, vtable lbl_803CAE60
 */
class Unk803CAE60 : public Unk803C8430, public IRPSysHostIOSocket {
public:
    char unk_10[0x74 - 0x10]; // at 0x10
};

/**
 * @brief Lane layout of the bowling scene, 0x20 bytes, vtable lbl_803CAD18
 */
class Unk803CAD18 : public Unk803C8430 {
public:
    char unk_0C[0x20 - 0xC]; // at 0xC
};

/**
 * @brief Lane layout of the bowling scene, 0x28 bytes, vtable lbl_803CACE8
 */
class Unk803CACE8 : public Unk803C8430 {
public:
    char unk_0C[0x28 - 0xC]; // at 0xC
};

/**
 * @brief Lane layout of the bowling scene, 0x24 bytes, vtable lbl_803C1C70
 */
class Unk803C1C70 : public Unk803C8430 {
public:
    char unk_0C[0x24 - 0xC]; // at 0xC
};

/**
 * @brief Lane layout of the bowling scene, 0x18 bytes, vtable lbl_803CACB8
 */
class Unk803CACB8 : public Unk803C8430 {
public:
    char unk_0C[0x18 - 0xC]; // at 0xC
};

/**
 * @brief Lane layout of the bowling scene, 0x24 bytes, vtable lbl_803CAC88
 */
class Unk803CAC88 : public Unk803C8430 {
public:
    char unk_0C[0x24 - 0xC]; // at 0xC
};

/**
 * @brief Lane layout of the bowling scene, 0x24 bytes, vtable lbl_803CAED0
 */
class Unk803CAED0 : public Unk803C8430 {
public:
    char unk_0C[0x24 - 0xC]; // at 0xC
};

/**
 * @brief Lane layout of the bowling scene, 0x30 bytes, vtable lbl_803CAC58
 */
class Unk803CAC58 : public Unk803C8430 {
public:
    char unk_0C[0x30 - 0xC]; // at 0xC
};

//! @}

#endif
