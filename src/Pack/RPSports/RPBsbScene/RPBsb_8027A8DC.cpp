#include <Pack/RPSports/RPBsbScene/RPBsb_8027A8DC.h>

#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSystem.h>

#include <revolution/MTX/vec.h>

// Declarations of data defined in other units
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;
extern RPBsbInputMode* lbl_804BF708;
extern void* lbl_804BF740;
extern RPUtlObjectData* lbl_804BF694;

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pNode);
extern "C" void fn_801C48F4(RPUtlBaseSequence* pObj,
                            RPUtlSequenceStateBase* pState);
extern "C" BOOL fn_801C4914(RPUtlBaseSequence* pObj);
extern "C" void fn_80260084(MotionObj* pObj);
extern "C" void fn_802600D8(MotionObj* pObj);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" s32 fn_801F93C4(void* pLayout, s32 index);
extern "C" void* fn_80258134(void* pObj);

//! Direction of the light
nw4r::math::VEC3 lbl_804A8708(1200.0f, 1800.0f, 1700.0f);

/**
 * @brief Constructor
 */
Unk8027A8DC::Unk8027A8DC()
    : mUnk80(1.0f), mp84(NULL), mp88(NULL), mp8C(NULL), mp90(NULL) {
    mGameState.set(this, &Unk8027A8DC::enterGame, &Unk8027A8DC::calcGame);
    mEndState.set(this, &Unk8027A8DC::enterEnd, &Unk8027A8DC::calcEnd);
}

/**
 * @brief Destructor
 */
Unk8027A8DC::~Unk8027A8DC() {}

/**
 * @brief Builds the controller of the scene
 */
static inline Unk8027A8DCController* New80258134() {
    Unk8027A8DCController* pObj = (Unk8027A8DCController*)::operator new(0x84);
    if (pObj != NULL) {
        pObj = (Unk8027A8DCController*)fn_80258134(pObj);
    }
    return pObj;
}

/**
 * @brief Builds the scene object from the given argument
 *
 * @param pThis Object to build
 * @param pArg Argument (the input object of the scene)
 */
extern "C" void fn_8027AE18(Unk8027A8DC* pThis, RPBsbTimer* pArg) {
    pThis->mp84 = new MotionObj[2];

    for (s32 i = 0; i < 2; i++) {
        pThis->mp84[i].mChannel = fn_801F93C4(lbl_804BF740, i);
    }

    pThis->mp8C = New80258134();
    pThis->mp8C->unk10();

    pArg->mpUnk04 = pThis->mp84;
    pArg->mpUnk00 = pThis->mp8C;

    switch (pArg->mUnk10) {
    case 0:
        pThis->mp88 = (Unk8027A8DCGame*)new RPBsbGameMatch();
        break;
    case 1:
        pThis->mp88 = (Unk8027A8DCGame*)new RPBsbGameShot();
        break;
    case 2:
        pThis->mp88 = (Unk8027A8DCGame*)new RPBsbGameRangeBoard();
        break;
    case 3:
        pThis->mp88 = (Unk8027A8DCGame*)new RPBsbGameAreaHit();
        break;
    default:
        pThis->mp88 = (Unk8027A8DCGame*)new RPBsbGameShot();
        break;
    }

    pThis->mp88->unk18(pArg);
    pThis->mp88->mpUnk140 = lbl_804BF694;
}

/**
 * @brief Sets up the objects
 */
void Unk8027A8DC::init() {
    mp8C->unk20();
    mp88->unk1C();

    mp90 = new RPUtlDohGraphSun(2);
    mp90->LoadResource();
    mp90->GetNode(0)->mViewNo = 2;

    Vec out;
    Vec vec;
    vec.x = 1200.0f;
    vec.y = 1800.0f;
    vec.z = 1700.0f;
    PSVECNormalize(&vec, &out);
}

/**
 * @brief Resets the objects and goes back to the start state
 */
void Unk8027A8DC::reset() {
    mp8C->unk24();
    mp88->unk20();
    mp90->Reset();

    for (int i = 0; i < 2; i++) {
        fn_802600D8(&mp84[i]);
    }

    fn_801C4914(this);
}

/**
 * @brief Updates the sequence
 */
int Unk8027A8DC::calc() {
    update();
    return 0;
}

/**
 * @brief Draws the game for the current screen and draw pass
 */
int Unk8027A8DC::draw() {
    u8 controller = lbl_804BF615;

    if (controller == lbl_804A4830.mUnk10 || controller == lbl_804A4830.mUnk11) {
        switch (lbl_804BDC0C) {
        case 1:
            mp88->unk2C();
            break;
        case 2:
            mp88->unk30();
            break;
        case 3:
            if (controller == lbl_804A4830.mUnk11) {
                mp8C->unk30();
            }
            break;
        case 6:
            mp88->unk34();
            break;
        case 7:
            mp88->unk38();
            break;
        case 9:
            mp88->unk3C();
            break;
        }
    }

    mp90->DrawDone();
    return 0;
}

/**
 * @brief Draws what the game puts on top
 */
int Unk8027A8DC::VF_0x20() {
    u8 controller = lbl_804BF615;

    if (controller != lbl_804A4830.mUnk12 &&
        (controller == lbl_804A4830.mUnk10 ||
         controller == lbl_804A4830.mUnk11) &&
        lbl_804BDC0C == 6) {
        mp88->unk44();
    }

    return 0;
}

/**
 * @brief Ends the game and removes the node from the list
 */
void Unk8027A8DC::VF_0x24() {
    mp88->unk48();
    fn_801BFD20(&static_cast<Unk803C17F8&>(*this));
}

/**
 * @brief Goes on to the game at once
 */
void Unk8027A8DC::calcStart() {
    fn_801C48F4(this, &mGameState);
}

/**
 * @brief Enters the game state
 */
void Unk8027A8DC::enterGame() {}

/**
 * @brief Updates the motion of both controllers
 */
inline void Unk8027A8DC::updateMotions() {
    for (int i = 0; i < 2; i++) {
        fn_80260084(&mp84[i]);
    }
}

/**
 * @brief Runs the game
 */
void Unk8027A8DC::calcGame() {
    f32 value = mUnk80;

    updateMotions();

    s32 result = mp88->unk24(value);
    mp8C->unk28();

    if (result != 0) {
        fn_801C48F4(this, &mEndState);
    }

    mp88->unk28();
    mp8C->unk2C();
    mp90->Calc(lbl_804A8708);
}

/**
 * @brief Leaves the scene the way the game mode asks for
 */
void Unk8027A8DC::enterEnd() {
    RPBsbInputMode* pSys = lbl_804BF708;
    switch (pSys->mMode) {
    case 2:
        RPSysSceneCreator::instance()->changeSceneAfterFade(8, false);
        break;
    case 0:
        mp88->unk50();
        fn_801EE838(lbl_804BF730);
        break;
    case 1: {
        u32 value = mp88->unk4C();
        fn_801E746C(pSys, (u16)value);
        fn_801E7440(pSys);
        break;
    }
    }
}

/**
 * @brief Keeps the objects up to date while the scene ends
 */
void Unk8027A8DC::calcEnd() {
    mp88->unk28();
    mp8C->unk2C();
    mp90->Calc(lbl_804A8708);
}
