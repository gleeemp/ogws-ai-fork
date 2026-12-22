#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>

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
