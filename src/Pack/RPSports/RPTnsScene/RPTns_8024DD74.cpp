#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B734.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysKokeshiLocation.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80225530.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <egg/core.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <nw4r/lyt/lyt_pane.h>

extern "C" void fn_801BD924(void* pA, void* pB);

/**
 * @brief Destructor
 */
Unk803C4F58::~Unk803C4F58() {}

/**
 * @brief Constructs the object of this unit
 */
Unk803C4F58::Unk803C4F58() {}

// Extern Data
nw4r::math::MTX33 lbl_804A63B8[2];
nw4r::math::VEC3 lbl_804A6400[2];

/**
 * @brief Initializes the object from the shared tables
 */
void Unk803C4F58::unk0C() {
    mUnk60 = 0;
    s32 index = mUnk60;

    nw4r::math::VEC3* pVec = &lbl_804A6400[index];
    nw4r::math::MTX33* pEntry = &lbl_804A63B8[index];

    mPos.x = pVec->x;
    mPos.y = pVec->y;
    mPos.z = pVec->z;

    *(Unk8023E50CMtx*)&mRot = *(Unk8023E50CMtx*)pEntry;
    mUnk64 = index;
    mUnk38 = 30.0f;
}

/**
 * @brief Reloads the object from the shared tables and mirrors it when it is flipped
 */
// TODO(fork): 93.61% registers: f64 locals reproduce retail's two fneg/frsp
// narrowings; the remaining 12 differing instructions are FPR allocation
// (retail keeps the -_12 negation in f1 and mPos.z in f3 where ours swaps
// them, t in f4 where ours has f0, the narrowed na in f1 where ours has f4,
// and -mPos.z in f8 where ours negates f1 in place).
void Unk803C4F58::unk14() {
    s32 index = mUnk60;

    nw4r::math::VEC3* pVec = &lbl_804A6400[index];
    nw4r::math::MTX33* pEntry = &lbl_804A63B8[index];

    mPos.x = pVec->x;
    mPos.y = pVec->y;
    mPos.z = pVec->z;
    *(Unk8023E50CMtx*)&mRot = *(Unk8023E50CMtx*)pEntry;

    fn_801BD924(&mRot, &mRot);

    if (mUnk64 == 1) {
        f64 na = -mRot._00;
        f64 ne = -mRot._12;
        f32 t = (f32)ne * mRot._02;
        t += mRot._10 * (f32)na;

        mPos.z = -mPos.z;
        mRot._22 = -mRot._22;
        mRot._00 = -mRot._00;
        mRot._10 = mRot._10 - 2.0f * ((f32)na * t);
        mRot._12 = (f32)ne - 2.0f * (mRot._02 * t);
    }
}

/**
 * @brief Stores a value in the object
 */
extern "C" void fn_8024DD78(Unk803C4F58* pObj, u32 value) {
    pObj->mUnk60 = value;
}

/**
 * @brief Empty stub
 */
void Unk803C4F58::unk1C() {}
