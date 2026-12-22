#include <Pack/RPSports/RPBoxScene.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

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
extern u16 lbl_804BE930;
extern u16 lbl_804BE932;
extern u16 lbl_804BE934;

int fn_801F9410(void* pMgr);
int fn_801F8E04(void* pDB);
void* fn_801F8E0C(void* pDB, s16 index);
u16 fn_801F8DEC(void* pData);
f32 fn_801EFA00(void* pObj, int arg);
int fn_802CB9CC(void* pObj, int arg);
}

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

// TODO(fork): 97.4% register allocation and the random-offset loop's
// scheduling: fmadds where retail keeps fmuls and fadds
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
                    f32 random = RPUtlRandom::getF32();
                    f32 offset = random *
                                 (static_cast<f32>(lbl_804BE934) /
                                  lbl_804BE930);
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

/**
 * @brief Unused
 */
extern "C" void fn_803053C4() {}
