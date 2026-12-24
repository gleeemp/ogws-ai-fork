#include <Pack/RPSports/RPBsbScene/RPBsb_80275424.h>

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801C3374(void* pObj);
extern "C" void fn_801C33F0(void* pObj, s32 arg);
extern "C" void fn_8027B2D4(void* pObj);
extern "C" void fn_8027B300(void* pObj);
extern "C" s32 fn_8027B6CC(void* pObj);

// Extern Data
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;

//! @brief Global object the draw function checks
struct Unk804A4830 {
    u8 pad_00[0x14]; // at 0x0
    u8 m14;          // at 0x14
};
extern Unk804A4830 lbl_804A4830;

//! Frames before the layout starts
f32 lbl_804BE398 = 50.0f;
//! Frames added per update
f32 lbl_804BE39C = 1.0f;

RPBsbLytTimer::RPBsbLytTimer()
    : mpUnk14(NULL),
      mpUnk18(NULL),
      mUnk1C(0),
      mUnk20(0.0f),
      mUnk24(0),
      mUnk28(0),
      mUnk2C(0) {}

RPBsbLytTimer::~RPBsbLytTimer() {}

void RPBsbLytTimer::create() {}

void RPBsbLytTimer::init() {}

void RPBsbLytTimer::reset() {
    mUnk1C = 0;
    mUnk20 = 0.0f;
    mUnk24 = 0;
    mUnk28 = 0;
    mUnk2C = 0;
}

int RPBsbLytTimer::calc() {
    if (mpUnk14 != NULL) {
        switch (mUnk1C) {
        case 0:
            mUnk20 += lbl_804BE39C;
            if (mUnk20 > lbl_804BE398) {
                fn_8027B300(mpUnk14);
                mUnk1C++;
            }
            break;
        case 2:
            fn_8027B2D4(mpUnk14);
            mUnk1C++;
            break;
        case 3:
            if (fn_8027B6CC(mpUnk14)) {
                fn_801BFD20(this);
            }
            break;
        }

        mpUnk14->calc();
    } else if (mpUnk18 != NULL) {
        switch (mUnk1C) {
        case 0:
            mUnk20 += lbl_804BE39C;
            if (mUnk20 > lbl_804BE398) {
                fn_801C33F0(mpUnk18, 0);
                mUnk1C++;
            }
            break;
        case 2:
            fn_801C3374(mpUnk18);
            mUnk1C++;
            break;
        case 3:
            if (mpUnk18->mUnkAD != 0) {
                fn_801BFD20(this);
            }
            break;
        }

        mpUnk18->calc();
    }

    return 0;
}

int RPBsbLytTimer::draw() {
    if (lbl_804A4830.m14 == lbl_804BF615 && lbl_804BDC0C == 5) {
        if (mpUnk14 != NULL) {
            mpUnk14->draw();
        } else if (mpUnk18 != NULL) {
            mpUnk18->draw();
        }
    }

    return 0;
}

void RPBsbLytTimer::VF_0x24() {
    fn_801BFD20(this);
}
