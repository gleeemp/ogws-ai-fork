#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020AF18.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>

// Declarations of functions defined in other units
extern "C" void fn_8020A5F0(Unk8020A5F0* pObj);
extern "C" void fn_8020AF18(Unk8020B120* pObj, RPSysLytResAccessor* pAccessor);
extern "C" void fn_8020ADBC(Unk8020A5F0* pObj, RPSysLytResAccessor* pAccessor);

// Declarations of data defined in other units
extern "C" char lbl_8038A624[];
extern "C" const char* lbl_8038A5E0[];
extern "C" const char* lbl_804C2290;

/**
 * @brief Destructor
 */
Unk8020B294::~Unk8020B294() {}

/**
 * @brief Constructor
 */
Unk8020B294::Unk8020B294() {
    mpUnk04 = new Unk8020B120;
    mpUnk08 = new Unk8020A5F0;
}

/**
 * @brief Loads the layout resources
 *
 * @param pObj Object
 */
extern "C" void fn_8020B218(Unk8020B294* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile =
        RPUtlGameResourceMgr::instance()->getFile(lbl_8038A624 + 0x178, 1);
    pAccessor->mountArchive(pFile, NULL);
    fn_8020AF18(pObj->mpUnk04, pAccessor);
    fn_8020ADBC(pObj->mpUnk08, pAccessor);
}

/**
 * @brief Unbinds and resets the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8020B19C(Unk8020B294* pObj) {
    Unk8020B120* pHolder = pObj->mpUnk04;
    pHolder->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pHolder->mpAnmObj[0], pHolder->mpPanes[0], true);
    pHolder->mpAnmObj[0]->mFrameCtrl.mFrame = 0.0f;
    pHolder->mpAnmObj[0]->mFrameCtrl.mUpdateRate = 0.0f;
    Unk8020A5F0* pHolder2 = pObj->mpUnk08;
    pHolder2->mState = 0;
    pHolder2->field_0x40 = NULL;
    pHolder2->field_0x44 = NULL;
    pHolder2->field_0x48 = NULL;
    pHolder2->field_0x4C = NULL;
}

/**
 * @brief Calculates both layouts
 *
 * @param pObj Object
 */
extern "C" void fn_8020B160(Unk8020B294* pObj) {
    pObj->mpUnk04->mpLayout->calc();
    fn_8020A5F0(pObj->mpUnk08);
}

/**
 * @brief Draws both layouts
 *
 * @param pObj Object
 */
extern "C" void fn_8020B120(Unk8020B294* pObj) {
    pObj->mpUnk04->mpLayout->draw();
    pObj->mpUnk08->mpLayout->draw();
}

/**
 * @brief Resets and binds the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8020B09C(Unk8020B294* pObj) {
    Unk8020B120* pHolder = pObj->mpUnk04;
    RPSysLytAnmObj* pAnmObj = pHolder->mpAnmObj[0];
    pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
    pAnmObj->mFrameCtrl.mFlags = 0;
    pAnmObj->mFrameCtrl.mIsEnabled = 1;
    pHolder->mpAnmObj[0]->mFrameCtrl.mUpdateRate = 1.0f;
    pHolder->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pHolder->mpAnmObj[0], pHolder->mpPanes[0], true);
}

/**
 * @brief Resets the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8020B044(Unk8020B294* pObj) {
    Unk8020A5F0* pHolder = pObj->mpUnk08;
    RPSysLytAnmObj* pAnmObj = pHolder->mpAnmObj04;
    pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
    pAnmObj->mFrameCtrl.mFlags = 0;
    pAnmObj->mFrameCtrl.mIsEnabled = 1;
    pHolder->mpAnmObj04->mFrameCtrl.mUpdateRate = 1.0f;
    pHolder->mState = 1;
}

// TODO(fork): 99.07% registers: the pane loop's two index registers take each
// other's colour (retail keeps the name array in r29 and the pane array in
// r30) and the whole function follows from that one swap. An initialiser list
// instead of the copy loop, address-of and temporary spellings for either
// side, a do/while with its counter outside, and every declaration order tried
// here are byte-flat or worse.
/**
 * @brief Creates the layout, its animation object and the three panes it holds
 *
 * @param pObj Layout group
 * @param pAccessor Layout resource accessor to create them from
 */
extern "C" void fn_8020AF18(Unk8020B120* pObj,
                            RPSysLytResAccessor* pAccessor) {
    pObj->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_8038A624 + 0x167);

    const char** ppName = lbl_8038A5E0;
    const char* names[3];
    names[0] = *ppName++;
    names[1] = *ppName++;
    names[2] = *ppName;
    for (s32 i = 2; i >= 0; i--) {
        pObj->mpPanes[i] = pObj->mpLayout->findPane(names[i]);
    }

    s32 i = 0;
    const char* name = lbl_804C2290;
    do {
        pObj->mpAnmObj[i] = pObj->mpLayout->createAnmObj(NULL, pAccessor, name);
    } while (--i >= 0);

    pObj->mpPanes[0]->SetVisible(true);
    if (RPSysProjectLocal::instance()->getRegion() ==
        RPSysProjectLocal::ERegion_NTSC_J) {
        pObj->mpPanes[2]->SetVisible(true);
        pObj->mpPanes[1]->SetVisible(false);
    } else {
        pObj->mpPanes[2]->SetVisible(false);
        pObj->mpPanes[1]->SetVisible(true);
    }
}
