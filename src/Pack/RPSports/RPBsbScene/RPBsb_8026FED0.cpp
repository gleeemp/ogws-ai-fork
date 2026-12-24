#include <Pack/RPSports/RPBsbScene/RPBsb_8026FED0.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>

// Declarations of functions defined in other units
extern "C" void fn_801BFD48(Unk803C17F8* pNode, s32 key,
                            Unk803C17F8* pAfter);

// Declarations of data defined in other units
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;

/**
 * @brief Constructor
 */
RPBsbGameShot::RPBsbGameShot()
    : mpUnk204(NULL), mpUnk208(NULL), mpUnk20C(NULL), mpUnk210(NULL), mpUnk214(NULL), mUnk218(0), mUnk21C(0), mUnk220(0), mUnk224(0), mUnk230(0.0f), mUnk234(0.0f) {
    mState6.set(this, &RPBsbGameShot::VF_0x94, &RPBsbGameShot::VF_0x98);
    mState7.set(this, &RPBsbGameShot::VF_0x9C, &RPBsbGameShot::VF_0xA0);
    mState8.set(this, &RPBsbGameShot::VF_0xA4, &RPBsbGameShot::VF_0xA8);
    mState9.set(this, &RPBsbGameShot::VF_0xAC, &RPBsbGameShot::VF_0xB0);
    mState10.set(this, &RPBsbGameShot::VF_0xB4, &RPBsbGameShot::VF_0xB8);
    mState11.set(this, &RPBsbGameShot::VF_0xBC, &RPBsbGameShot::VF_0xC0);
}

/**
 * @brief Destructor
 */
RPBsbGameShot::~RPBsbGameShot() {}
