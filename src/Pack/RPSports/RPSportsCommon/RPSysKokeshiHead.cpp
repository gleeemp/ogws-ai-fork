#include <Pack/RPSports/RPSportsCommon/RPSysKokeshiHead.h>

#include <egg/math.h>

#include <revolution/MTX.h>

/**
 * @brief Follows both of this head's models to the head joint matrix and shows or hides them
 *
 * @param pHead Mii head
 * @param flag Whether the two models are drawn
 */
extern "C" void fn_801D8E6C(Unk803C20A0* pHead, s32 flag) {
    EGG::Matrix34f mtx;
    nw4r::g3d::ScnObj* pScnObj;

    pScnObj = pHead->GetBodyModel()->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                        (const nw4r::math::MTX34*)&pHead->mMtx);
    }

    pHead->GetBodyModel()->SetBaseScale(pHead->mOffset);
    pHead->GetBodyModel()->Calc();

    pHead->GetHeadJointMtx(&mtx);

    pScnObj = pHead->GetNigaoeModel()->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                        (const nw4r::math::MTX34*)&mtx);
    }

    pHead->GetNigaoeModel()->SetBaseScale(pHead->mOffset);
    pHead->GetNigaoeModel()->Calc();

    if (flag != 0) {
        pHead->GetNigaoeModel()->mDrawGroup = 1;
        pHead->GetBodyModel()->mDrawGroup = 1;
    } else {
        pHead->GetNigaoeModel()->mDrawGroup = 0;
        pHead->GetBodyModel()->mDrawGroup = 0;
    }

    if (pHead->mFlags & 1) {
        pHead->GetNigaoeModel()->Entry();
        pHead->GetBodyModel()->Entry();
    }
}

/**
 * @brief Sets the joint matrix and the joint offset of this head
 *
 * @param pHead Mii head
 * @param pMtx Joint matrix
 * @param pOffset Joint offset
 */
extern "C" void fn_801D8DF0(Unk803C20A0* pHead, const EGG::Matrix34f* pMtx,
                            const EGG::Vector3f* pOffset) {
    pHead->mMtx.copyFrom(*pMtx);

    pHead->mOffset.x = pOffset->x;
    pHead->mOffset.y = pOffset->y;
    pHead->mOffset.z = pOffset->z;
}

/**
 * @brief Resets the joint matrix and the joint offset of this head
 *
 * @param pHead Mii head
 */
extern "C" void fn_801D8F84(Unk803C20A0* pHead) {
    pHead->mFlags |= 1;

    pHead->mOffset.x = 1.0f;
    pHead->mOffset.y = 1.0f;
    pHead->mOffset.z = 1.0f;

    PSMTXIdentity(pHead->mMtx.m);
}

/**
 * @brief Destructor
 */
Unk803C20A0::~Unk803C20A0() {}

/**
 * @brief Constructor
 *
 * @param pGenInfo Mii generation parameters
 */
Unk803C20A0::Unk803C20A0(const RPSysKokeshiGenInfo* pGenInfo)
    : RPSysKokeshi(pGenInfo), IRPSysHostIOSocket("Kokeshi Head"), mFlags(0) {}
