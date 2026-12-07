#include <types.h>

#include <Pack/RPKernel/RPSysKokeshiCtrlMgr.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>

// Forward declarations
struct RPSysMenuKokeshiMgr;

// Extern Functions
extern "C" void* spInstance__19RPSysKokeshiManager;
extern "C" void SetMaterialType__19RPSysKokeshiManagerFP10RPGrpModelQ213RPGrpModelRfl12MaterialType(
    void* pMgr, void* pModel, int type);
extern "C" void SetMatTevColorEffect__19RPSysKokeshiManagerFP10RPGrpModelUcUcUcUc(
    void* pMgr, void* pModel, u8 a, u8 b, u8 c, u8 d);
extern "C" void SetBrightnessColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor(
    void* pMgr, void* pModel, u8* pColor);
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
struct RPSysMenuKokeshiMgr : public IRPSysHostIOSocket {
    u8 unk04[0x8 - 0x4];     // at 0x4
    KokeshiEntry mEntries[4];  // at 0x8
    u8 mField48;            // at 0x48
    u8 pad_0x49[3];         // at 0x49
    u32 mAlpha;             // at 0x4C
    u8 mField50;            // at 0x50
    u8 mScreen;             // at 0x51
    u8 mSource;             // at 0x52
    u8 mCount[6];           // at 0x53
    u8 mColor[4];           // at 0x59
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
 * @brief Resets every model and the camera of this menu
 */
extern "C" void fn_801D9D44(RPSysMenuKokeshiMgr* pThis) {
    pThis->mField48 = 0;
    pThis->mAlpha = 0;
    pThis->mField60 = -2.0f;
    pThis->mField64 = 14.0f;

    pThis->mpCamera->mPosition.x = 0.0f;
    pThis->mpCamera->mPosition.y = 0.0f;
    pThis->mpCamera->mPosition.z = 50.0f;

    for (int source = 0; source < 6; source++) {
        for (int i = 0; i < pThis->mCount[source]; i++) {
            fn_801D8F84(pThis->mModels[source][i]);
            ((KokeshiModel*)pThis->mModels[source][i])->mpMatA4->mFlags &= ~1;
            ((KokeshiModel*)pThis->mModels[source][i])->mpMatA8->mFlags &= ~1;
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
extern "C" void fn_801D95E0(RPSysMenuKokeshiMgr* pThis, int entryCount) {
    void* pMgr = spInstance__19RPSysKokeshiManager;

    for (int source = 0; source < 6; source++) {
        for (int i = 0; i < pThis->mCount[source]; i++) {
            KokeshiModel* pModel =
                (KokeshiModel*)pThis->mModels[source][i];

            SetMaterialType__19RPSysKokeshiManagerFP10RPGrpModelQ213RPGrpModelRfl12MaterialType(
                pMgr, pModel->mpMatA4, 0);
            SetMatTevColorEffect__19RPSysKokeshiManagerFP10RPGrpModelUcUcUcUc(
                pMgr, pModel->mpMatA8, 0xFF, 0, 0, 0);
        }
    }

    for (int i = 0; i < entryCount; i++) {
        KokeshiModel* pModel = (KokeshiModel*)pThis->mModels
            [pThis->mEntries[i].mSource][pThis->mEntries[i].mSlot];

        SetMaterialType__19RPSysKokeshiManagerFP10RPGrpModelQ213RPGrpModelRfl12MaterialType(
            pMgr, pModel->mpMatA4, 2);
        SetBrightnessColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor(
            pMgr, pModel->mpMatA4, pThis->mColor);
        SetMatTevColorEffect__19RPSysKokeshiManagerFP10RPGrpModelUcUcUcUc(
            pMgr, pModel->mpMatA8, pThis->mColor[3], pThis->mColor[0],
            pThis->mColor[1], pThis->mColor[2]);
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

extern "C" void fn_801D8DF0(void* pHead, void* pMtx, void* pOffset);
extern "C" void fn_801D8E6C(void* pHead, u32 flag);
extern "C" void fn_801D9078(void* pMtx, RPSysMenuKokeshiMgr* pThis,
                            u32 entry);

struct KokeshiVec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct KokeshiMtx34 {
    f32 m[12];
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

                KokeshiMtx34 mtx;
                fn_801D9078(&mtx, pThis, pThis->mArrays[i].mpFirst[j]);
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
        pArchive, (const char*)lbl_80384F70, NULL);

    fn_801DABE8(fn_801ADE90(RPGrpModelManager::GetCurrent(), pThis->mSource),
                (EGG::IBinary<EGG::LightManager>::Bin*)pFile);

    void* pFile2 = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)(lbl_80384F70 + 0x1F), NULL);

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
