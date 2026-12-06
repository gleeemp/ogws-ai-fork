#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

extern f32 lbl_804C68F8;
extern f32 lbl_804C68FC;

/**
 * @brief Pair of matrices stored per entry
 */
struct RPBowMtxPair {
    nw4r::math::MTX34 mMtx1;  // at 0x0
    nw4r::math::MTX34 mMtx2;  // at 0x30
};

namespace Bowling {

/**
 * @brief Initializes the entries of the lane array
 *
 * @param pObj Object
 * @param idx First entry to initialize
 */
void fn_8034E974(void* pObj, int idx) {
    u8* pBase = (u8*)pObj;
    f32 f2 = idx == 0 ? lbl_804C68F8 : *(f32*)(pBase + 0x1C);
    f32 f1 = lbl_804C68F8;
    f32 f0 = lbl_804C68FC;
    u8* pEntry = pBase + idx * 0x60;

    for (int i = idx; i < 10; i++) {
        *(nw4r::math::MTX34*)(pEntry + 0x10) =
            nw4r::math::MTX34(f1, f1, f1, f2, f1, f1, f1, f1, f1, f1, f1, f0);
        *(nw4r::math::MTX34*)(pEntry + 0x40) =
            nw4r::math::MTX34(f1, f1, f1, f2, f1, f1, f1, f1, f1, f1, f1, f0);
        pEntry += 0x60;
    }
}

} // namespace Bowling

// Extern Functions
extern "C" void __dl__FPv(void* pMem);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, s32 freeFlag);

extern "C" RP_DEBUG_STUB_1* fn_8034F4D0(RP_DEBUG_STUB_1* pObj, s32 freeFlag);
extern "C" void fn_8034F070(void* pObj);

//! Number of lanes handled by this unit
static const int LANE_COUNT = 4;

/**
 * @brief Object owned by one lane
 */
class IRPBowLaneObj {
public:
    virtual void vf08();        // at 0x08
    virtual void vf0C();        // at 0x0C
    virtual void vf10();        // at 0x10
    virtual void vf14();        // at 0x14
    virtual void vf18();        // at 0x18
    virtual void vf1C();        // at 0x1C
    virtual void vf20();        // at 0x20
    virtual void vf24(bool);    // at 0x24
    virtual bool vf28();        // at 0x28
    virtual int vf2C();         // at 0x2C
};

/**
 * @brief State of one lane
 */
struct RPBowLaneEntry {
    IRPBowLaneObj* mpObj;  // at 0x0
    u8 mState;             // at 0x4
    u8 mFlag;              // at 0x5
    u8 pad_0x06[2];        // at 0x6
    s32 mFrame;            // at 0x8
};

/**
 * @brief Object holding the per-lane state of the bowling scene
 */
struct RPBowLaneHolder {
    u8 pad_0x00[0xC];                  // at 0x0
    RPBowLaneEntry mLanes[LANE_COUNT]; // at 0xC
    u8 pad_0x3C[0xB4];                 // at 0x3C
    RP_DEBUG_STUB_1* mpUnkF0;          // at 0xF0
    s32 mUnkF4;                        // at 0xF4
    u8 pad_0xF8[0x8];                  // at 0xF8
    u32 mState;                        // at 0x100
};

/**
 * @brief Object referenced by the lane holder
 */
struct RPBowLaneHolderUnk {
    u8 pad_0x00[0x34];  // at 0x0
    u8 mFlag;           // at 0x34
};

/**
 * @brief Does nothing
 */
extern "C" void fn_8034F164() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8034F440() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8034F56C() {}

struct RPBowLaneOrder {
    s32 mIdx[4];
};

extern RPBowLaneOrder lbl_80393350;

/**
 * @brief Finds the lane object of the specified lane and reads its value
 *
 * @param pObj Lane holder
 */
extern "C" int fn_8034F53C(RPBowLaneHolder* pObj) {
    if (pObj->mUnkF4 == -1) {
        return 1;
    }

    return pObj->mLanes[pObj->mUnkF4].mpObj->vf2C();
}

/**
 * @brief Finds the first lane that finished its frame
 *
 * @param pObj Lane holder
 * @param lane Lane to test
 */
extern "C" int fn_8034F570(RPBowLaneHolder* pObj, s32 lane) {
    RPBowLaneOrder order = lbl_80393350;

    for (u32 i = 0; i < LANE_COUNT; i++) {
        s32 idx = order.mIdx[i];

        if (pObj->mLanes[idx].mFlag &&
            pObj->mLanes[idx].mpObj->vf28() &&
            pObj->mLanes[idx].mFrame > 0) {
            if (idx == 0) {
                pObj->mState = 0;
            }

            pObj->mLanes[idx].mState = 0;
            pObj->mLanes[idx].mpObj->vf24(false);
            pObj->mLanes[idx].mFlag = 0;
            return 1;
        }

        if (idx == lane) {
            return 0;
        }
    }

    if (lane != -1) {
        return pObj->mLanes[lane].mFlag == 0;
    }

    return pObj->mLanes[pObj->mUnkF4].mFlag == 0;
}

/**
 * @brief Sets the state of the specified lane
 *
 * @param pObj Lane holder
 * @param idx Lane index
 * @param state New state
 */
extern "C" void fn_8034F6A0(RPBowLaneHolder* pObj, u32 idx, bool state) {
    if (idx == 0) {
        if (state) {
            if (!pObj->mLanes[idx].mFlag) {
                pObj->mState = 1;
            }
        }

        if (!state || !((RPBowLaneHolderUnk*)pObj->mpUnkF0)->mFlag) {
            pObj->mState = 0;
        }
    }

    pObj->mLanes[idx].mState = state;

    if (!state) {
        return;
    }

    pObj->mLanes[idx].mFlag = 1;
    pObj->mUnkF4 = idx;
}

/**
 * @brief Destructor of the object at offset 0x4
 *
 * @param pObj Object
 */
extern "C" void fn_8034F52C(void* pObj) {
    fn_8034F070((u8*)pObj - 4);
}

/**
 * @brief Destructor of the object at offset 0x4
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_1* fn_8034F534(RP_DEBUG_STUB_1* pObj, s32 freeFlag) {
    RP_DEBUG_STUB_1* (*pFn)(RP_DEBUG_STUB_1*, s32) = fn_8034F4D0;
    return pFn((RP_DEBUG_STUB_1*)((u8*)pObj - 4), freeFlag);
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_1* fn_8034F4D0(RP_DEBUG_STUB_1* pObj,
                                        s32 freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}


/**
 * @brief Object with a virtual table reached at offset 0x44
 */
class IRPBowUnkModel {
public:
    virtual void vf08();                               // at 0x8
    virtual void vf0C();                               // at 0xC
    virtual void vf10();                               // at 0x10
    virtual void vf14();                               // at 0x14
    virtual void vf18(RPGrpModel* pModel, void* pArg); // at 0x18
};

/**
 * @brief Object registering two models
 */
struct RPBowModelPair {
    u8 pad_00[0x8];            // at 0x0
    RPGrpModel* mpModel8;      // at 0x8
    RPGrpModel* mpModelC;      // at 0xC
};

/**
 * @brief Registers two models and builds the bounding info of the first
 *
 * @param pObj Object
 * @param pModel First model
 * @param pModel2 Second model
 */
extern "C" void fn_8034F444(RPBowModelPair* pObj, RPGrpModel* pModel,
                            RPGrpModel* pModel2) {
    pObj->mpModel8 = pModel;
    pObj->mpModelC = pModel2;

    void* pArg = pObj != NULL ? (void*)((u8*)pObj + 4) : (void*)pObj;
    ((IRPBowUnkModel*)pModel)->vf18(pModel, pArg);

    if (pModel2 != NULL) {
        ((IRPBowUnkModel*)pModel2)->vf18(pModel2, pArg);
    }

    pModel->CreateBoundingInfo(1);
}

