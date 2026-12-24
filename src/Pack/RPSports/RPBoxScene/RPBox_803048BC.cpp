#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>

#include <Pack/RPSports/RPBoxScene.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>

#include <Pack/RPKernel.h>

#include <Pack/RPSystem.h>

#include <Pack/RPUtility.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803001ECPriv.h>

#include <Pack/RPUtility/RPUtlFrameStep.h>

u16 lbl_804BE930 = 1500;
u16 lbl_804BE932 = 1600;
u16 lbl_804BE934 = 50;

struct Unk80304D70Scene {
    char unk0[0x68];  // at 0x0
    void* unk68;      // at 0x68
    char unk6C[0x24]; // at 0x6C
    void* unk90;      // at 0x90
    char unk94[0x18]; // at 0x94
    void* unkAC;      // at 0xAC
};

extern "C" {
extern Unk80304D70Scene* lbl_804BF958;
extern void* lbl_804BF740;

int fn_801F9410(void* pMgr);
int fn_801F8E04(void* pDB);
void* fn_801F8E0C(void* pDB, s16 index);
u16 fn_801F8DEC(void* pData);
f32 fn_801EFA00(void* pObj, s32 arg);
int fn_802CB9CC(void* pObj, int arg);
}

/**
 * @brief Unused
 */
extern "C" void fn_803053C4() {}

/**
 * @brief Constructs the Kokeshi manager
 */
Unk80304A5C::Unk80304A5C() {
    mpMiddleDB = NULL;

    for (int i = 0; i < 6; i++) {
        mEntries[i].mpModel = NULL;
        mEntries[i].mpIcon = NULL;
    }
}

/**
 * @brief Creates the middle database and the six Kokeshi with their icons
 */
void Unk80304A5C::unk0C() {
    void* pDB = lbl_804BF958->unk90;
    int playerNum = fn_801F9410(lbl_804BF740);

    RPSysMiddleDBGenInfo dbInfo;
    RPSysAppMiiManager* pMiiManager =
        RP_GET_INSTANCE(RPSysResourceManager)->GetAppMiiManager();
    dbInfo.SetType(RFLMiddleDBType_UserSet);
    dbInfo.SetSize(fn_801F8E04(pDB) + 4);
    dbInfo.SetMiiManager(pMiiManager);
    mpMiddleDB = new RPSysMiddleDB(&dbInfo);

    RPSysKokeshiLocation location;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(mpMiddleDB);

    for (int i = 0; i < 6; i++) {
        mEntries[i].mUnk8 = 0;
        mEntries[i].mUnkC = -1;

        RPSysKokeshiGenInfo info;
        info.SetViewNo(3);
        info.SetResolution(RFLResolution_128M);
        info.SetExpressionFlag(0x21);
        info.SetBodyType(7);

        if (i < playerNum) {
            info.SetGenType(RPSysKokeshiManager::GenType_Player);
            info.SetPlayerNo(i);
            mEntries[i].mUnk8 |= 3;
        } else if (i == 4) {
            f32 score = lbl_804BF958->unk68 == NULL
                            ? 0.0f
                            : fn_801EFA00(lbl_804BF958->unk68, 0);
            mUnk80 = score / lbl_804BE930;
            if (mUnk80 > 1.0f) {
                mUnk80 = 1.0f;
            }

            if (0.0f < mUnk80 && mUnk80 < 1.0f) {
                f32 value = 0.0f;
                while (value <= 0.0f || value >= 1.0f) {
                    f32 ratio = static_cast<f32>(lbl_804BE934) / lbl_804BE930;
                    f32 offset = ratio * RPUtlRandom::getF32();
                    value = mUnk80 + offset;
                }
                mUnk80 = value;
            }

            mUnk84 = 38.0f * (1.0f - mUnk80);
            if (1.0f != mUnk80 && static_cast<u16>(mUnk84) == 0) {
                mUnk84 = 1;
            }

            if (static_cast<u16>(mUnk84) == 0) {
                f32 score2 = lbl_804BF958->unk68 == NULL
                                 ? 0.0f
                                 : fn_801EFA00(lbl_804BF958->unk68, 0);
                if (score2 >= lbl_804BE932 &&
                    fn_802CB9CC(lbl_804BF958->unkAC, 0)) {
                    mUnk84 = 39.0f * RPUtlRandom::getF32();
                }
            }

            u16 index = fn_801F8DEC(fn_801F8E0C(pDB, mUnk84));
            mEntries[i].mUnkC = index;
            mpMiddleDB->SetCurrentIndex(index);
            info.SetGenType(RPSysKokeshiManager::GenType_Friend);
            info.SetLocation(location);
            mEntries[i].mUnk8 |= 2;
        } else if (i == 5) {
            mEntries[i].mUnkC = 24;
            mpMiddleDB->SetCurrentIndex(24);
            info.SetBodyType(8);
            info.SetGenType(RPSysKokeshiManager::GenType_Friend);
            info.SetLocation(location);
            mEntries[i].mUnk8 |= 2;
        }

        if (mEntries[i].mUnk8 & 2) {
            RPSysKokeshi* pKokeshi = new RPSysKokeshi(&info);
            mEntries[i].mpModel =
                reinterpret_cast<Unk80304A5CModel*>(pKokeshi);

            RPSysKokeshiGenInfo iconInfo = pKokeshi->GetGenInfo();
            iconInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
            iconInfo.SetIconWidth(56);
            iconInfo.SetIconHeight(56);
            iconInfo.SetIconMipMap(true);
            iconInfo.SetIconBGType(RFLIconBG_Direct);
            iconInfo.SetIconView(RPSysKokeshiManager::IconView_Front);
            mEntries[i].mpIcon = new RPSysKokeshiIcon(&iconInfo);
        }
    }

    mUnk7C = 0;
}

// Extern Data
extern u32 lbl_803C9C08[];

extern "C" void fn_801F9390(void* pObj);
extern "C" void fn_801F8494();
extern "C" void fn_801F8F5C(void* pObj, s32 id);
extern "C" u32 fn_801F8DA8();
extern "C" void* fn_801F8D70();
extern "C" u32 fn_801F8D84();

extern "C" const char* fn_802CA950(const char* pName);
extern const u16 lbl_804C53D0;

// Body poses of the Kokeshi, then the punch poses
const char* lbl_803C9C18[16] = {
    "box_wait1R",       "box_down1R",       "box_down2R",
    "box_pose_waitR",   "box_pose_walkR",   "box_c_nobR",
    "box_c_waitR",      "box_c_weaveR",     "box_c_shadowR",
    "box_c_throw1_cR",  "box_c_throw1_1R",  "box_c_throw1_2R",
    "box_c_throw1_1L",  "box_c_throw1_2L",  "box_c_throw2_L",
    "box_c_throw2_R",
};

const char* lbl_803C9C58[14] = {
    "box_punch_jab_R",        "box_punch_straight_l_R",
    "box_punch_straight_r_R", "box_punch_upper_l_R",
    "box_punch_upper_r_R",    "box_punch_hook_l_R",
    "box_punch_hook_r_R",     "box_punch_jab_L",
    "box_punch_straight_l_L", "box_punch_straight_r_L",
    "box_punch_upper_l_L",    "box_punch_upper_r_L",
    "box_punch_hook_l_L",     "box_punch_hook_r_L",
};

/**
 * @brief Loads the Kokeshi's clothes and poses, and creates the two recorders
 */
// TODO(fork): 98.5% retail passes a fifth, zero argument to RegistFromResFile
// that no declared overload takes (see fn_802E5728)
extern "C" void fn_80304B58(Unk80304A5C* pObj) {
    for (int i = 0; i < 6; i++) {
        if (pObj->mEntries[i].mUnk8 & 2) {
            RPSysKokeshiOverloadInfo info;
            info.SetClothesType(i == 5 ? 9 : 8);

            reinterpret_cast<RPSysKokeshi*>(pObj->mEntries[i].mpModel)
                ->LoadResource(&info);
            reinterpret_cast<RPSysKokeshi*>(pObj->mEntries[i].mpModel)
                ->ApplyLightTexture(0);

            reinterpret_cast<RPSysKokeshi*>(pObj->mEntries[i].mpModel)
                ->GetNigaoeModel()
                ->CreateBoundingInfo(1);
            RPGrpModel* pBody =
                reinterpret_cast<RPSysKokeshi*>(pObj->mEntries[i].mpModel)
                    ->GetBodyModel();
            pBody->CreateBoundingInfo(1);
            reinterpret_cast<RPSysKokeshi*>(pObj->mEntries[i].mpModel)
                ->GetLeftHandModel()
                ->CreateBoundingInfo(1);
            reinterpret_cast<RPSysKokeshi*>(pObj->mEntries[i].mpModel)
                ->GetRightHandModel()
                ->CreateBoundingInfo(1);

            RPGrpHandle avatar = RPGrpModelResManager::GetCurrent()->CreateData(
                RPGrpModelResManager::Type_ResFile,
                (void*)fn_802CA950("G3D/box_avatarC0.brres"));
            RPGrpHandle punch = RPGrpModelResManager::GetCurrent()->CreateData(
                RPGrpModelResManager::Type_ResFile,
                (void*)fn_802CA950("G3D/box_punch.brres"));

            pBody->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 30);

            for (int j = 0; j < 16; j++) {
                pBody->GetModelAnm()->RegistFromResFile(
                    RPGrpModelAnm::Anm_Chr, j, avatar, lbl_803C9C18[j]);
            }
            for (int j = 16; j < 30; j++) {
                pBody->GetModelAnm()->RegistFromResFile(
                    RPGrpModelAnm::Anm_Chr, j, punch, lbl_803C9C58[j - 16]);
            }
        }
    }

    for (int i = 0; i < 2; i++) {
        pObj->mpUnk74[i] = new RPGrpModelRecord(
            lbl_804C53D0,
            reinterpret_cast<RPSysKokeshi*>(pObj->mEntries[0].mpModel)
                ->GetBodyModel());
        pObj->mpUnk74[i]->Clear();
    }
}

extern "C" void fn_80304B04(Unk80304A5C* pObj) {
    pObj->mUnk7C = 0;
    for (s32 i = 0; i < 2; i++) {
        pObj->mpUnk74[i]->Clear();
    }
}

extern "C" void fn_80304A5C(Unk80304A5C* pObj, u8 idx, Unk80304A5COut* pOut) {
    pOut->mUnk00 = pObj->mEntries[idx].mpModel->mUnkA4;
    pOut->mpUnk04 = pObj->mEntries[idx].mpModel->mpUnkA8;
    pOut->mUnk10 = pObj->mEntries[idx].mpModel->mUnkAC;
    pOut->mUnk14 = pObj->mEntries[idx].mpModel->mUnkB0;
    pOut->mpUnk04->mpUnk38 = pObj->mpUnk74[pObj->mUnk7C];
    pObj->mpUnk74[pObj->mUnk7C]->Clear();
    pObj->mUnk7C++;
    if (pObj->mUnk7C >= 2) {
        pObj->mUnk7C = 0;
    }
}

extern "C" f32 fn_80304A3C(void*, s32 arg) {
    void* q = lbl_804BF958->unk68;
    if (q == NULL) {
        return 0.0f;
    }
    return fn_801EFA00(q, arg);
}

extern "C" void* fn_803049EC(Unk80304A5C* pObj, u8 idx) {
    Unk80304930Entry* pEntry = &pObj->mEntries[idx];
    if (pEntry->mUnk8 & 1) {
        return pEntry->mpModel->unk68;
    }
    fn_801F8F5C(lbl_804BF958->unk90, (u16)pEntry->mUnkC);
    return fn_801F8D70();
}

extern "C" s16 fn_803049DC(Unk80304A5C* pObj, u8 idx) {
    return pObj->mEntries[idx].mUnkC;
}

extern "C" s32 fn_80304990(Unk80304A5C* pObj, u8 idx) {
    s16 id = pObj->mEntries[idx].mUnkC;
    if (id != -1) {
        fn_801F8F5C(lbl_804BF958->unk90, id);
        return (s16)fn_801F8D84();
    }
    return -1;
}

extern "C" u32 fn_80304930(Unk80304A5C* pObj, u8 idx) {
    u32 result;
    s16 id = pObj->mEntries[idx].mUnkC;
    if (id == -1) {
        fn_801F9390(lbl_804BF740);
        fn_801F8494();
    } else {
        fn_801F8F5C(lbl_804BF958->unk90, (u16)id);
        result = fn_801F8DA8() == 1;
    }
    return result;
}

extern "C" u32 fn_80304914(Unk80304A5C* pObj, u8 idx) {
    return pObj->mEntries[idx].mUnkC == 0x18;
}
DECL_DTOR_TWIN(fn_803048D4)

extern "C" void fn_803048C4(Unk803048C4Obj* pObj) {
    pObj->mpVt = (void**)lbl_803C9C08;
}

extern "C" void fn_803048C0(Mtx pMtx) {
    PSMTXIdentity(pMtx);
}

extern "C" void fn_803048BC() {}
