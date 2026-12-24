#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

#include <nw4r/lyt.h>
#include <Pack/RPUtility/RPUtl_801CBB98.h>

// System window manager singleton, owned by RPSysSystemWinMgr.cpp
extern "C" RPSysSystemWinMgr* lbl_804BF5A0;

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

extern "C" s32 fn_801CBE74(const f32* a, const f32* b, const f32* m, const f32* ext, f32* pOut) {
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

// TODO(fork): 92.79% registers: every product and c/u sum is shared as retail
// computes them; the rest is the FPR assignment and scheduling of the corners.
extern "C" void fn_801CBB98(Unk801CBB98* p, const nw4r::math::VEC3* pA,
                           const f32* pV, const nw4r::math::VEC3* pB) {
    f32 pz = pV[2] * pB->x;
    f32 py = pV[1] * pB->x;
    f32 px = pV[0] * pB->x;
    f32 qx = pV[3] * pB->y;
    f32 qy = pV[4] * pB->y;
    f32 qz = pV[5] * pB->y;
    f32 y0 = pA->y - py;
    f32 x0 = pA->x - px;
    f32 z1 = pA->z + pz;
    f32 y1 = pA->y + py;
    f32 x1 = pA->x + px;
    f32 z0 = pA->z - pz;
    f32 rx = pV[6] * pB->z;
    f32 ry = pV[7] * pB->z;
    f32 rz = pV[8] * pB->z;
    f32 uy1 = qy + ry;
    f32 ux1 = qx + rx;
    f32 uy0 = qy - ry;
    f32 ux0 = qx - rx;
    f32 uz1 = qz + rz;
    f32 uz0 = qz - rz;
    p->m[0] = x0 + ux1;
    p->m[1] = y0 + uy1;
    p->m[2] = z0 + uz1;
    p->m[3] = x1 + ux1;
    p->m[4] = y1 + uy1;
    p->m[5] = z1 + uz1;
    p->m[6] = x1 + ux0;
    p->m[7] = y1 + uy0;
    p->m[8] = z1 + uz0;
    p->m[9] = x0 + ux0;
    p->m[10] = y0 + uy0;
    p->m[11] = z0 + uz0;
    p->m[12] = x1 - ux0;
    p->m[13] = y1 - uy0;
    p->m[14] = z1 - uz0;
    p->m[15] = x0 - ux0;
    p->m[16] = y0 - uy0;
    p->m[17] = z0 - uz0;
    p->m[18] = x0 - ux1;
    p->m[19] = y0 - uy1;
    p->m[20] = z0 - uz1;
    p->m[21] = x1 - ux1;
    p->m[22] = y1 - uy1;
    p->m[23] = z1 - uz1;
    p->m[24] = pV[3];
    p->m[25] = pV[4];
    p->m[26] = pV[5];
    p->m[27] = pV[6];
    p->m[28] = pV[7];
    p->m[29] = pV[8];
    p->m[30] = pV[0];
    p->m[31] = pV[1];
    p->m[32] = pV[2];
    p->m[33] = -pV[0];
    p->m[34] = -pV[1];
    p->m[35] = -pV[2];
    p->m[36] = -pV[6];
    p->m[37] = -pV[7];
    p->m[38] = -pV[8];
    p->m[39] = -pV[3];
    p->m[40] = -pV[4];
    p->m[41] = -pV[5];
}
