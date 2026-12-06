#include <types.h>

// Forward declarations
struct RPSysMenuKokeshiMgr;

// Extern Functions
extern "C" int isIdle__19RPSysKokeshiCtrlMgrCFl(void* pCtrl, long channel);
extern "C" int isLoadError__19RPSysKokeshiCtrlMgrCFl(void* pCtrl,
                                                     long channel);
extern "C" int notifyReleaseResource__19RPSysKokeshiCtrlMgrFl(void* pCtrl,
                                                              long channel);
extern "C" int resetResource__19RPSysKokeshiCtrlMgrFl(void* pCtrl,
                                                      long channel);
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pSocket, int freeFlag);
extern "C" void* spInstance__19RPSysKokeshiManager;
extern "C" void SetMaterialType__19RPSysKokeshiManagerFP10RPGrpModelQ213RPGrpModelRfl12MaterialType(
    void* pMgr, void* pModel, int type);
extern "C" void SetMatTevColorEffect__19RPSysKokeshiManagerFP10RPGrpModelUcUcUcUc(
    void* pMgr, void* pModel, u8 a, u8 b, u8 c, u8 d);
extern "C" void SetBrightnessColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor(
    void* pMgr, void* pModel, u8* pColor);
extern "C" void fn_801D8F84(void* pHead);
extern "C" void* spInstance__16RPSysSaveDataMgr;
extern "C" void getPartyPlayerData__16RPSysSaveDataMgrCFl(void* pOut,
                                                          void* pMgr,
                                                          long index);
extern "C" void getSportsPlayerData__16RPSysSaveDataMgrCFl(void* pOut,
                                                           void* pMgr,
                                                           long index);
extern "C" void getCreateID__17RPPartyPlayerDataCFP11RFLCreateID(void* pThis,
                                                                void* pID);
extern "C" void getCreateID__18RPSportsPlayerDataCFP11RFLCreateID(void* pThis,
                                                                 void* pID);
extern "C" short GetOfficialDBIndexFromCreateID__19RPSysKokeshiManagerFPC11RFLCreateID(
    void* pID);
extern "C" void reset__17RPPartyPlayerDataFv(void* pThis);
extern "C" void reset__18RPSportsPlayerDataFv(void* pThis);
extern "C" void setPartyPlayerData__16RPSysSaveDataMgrFRC17RPPartyPlayerDatal(
    void* pMgr, void* pData, long index);
extern "C" void setSportsPlayerData__16RPSysSaveDataMgrFRC18RPSportsPlayerDatal(
    void* pMgr, void* pData, long index);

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
struct RPSysMenuKokeshiMgr {
    u8 pad_0x00[0x8];        // at 0x0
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
    struct {
        u8 pad_0x0[0xC0];  // at 0x0
        f32 mFieldC0;      // at 0xC0
        f32 mFieldC4;      // at 0xC4
        f32 mFieldC8;      // at 0xC8
    }* mpCamera;            // at 0x68
    struct {
        u32* mpFirst;       // at 0x0
        u32* mpSecond;      // at 0x4
    } mArrays[6];           // at 0x6C
    u8** mModels[6];         // at 0x9C
    void* mpCtrl;           // at 0xB4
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
    return isLoadError__19RPSysKokeshiCtrlMgrCFl(pThis->mpCtrl, channel);
}

/**
 * @brief Resets a Kokeshi controller resource
 */
extern "C" int fn_801D95A0(RPSysMenuKokeshiMgr* pThis, long channel) {
    return resetResource__19RPSysKokeshiCtrlMgrFl(pThis->mpCtrl, channel);
}

/**
 * @brief Tests whether the Kokeshi controller is busy
 */
extern "C" bool fn_801D95A8(RPSysMenuKokeshiMgr* pThis, long channel) {
    return isIdle__19RPSysKokeshiCtrlMgrCFl(pThis->mpCtrl, channel);
}

/**
 * @brief Releases a Kokeshi controller resource
 */
extern "C" int fn_801D95D8(RPSysMenuKokeshiMgr* pThis, long channel) {
    return notifyReleaseResource__19RPSysKokeshiCtrlMgrFl(pThis->mpCtrl,
                                                          channel);
}

/**
 * @brief Scales an offset by the menu scale into a 3D vector
 */
extern "C" void fn_801D929C(f32* pOut, RPSysMenuKokeshiMgr* pThis,
                           u8* pSource) DECOMP_DONT_INLINE;
extern "C" void fn_801D929C(f32* pOut, RPSysMenuKokeshiMgr* pThis,
                           u8* pSource) {
    struct Vec2 {
        f32 x;
        f32 y;
    };
    Vec2 vec = *(Vec2*)(pSource + 0x44);

    pOut[0] = vec.x;
    pOut[1] = vec.y;
    pOut[2] = vec.x;

    f32 scale = pThis->mField64;
    pOut[0] *= scale;
    pOut[1] *= scale;
    pOut[2] *= scale;
}

/**
 * @brief Destroys this menu and optionally frees it
 *
 * @param pThis Menu
 * @param freeFlag Whether the menu should be freed
 * @return Destroyed menu
 */
extern "C" void* fn_801DA294(RPSysMenuKokeshiMgr* pThis, int freeFlag) {
    if (pThis != NULL) {
        __dt__18IRPSysHostIOSocketFv(pThis, 0);

        if (freeFlag > 0) {
            ::operator delete(pThis);
        }
    }

    return pThis;
}

/**
 * @brief Resets the party player data of every save slot
 */
extern "C" void fn_801D9314(RPSysMenuKokeshiMgr* pThis) {
    pThis->mField50 = 0;
    void* pMgr = spInstance__16RPSysSaveDataMgr;

    for (int i = 0; i < 100; i++) {
        u8 data[0xD0];
        u8 id[8];

        getPartyPlayerData__16RPSysSaveDataMgrCFl(data, pMgr, i);
        getCreateID__17RPPartyPlayerDataCFP11RFLCreateID(data, id);

        bool valid = false;
        for (int j = 0; j < 8; j++) {
            if (id[j] != 0) {
                valid = true;
            }
        }

        if (!valid) {
            continue;
        }
        if (i == GetOfficialDBIndexFromCreateID__19RPSysKokeshiManagerFPC11RFLCreateID(
                     id)) {
            continue;
        }

        pThis->mField50 = 1;
        reset__17RPPartyPlayerDataFv(data);
        setPartyPlayerData__16RPSysSaveDataMgrFRC17RPPartyPlayerDatal(pMgr,
                                                                       data, i);
    }
}

/**
 * @brief Resets the sports player data of every save slot
 */
extern "C" void fn_801D944C(RPSysMenuKokeshiMgr* pThis) {
    pThis->mField50 = 0;
    void* pMgr = spInstance__16RPSysSaveDataMgr;

    for (int i = 0; i < 100; i++) {
        u8 data[0x460];
        u8 id[8];

        getSportsPlayerData__16RPSysSaveDataMgrCFl(data, pMgr, i);
        getCreateID__18RPSportsPlayerDataCFP11RFLCreateID(data, id);

        bool valid = false;
        for (int j = 0; j < 8; j++) {
            if (id[j] != 0) {
                valid = true;
            }
        }

        if (!valid) {
            continue;
        }
        if (i == GetOfficialDBIndexFromCreateID__19RPSysKokeshiManagerFPC11RFLCreateID(
                     id)) {
            continue;
        }

        pThis->mField50 = 1;
        reset__18RPSportsPlayerDataFv(data);
        setSportsPlayerData__16RPSysSaveDataMgrFRC18RPSportsPlayerDatal(
            pMgr, data, i);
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

    pThis->mpCamera->mFieldC0 = 0.0f;
    pThis->mpCamera->mFieldC4 = 0.0f;
    pThis->mpCamera->mFieldC8 = 50.0f;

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
 * @brief Finds an entry of a 16-byte record array by its two keys
 *
 * @param pEntry First record
 * @param key Key at offset 0xC
 * @param id Key at offset 0x10
 * @param count Number of records
 * @return 1 when found, 0 otherwise
 */
extern "C" int fn_801D9700(u8* pEntry, int key, u32 id, int count) {
    for (; count > 0; count--) {
        if (key == *(int*)(pEntry + 0xC) && id == *(u16*)(pEntry + 0x10)) {
            return 1;
        }

        pEntry += 0x10;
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

extern "C" void* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pMgr,
                                                             u8 index);
extern void* spCurrent__17RPGrpModelManager;
extern "C" void CalcMatrix__11RPGrpCameraFv(void* pCamera);
extern "C" void calc__19RPSysKokeshiCtrlMgrFv(void* pCtrl);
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
    u8* pDraw = *(u8**)(*(u8**)(
        (u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(
            spCurrent__17RPGrpModelManager, 1) + 0x20) + 0xC);
    pDraw[0x7D] = alpha;

    CalcMatrix__11RPGrpCameraFv(pThis->mpCamera);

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
                    fn_801D929C(&tmp.x, pThis,
                                (u8*)pThis->mArrays[i].mpSecond[j]);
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

    calc__19RPSysKokeshiCtrlMgrFv(pThis->mpCtrl);
}

/**
 * @brief Four-byte identification value
 */
struct KokeshiID {
    u8 b[4]; // at 0x0
};

/**
 * @brief Object whose first virtuals expose and take the identification value
 */
struct KokeshiIDHolder {
    virtual void v1(KokeshiID* pID); // at 0x8
    virtual void v2();               // at 0xC
    virtual const char* v3();        // at 0x10
};

extern "C" {
extern void CreateLightTexture__19RPSysKokeshiManagerFUc(u8 source);
extern void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    void* pArchive, const char* pName, u32* pSize);
extern void* fn_801ADE90(void* pModelMgr, u8 source);
extern void* spCurrent__17RPGrpModelManager;
extern void* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pModelMgr,
                                                         u8 source);
extern void __ct__24RPSysKokeshiOverloadInfoFv(void* pInfo);
extern void __dt__24RPSysKokeshiOverloadInfoFv(void* pInfo, s32 freeFlag);
extern void fn_801D9E50(RPSysMenuKokeshiMgr* pThis);
}

/**
 * @brief Overload information handed to every Kokeshi model
 */
struct RPSysKokeshiOverloadInfo {
    u16 mType; // at 0x0
};

/**
 * @brief Virtual interface of a Kokeshi model
 */
class KokeshiModelVirtual {
public:
    virtual void vfn_08();                       // at 0x8
    virtual void vfn_0C(RPSysKokeshiOverloadInfo* pInfo); // at 0xC
    virtual void vfn_10(u8 source);              // at 0x10
};

/**
 * @brief Draw path manager of one Kokeshi
 */
struct KokeshiDrawPathMgr {
    u8 pad_0x0[0x18]; // at 0x0
    void* mpPath;     // at 0x18
};

extern "C" {
extern u8 lbl_80384F70[];
extern void system_halt(char* pFile, int line, char* pMsg, ...);
}

/**
 * @brief Checks the identification value against another one and commits it
 */
extern "C" void fn_801DAABC(KokeshiIDHolder* pThis,
                            KokeshiID* pOther) DECOMP_DONT_INLINE {
    if (pOther == NULL) {
        system_halt((char*)(lbl_80384F70 + 0x45), 0x56,
                    (char*)(lbl_80384F70 + 0x52));
    }

    if (pThis->v3()[0] != pOther->b[0] || pThis->v3()[1] != pOther->b[1] ||
        pThis->v3()[2] != pOther->b[2] || pThis->v3()[3] != pOther->b[3]) {
        system_halt((char*)(lbl_80384F70 + 0x45), 0x5d,
                    (char*)(lbl_80384F70 + 0x56));
    }

    pThis->v1(pOther);
}

/**
 * @brief Checks the identification value against another one and commits it
 */
extern "C" void fn_801DABE8(KokeshiIDHolder* pThis,
                            KokeshiID* pOther) DECOMP_DONT_INLINE {
    if (pOther == NULL) {
        system_halt((char*)(lbl_80384F70 + 0x45), 0x56,
                    (char*)(lbl_80384F70 + 0x52));
    }

    if (pThis->v3()[0] != pOther->b[0] || pThis->v3()[1] != pOther->b[1] ||
        pThis->v3()[2] != pOther->b[2] || pThis->v3()[3] != pOther->b[3]) {
        system_halt((char*)(lbl_80384F70 + 0x45), 0x5d,
                    (char*)(lbl_80384F70 + 0x56));
    }

    pThis->v1(pOther);
}

/**
 * @brief Loads every Kokeshi model of the current party and sets its source
 */
extern "C" void fn_801DA100(RPSysMenuKokeshiMgr* pThis, void* pArchive) {
    CreateLightTexture__19RPSysKokeshiManagerFUc(pThis->mSource);

    void* pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        pArchive, (const char*)lbl_80384F70, NULL);

    fn_801DABE8((KokeshiIDHolder*)fn_801ADE90(spCurrent__17RPGrpModelManager,
                                              pThis->mSource),
                (KokeshiID*)pFile);

    void* pFile2 =
        GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
            pArchive, (const char*)(lbl_80384F70 + 0x1F), NULL);

    u8* pFlags;

    KokeshiDrawPathMgr* pMgr = (KokeshiDrawPathMgr*)
        GetDrawPathManager__17RPGrpModelManagerCFUc(
            spCurrent__17RPGrpModelManager, pThis->mSource);

    void* pPath = pMgr->mpPath;

    pFlags = *(u8**)((u8*)pPath + 0xC);
    pFlags[4] |= 4;

    fn_801DAABC((KokeshiIDHolder*)*(void**)((u8*)pPath + 0xC),
                (KokeshiID*)pFile2);

    RPSysKokeshiOverloadInfo info;
    __ct__24RPSysKokeshiOverloadInfoFv(&info);
    info.mType = 4;

    for (s32 i = 0; i < 6; i++) {
        for (s32 j = 0; j < pThis->mCount[i]; j++) {
            if (pThis->mModels[i][j] == NULL) {
                continue;
            }

            ((KokeshiModelVirtual*)pThis->mModels[i][j])->vfn_0C(&info);

            *(u8*)((u8*)((KokeshiModel*)pThis->mModels[i][j])->mpMatA4 + 1) =
                pThis->mSource;
            *(u8*)((u8*)((KokeshiModel*)pThis->mModels[i][j])->mpMatA8 + 1) =
                pThis->mSource;

            ((KokeshiModelVirtual*)pThis->mModels[i][j])->vfn_10(pThis->mSource);
        }
    }

    fn_801D9E50(pThis);
    __dt__24RPSysKokeshiOverloadInfoFv(&info, -1);
}
