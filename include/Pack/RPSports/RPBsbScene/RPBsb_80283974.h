#ifndef RP_SPORTS_BSB_80283974_H
#define RP_SPORTS_BSB_80283974_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlLyt.h>

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Layout with the ten balls of the area hit game (0x30 bytes)
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbAreaHitLayout : public Unk803C19A8 {
public:
    RPBsbAreaHitLayout();

    virtual ~RPBsbAreaHitLayout(); // at 0x8
    virtual void create();         // at 0xC
    virtual void init();           // at 0x10
    virtual void reset();          // at 0x14
    virtual int calc();            // at 0x18
    virtual void VF_0x24();        // at 0x24
    virtual void findPanes();      // at 0x28

    //! Starts the animation that shows the layout
    void startIn();
    //! Starts the animation that hides the layout
    void startOut();
    //! Marks a ball as thrown
    void playBall(int ball);
    //! Shows how many points a ball made (1 to 3, 0 for none)
    void setResult(int ball, int points);

public:
    f32 mUnk2C; // at 0x2C
};

//! @}

#endif
