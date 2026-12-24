#ifndef RP_SPORTS_BSB_80283DD4_H
#define RP_SPORTS_BSB_80283DD4_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlObject.h>

// Forward declarations
class RPBsbAreaHitLayout;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Shows and hides the ball layout of the area hit game (0x24 bytes)
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbAreaHitChecker : public Unk803C17F8 {
public:
    RPBsbAreaHitChecker();

    virtual ~RPBsbAreaHitChecker(); // at 0x8
    virtual void create();          // at 0xC
    virtual void init();            // at 0x10
    virtual void reset();           // at 0x14
    virtual int calc();             // at 0x18
    virtual int draw();             // at 0x1C
    virtual void VF_0x24();         // at 0x24

    //! Shows the layout from the start
    void start();
    //! Marks a ball as thrown
    void playBall(int ball);
    //! Shows how many points a ball made
    void setResult(int ball, int points);
    //! Hides the layout
    void finish();

public:
    RPBsbAreaHitLayout* mpLayout; // at 0x14
    s32 mStep;                    // at 0x18
    f32 mTimer;                   // at 0x1C
    s32 mBallNum;                 // at 0x20
};

//! @}

#endif
