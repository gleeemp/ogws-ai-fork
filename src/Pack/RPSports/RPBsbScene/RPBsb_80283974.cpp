#include <Pack/RPSports/RPBsbScene/RPBsb_80283974.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPUtility/RPUtlLytEntry.h>

#include <cstdio>

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801C41F0(RPUtlLytEntry* pEntry);
extern "C" void fn_801C42A4(RPUtlLytEntry* pEntry, void* pPane);
extern "C" void fn_801C43D0(Unk803C19A8* pObj, s32 index, void* pPane);
extern "C" RPUtlLytEntry* fn_801C43E4(Unk803C19A8* pObj, s32 index,
                                      const char* pName, s32 arg3);
extern "C" void fn_801C446C(Unk803C19A8* pObj, s32 numEntries, s32 numPanes);
extern "C" void* fn_801C4528(Unk803C19A8* pObj, s32 index);
extern "C" RPUtlLytEntry* fn_801C4538(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C45D4(Unk803C19A8* pObj, const char* pArc,
                            const char* pLayout);

//! Balls the layout shows
#define BALL_MAX 10

static const char* sArchiveName = "baseball.arc";
static const char* sLayoutName = "bblAreaHit_00.brlyt";
static const char* sHit3AnmName = "bblAreaHit_00_hit3_00.brlan";
static const char* sHit2AnmName = "bblAreaHit_00_hit2_00.brlan";
static const char* sHit1AnmName = "bblAreaHit_00_hit1_00.brlan";
static const char* sOffBallAnmName = "bblAreaHit_00_offBall_00.brlan";

// Pane names nothing reads; only their strings are left in the binary
const char* scAreaHit3BallOn[] = {
    "P_3ballOn_00", "P_3ballOn_01", "P_3ballOn_02",
};

const char* scAreaHit3BallHit[] = {
    "P_3ballHit_00", "P_3ballHit_01", "P_3ballHit_02",
};

const char* scAreaHit10BallOn[] = {
    "P_10ballOn_00", "P_10ballOn_01", "P_10ballOn_02",
    "P_10ballOn_03", "P_10ballOn_04", "P_10ballOn_05",
    "P_10ballOn_06", "P_10ballOn_07", "P_10ballOn_08",
    "P_10ballOn_09",
};

const char* scAreaHit10BallHit[] = {
    "P_10ballHit_00", "P_10ballHit_01", "P_10ballHit_02",
    "P_10ballHit_03", "P_10ballHit_04", "P_10ballHit_05",
    "P_10ballHit_06", "P_10ballHit_07", "P_10ballHit_08",
    "P_10ballHit_09",
};

const char* scAreaHitWindows[] = {
    "N_3ballWindow_00", "N_10ballWindow_00",
};

static inline RPSysLytAnmObj* GetAnmObj(RPUtlLytEntry* pEntry) {
    return (RPSysLytAnmObj*)pEntry->mpAnmObj;
}

/**
 * @brief Constructor
 */
RPBsbAreaHitLayout::RPBsbAreaHitLayout() : mUnk2C(0.0f) {}

/**
 * @brief Destructor
 */
RPBsbAreaHitLayout::~RPBsbAreaHitLayout() {}

/**
 * @brief Allocates four animations and one pane for every ball
 */
void RPBsbAreaHitLayout::create() {
    fn_801C446C(this, BALL_MAX * 4, BALL_MAX);
}

/**
 * @brief Loads the layout and its animations
 */
void RPBsbAreaHitLayout::init() {
    fn_801C45D4(this, sArchiveName, sLayoutName);

    for (int i = 0; i < BALL_MAX; i++) {
        fn_801C43E4(this, i, sHit3AnmName, -1);
        fn_801C43E4(this, i + BALL_MAX, sHit2AnmName, -1);
        fn_801C43E4(this, i + BALL_MAX * 2, sHit1AnmName, -1);
        fn_801C43E4(this, i + BALL_MAX * 3, sOffBallAnmName, -1);
    }

    findPanes();
}

/**
 * @brief Rewinds every animation and holds each ball at the first frame of the
 * thrown animation
 */
void RPBsbAreaHitLayout::reset() {
    mpLayout->unbindAllAnmObj();

    for (int i = 0; i < BALL_MAX; i++) {
        GetAnmObj(fn_801C4538(this, i))->resetFrame();
        GetAnmObj(fn_801C4538(this, i + BALL_MAX))->resetFrame();
        GetAnmObj(fn_801C4538(this, i + BALL_MAX * 2))->resetFrame();
        GetAnmObj(fn_801C4538(this, i + BALL_MAX * 3))->resetFrame();

        RPUtlLytEntry* pEntry = fn_801C4538(this, i + BALL_MAX * 3);
        fn_801C42A4(pEntry, fn_801C4528(this, i));
        GetAnmObj(pEntry)->setRate(0.0f);
        GetAnmObj(pEntry)->restart();
    }

    Unk803C19A8::calc();
}

/**
 * @brief Updates the layout
 */
int RPBsbAreaHitLayout::calc() {
    return Unk803C19A8::calc();
}

/**
 * @brief Removes the layout from the object list
 */
void RPBsbAreaHitLayout::VF_0x24() {
    fn_801BFD20(this);
}

void RPBsbAreaHitLayout::startIn() {
    mpLayout->startDynAnmIn(0);
}

void RPBsbAreaHitLayout::startOut() {
    mpLayout->startDynAnmOut(0);
}

void RPBsbAreaHitLayout::playBall(int ball) {
    fn_801C41F0(fn_801C4538(this, ball + BALL_MAX * 3));
}

void RPBsbAreaHitLayout::setResult(int ball, int points) {
    if (points != 0) {
        RPUtlLytEntry* pEntry;

        switch (points) {
        case 1: {
            pEntry = fn_801C4538(this, ball + BALL_MAX * 2);
            break;
        }
        case 2: {
            pEntry = fn_801C4538(this, ball + BALL_MAX);
            break;
        }
        case 3: {
            pEntry = fn_801C4538(this, ball);
            break;
        }
        }

        fn_801C42A4(pEntry, fn_801C4528(this, ball));
        fn_801C41F0(pEntry);
    }
}

/**
 * @brief Finds the pane of every ball
 */
void RPBsbAreaHitLayout::findPanes() {
    char name[0x3C];

    for (int i = 0; i < BALL_MAX; i++) {
        std::sprintf(name, "P_on_%02d", i);
        fn_801C43D0(this, i, mpLayout->findPane(name));
    }
}
