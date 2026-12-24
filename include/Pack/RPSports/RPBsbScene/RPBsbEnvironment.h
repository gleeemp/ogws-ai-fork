#ifndef RP_SPORTS_BSB_ENVIRONMENT_H
#define RP_SPORTS_BSB_ENVIRONMENT_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlBaseSequence.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Forward declarations
class RPGrpCamera;
class RPGrpScreen;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Screen rectangle keyframe of the environment (8 bytes)
 *
 * TODO(fork): placeholder name; the fields hold the screen centre and size
 * that the environment interpolates between two keyframes.
 */
struct RPBsbScreenRect {
    RPBsbScreenRect() : centerX(0), centerY(0), width(0), height(0) {}

    s16 centerX; // at 0x0
    s16 centerY; // at 0x2
    u16 width;   // at 0x4
    u16 height;  // at 0x6
};

/**
 * @brief Environment of the baseball scene: its cameras, screens and lights,
 * and the sequence that opens and closes the window screen (0xD4 bytes)
 *
 * TODO(fork): placeholder names; no symbol in the binary names the class.
 */
class RPBsbEnvironment : public RPUtlBaseSequence, public Unk803C17F8 {
public:
    RPBsbEnvironment();

    virtual ~RPBsbEnvironment(); // at 0x8
    virtual void calcStart();    // at 0x14
    virtual void create();       // at 0x40
    virtual void init();         // at 0x44
    virtual void reset();        // at 0x48
    virtual int calc();          // at 0x4C
    virtual int draw();          // at 0x50
    virtual void VF_0x24();      // at 0x54

    virtual void enterIdle();  // at 0x58
    virtual void calcIdle();   // at 0x5C
    virtual void enterOpen();  // at 0x60
    virtual void calcOpen();   // at 0x64
    virtual void enterClose(); // at 0x68
    virtual void calcClose();  // at 0x6C

    //! Puts the screens back to their first size and position
    void resetScreens();
    //! Chooses the views that are updated
    void setViews(int isMain, int isSub);

public:
    RPUtlSequenceState<RPBsbEnvironment> mIdleState;  // at 0x40
    RPUtlSequenceState<RPBsbEnvironment> mOpenState;  // at 0x60
    RPUtlSequenceState<RPBsbEnvironment> mCloseState; // at 0x80
    u32 mUnkA0;                                       // at 0xA0
    f32 mFrame;                                       // at 0xA4
    s32 mScreenNo;                                    // at 0xA8
    u8 mUnkAC;                                        // at 0xAC
    RPGrpCamera* mpCamera0;                           // at 0xB0
    RPGrpCamera* mpCamera1;                           // at 0xB4
    RPGrpScreen* mpScreens[3];                        // at 0xB8
    RPBsbScreenRect mCurrent;                         // at 0xC4
    RPBsbScreenRect mPrevious;                        // at 0xCC
};

//! @}

#endif
