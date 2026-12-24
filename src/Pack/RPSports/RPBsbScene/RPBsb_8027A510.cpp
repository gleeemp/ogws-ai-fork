#include <Pack/RPSports/RPBsbScene/RPBsb_8027A510.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026FED0.h>

// Declarations of data defined in other units
extern RPBsbGameTextLayout* lbl_804BF818;

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(Unk803C17F8* pNode);
extern "C" void fn_801BFD48(Unk803C17F8* pNode, u32 mask, int value);
extern "C" void fn_802731B4(RPBsbTimer* pObj);
extern "C" void fn_802743D0();
extern "C" void fn_80274414();
extern "C" void fn_8027A3C4(Unk8027A510Obj* pObj, RPBsbTimer* pTimer);
extern "C" void fn_8027AE18(Unk8027A8DC* pObj, RPBsbTimer* pTimer);

/**
 * @brief Constructor
 */
Unk8027A510Obj::Unk8027A510Obj()
    : mStep(0),
      mpTimer(NULL),
      mpUnk1C(NULL),
      mpText(NULL),
      mpGame(NULL),
      mpText2(NULL) {
    mpShots[0] = NULL;
    mpShots[1] = NULL;
}

/**
 * @brief Destructor
 */
Unk8027A510Obj::~Unk8027A510Obj() {}

/**
 * @brief Creates the timer, the camera shots, the text layout and the game
 */
void Unk8027A510Obj::create() {
    mpTimer = new RPBsbTimer();

    fn_802731B4(mpTimer);
    fn_8027A3C4(this, mpTimer);

    Unk8026E440* pShot = new Unk8026E440();

    mpShots[0] = pShot;
    mpTimer->mpUnk08 = pShot;

    pShot = new Unk8026E440();

    mpShots[1] = pShot;
    mpTimer->mpUnk0C = pShot;

    fn_80274414();

    mpText = lbl_804BF818;
    mpText->create();

    mpGame = new Unk8027A8DC();

    fn_8027AE18(mpGame, mpTimer);
}

/**
 * @brief Sets up the game and the text layouts
 */
void Unk8027A510Obj::init() {
    if (mpGame != NULL) {
        mpGame->init();
    }

    if (mpText != NULL) {
        mpText->init();
    }

    if (mpText2 != NULL) {
        mpText2->init();
    }
}

/**
 * @brief Gives the camera shots their screens and resets the game and the text
 * layouts
 */
void Unk8027A510Obj::reset() {
    mStep = 0;

    mpShots[0]->setUp(lbl_804A4830.mpTargets[0], lbl_804A4830.mpScreens[0]);
    mpShots[1]->setUp(lbl_804A4830.mpTargets[1], lbl_804A4830.mpScreens[1]);

    if (mpGame != NULL) {
        mpGame->reset();
    }

    if (mpText != NULL) {
        mpText->reset();
    }

    if (mpText2 != NULL) {
        mpText2->reset();
    }
}

/**
 * @brief Puts the game and the text layout on the object list, once
 */
int Unk8027A510Obj::calc() {
    switch (mStep) {
    case 0: {
        fn_801BFD48(&static_cast<Unk803C17F8&>(*mpGame), 0x4000, 0);
        fn_801BFD48(mpText, 0x3FFE, 0);
        mStep++;
        break;
    }
    case 1: {
        break;
    }
    }

    return 0;
}

int Unk8027A510Obj::VF_0x20() {
    return 0;
}

/**
 * @brief Removes the game and the text layouts from the object list
 */
void Unk8027A510Obj::VF_0x24() {
    if (mpText != NULL) {
        mpText->VF_0x24();
    }

    fn_802743D0();

    if (mpGame != NULL) {
        mpGame->VF_0x24();
    }

    if (mpText2 != NULL) {
        mpText2->VF_0x24();
    }

    fn_801BFD20(this);
}
