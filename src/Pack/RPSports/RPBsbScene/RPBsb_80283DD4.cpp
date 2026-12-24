#include <Pack/RPSports/RPBsbScene/RPBsb_80283DD4.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80283974.h>

// Extern Functions
extern "C" int fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 mask, int value);

//! Balls of one game
s32 lbl_804BE640 = 10;
//! How much of the closing timer passes every frame
f32 lbl_804BE644 = 0.1f;

/**
 * @brief Constructor
 */
RPBsbAreaHitChecker::RPBsbAreaHitChecker()
    : mpLayout(NULL), mStep(0), mTimer(0.0f), mBallNum(0) {}

/**
 * @brief Destructor
 */
RPBsbAreaHitChecker::~RPBsbAreaHitChecker() {}

void RPBsbAreaHitChecker::create() {}

void RPBsbAreaHitChecker::init() {}

/**
 * @brief Goes back to the first step
 */
void RPBsbAreaHitChecker::reset() {
    mStep = 0;
    mBallNum = 0;
    mTimer = 0.0f;
}

void RPBsbAreaHitChecker::start() {
    reset();

    if (fn_801BFD0C(this) == 0) {
        mBallNum = lbl_804BE640;
        fn_801BFD48(this, 0x4000, 0);
    }
}

void RPBsbAreaHitChecker::playBall(int ball) {
    mpLayout->playBall(ball);
}

void RPBsbAreaHitChecker::setResult(int ball, int points) {
    mpLayout->setResult(ball, points);
}

void RPBsbAreaHitChecker::finish() {
    mStep = 2;
}

/**
 * @brief Shows the layout, and hides it once the game is over
 */
int RPBsbAreaHitChecker::calc() {
    switch (mStep) {
    case 0: {
        mpLayout->startIn();
        mStep++;
        break;
    }
    case 2: {
        mpLayout->startOut();
        mTimer = 1.0f;
        mStep++;
        break;
    }
    case 3: {
        mTimer -= lbl_804BE644;

        if (mTimer < 0.0f) {
            mTimer = 0.0f;
            mStep++;
            fn_801BFD20(this);
        }
        break;
    }
    }

    return 0;
}

int RPBsbAreaHitChecker::draw() {
    return 0;
}

/**
 * @brief Removes the checker from the object list
 */
void RPBsbAreaHitChecker::VF_0x24() {
    fn_801BFD20(this);
}
