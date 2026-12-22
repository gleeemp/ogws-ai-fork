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

/**
 * @brief Fields of the Mii manager read by this unit
 * @details TODO(fork): view of RPSysKokeshiManager, whose LoadError is private.
 */
struct KokeshiLoadErrorView {
    u8 pad00[0x40]; // at 0x0
    s32 mLoadError; // at 0x40, RPSysKokeshiManager::LoadError
};


extern "C" void fn_801CCB4C(RPUtlLoadSaveDataSceneVt* pScene) {
    RPSysSaveDataMgr* pMgr = RPSysSaveDataMgr::instance();
    pScene->mpSaveDataMgr = pMgr;
    pScene->mpWinMgr = lbl_804BF5A0;
    pScene->mpMessageText = NULL;
    pMgr->setSaveDisable(false);
}

extern "C" void fn_801CCB48() {}

extern "C" void fn_801CCB44() {}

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

extern "C" void fn_801CCA08() {}

extern "C" void fn_801CCA04() {}

extern "C" void fn_801CC9F4(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->unk60();
}

extern "C" void fn_801CC9E8(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0;
}

extern "C" void fn_801CC9D8(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 1;
    pScene->mpSaveDataMgr->existPackFileAsync();
}

extern "C" void fn_801CC9C8(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 2;
    pScene->mpSaveDataMgr->loadAsync();
}

extern "C" void fn_801CC9BC(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 3;
}

extern "C" void fn_801CC9B0(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 4;
}

extern "C" void fn_801CC9A0(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 5;
    pScene->mpSaveDataMgr->existNandMemoryAsync();
}

extern "C" void fn_801CC974(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 6;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                      0x69, NULL, 1, pScene->mpMessageText);
}

extern "C" void fn_801CC914(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 7;
    if (pScene->mpSaveDataMgr->existPackFileSync() &&
        pScene->mpSaveDataMgr->isPackFileExist()) {
        pScene->mpSaveDataMgr->deletePackFileSync();
    }
    pScene->mpSaveDataMgr->createPackFileAsync();
}

extern "C" void fn_801CC8F0(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 8;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                      0x6B, NULL, 0);
}

extern "C" void fn_801CC8CC(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 9;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0xA0, NULL, 0);
}

extern "C" void fn_801CC8A8(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xA;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0x35, NULL, 0);
}

extern "C" void fn_801CC840(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xB;
    u32 size = pScene->mpSaveDataMgr->getUserBlockSize();
    wchar_t buffer[16];
    RPSysStringUtility::GetStringHalfSizeNumber(size, buffer, 0x10, 0);
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0x68, NULL, 1, buffer);
}

extern "C" void fn_801CC7D8(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xC;
    u32 num = pScene->mpSaveDataMgr->getSaveFileNum();
    wchar_t buffer[16];
    RPSysStringUtility::GetStringHalfSizeNumber(num, buffer, 0x10, 0);
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0x6E, NULL, 1, buffer);
}

extern "C" void fn_801CC7B4(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xD;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0x65, NULL, 0);
}

extern "C" void fn_801CC790(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xE;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0x64, NULL, 0);
}

extern "C" void fn_801CC76C(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0xF;
    pScene->mpWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR,
                                      0xAA, NULL, 0);
}

extern "C" void fn_801CC760(RPUtlLoadSaveDataSceneVt* pScene) {
    pScene->mState = 0x10;
}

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

extern "C" void fn_801CC4EC(RPUtlLoadSaveDataSceneVt* pScene) {
    if (pScene->mpSaveDataMgr->isSaveFileBroken()) {
        pScene->unk98();
    } else {
        pScene->unk70();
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

extern "C" void fn_801CC2C8(RPUtlLoadSaveDataSceneVt* pScene) {
    if (pScene->mpWinMgr->getResult() != RPSysSystemWinMgr::RESULT_CONTINUE) {
        return;
    }
    pScene->unk70();
}

extern "C" void fn_801CC2A4(RPUtlLoadSaveDataSceneVt* pScene) {
    if (pScene->mpWinMgr->getResult() != RPSysSystemWinMgr::RESULT_CONTINUE) {
        return;
    }
    pScene->unkA0();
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

extern "C" void fn_801CC0C8(RPUtlLoadSaveDataSceneVt* pScene) {
    if (pScene->mpWinMgr->getResult() != RPSysSystemWinMgr::RESULT_CONTINUE) {
        return;
    }
    pScene->unkA0();
}

extern "C" void fn_801CC0BC() {
    RPSysSceneMgr::instance()->returnToMenu(false);
}

// TODO(fork): 96.77% scheduling: two callee-saved copies (stw r31 and mr r31)
// sit at the top, while retail places them after the first fmadds.
extern "C" s32 fn_801CBE74(f32* a, f32* b, f32* m, f32* ext, f32* pOut) {
    nw4r::math::VEC3 d;
    d.x = a[0] - b[0];
    d.y = a[1] - b[1];
    d.z = a[2] - b[2];
    f32 t1 = m[2] * d.z + (m[0] * d.x + m[1] * d.y);
    if (t1 >= ext[0]) {
        return 0;
    }
    if (t1 <= -ext[0]) {
        return 0;
    }
    f32 t2 = m[5] * d.z + (m[3] * d.x + m[4] * d.y);
    if (t2 >= ext[1]) {
        return 0;
    }
    if (t2 <= -ext[1]) {
        return 0;
    }
    f32 t3 = m[8] * d.z + (m[6] * d.x + m[7] * d.y);
    if (t3 >= ext[2]) {
        return 0;
    }
    if (t3 <= -ext[2]) {
        return 0;
    }
    f32 v[3];
    f32 tMin;
    if (t1 >= 0.0f) {
        tMin = ext[0] - t1;
        v[0] = 1.0f;
    } else {
        tMin = ext[0] + t1;
        v[0] = -1.0f;
    }
    f32 tY;
    if (t2 >= 0.0f) {
        tY = ext[1] - t2;
        v[1] = 1.0f;
    } else {
        tY = ext[1] + t2;
        v[1] = -1.0f;
    }
    f32 tZ;
    if (t3 >= 0.0f) {
        tZ = ext[2] - t3;
        v[2] = 1.0f;
    } else {
        tZ = ext[2] + t3;
        v[2] = -1.0f;
    }
    if (tMin <= tY) {
        v[1] = 0.0f;
        if (tMin <= tZ) {
            v[2] = 0.0f;
        } else {
            tMin = tZ;
            v[0] = 0.0f;
        }
    } else {
        tMin = tY;
        v[0] = 0.0f;
        if (tY <= tZ) {
            v[2] = 0.0f;
        } else {
            v[1] = 0.0f;
            tMin = tZ;
        }
    }
    fn_801BD9F4(pOut, m, v);
    pOut[3] = tMin;
    return 1;
}

extern "C" void fn_801CBE70() {}

/**
 * @brief Output of fn_801CBB98: 8 box corners, then 6 face directions
 * @details TODO(fork): placeholder type; its owner is not named in symbols.txt.
 * The first 0x60 bytes are eight corner points, the rest six direction vectors.
 */
struct Unk801CBB98 {
    f32 m[0xA8 / 4]; // at 0x0
};

// TODO(fork): 63.5% registers: the arithmetic order follows the target but
// mwcc allocates the temporaries to different FPRs.
extern "C" void fn_801CBB98(Unk801CBB98* p, const nw4r::math::VEC3* pA,
                           const f32* pV, const nw4r::math::VEC3* pB) {
    f32 v3 = pV[3], v4 = pV[4], v5 = pV[5];
    f32 v0 = pV[0], v1 = pV[1], v2 = pV[2];
    f32 v6 = pV[6], v7 = pV[7], v8 = pV[8];
    f32 ax = pA->x, ay = pA->y, az = pA->z;
    f32 bx = pB->x, by = pB->y, bz = pB->z;

    f32 t8 = v3 * by;
    f32 t9 = v4 * by;
    f32 t10 = v5 * by;
    f32 t5 = v0 * bx;
    f32 t6 = v1 * bx;
    f32 t7 = v2 * bx;
    f32 s25 = ax + t5;
    f32 s0 = ax - t5;
    f32 s24 = ay + t6;
    f32 t1 = v6 * bz;
    f32 t15 = v7 * bz;
    f32 t4 = v8 * bz;
    f32 s20 = t8 + t1;
    f32 s22 = ay - t6;
    f32 s2 = t9 - t15;
    f32 s1 = t8 - t1;
    f32 s19 = t9 + t15;
    f32 s5 = s25 + s20;
    f32 s9 = s0 + s1;
    f32 s15 = s25 + s1;
    f32 s16 = s24 + s2;
    p->m[3] = s5;
    f32 s8 = s22 + s2;
    f32 s5b = s24 - s2;
    p->m[9] = s9;
    f32 s2b = s22 - s2;
    f32 s23 = az + t7;
    p->m[6] = s15;
    f32 s21 = az - t7;
    f32 s18 = t10 + t4;
    p->m[7] = s16;
    f32 s17 = t10 - t4;
    f32 s7 = s22 + s19;
    p->m[10] = s8;
    f32 s3 = s0 + s20;
    f32 s6 = s21 + s18;
    p->m[13] = s5b;
    f32 s4 = s24 + s19;
    p->m[0] = s3;
    f32 s3b = s23 + s18;
    f32 s10 = s23 + s17;
    p->m[1] = s7;
    f32 s7b = s21 + s17;
    f32 s22b = s22 - s19;
    p->m[2] = s6;
    f32 s6b = s25 - s1;
    f32 s9b = s23 - s18;
    p->m[4] = s4;
    f32 s4b = s23 - s17;
    p->m[5] = s3b;
    f32 s3c = s0 - s1;
    f32 s1b = s21 - s17;
    f32 s0b = s0 - s20;
    p->m[8] = s10;
    f32 s21b = s21 - s18;
    f32 s17b = s25 - s20;
    p->m[11] = s7b;
    f32 s10b = s24 - s19;
    p->m[12] = s6b;
    p->m[14] = s4b;
    p->m[15] = s3c;
    p->m[16] = s2b;
    p->m[17] = s1b;
    p->m[18] = s0b;
    p->m[19] = s22b;
    p->m[20] = s21b;
    p->m[21] = s17b;
    p->m[22] = s10b;
    p->m[23] = s9b;

    p->m[24] = v3;
    p->m[25] = v4;
    p->m[26] = v5;
    p->m[27] = v6;
    p->m[28] = v7;
    p->m[29] = v8;
    p->m[30] = v0;
    p->m[31] = v1;
    p->m[32] = v2;
    p->m[33] = -v0;
    p->m[34] = -v1;
    p->m[35] = -v2;
    p->m[36] = -v6;
    p->m[37] = -v7;
    p->m[38] = -v8;
    p->m[39] = -v3;
    p->m[40] = -v4;
    p->m[41] = -v5;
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

extern "C" void fn_801CBAFC() {}

extern "C" void fn_801CBAF8() {}

extern "C" void fn_801CBAF4() {}

extern "C" void fn_801CBAF0() {}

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

extern "C" void fn_801CB57C(Unk801CB500Obj* pObj, int index,
                           RPSysLytAnmObj* pAnmObj) {
    pObj->mAnmObjs[index] = pAnmObj;
}

extern "C" void fn_801CB574(Unk801CB500Obj* pObj, nw4r::lyt::Pane* pPane) {
    pObj->mpPane = pPane;
}

extern "C" void fn_801CB56C(Unk801CB500Obj* pObj, nw4r::lyt::Pane* pPane) {
    pObj->mpUnk4 = pPane;
}

extern "C" nw4r::lyt::Pane* fn_801CB564(Unk801CB500Obj* pObj) {
    return pObj->mpPane;
}

extern "C" nw4r::lyt::Pane* fn_801CB55C(Unk801CB500Obj* pObj) {
    return pObj->mpUnk4;
}

extern "C" s32 fn_801CB52C(Unk801CB500Obj* pObj) {
    s32 index = pObj->mAnmIndex;
    if (index != -1) {
        AnmObjFields* pAnmObj = (AnmObjFields*)pObj->mAnmObjs[index];
        return pAnmObj->unkA - pAnmObj->unk8;
    }
    return 0;
}

extern "C" void fn_801CB524(Unk801CB500Obj* pObj, int index, u32 value) {
    fn_801CCBA0(&pObj->mFrames34, index, value);
}

extern "C" void fn_801CB51C(Unk801CB500Obj* pObj, int index, u32 value) {
    fn_801CCBA0(&pObj->mFrames74, index, value);
}

extern "C" void fn_801CB504(Unk801CB500Obj* pObj, u32 flag) {
    // TODO(fork): writes Pane::mFlag (at 0xB7) directly; SetVisible() masks
    // the value through a bool and drops the match to 43%.
    u8* pFlag = (u8*)pObj->mpPane;
    pFlag[0xB7] = (pFlag[0xB7] & 0xFE) | flag;
}

extern "C" void fn_801CB500() {}
