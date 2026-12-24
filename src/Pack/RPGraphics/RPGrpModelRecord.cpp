#include <Pack/RPGraphics.h>

#include <MSL/new>

extern "C" void* fn_801B4608(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801B4AE4(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801B4B24(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/******************************************************************************
 *
 * RPGrpModelRecorder
 *
 ******************************************************************************/

/**
 * @brief Constructor
 *
 * @param frameNum Number of frames to capture
 */
// TODO(fork): 93.13% scheduling: retail stores the vptr before mFrameNum; MWCC emits it after.
// A (u16) cast on frameNum reaches 100% but only by steering the scheduler: fakematch, do not keep.
RPGrpModelRecorder::RPGrpModelRecorder(u16 frameNum) {
    mFrameNum = frameNum;
    mpFrames = NULL;

    Alloc(frameNum);
}

void RPGrpModelRecorder::Alloc(u16 frameNum) {
    mpFrames = new RPGrpModelRecordFrame[frameNum];
}

void RPGrpModelRecorder::Clear() {
    for (int i = 0; i < GetFrameNum(); i++) {
        ClearFrame(&mpFrames[i]);
    }
}

/******************************************************************************
 *
 * RPGrpModelRecorderG3D
 *
 ******************************************************************************/

/**
 * @brief Constructor
 *
 * @param frameNum Number of frames to capture
 * @param jointNum Number of joints to capture
 */
RPGrpModelRecorderG3D::RPGrpModelRecorderG3D(u16 frameNum, u16 jointNum)
    : RPGrpModelRecorder(frameNum), mJointNum(jointNum) {

    for (int i = 0; i < mFrameNum; i++) {
        mpFrames[i].pJoints = new RPGrpModelRecordJoint[mJointNum];

        for (int j = 0; j < mJointNum; j++) {
            nw4r::math::MTX34Identity(&mpFrames[i].pJoints[j].transform);
        }
    }
}

void RPGrpModelRecorderG3D::CopyFrame(RPGrpModelRecordFrame* pDst,
                                      const RPGrpModelRecordFrame* pSrc) {
    for (int i = 0; i < mJointNum; i++) {
        nw4r::math::MTX34Copy(&pDst->pJoints[i].transform,
                              &pSrc->pJoints[i].transform);
    }

    nw4r::math::MTX34Copy(&pDst->transform, &pSrc->transform);
}

void RPGrpModelRecorderG3D::ClearFrame(RPGrpModelRecordFrame* pFrame) const {
    for (int i = 0; i < mJointNum; i++) {
        nw4r::math::MTX34Identity(&pFrame->pJoints[i].transform);
    }

    nw4r::math::MTX34Identity(&pFrame->transform);
}

// TODO(fork): matches fn_801B3E68; the frame interpolation is still open.
void RPGrpModelRecorderG3D::InterpolateFrame(RPGrpModelRecordFrame*,
                                            const RPGrpModelRecordFrame*,
                                            const RPGrpModelRecordFrame*,
                                            f32) {}

/******************************************************************************
 *
 * RPGrpModelRecord
 *
 ******************************************************************************/

/**
 * @brief Constructor
 *
 * @param frameNum Number of frames to capture
 * @param pModel Owner model
 */
RPGrpModelRecord::RPGrpModelRecord(u16 frameNum, RPGrpModel* pModel) {
    u16 jointNum =
        pModel->GetJointNum() == 0 ? 1 : pModel->GetJointNum();

    mpModelRecorder = new RPGrpModelRecorderG3D(frameNum, jointNum);
    mFrameMtx.pJoints = new RPGrpModelRecordJoint[jointNum];
}

/**
 * @brief Clears the recorded data
 */
void RPGrpModelRecord::Clear() {
    for (int i = 0; i < mpModelRecorder->GetJointNum(); i++) {
        nw4r::math::MTX34Identity(&mFrameMtx.pJoints[i].transform);
    }

    nw4r::math::MTX34Identity(&mFrameMtx.transform);

    mpModelRecorder->Clear();

    mFlags = 0;
    mFrame = 0.0f;
    mJointNum = 0;
}

/**
 * @brief Records the current frame, or applies the played-back frame to the model
 *
 * @param pModel Model to record
 */
void RPGrpModelRecord::Calc(RPGrpModel* pModel) {
    u16 jointNum =
        pModel->GetJointNum() == 0 ? 1 : pModel->GetJointNum();

    if (mFlags & 1) {
        for (u32 i = 0; static_cast<int>(i) < jointNum; i++) {
            nw4r::math::MTX34Copy(&mFrameMtx.pJoints[i].transform,
                                  pModel->ReferWorldMtx(i));
        }

        nw4r::math::MTX34Copy(
            &mFrameMtx.transform,
            pModel->GetScnObj()->GetMtxPtr(nw4r::g3d::ScnObj::MTX_LOCAL));

        mpModelRecorder->CopyFrame(mpModelRecorder->GetFrame(mJointNum),
                                   &mFrameMtx);
    } else if (mFlags & 2) {
        f32 position = mFrame;
        int frame = static_cast<int>(position);
        u16 endFrame = frame + 1;

        if (endFrame >= mpModelRecorder->GetFrameNum()) {
            endFrame = 0;
        }

        f32 fraction = position - static_cast<int>(position);
        mpModelRecorder->InterpolateFrame(
            &mFrameMtx, mpModelRecorder->GetFrame((u16)frame),
            mpModelRecorder->GetFrame(endFrame), fraction);

        for (u32 i = 0; static_cast<int>(i) < jointNum; i++) {
            nw4r::math::MTX34Copy(pModel->ReferWorldMtx(i),
                                  &mFrameMtx.pJoints[i].transform);
        }

        if (pModel->GetScnObj() != NULL) {
            pModel->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                                        &mFrameMtx.transform);
        }
    }

    mFlags = 0;
}

/**
 * @brief Recorded matrix entry
 */
struct RPGrpModelRecordMtx {
    Mtx mMtx;   // at 0x0
    Mtx* mpMtx; // at 0x30
};

/**
 * @brief View of the recorded matrix array used by its unnamed functions
 */
struct RPGrpModelRecordMtxArrayView {
    u16 mCount;                  // at 0x0
    RPGrpModelRecordMtx* mpData; // at 0x4
    void* mpVtable;              // at 0x8
    u16 mFrameNum;               // at 0xC
};

extern "C" void fn_801B3DF0(RPGrpModelRecordMtxArrayView* pArray,
                            RPGrpModelRecordMtx* pEntry) {
    for (int i = 0; i < pArray->mFrameNum; i++) {
        PSMTXIdentity(pEntry->mpMtx[i]);
    }

    PSMTXIdentity(pEntry->mMtx);
}

/**
 * @brief Copies one recorded matrix entry (its matrix and every frame's matrix) into another
 */
extern "C" void fn_801B4598(RPGrpModelRecordMtxArrayView* pArray,
                            RPGrpModelRecordMtx* pDst,
                            const RPGrpModelRecordMtx* pSrc) {
    for (int i = 0; i < pArray->mFrameNum; i++) {
        PSMTXCopy(pSrc->mpMtx[i], pDst->mpMtx[i]);
    }

    PSMTXCopy(pSrc->mMtx, pDst->mMtx);
}
