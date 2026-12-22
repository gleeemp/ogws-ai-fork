#ifndef RP_GRAPHICS_MODEL_RECORD_H
#define RP_GRAPHICS_MODEL_RECORD_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_graphics
//! @{

// Forward declarations
class RPGrpModel;

/**
 * @brief Recorded joint transformation
 */
struct RPGrpModelRecordJoint {
    nw4r::math::MTX34 transform; // at 0x0
};

/**
 * @brief Recorded frame transformation
 */
struct RPGrpModelRecordFrame {
    nw4r::math::MTX34 transform;    // at 0x0
    RPGrpModelRecordJoint* pJoints; // at 0x30
};

/**
 * @brief Base class for model recorders
 */
class RPGrpModelRecorder {
protected:
    u16 mFrameNum;                   // at 0x0
    RPGrpModelRecordFrame* mpFrames; // at 0x4

public:
    /**
     * @brief Constructor
     *
     * @param frameNum Number of frames to capture
     */
    explicit RPGrpModelRecorder(u16 frameNum) DECOMP_DONT_INLINE;

    /**
     * @brief Destructor
     */
    virtual ~RPGrpModelRecorder() {} // at 0x8

    virtual void
    CopyFrame(RPGrpModelRecordFrame* pDst,
              const RPGrpModelRecordFrame* pSrc) = 0; // at 0xC
    virtual void InterpolateFrame(RPGrpModelRecordFrame* pDst,
                                  const RPGrpModelRecordFrame* pSrc0,
                                  const RPGrpModelRecordFrame* pSrc1,
                                  f32 t) = 0;               // at 0x10
    virtual void ClearFrame(RPGrpModelRecordFrame* pFrame) const = 0; // at 0x14

    void Clear();

    u16 GetFrameNum() const {
        return mFrameNum;
    }

    RPGrpModelRecordFrame* GetFrame(int idx) {
        return &mpFrames[idx];
    }

private:
    void Alloc(u16 frameNum);
};

/**
 * @brief Model recorder implementation for nw4r::g3d
 */
class RPGrpModelRecorderG3D : public RPGrpModelRecorder {
public:
    /**
     * @brief Constructor
     *
     * @param frameNum Number of frames to capture
     * @param jointNum Number of joints to capture
     */
    RPGrpModelRecorderG3D(u16 frameNum, u16 jointNum);

    virtual void
    CopyFrame(RPGrpModelRecordFrame* pDst,
              const RPGrpModelRecordFrame* pSrc) override; // at 0xC

    virtual void InterpolateFrame(RPGrpModelRecordFrame* pDst,
                                  const RPGrpModelRecordFrame* pSrc0,
                                  const RPGrpModelRecordFrame* pSrc1,
                                  f32 t) override; // at 0x10

    virtual void
    ClearFrame(RPGrpModelRecordFrame* pFrame) const override; // at 0x14

    u16 GetJointNum() const {
        return mJointNum;
    }

private:
    u16 mJointNum; // at 0xC
};

/**
 * @brief Model transformation recorder
 */
class RPGrpModelRecord {
public:
    /**
     * @brief Constructor
     *
     * @param frameNum Number of frames to capture
     * @param pModel Owner model
     */
    RPGrpModelRecord(u16 frameNum, RPGrpModel* pModel);

    /**
     * @brief Clears the recorded data
     */
    void Clear();

    //! Assumed name: requests a frame for the next capture
    void SetFrame(f32 frame) {
        mFlags |= 2;
        mFrame = frame;
    }
    //! Assumed name: requests an index for the next capture
    void SetIndex(u16 index) {
        mFlags |= 1;
        mJointNum = index;
    }

    /**
     * @brief Records the current frame
     *
     * @param pModel Model to record
     */
    void Calc(RPGrpModel* pModel);

private:
    u16 mFlags;                             // at 0x0
    f32 mFrame;                             // at 0x4
    RPGrpModelRecorderG3D* mpModelRecorder; // at 0x8
    RPGrpModelRecordFrame mFrameMtx;        // at 0xC
    u16 mJointNum;                          // at 0x40

public:
    virtual ~RPGrpModelRecord() {} // at 0x44
};

//! @}

#endif
