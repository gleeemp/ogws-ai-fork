#ifndef RP_UTILITY_DOH_GRAPH_SUN_H
#define RP_UTILITY_DOH_GRAPH_SUN_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/IRPGrpModelCallback.h>

#include <nw4r/math.h>

//! @addtogroup rp_utility
//! @{

// Forward declarations
class RPGrpModel;

/**
 * @brief Sun and lens flare, drawn once in each view
 */
class RPUtlDohGraphSun : public IRPGrpModelCallback {
public:
    /**
     * @brief State of the sun in one view
     */
    struct Node {
        s8 mViewNo;               // at 0x0
        RPGrpModel* mpSunModel;   // at 0x4
        RPGrpModel* mpFlareModel; // at 0x8
        nw4r::math::VEC3 mScreenPos; // at 0xC
        f32 mLeft;                // at 0x18
        f32 mTop;                 // at 0x1C
        f32 mRight;               // at 0x20
        f32 mBottom;              // at 0x24
        f32 mVisibleRate;         // at 0x28
        u8 mCenterVisible;        // at 0x2C
        f32 mGlare;               // at 0x30
        u8 mEnable;               // at 0x34

        Node() {}
    };

private:
    u8 mNodeNum;               // at 0x4
    Node* mpNodes;             // at 0x8
    nw4r::math::VEC3 mPosition; // at 0xC
    f32 unk18;
    f32 mSunRadius; // at 0x1C

public:
    // The scenes adjust these directly
    f32 mScreenRadius;   // at 0x20
    f32 mFlareDistance;  // at 0x24
    f32 mSunAngleMin;    // at 0x28
    f32 mFlareAngleMin;  // at 0x2C
    f32 mSunAlpha;       // at 0x30
    f32 mFlareScaleFar;  // at 0x34
    f32 mFlareScale;     // at 0x38
    f32 mFlareScaleZ;    // at 0x3C
    f32 mFlareScaleHidden; // at 0x40
    f32 mSampleRadius;   // at 0x44
    f32 mBlendRate;      // at 0x48
    u8 mSunModelAlpha;   // at 0x4C
    f32 mConeScale;      // at 0x50

public:
    RPUtlDohGraphSun(s32 nodeNum);
    virtual ~RPUtlDohGraphSun() {} // at 0x8

    //! Sets the flare's depth scale and the scale it has while hidden
    void SetFlareScaleRange(f32 scaleZ, f32 scaleHidden) {
        mFlareScaleZ = scaleZ;
        mFlareScaleHidden = scaleHidden;
    }

    virtual void EditWorldMtx(RPGrpModel* pModel); // at 0x14

    void LoadResource();
    void Reset();
    void Calc(const nw4r::math::VEC3& rPosition);
    void DrawDone();

    Node* GetNode(int idx) {
        return &mpNodes[idx];
    }

private:
    void CalcVisibleRate();
};

//! @}

#endif
