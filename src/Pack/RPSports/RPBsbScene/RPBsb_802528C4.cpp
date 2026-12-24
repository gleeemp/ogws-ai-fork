#include <Pack/RPSports/RPBsbScene/RPBsb_8024F1FC.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/types_pack.h>

//! Fabricated class; the angle RPBsb_8024F1FC.cpp reads
RPUtlVec3 lbl_804A6454(5.0f, 0.0f, -5.0f);

// Extern Functions

// TODO(fork): 99.90% layout: the fourteen state pmf records this constructor builds start at
// .data 0x803C50F4 in retail, 0x9C into the jumptable_803C5058 data range that splits.txt gives
// to RPBsb_8024F1FC.cpp, so their base offsets inside that block are the only difference left.

/**
 * @brief Constructor
 */
RPBsbGameMatch::RPBsbGameMatch()
    : mUnk224(0), mUnk228(0), mUnk274(0), mpUnk27C(NULL), mpUnk280(NULL), mpUnk284(NULL), mpUnk288(NULL), mpUnk28C(NULL), mpUnk290(NULL), mpUnk294(NULL), mpUnk2A0(NULL), mpUnk2A4(NULL), mpUnk2A8(NULL), mpUnk2AC(NULL), mpUnk2B0(NULL), mpUnk2B4(NULL), mpUnk2B8(NULL), mpUnk2BC(NULL) {
    mpUnk298[0] = NULL;
    mpUnk298[1] = NULL;

    mState6.set(this, &RPBsbGameMatch::VF_0x94, &RPBsbGameMatch::VF_0x98);
    mState7.set(this, &RPBsbGameMatch::VF_0xA4, &RPBsbGameMatch::VF_0xA8);
    mState8.set(this, &RPBsbGameMatch::VF_0x9C, &RPBsbGameMatch::VF_0xA0);
    mState9.set(this, &RPBsbGameMatch::VF_0xAC, &RPBsbGameMatch::VF_0xB0);
    mState10.set(this, &RPBsbGameMatch::VF_0xB4, &RPBsbGameMatch::VF_0xB8);
    mState11.set(this, &RPBsbGameMatch::VF_0xBC, &RPBsbGameMatch::VF_0xC0);
    mState12.set(this, &RPBsbGameMatch::VF_0x84, &RPBsbGameMatch::VF_0x88);
}

/**
 * @brief Destructor
 */
RPBsbGameMatch::~RPBsbGameMatch() {}
