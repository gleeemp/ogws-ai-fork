#include <types.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPKernel/IRPSysKokeshiCtrlDataCallback.h>
#include <Pack/RPKernel/RPSysKokeshiCtrlMgr.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIterater.h>
#include <Pack/RPKernel/RPSysKokeshiLocation.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSysKokeshiHead.h>
#include <egg/math/eggMatrix.h>
#include <nw4r/math.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>

// Forward declarations
struct RPSysMenuKokeshiMgr;

// Extern Functions
extern "C" void* spInstance__19RPSysKokeshiManager;
extern "C" void fn_801D8F84(void* pHead);

/**
 * @brief Material of a Kokeshi avatar model
 */
struct KokeshiMaterial {
    u8 pad_0x0[0x8];  // at 0x0
    u16 mFlags;       // at 0x8
};

/**
 * @brief Kokeshi avatar model
 */
struct KokeshiModel {
    /**
     * @brief Accesses the ID of the avatar
     */
    u32 getID() const {
        return mID;
    }

    u8 pad_0x0[0x10];        // at 0x0
    u16 mID;                // at 0x10
    u8 pad_0x12[0x8A];       // at 0x12
    u32 mFlags9C;           // at 0x9C
    u8 pad_0xA0[0x4];        // at 0xA0
    KokeshiMaterial* mpMatA4;  // at 0xA4
    KokeshiMaterial* mpMatA8;  // at 0xA8
};

/**
 * @brief One slot of the Kokeshi model table
 */
struct KokeshiEntry {
    u8* mpModel;  // at 0x0
    int mSource;  // at 0x4
    u16 mSlot;    // at 0x8
    u8 mType;     // at 0xA
    u8 pad_0xB;   // at 0xB
    u16 mID;      // at 0xC
};

/**
 * @brief Sports menu Kokeshi avatar manager
 */
struct RPSysMenuKokeshiMgr : public IRPSysHostIOSocket,
                              public IRPSysKokeshiCtrlDataCallback {
    RPSysMenuKokeshiMgr(u8 screen, u8 source);

    // TODO(fork): the bodies of these two overrides are still the free
    // functions fn_801DA2EC and fn_801DA26C further down this file.
    virtual void onCreateResource(s32 chan, u8 index);
    virtual void onReleaseResource(s32 chan, u8 index);

    KokeshiEntry mEntries[4];  // at 0x8
    u8 mField48;            // at 0x48
    u8 pad_0x49[3];         // at 0x49
    u32 mAlpha;             // at 0x4C
    u8 mField50;            // at 0x50
    u8 mScreen;             // at 0x51
    u8 mSource;             // at 0x52
    u8 mCount[6];           // at 0x53
    GXColor mColor;         // at 0x59
    f32 mField60;           // at 0x60
    f32 mField64;           // at 0x64
    RPGrpCamera* mpCamera;  // at 0x68
    struct {
        u32* mpFirst;       // at 0x0
        u32* mpSecond;      // at 0x4
    } mArrays[6];           // at 0x6C
    u8** mModels[6];         // at 0x9C
    RPSysKokeshiCtrlMgr* mpCtrl;  // at 0xB4

    virtual ~RPSysMenuKokeshiMgr();
};

extern "C" void fn_801DA26C(RPSysMenuKokeshiMgr* pThis, int index, u8 slot)
    DECOMP_DONT_INLINE;
extern "C" void fn_801DA2EC(RPSysMenuKokeshiMgr* pThis, int index, int arg);
extern "C" void fn_801D95E0(RPSysMenuKokeshiMgr* pThis, int entryCount);

/**
 * @brief Gets the fade alpha
 */
extern "C" u8 fn_801D9300(RPSysMenuKokeshiMgr* pThis) {
    return pThis->mAlpha;
}

/**
 * @brief Sets the fade-in flag
 */
extern "C" void fn_801D930C(RPSysMenuKokeshiMgr* pThis, u8 flag) {
    pThis->mField48 = flag;
}

/**
 * @brief Hides this menu
 */
extern "C" void fn_801D9584(RPSysMenuKokeshiMgr* pThis) {
    pThis->mField50 = 0;
}

/**
 * @brief Tests whether this menu is visible
 */
extern "C" u8 fn_801D9590(RPSysMenuKokeshiMgr* pThis) {
    return pThis->mField50;
}

/**
 * @brief Tests whether the Kokeshi controller failed to load a resource
 */
extern "C" int fn_801D9598(RPSysMenuKokeshiMgr* pThis, long channel) {
    return pThis->mpCtrl->isLoadError(channel);
}

/**
 * @brief Resets a Kokeshi controller resource
 */
extern "C" void fn_801D95A0(RPSysMenuKokeshiMgr* pThis, long channel) {
    pThis->mpCtrl->resetResource(channel);
}

/**
 * @brief Tests whether the Kokeshi controller is busy
 */
extern "C" bool fn_801D95A8(RPSysMenuKokeshiMgr* pThis, long channel) {
    return pThis->mpCtrl->isIdle(channel);
}

/**
 * @brief Releases a Kokeshi controller resource
 */
extern "C" void fn_801D95D8(RPSysMenuKokeshiMgr* pThis, long channel) {
    pThis->mpCtrl->notifyReleaseResource(channel);
}

/**
 * @brief Scales an offset by the menu scale into a 3D vector
 */
extern "C" void fn_801D929C(f32* pOut, RPSysMenuKokeshiMgr* pThis,
                           nw4r::lyt::Pane* pPane) DECOMP_DONT_INLINE;
extern "C" void fn_801D929C(f32* pOut, RPSysMenuKokeshiMgr* pThis,
                           nw4r::lyt::Pane* pPane) {
    nw4r::math::VEC2 vec = pPane->GetScale();

    pOut[0] = vec.x;
    pOut[1] = vec.y;
    pOut[2] = vec.x;

    f32 scale = pThis->mField64;
    pOut[0] *= scale;
    pOut[1] *= scale;
    pOut[2] *= scale;
}

/**
 * @brief Destructor
 */
RPSysMenuKokeshiMgr::~RPSysMenuKokeshiMgr() {}

/**
 * @brief Resets the party player data of every save slot
 */
extern "C" void fn_801D9314(RPSysMenuKokeshiMgr* pThis) {
    pThis->mField50 = 0;
    RPSysSaveDataMgr* pMgr = RPSysSaveDataMgr::instance();

    for (int i = 0; i < 100; i++) {
        RPPartyPlayerData data = pMgr->getPartyPlayerData(i);
        RFLCreateID id;

        data.getCreateID(&id);

        bool valid = false;
        for (int j = 0; j < 8; j++) {
            if (id.data[j] != 0) {
                valid = true;
            }
        }

        if (!valid) {
            continue;
        }
        if (i == RPSysKokeshiManager::GetOfficialDBIndexFromCreateID(&id)) {
            continue;
        }

        pThis->mField50 = 1;
        data.reset();
        pMgr->setPartyPlayerData(data, i);
    }
}

/**
 * @brief Resets the sports player data of every save slot
 */
extern "C" void fn_801D944C(RPSysMenuKokeshiMgr* pThis) {
    pThis->mField50 = 0;
    RPSysSaveDataMgr* pMgr = RPSysSaveDataMgr::instance();

    for (int i = 0; i < 100; i++) {
        RPSportsPlayerData data = pMgr->getSportsPlayerData(i);
        RFLCreateID id;

        data.getCreateID(&id);

        bool valid = false;
        for (int j = 0; j < 8; j++) {
            if (id.data[j] != 0) {
                valid = true;
            }
        }

        if (!valid) {
            continue;
        }
        if (i == RPSysKokeshiManager::GetOfficialDBIndexFromCreateID(&id)) {
            continue;
        }

        pThis->mField50 = 1;
        data.reset();
        pMgr->setSportsPlayerData(data, i);
    }
}

/**
 * @brief Pairs of Kokeshi menu offsets, selected by entry
 */
struct KokeshiOffsetPair {
    f32 x; // at 0x0
    f32 y; // at 0x4
};

/**
 * @brief Offset table of the Kokeshi menu
 */
struct KokeshiOffsetTable {
    KokeshiOffsetPair entries[5]; // at 0x0
};

/**
 * @brief Screen fields written while switching TV modes
 */
struct UnkScreenKokeshi {
    u8 pad_00[0x8];      // at 0x0
    f32 mSizeX;          // at 0x8
    u8 pad_0C[0x34 - 0xC]; // at 0xC
    u16 mFlags;          // at 0x34
    u8 pad_36[0x40 - 0x36]; // at 0x36
    f32 mPositionX;      // at 0x40
};

extern KokeshiOffsetTable lbl_80384F48;
extern "C" s32 sTVMode__Q23EGG6Screen;

/**
 * @brief Places the Kokeshi menu at the given entry and fits the screen to the
 * current TV mode
 *
 * @param pThis Object
 * @param index Table index
 * @param entry Entry within the table
 */
extern "C" void fn_801D9A20(RPSysMenuKokeshiMgr* pThis, s32 index, s32 entry) {
    KokeshiOffsetTable offsets = lbl_80384F48;

    s32 i = index == 2 ? entry : 0;
    pThis->mField60 = offsets.entries[i].x;
    pThis->mField64 = offsets.entries[i].y;

    RPGrpScreen* pScreen =
        RPGrpRenderer::GetCurrent()->GetView(pThis->mScreen)->GetScreen();

    if (index == 0) {
        if (sTVMode__Q23EGG6Screen == 0) {
            pScreen->SetPositionX(38.0f);
            pScreen->SetSizeX(532.0f);
        } else {
            pScreen->SetPositionX(51.0f);
            pScreen->SetSizeX(734.0f);
        }
    } else {
        pScreen->mFlags |= 1;
        pScreen->mPosition.x = 0.0f;
        pScreen->SetSizeX((f32)EGG::Screen::GetSizeXMax());
    }
}













/**
 * @brief Resets every model and the camera of this menu
 */
extern "C" void fn_801D9D44(RPSysMenuKokeshiMgr* pThis) {
    pThis->mField48 = 0;
    pThis->mAlpha = 0;
    pThis->mField60 = -2.0f;
    pThis->mField64 = 14.0f;

    RPGrpCamera* pCamera = pThis->mpCamera;
    pCamera->mPosition = nw4r::math::VEC3(0.0f, 0.0f, 50.0f);

    for (int source = 0; source < 6; source++) {
        for (int i = 0; i < pThis->mCount[source]; i++) {
            fn_801D8F84(pThis->mModels[source][i]);
            ((RPSysKokeshi*)pThis->mModels[source][i])
                ->GetNigaoeModel()
                ->mFlags &= ~1;
            ((RPSysKokeshi*)pThis->mModels[source][i])
                ->GetBodyModel()
                ->mFlags &= ~1;
            pThis->mArrays[source].mpFirst[i] = 0;
            pThis->mArrays[source].mpSecond[i] = 0;
        }
    }

    fn_801D95E0(pThis, 0);
}

/**
 * @brief Applies the material types and colors of every model
 *
 * @param pThis Menu
 * @param entryCount Number of used entries in the model table
 */
// TODO(fork): 88.72% layout/types: retail passes &mColor to SetBrightnessColor, so
// its parameter was a reference; the by-value one copies GXColor to the stack
// (`const GXColor` by value changes nothing). The fix needs this header and the
// definition in RPSysKokeshiManager.cpp.
extern "C" void fn_801D95E0(RPSysMenuKokeshiMgr* pThis, int entryCount) {
    RPSysKokeshiManager* pMgr =
        (RPSysKokeshiManager*)spInstance__19RPSysKokeshiManager;

    for (int source = 0; source < 6; source++) {
        for (int i = 0; i < pThis->mCount[source]; i++) {
            RPSysKokeshi* pModel =
                (RPSysKokeshi*)pThis->mModels[source][i];
            RPGrpModel* pFace = pModel->GetNigaoeModel();
            RPGrpModel* pBody = pModel->GetBodyModel();

            pMgr->SetMaterialType(pFace, (RPGrpModelRfl::MaterialType)0);
            pMgr->SetMatTevColorEffect(pBody, 0xFF, 0, 0, 0);
        }
    }

    for (int i = 0; i < entryCount; i++) {
        RPSysKokeshi* pModel = (RPSysKokeshi*)pThis->mModels
            [pThis->mEntries[i].mSource][pThis->mEntries[i].mSlot];
        RPGrpModel* pFace = pModel->GetNigaoeModel();
        RPGrpModel* pBody = pModel->GetBodyModel();

        pMgr->SetMaterialType(pFace, (RPGrpModelRfl::MaterialType)2);
        pMgr->SetBrightnessColor(pFace, pThis->mColor);
        pMgr->SetMatTevColorEffect(pBody, pThis->mColor.a, pThis->mColor.r,
                                   pThis->mColor.g, pThis->mColor.b);
    }
}

/**
 * @brief Gets one entry of an array of 16-byte records
 */
extern "C" u8* fn_801D973C(u8* pBase, int index) {
    return pBase + index * 16 + 8;
}

/**
 * @brief Gets one model of a source
 */
extern "C" u8* fn_801D92E4(RPSysMenuKokeshiMgr* pThis, int source, int slot) {
    return pThis->mModels[source][slot] + 0x68;
}

/**
 * @brief Finds an entry of the model table by its two keys
 *
 * @param pThis Menu
 * @param key Key at offset 0x4 of the entry
 * @param id Key at offset 0x8 of the entry
 * @param count Number of records
 * @return 1 when found, 0 otherwise
 */
extern "C" int fn_801D9700(RPSysMenuKokeshiMgr* pThis, int key, u32 id,
                           int count) {
    for (int i = 0; i < count; i++) {
        if (key == pThis->mEntries[i].mSource &&
            id == pThis->mEntries[i].mSlot) {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Resets every model of a source
 */
extern "C" void fn_801D98F0(RPSysMenuKokeshiMgr* pThis, int source) {
    for (int i = 0; i < pThis->mCount[source]; i++) {
        ((KokeshiModel*)pThis->mModels[source][i])->mpMatA4->mFlags &= ~1;
        ((KokeshiModel*)pThis->mModels[source][i])->mpMatA8->mFlags &= ~1;
        pThis->mArrays[source].mpFirst[i] = 0;
        pThis->mArrays[source].mpSecond[i] = 0;
    }
}

/**
 * @brief Resets one model of a source
 */
extern "C" void fn_801D996C(RPSysMenuKokeshiMgr* pThis, int source,
                           int slot) {
    ((KokeshiModel*)pThis->mModels[source][slot])->mpMatA4->mFlags &= ~1;
    ((KokeshiModel*)pThis->mModels[source][slot])->mpMatA8->mFlags &= ~1;
    pThis->mArrays[source].mpFirst[slot] = 0;
    pThis->mArrays[source].mpSecond[slot] = 0;
}

/**
 * @brief Sets one model of a source and its two attached values
 */
extern "C" void fn_801D99C8(RPSysMenuKokeshiMgr* pThis, u32 first, u32 second,
                           int source, int slot) {
    ((KokeshiModel*)pThis->mModels[source][slot])->mpMatA4->mFlags |= 1;
    ((KokeshiModel*)pThis->mModels[source][slot])->mpMatA8->mFlags |= 1;
    pThis->mArrays[source].mpFirst[slot] = first;
    pThis->mArrays[source].mpSecond[slot] = second;
}

/**
 * @brief Registers one model in an entry of the model table
 */
extern "C" void fn_801D983C(RPSysMenuKokeshiMgr* pThis, int source, u16 slot,
                           int index) {
    KokeshiEntry* pEntry = &pThis->mEntries[index];

    pEntry->mpModel = pThis->mModels[source][slot];
    pEntry->mSource = source;
    pEntry->mSlot = slot;

    switch (source) {
    case 0:
        pEntry->mType = 0;
        break;
    case 1:
        pEntry->mType = 6;
        break;
    case 2:
        pEntry->mType = 2;
        break;
    case 3:
        pEntry->mType = 3;
        break;
    case 4:
        pEntry->mType = 4;
        break;
    case 5:
        pEntry->mType = 5;
        break;
    }

    pThis->mEntries[index].mID =
        *(u16*)(pThis->mEntries[index].mpModel + 0x10);
}

/**
 * @brief Finds a model of a source by its ID and registers it in the table
 */
extern "C" void fn_801D974C(RPSysMenuKokeshiMgr* pThis, s8 source, u16 slot,
                           int index) {
    pThis->mEntries[index].mType = source;
    pThis->mEntries[index].mID = slot;

    switch (source) {
    case 0:
        pThis->mEntries[index].mSource = 0;
        break;
    case 6:
        pThis->mEntries[index].mSource = 1;
        break;
    case 2:
        pThis->mEntries[index].mSource = 2;
        break;
    case 3:
        pThis->mEntries[index].mSource = 3;
        break;
    case 4:
        pThis->mEntries[index].mSource = 4;
        break;
    case 5:
        pThis->mEntries[index].mSource = 5;
        break;
    }

    for (int i = 0; i < pThis->mCount[pThis->mEntries[index].mSource]; i++) {
        if (((KokeshiModel*)pThis->mModels[pThis->mEntries[index].mSource][i])->mID == slot) {
            pThis->mEntries[index].mpModel =
                pThis->mModels[pThis->mEntries[index].mSource][i];
            pThis->mEntries[index].mSlot = i;
            return;
        }
    }
}

/**
 * @brief Removes one model through an adjusted this pointer
 */
extern "C" void fn_801DAD14(RPSysMenuKokeshiMgr* pThis, int source, u8 slot) {
    fn_801DA26C((RPSysMenuKokeshiMgr*)((u8*)pThis - 4), source, slot);
}

/**
 * @brief Removes one model from a source
 */
extern "C" void fn_801DA26C(RPSysMenuKokeshiMgr* pThis, int source, u8 slot) {
    int index = source + 2;
    pThis->mModels[index][slot] = NULL;
    pThis->mCount[index] = 0;
}

/**
 * @brief Creates one model through an adjusted this pointer
 */
extern "C" void fn_801DAD1C(RPSysMenuKokeshiMgr* pThis, int index, int arg) {
    fn_801DA2EC((RPSysMenuKokeshiMgr*)((u8*)pThis - 4), index, arg);
}

/**
 * @brief Creates one Kokeshi head and adds it to a model list
 *
 * @param pThis Object
 * @param index Model list index
 * @param arg Mii index
 */
extern "C" void fn_801DA2EC(RPSysMenuKokeshiMgr* pThis, int index, int arg) {
    s32 modelIndex = index + 2;

    RPSysKokeshiLocation location;
    location.SetIndex(arg);
    location.SetDataSource((RFLDataSource)(index + 2));

    RPSysKokeshiGenInfo genInfo;
    genInfo.SetGenType((RPSysKokeshiManager::GenType)2);
    genInfo.SetBodyType(9);
    genInfo.SetLocation(location);

    pThis->mModels[modelIndex][pThis->mCount[modelIndex]] =
        (u8*)new Unk803C20A0(&genInfo);

    RPSysKokeshiOverloadInfo info;
    info.SetClothesType(4);

    ((RPSysKokeshi*)pThis->mModels[modelIndex][pThis->mCount[modelIndex]])
        ->LoadResource(&info);
    ((RPSysKokeshi*)pThis->mModels[modelIndex][pThis->mCount[modelIndex]])
        ->GetNigaoeModel()
        ->SetDrawScene(pThis->mSource);
    ((RPSysKokeshi*)pThis->mModels[modelIndex][pThis->mCount[modelIndex]])
        ->GetBodyModel()
        ->SetDrawScene(pThis->mSource);
    ((RPSysKokeshi*)pThis->mModels[modelIndex][pThis->mCount[modelIndex]])
        ->ApplyLightTexture(pThis->mSource);

    fn_801D8F84(pThis->mModels[modelIndex][pThis->mCount[modelIndex]]);

    pThis->mCount[modelIndex]++;
}

extern "C" void fn_801D8DF0(void* pHead, void* pMtx, void* pOffset);
extern "C" void fn_801D8E6C(void* pHead, u32 flag);
extern "C" void fn_801D9078(EGG::Matrix34f* pMtx, RPSysMenuKokeshiMgr* pThis,
                            void* pModel);

struct KokeshiVec3 {
    f32 x;
    f32 y;
    f32 z;
};

/**
 * @brief Updates the kokeshi avatars' animation and alpha
 */
extern "C" void fn_801D9BC0(RPSysMenuKokeshiMgr* pThis) {
    if (pThis->mField48 != 0) {
        pThis->mAlpha += 30;

        if ((s32)pThis->mAlpha > 0xFF) {
            pThis->mAlpha = 0xFF;
        }
    } else {
        pThis->mAlpha -= 30;

        if ((s32)pThis->mAlpha < 0) {
            pThis->mAlpha = 0;
        }
    }

    u8 alpha = pThis->mAlpha;
    RPGrpDrawPathManager* pPathMgr =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(1);
    pPathMgr->GetDrawPathXluSnap()->GetXluSnap()->BYTE_0x7D = alpha;

    pThis->mpCamera->CalcMatrix();

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < pThis->mCount[i]; j++) {
            if (pThis->mArrays[i].mpFirst[j] != 0) {
                KokeshiVec3 offset;
                f32 scale = pThis->mField64;
                offset.x = scale;
                offset.y = scale;
                offset.z = scale;

                if (pThis->mArrays[i].mpSecond[j] != 0) {
                    KokeshiVec3 tmp;
                    fn_801D929C(
                        &tmp.x, pThis,
                        (nw4r::lyt::Pane*)pThis->mArrays[i].mpSecond[j]);
                    offset = tmp;
                }

                EGG::Matrix34f mtx;
                fn_801D9078(&mtx, pThis,
                            (void*)pThis->mArrays[i].mpFirst[j]);
                fn_801D8DF0(pThis->mModels[i][j], &mtx, &offset);
                fn_801D8E6C(pThis->mModels[i][j],
                             pThis->mAlpha != 0xFF);
            }
        }
    }

    pThis->mpCtrl->calc();
}

extern "C" {
extern void fn_801D9E50(RPSysMenuKokeshiMgr* pThis);
extern EGG::LightManager* fn_801ADE90(RPGrpModelManager* pModelMgr,
                                     u8 source);
}

extern "C" {
extern u8 lbl_80384F70[];
extern void system_halt(char* pFile, int line, char* pMsg, ...);
extern s32 lbl_80384F30[];
extern s32 lbl_804C1DF0;
extern s32 lbl_804C1DF4;
extern "C" void fn_801AF628(void* pRenderer, u8 screen, void* pCamera,
                            void* pScreen);
}

/**
 * @brief Constructor
 */
// TODO(fork): 98.46% registers: every register and every control transfer is
// retail's; what is left is the two zero-fill loops below, where retail reloads
// the count from the stack for the unrolled-copy trip test (a second read of
// `counts[i]`) while this body reuses the register it already holds. The reload
// is decided before register allocation, in the unroller's CommonSubs merge (a
// reference decomp of the same constructor traced it there and abandoned
// matching after a full sweep); nine more condition spellings, int/u32
// indices, a positive-count guard, cast bounds and a u32 count array changed
// nothing here, and neither did a bare-count guard, the step moved into the
// body, or a while with the bound on the left, so it is not reachable from a
// plain source shape.
RPSysMenuKokeshiMgr::RPSysMenuKokeshiMgr(u8 screen, u8 source)
    : IRPSysHostIOSocket((const char*)(lbl_80384F70 + 0x3A)) {
    mField48 = 0;
    mAlpha = 0;
    mField50 = 0;
    mScreen = screen;
    mSource = source;
    mColor.r = 0x82;
    mColor.g = 0x8C;
    mColor.b = 0x96;
    mColor.a = 0;

    mpCamera = new RPGrpCamera;
    mpCamera->mCameraType = RPGrpCamera::ECameraType_LookAt;

    RPGrpScreen* pScreen = new RPGrpScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pScreen->SetFovy(5.0f);
    pScreen->mFlags |= 7;

    fn_801AF628(RPGrpRenderer::GetCurrent(), mScreen, mpCamera, pScreen);

    RPGrpRenderer::GetCurrent()->GetView(mScreen)->SetDrawScene(mSource);
    RPGrpRenderer::GetCurrent()
        ->GetView(mScreen)
        ->SetFlags(RPGrpView::EFlag_FillBufferTexture);

    for (int i = 0; i < 6; i++) {
        mCount[i] = 0;
    }

    s32 counts[6];
    const s32* pCount = lbl_80384F30;
    for (int i = 0; i < 6; i++) {
        counts[i] = *pCount++;
    }

    for (int i = 0; i < 6; i++) {
        mArrays[i].mpFirst =
            (u32*)::operator new[](counts[i] * 4);
        mArrays[i].mpSecond =
            (u32*)::operator new[](counts[i] * 4);
    }

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < counts[i]; j++) {
            mArrays[i].mpFirst[j] = 0;
            mArrays[i].mpSecond[j] = 0;
        }
    }

    for (int i = 0; i < 6; i++) {
        mModels[i] = (u8**)::operator new[](counts[i] * 4);
    }

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < counts[i]; j++) {
            mModels[i][j] = NULL;
        }
    }

    s32 sources[2];
    sources[0] = lbl_804C1DF0;
    sources[1] = lbl_804C1DF4;

    for (int i = 0; i <= 1; i++) {
        RPSysKokeshiIterater iterater((RFLDataSource)sources[i]);
        RPSysKokeshiLocation location;
        location.SetDataSource((RFLDataSource)sources[i]);

        RPSysKokeshiGenInfo genInfo;
        genInfo.SetGenType((RPSysKokeshiManager::GenType)2);
        genInfo.SetBodyType(9);

        s32 slot = 0;
        for (int j = 0; j < 100; j++) {
            if (!iterater.Update()) {
                break;
            }
            location.SetIndex(iterater.GetIndex());
            genInfo.SetLocation(location);
            mModels[i][slot] = (u8*)new Unk803C20A0(&genInfo);
            slot++;
            mCount[i]++;
        }
    }

    mpCtrl = new RPSysKokeshiCtrlMgr(this, EGG::Heap::getCurrentHeap(),
                                    0x100000);
}

/**
 * @brief Checks the magic of a light texture binary and applies it
 */
extern "C" void fn_801DAABC(
    EGG::LightTextureManager* pThis,
    EGG::IBinary<EGG::LightTextureManager>::Bin* pOther) DECOMP_DONT_INLINE {
    if (pOther == NULL) {
        system_halt((char*)(lbl_80384F70 + 0x45), 0x56,
                    (char*)(lbl_80384F70 + 0x52));
    }

    if (pThis->GetBinaryType()[0] != pOther->magic[0] ||
        pThis->GetBinaryType()[1] != pOther->magic[1] ||
        pThis->GetBinaryType()[2] != pOther->magic[2] ||
        pThis->GetBinaryType()[3] != pOther->magic[3]) {
        system_halt((char*)(lbl_80384F70 + 0x45), 0x5d,
                    (char*)(lbl_80384F70 + 0x56));
    }

    pThis->SetBinaryInner(*pOther);
}

/**
 * @brief Checks the magic of a light manager binary and applies it
 */
extern "C" void fn_801DABE8(
    EGG::LightManager* pThis,
    EGG::IBinary<EGG::LightManager>::Bin* pOther) DECOMP_DONT_INLINE {
    if (pOther == NULL) {
        system_halt((char*)(lbl_80384F70 + 0x45), 0x56,
                    (char*)(lbl_80384F70 + 0x52));
    }

    if (pThis->GetBinaryType()[0] != pOther->magic[0] ||
        pThis->GetBinaryType()[1] != pOther->magic[1] ||
        pThis->GetBinaryType()[2] != pOther->magic[2] ||
        pThis->GetBinaryType()[3] != pOther->magic[3]) {
        system_halt((char*)(lbl_80384F70 + 0x45), 0x5d,
                    (char*)(lbl_80384F70 + 0x56));
    }

    pThis->SetBinaryInner(*pOther);
}

/**
 * @brief Loads every Kokeshi model of the current party and sets its source
 */
extern "C" void fn_801DA100(RPSysMenuKokeshiMgr* pThis, EGG::Archive* pArchive) {
    RPSysKokeshiManager::CreateLightTexture(pThis->mSource);

    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, "Environment/scene_Light.plight", NULL);

    fn_801DABE8(fn_801ADE90(RPGrpModelManager::GetCurrent(), pThis->mSource),
                (EGG::IBinary<EGG::LightManager>::Bin*)pFile);

    void* pFile2 = RPSysResourceManager::GetFileFromArchive(
        pArchive, "Environment/scene_Lm.plmap", NULL);

    EGG::LightTextureManager* pLightTexMgr;

    RPGrpDrawPathLightMap* pLightMap =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(pThis->mSource)
            ->GetDrawPathLightMap();

    pLightMap->GetLightTextureManager()->mFlags |= 4;

    pLightTexMgr = pLightMap->GetLightTextureManager();
    fn_801DAABC(pLightTexMgr,
                (EGG::IBinary<EGG::LightTextureManager>::Bin*)pFile2);

    RPSysKokeshiOverloadInfo info;
    info.SetClothesType(4);

    for (s32 i = 0; i < 6; i++) {
        for (s32 j = 0; j < pThis->mCount[i]; j++) {
            if (pThis->mModels[i][j] == NULL) {
                continue;
            }

            ((RPSysKokeshi*)pThis->mModels[i][j])->LoadResource(&info);

            ((RPSysKokeshi*)pThis->mModels[i][j])
                ->GetNigaoeModel()
                ->SetDrawScene(pThis->mSource);
            ((RPSysKokeshi*)pThis->mModels[i][j])
                ->GetBodyModel()
                ->SetDrawScene(pThis->mSource);

            ((RPSysKokeshi*)pThis->mModels[i][j])
                ->ApplyLightTexture(pThis->mSource);
        }
    }

    fn_801D9E50(pThis);
}

/**
 * @brief Sorts the Kokeshi models by debut time and moves the flagged ones back
 *
 * @param pThis Menu
 */
extern "C" void fn_801D9E50(RPSysMenuKokeshiMgr* pThis) {
    u16 idI;
    u16 idJ;
    s32 found = 0;

    if (RPSysProjectLocal::instance()->getPack() == 0) {
        fn_801D944C(pThis);

        for (s32 i = 0; i < pThis->mCount[0] - 1; i++) {
            for (s32 j = i + 1; j < pThis->mCount[0]; j++) {
                idI = ((KokeshiModel*)pThis->mModels[0][i])->getID();
                idJ = ((KokeshiModel*)pThis->mModels[0][j])->getID();
                RPSportsPlayerData dataI = RPSysSaveDataMgr::instance()->getSportsPlayerData(idI);
                u32 timeI = dataI.getDebutTime();
                RPSportsPlayerData dataJ = RPSysSaveDataMgr::instance()->getSportsPlayerData(idJ);

                if (timeI < dataJ.getDebutTime()) {
                    u8* pTmp = pThis->mModels[0][i];
                    pThis->mModels[0][i] = pThis->mModels[0][j];
                    pThis->mModels[0][j] = pTmp;
                }
            }
        }

        for (s32 i = 0; i < pThis->mCount[0]; i++) {
            RPSportsPlayerData data =
                RPSysSaveDataMgr::instance()->getSportsPlayerData(
                    ((KokeshiModel*)pThis->mModels[0][i])->getID());

            if (data.getDebutTime() == 0) {
                found = i;
                break;
            }
        }
    } else {
        fn_801D9314(pThis);

        for (s32 i = 0; i < pThis->mCount[0] - 1; i++) {
            for (s32 j = i + 1; j < pThis->mCount[0]; j++) {
                idI = ((KokeshiModel*)pThis->mModels[0][i])->getID();
                idJ = ((KokeshiModel*)pThis->mModels[0][j])->getID();
                RPPartyPlayerData dataI = RPSysSaveDataMgr::instance()->getPartyPlayerData(idI);
                u32 timeI = dataI.getDebutTime();
                RPPartyPlayerData dataJ = RPSysSaveDataMgr::instance()->getPartyPlayerData(idJ);

                if (timeI < dataJ.getDebutTime()) {
                    u8* pTmp = pThis->mModels[0][i];
                    pThis->mModels[0][i] = pThis->mModels[0][j];
                    pThis->mModels[0][j] = pTmp;
                }
            }
        }

        for (s32 i = 0; i < pThis->mCount[0]; i++) {
            RPPartyPlayerData data =
                RPSysSaveDataMgr::instance()->getPartyPlayerData(
                    ((KokeshiModel*)pThis->mModels[0][i])->getID());

            if (data.getDebutTime() == 0) {
                found = i;
                break;
            }
        }
    }

    for (s32 i = found; i < pThis->mCount[0] - 1; i++) {
        if ((((KokeshiModel*)pThis->mModels[0][i])->mFlags9C >> 17 & 1) == 0) {
            for (s32 j = i + 1; j < pThis->mCount[0]; j++) {
                if ((((KokeshiModel*)pThis->mModels[0][j])->mFlags9C >> 17 & 1) != 0) {
                    u8* pTmp = pThis->mModels[0][i];
                    pThis->mModels[0][i] = pThis->mModels[0][j];
                    pThis->mModels[0][j] = pTmp;
                }
            }
        }
    }
}

/**
 * @brief Builds the billboard matrix of one Kokeshi avatar from the screen
 * position stored in its model matrix
 *
 * @param pMtx Destination matrix
 * @param pThis Manager
 * @param pModel Kokeshi model
 */
extern "C" void fn_801D9078(EGG::Matrix34f* pMtx, RPSysMenuKokeshiMgr* pThis,
                            void* pModel) {
    // scaffolding: the model's world matrix, read until its type is known
    EGG::Matrix34f mtx = *(EGG::Matrix34f*)((u8*)pModel + 0x84);

    nw4r::math::VEC2 screenPos;
    screenPos.y = mtx(1, 3);
    screenPos.x = mtx(0, 3);

    EGG::Vector3f pos;
    RPGrpRenderer::GetCurrent()
        ->GetView(pThis->mScreen)
        ->GetScreenToWorld(&pos, screenPos);
    pos.y += pThis->mField60;

    // scaffolding: the camera's matrix, read until its type is known
    EGG::Matrix34f camMtx = *(EGG::Matrix34f*)pThis->mpCamera;
    EGG::Vector3f camPos(camMtx(0, 3), camMtx(1, 3), camMtx(2, 3));

    EGG::Vector3f dir = camPos - pos;
    EGG::Vector3f up(0.0f, 1.0f, 0.0f);
    EGG::Vector3f right = up.cross(dir);
    up = dir.cross(right);

    right.normalise();
    up.normalise();
    dir.normalise();

    pMtx->setBase(0, right);
    pMtx->setBase(1, up);
    pMtx->setBase(2, dir);
    pMtx->setTranslation(pos);
}
