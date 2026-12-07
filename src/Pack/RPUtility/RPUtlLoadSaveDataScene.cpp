#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

#include <nw4r/lyt.h>

/**
 * @brief Entry of the animation frame tables at 0x34 and 0x74
 */
struct Unk801CCB70Entry {
    u8 isValid;   // at 0x0
    u8 pad_01[3]; // at 0x1
    u32 value;    // at 0x4
};

/**
 * @brief Animation frame table, one entry per animation of the object
 */
struct Unk801CCB70Table {
    // total size: 0x40
    Unk801CCB70Entry entries[8]; // at 0x0
};

/**
 * @brief One pane's set of layout animations
 * @details TODO(fork): placeholder name; the class is not named in
 * symbols.txt. It is built by fn_801CBB00 (0xBC bytes) and shared by the menu
 * units, which set the animation slot at 0x30 to 2 or 6 and then bind the
 * chosen animation (fn_801E51B4, RPSports_801CDD90).
 */
class Unk801CB500Obj {
public:
    //! Virtual function table
    void* mpVTable; // at 0x0
    //! Pane tested for a cursor position
    nw4r::lyt::Pane* mpUnk4; // at 0x4
    //! Pane the animations are bound to
    nw4r::lyt::Pane* mpPane; // at 0x8
    //! Current animation, or -1 when none plays
    s32 mAnmIndex; // at 0xC
    //! Layout animations
    RPSysLytAnmObj* mAnmObjs[8]; // at 0x10
    //! Animation the object starts with
    s32 mDefaultAnmIndex; // at 0x30
    //! Frames of the current player's animations
    Unk801CCB70Table mFrames34; // at 0x34
    //! Frames of the other player's animations
    Unk801CCB70Table mFrames74; // at 0x74
    //! Whether the pane takes its place in the child order when bound
    u8 mUnkB4; // at 0xB4
    //! Whether the animations are force-bound to the pane
    u8 mUnkB5; // at 0xB5
    //! Whether the frames of the previous animation are kept
    u8 mUnkB6; // at 0xB6
    u8 mUnkB7; // at 0xB7
    //! Frame the object starts with
    s32 mUnkB8; // at 0xB8
};

/**
 * @brief Fields of a layout animation object read by this unit
 * @details TODO(fork): view of RPSysLytAnmObj, whose frame controller is
 * private; 0x4..0x18 is its RPSysFrameCtrl.
 */
struct AnmObjFields {
    u8 pad00[0x4];  // at 0x0
    u8 unk4;        // at 0x4
    u8 unk5;        // at 0x5
    u16 unk6;       // at 0x6
    s16 unk8;       // at 0x8
    s16 unkA;       // at 0xA
    u16 unkC;       // at 0xC
    u8 pad0E[0x6];  // at 0xE
    f32 frame;      // at 0x14
};

// System window manager singleton, owned by RPSysSystemWinMgr.cpp
extern "C" RPSysSystemWinMgr* lbl_804BF5A0;

// This object's table of virtual functions
extern "C" char lbl_803C1B88[];

extern "C" {
int fn_801CCB70(Unk801CCB70Table* pTable, int index);
int fn_801CCB94(Unk801CCB70Table* pTable, int index);
void fn_801CCBA0(Unk801CCB70Table* pTable, int index, u32 value);
void fn_801CCBB8(Unk801CCB70Table* pTable);
void fn_801BD9F4(f32* pOut, const f32* m, f32* v);
}

extern "C" void fn_801CB500() {}

extern "C" void fn_801CB504(Unk801CB500Obj* pObj, u32 flag) {
    // TODO(fork): writes Pane::mFlag (at 0xB7) directly; SetVisible() masks
    // the value through a bool and drops the match to 43%.
    u8* pFlag = (u8*)pObj->mpPane;
    pFlag[0xB7] = (pFlag[0xB7] & 0xFE) | flag;
}

extern "C" void fn_801CB51C(Unk801CB500Obj* pObj, int index, u32 value) {
    fn_801CCBA0(&pObj->mFrames74, index, value);
}

extern "C" void fn_801CB524(Unk801CB500Obj* pObj, int index, u32 value) {
    fn_801CCBA0(&pObj->mFrames34, index, value);
}

extern "C" s32 fn_801CB52C(Unk801CB500Obj* pObj) {
    s32 index = pObj->mAnmIndex;
    if (index != -1) {
        AnmObjFields* pAnmObj = (AnmObjFields*)pObj->mAnmObjs[index];
        return pAnmObj->unkA - pAnmObj->unk8;
    }
    return 0;
}

extern "C" nw4r::lyt::Pane* fn_801CB55C(Unk801CB500Obj* pObj) {
    return pObj->mpUnk4;
}

extern "C" nw4r::lyt::Pane* fn_801CB564(Unk801CB500Obj* pObj) {
    return pObj->mpPane;
}

extern "C" void fn_801CB56C(Unk801CB500Obj* pObj, nw4r::lyt::Pane* pPane) {
    pObj->mpUnk4 = pPane;
}

extern "C" void fn_801CB574(Unk801CB500Obj* pObj, nw4r::lyt::Pane* pPane) {
    pObj->mpPane = pPane;
}

extern "C" void fn_801CB57C(Unk801CB500Obj* pObj, int index,
                           RPSysLytAnmObj* pAnmObj) {
    pObj->mAnmObjs[index] = pAnmObj;
}

extern "C" bool fn_801CB58C(void* self, s32 index, RPSysLayout* pLayout) {
    Unk801CB500Obj* p = (Unk801CB500Obj*)self;
    if (p->mAnmIndex == index) {
        return false;
    }
    for (int i = 0; i < 8; i++) {
        if (p->mAnmObjs[i] != NULL) {
            ((AnmObjFields*)p->mAnmObjs[i])->frame = 0.0f;
            ((AnmObjFields*)p->mAnmObjs[i])->unk6 = 0;
        }
    }
    s32 old = p->mAnmIndex;
    p->mAnmIndex = index;
    if (index == 2 || index == 6) {
        pLayout->unbindAnmObj(p->mAnmObjs[index]);
        ((AnmObjFields*)p->mAnmObjs[index])->unk4 = 1;
        ((AnmObjFields*)p->mAnmObjs[index])->frame = -1.0f;
        p->mAnmObjs[index]->play(
            (s16)(int)(p->mAnmObjs[index]->getFrameMax() - 1.0f));
        if (p->mUnkB6 == 1) {
            s32 frame;
            if (old == 1) {
                frame = (s32)((AnmObjFields*)p->mAnmObjs[1])->frame;
            } else if (old == 5) {
                frame = (s32)((AnmObjFields*)p->mAnmObjs[5])->frame;
            }
            ((AnmObjFields*)p->mAnmObjs[index])->frame = (f32)frame;
        } else if (fn_801CCB94((Unk801CCB70Table*)((u8*)self + 0x74), index)) {
            ((AnmObjFields*)p->mAnmObjs[index])->frame =
                (f32)fn_801CCB70((Unk801CCB70Table*)((u8*)self + 0x74), index);
        }
        if (p->mUnkB5) {
            RPSysLayout::forceBindAnmObjToPane(p->mAnmObjs[index], p->mpPane,
                                               true);
        } else {
            RPSysLayout::bindAnmObjToPane(p->mAnmObjs[index], p->mpPane, true);
        }
        return true;
    }
    pLayout->unbindAnmObj(p->mAnmObjs[index]);
    if (fn_801CCB94((Unk801CCB70Table*)((u8*)self + 0x34), index)) {
        ((AnmObjFields*)p->mAnmObjs[index])->unkC =
            (u16)fn_801CCB70((Unk801CCB70Table*)((u8*)self + 0x34), index);
        ((AnmObjFields*)p->mAnmObjs[index])->unk4 = 2;
    } else {
        ((AnmObjFields*)p->mAnmObjs[index])->unk4 = 0;
    }
    ((AnmObjFields*)p->mAnmObjs[index])->frame =
        (f32)((AnmObjFields*)p->mAnmObjs[index])->unk8;
    ((AnmObjFields*)p->mAnmObjs[index])->unk5 = 0;
    ((AnmObjFields*)p->mAnmObjs[index])->unk6 = 1;
    if (p->mUnkB6 == 1) {
        s32 frame;
        if (old == 2 && index == 1) {
            frame = (s32)((AnmObjFields*)p->mAnmObjs[2])->frame;
        } else if (old == 6 && index == 5) {
            frame = (s32)((AnmObjFields*)p->mAnmObjs[6])->frame;
        }
        ((AnmObjFields*)p->mAnmObjs[index])->frame = (f32)frame;
    } else if (fn_801CCB94((Unk801CCB70Table*)((u8*)self + 0x74), index)) {
        ((AnmObjFields*)p->mAnmObjs[index])->frame =
            (f32)fn_801CCB70((Unk801CCB70Table*)((u8*)self + 0x74), index);
    } else {
        ((AnmObjFields*)p->mAnmObjs[index])->frame = 0.0f;
    }
    if (p->mUnkB5) {
        RPSysLayout::forceBindAnmObjToPane(p->mAnmObjs[index], p->mpPane, true);
    } else {
        RPSysLayout::bindAnmObjToPane(p->mAnmObjs[index], p->mpPane, true);
    }
    if (p->mUnkB4 == 1) {
        RPSysLayout::becomeYoungestChild(p->mpPane);
    }
    return true;
}

extern "C" bool fn_801CB9A0(Unk801CB500Obj* pObj, EGG::Vector2f* pPoint,
                           RPSysLayout* pLayout) {
    if (pLayout == NULL) {
        return false;
    }
    nw4r::lyt::Pane* pPane = pObj->mpUnk4;
    if (pPane == NULL) {
        return false;
    }
    return pLayout->isInsideBounding(RPSysLayout::castToBounding(pPane),
                                     *pPoint);
}

extern "C" void fn_801CBA0C(Unk801CB500Obj* pObj, RPSysLayout* pLayout) {
    if (pObj->mAnmObjs[pObj->mDefaultAnmIndex] != NULL) {
        pObj->mAnmIndex = pObj->mDefaultAnmIndex;
        pLayout->unbindAnmObj(pObj->mAnmObjs[pObj->mDefaultAnmIndex]);
        ((AnmObjFields*)pObj->mAnmObjs[pObj->mDefaultAnmIndex])->frame =
            (f32)pObj->mUnkB8;
        ((AnmObjFields*)pObj->mAnmObjs[pObj->mDefaultAnmIndex])->unk6 = 0;
        if (pObj->mUnkB5) {
            RPSysLayout::forceBindAnmObjToPane(
                pObj->mAnmObjs[pObj->mDefaultAnmIndex], pObj->mpPane, true);
        } else {
            RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[pObj->mDefaultAnmIndex],
                                          pObj->mpPane, true);
        }
    }
}

extern "C" Unk801CB500Obj* fn_801CBB00(Unk801CB500Obj* pObj) {
    pObj->mpVTable = lbl_803C1B88;
    fn_801CCBB8(&pObj->mFrames34);
    fn_801CCBB8(&pObj->mFrames74);
    pObj->mAnmObjs[0] = NULL;
    pObj->mAnmObjs[1] = NULL;
    pObj->mAnmObjs[2] = NULL;
    pObj->mAnmObjs[3] = NULL;
    pObj->mAnmObjs[4] = NULL;
    pObj->mAnmObjs[5] = NULL;
    pObj->mAnmObjs[6] = NULL;
    pObj->mAnmObjs[7] = NULL;
    pObj->mpUnk4 = NULL;
    pObj->mpPane = NULL;
    pObj->mAnmIndex = -1;
    pObj->mUnkB6 = 0;
    pObj->mUnkB4 = 1;
    pObj->mUnkB5 = 1;
    pObj->mDefaultAnmIndex = 2;
    pObj->mUnkB8 = 0;

    return pObj;
}

extern "C" void fn_801CBAF0() {}
extern "C" void fn_801CBAF4() {}
extern "C" void fn_801CBAF8() {}
extern "C" void fn_801CBAFC() {}
extern "C" void fn_801CBE70() {}

extern "C" s32 fn_801CBE74(f32* a, f32* b, f32* m, f32* ext, f32* pOut) {
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];
    f32 t1 = m[2] * dz + (m[0] * dx + m[1] * dy);
    f32 t2 = m[5] * dz + (m[3] * dx + m[4] * dy);
    f32 t3 = m[8] * dz + (m[6] * dx + m[7] * dy);
    f32 sp8, spC, sp10;
    f32 tMin;
    if (t1 >= ext[0]) {
        return 0;
    }
    if (t1 <= -ext[0]) {
        return 0;
    }
    if (t2 >= ext[1]) {
        return 0;
    }
    if (t2 <= -ext[1]) {
        return 0;
    }
    if (t3 >= ext[2]) {
        return 0;
    }
    if (t3 <= -ext[2]) {
        return 0;
    }
    if (t1 >= 0.0f) {
        tMin = ext[0] - t1;
        sp8 = 1.0f;
    } else {
        tMin = ext[0] + t1;
        sp8 = -1.0f;
    }
    f32 tY;
    if (t2 >= 0.0f) {
        tY = ext[1] - t2;
        spC = 1.0f;
    } else {
        tY = ext[1] + t2;
        spC = -1.0f;
    }
    f32 tZ;
    if (t3 >= 0.0f) {
        tZ = ext[2] - t3;
        sp10 = 1.0f;
    } else {
        tZ = ext[2] + t3;
        sp10 = -1.0f;
    }
    if (tMin <= tY) {
        spC = 0.0f;
        if (tMin <= tZ) {
            sp10 = 0.0f;
        } else {
            tMin = tZ;
            sp8 = 0.0f;
        }
    } else {
        tMin = tY;
        sp8 = 0.0f;
        if (tY <= tZ) {
            sp10 = 0.0f;
        } else {
            spC = 0.0f;
            tMin = tZ;
        }
    }
    fn_801BD9F4(pOut, m, &sp8);
    pOut[3] = tMin;
    return 1;
}

extern "C" void fn_801CC0BC() {
    RPSysSceneMgr::instance()->returnToMenu(false);
}

extern "C" void fn_801CC0C8(RPUtlLoadSaveDataSceneVt* pScene) {
    if (pScene->mpWinMgr->getResult() != RPSysSystemWinMgr::RESULT_CONTINUE) {
        return;
    }
    pScene->unkA0();
}

extern "C" void fn_801CC0EC(RPUtlLoadSaveDataSceneVt* pScene) {
    switch (pScene->mpWinMgr->getResult()) {
    case RPSysSystemWinMgr::RESULT_YES:
        pScene->unk7C();
        break;
    case RPSysSystemWinMgr::RESULT_NO:
        pScene->unk94();
        break;
    }
}

extern "C" void fn_801CC12C(RPUtlLoadSaveDataSceneVt* pScene) {
    switch (pScene->mpWinMgr->getResult()) {
    case RPSysSystemWinMgr::RESULT_YES:
        pScene->mpSaveDataMgr->setSaveDisable(true);
        pScene->unk70();
        break;
    case RPSysSystemWinMgr::RESULT_NO:
        pScene->unkA0();
        break;
    }
}

extern "C" void fn_801CC1A8(RPUtlLoadSaveDataSceneVt* pScene) {
    switch (pScene->mpWinMgr->getResult()) {
    case RPSysSystemWinMgr::RESULT_YES:
        pScene->unkA0();
        break;
    case RPSysSystemWinMgr::RESULT_NO:
        pScene->unk94();
        break;
    }
}

extern "C" void fn_801CC1E8(RPUtlLoadSaveDataSceneVt* pScene) {
    switch (pScene->mpWinMgr->getResult()) {
    case RPSysSystemWinMgr::RESULT_YES:
        pScene->unkA0();
        break;
    case RPSysSystemWinMgr::RESULT_NO:
        pScene->unk94();
        break;
    }
}

extern "C" void fn_801CC228(RPUtlLoadSaveDataSceneVt* pScene) {
    switch (pScene->mpWinMgr->getResult()) {
    case RPSysSystemWinMgr::RESULT_YES:
        pScene->mpSaveDataMgr->setSaveDisable(true);
        pScene->unk70();
        break;
    case RPSysSystemWinMgr::RESULT_NO:
        pScene->unkA0();
        break;
    }
}

extern "C" void fn_801CC2A4(RPUtlLoadSaveDataSceneVt* pScene) {
    if (pScene->mpWinMgr->getResult() != RPSysSystemWinMgr::RESULT_CONTINUE) {
        return;
    }
    pScene->unkA0();
}

extern "C" void fn_801CC2C8(RPUtlLoadSaveDataSceneVt* pScene) {
    if (pScene->mpWinMgr->getResult() != RPSysSystemWinMgr::RESULT_CONTINUE) {
        return;
    }
    pScene->unk70();
}

extern "C" void fn_801CC2EC(RPUtlLoadSaveDataSceneVt* pScene) {
    if (!pScene->mpSaveDataMgr->isNandAccessFinish()) {
        return;
    }
    if (pScene->mpSaveDataMgr->isPackFileExist()) {
        pScene->unk80();
        return;
    }
    if (pScene->mpSaveDataMgr->isErrorOccured()) {
        if (pScene->mpSaveDataMgr->getErrorCode() == -3) {
            pScene->unk9C();
            return;
        }
        pScene->unk88();
        return;
    }
    pScene->unk88();
}

extern "C" void fn_801CC3B0(RPUtlLoadSaveDataSceneVt* pScene) {
    switch (pScene->mpWinMgr->getResult()) {
    case RPSysSystemWinMgr::RESULT_YES:
        pScene->unk7C();
        break;
    case RPSysSystemWinMgr::RESULT_NO:
        pScene->unk94();
        break;
    }
}

extern "C" void fn_801CC3F0(RPUtlLoadSaveDataSceneVt* pScene) {
    if (!pScene->mpSaveDataMgr->isNandAccessFinish()) {
        return;
    }
    if (pScene->mpSaveDataMgr->isNandMemoryExist()) {
        pScene->unk78();
        return;
    }
    if (pScene->mpSaveDataMgr->isErrorOccured()) {
        if (pScene->mpSaveDataMgr->getErrorCode() == -3) {
            pScene->unk9C();
            return;
        }
        pScene->unk88();
        return;
    }
    if (pScene->mpSaveDataMgr->getNandCheckAnswer() & 1 ||
        pScene->mpSaveDataMgr->getNandCheckAnswer() & 4) {
        pScene->unk8C();
        return;
    }
    pScene->unk90();
}

extern "C" void fn_801CC4EC(RPUtlLoadSaveDataSceneVt* pScene) {
    if (pScene->mpSaveDataMgr->isSaveFileBroken()) {
        pScene->unk98();
    } else {
        pScene->unk70();
    }
}

extern "C" void fn_801CC550(RPUtlLoadSaveDataSceneVt* pScene) {
    if (!pScene->mpSaveDataMgr->isNandAccessFinish()) {
        return;
    }
    if (pScene->mpSaveDataMgr->isErrorOccured()) {
        if (pScene->mpSaveDataMgr->getErrorCode() == -3) {
            pScene->unk9C();
            return;
        }
        if (pScene->mpSaveDataMgr->getErrorCode() == -4) {
            pScene->unk88();
            return;
        }
        pScene->unk98();
    } else {
        pScene->unk6C();
    }
}

extern "C" void fn_801CC614(RPUtlLoadSaveDataSceneVt* pScene) {
    if (!pScene->mpSaveDataMgr->isNandAccessFinish()) {
        return;
    }
    if (pScene->mpSaveDataMgr->isPackFileExist()) {
        pScene->unk68();
        return;
    }
    if (pScene->mpSaveDataMgr->isErrorOccured()) {
        if (pScene->mpSaveDataMgr->getErrorCode() == -3) {
            pScene->unk9C();
            return;
        }
        if (pScene->mpSaveDataMgr->getErrorCode() == -4) {
            pScene->unk88();
            return;
        }
        pScene->unk98();
        return;
    }
    pScene->unk74();
}

/**
 * @brief Fields of the Mii manager read by this unit
 * @details TODO(fork): view of RPSysKokeshiManager, whose LoadError is private.
 */
struct KokeshiLoadErrorView {
    u8 pad00[0x40]; // at 0x0
    s32 mLoadError; // at 0x40, RPSysKokeshiManager::LoadError
};

extern "C" void fn_801CC700(RPUtlLoadSaveDataSceneVt* pScene) {
    s32 error = ((KokeshiLoadErrorView*)RPSysKokeshiManager::instance())
                    ->mLoadError;
    switch (error) {
    case 0: // RPSysKokeshiManager::LoadError_Success
        pScene->unk64();
        break;
    case 1: // RPSysKokeshiManager::LoadError_Fail
        pScene->unk84();
        break;
    case 2: // RPSysKokeshiManager::LoadError_Busy
        pScene->unk9C();
        break;
    }
}

extern "C" void fn_801CC760(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0x10;
}

extern "C" void fn_801CC76C(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xF;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0xAA, NULL, 0);
}

extern "C" void fn_801CC790(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xE;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0x64, NULL, 0);
}

extern "C" void fn_801CC7B4(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xD;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0x65, NULL, 0);
}

extern "C" void fn_801CC7D8(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xC;
    u32 num = pScene->mpSaveDataMgr->getSaveFileNum();
    wchar_t buffer[16];
    RPSysStringUtility::GetStringHalfSizeNumber(num, buffer, 0x10, 0);
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0x6E, NULL, 1, buffer);
}

extern "C" void fn_801CC840(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xB;
    u32 size = pScene->mpSaveDataMgr->getUserBlockSize();
    wchar_t buffer[16];
    RPSysStringUtility::GetStringHalfSizeNumber(size, buffer, 0x10, 0);
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0x68, NULL, 1, buffer);
}

extern "C" void fn_801CC8A8(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xA;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0x35, NULL, 0);
}

extern "C" void fn_801CC8CC(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 9;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0xA0, NULL, 0);
}

extern "C" void fn_801CC8F0(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 8;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                      0x6B, NULL, 0);
}

extern "C" void fn_801CC914(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 7;
    if (pScene->mpSaveDataMgr->existPackFileSync() &&
        pScene->mpSaveDataMgr->isPackFileExist()) {
        pScene->mpSaveDataMgr->deletePackFileSync();
    }
    pScene->mpSaveDataMgr->createPackFileAsync();
}

extern "C" void fn_801CC974(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 6;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                      0x69, NULL, 1, pScene->mpMessageText);
}

extern "C" void fn_801CC9A0(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 5;
    pScene->mpSaveDataMgr->existNandMemoryAsync();
}

extern "C" void fn_801CC9B0(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 4;
}

extern "C" void fn_801CC9BC(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 3;
}

extern "C" void fn_801CC9C8(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 2;
    pScene->mpSaveDataMgr->loadAsync();
}

extern "C" void fn_801CC9D8(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 1;
    pScene->mpSaveDataMgr->existPackFileAsync();
}

extern "C" void fn_801CC9E8(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0;
}

extern "C" void fn_801CC9F4(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->unk60();
}

extern "C" void fn_801CCA04() {}
extern "C" void fn_801CCA08() {}

extern "C" void fn_801CCA0C(RPUtlLoadSaveDataSceneVt* pScene) {
    switch (pScene->mState) {
    case 0:
        pScene->unkA4();
        break;
    case 1:
        pScene->unkA8();
        break;
    case 2:
        pScene->unkAC();
        break;
    case 3:
        pScene->unkB0();
        break;
    case 4:
        pScene->unkB4();
        break;
    case 5:
        pScene->unkB8();
        break;
    case 6:
        pScene->unkBC();
        break;
    case 7:
        pScene->unkC0();
        break;
    case 8:
        pScene->unkC4();
        break;
    case 9:
        pScene->unkC8();
        break;
    case 10:
        pScene->unkCC();
        break;
    case 11:
        pScene->unkD0();
        break;
    case 12:
        pScene->unkD4();
        break;
    case 13:
        pScene->unkD8();
        break;
    case 14:
        pScene->unkDC();
        break;
    case 15:
        pScene->unkE0();
        break;
    case 16:
        pScene->unkE4();
        break;
    default:
        return;
    }
}

extern "C" void fn_801CCB44() {}
extern "C" void fn_801CCB48() {}

extern "C" void fn_801CCB4C(RPUtlLoadSaveDataSceneVt* pScene) {
    RPSysSaveDataMgr* pMgr = RPSysSaveDataMgr::instance();
    pScene->mpSaveDataMgr = pMgr;
    pScene->mpWinMgr = lbl_804BF5A0;
    pScene->mpMessageText = NULL;
    pMgr->setSaveDisable(false);
}
