#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <revolution/MTX.h>

#define nullptr 0

/**
 * @brief Unnamed bowling object with a transform matrix at 0xC
 */
struct UnkBowTransformObj {
    u8 pad_0x0[0x4];  // at 0x0
    u32 field_0x4;    // at 0x4
    u32 field_0x8;    // at 0x8
    Mtx mMtx;         // at 0xC
};

extern "C" void* __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub,
                                          int freeFlag);

extern "C" {
u8 lbl_804BF9E8;
u8 lbl_804BF9E9;
}

/**
 * @brief Exposes the protected animation holder of RPGrpModel
 */
struct UnkModelAccess : RPGrpModel {
    RPGrpModelAnm* GetModelAnm() {
        return mpModelAnm;
    }
};

/**
 * @brief Unnamed bowling object updated by this unit
 */
struct Unk80347D0C {
    u8 pad_0x00[0x4];         // at 0x0
    RPGrpModel* mpModels[2];  // at 0x4
    nw4r::math::MTX34 mMtx;   // at 0xC
    s32 field_0x3C;         // at 0x3C
    s32 field_0x40;         // at 0x40
    f32 field_0x44;          // at 0x44
    f32 field_0x48;          // at 0x48
};

/**
 * @brief Resets the two tracked members and their state fields
 */
extern "C" void fn_80348034(Unk80347D0C* pObj) {
    int i;

    for (i = 0; i < 2; i++) {
        ((UnkModelAccess*)pObj->mpModels[i])
            ->GetModelAnm()
            ->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);
        ((UnkModelAccess*)pObj->mpModels[i])
            ->GetModelAnm()
            ->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 0, 0.0f);
    }

    pObj->field_0x3C = 0;
    pObj->field_0x40 = 0;
    pObj->field_0x44 = -175.0f;
    pObj->field_0x48 = 0.0f;
    lbl_804BF9E8 = 0;
    lbl_804BF9E9 = 0;
}

/**
 * @brief Sets two fields of the object
 */
extern "C" void fn_803480F0(UnkBowTransformObj* pObj, u32 value4,
                            u32 value8) {
    pObj->field_0x4 = value4;
    pObj->field_0x8 = value8;
}

/**
 * @brief Places the object at the specified position
 *
 * @param pObj Object
 * @param x X position
 * @param z Z position
 */
extern "C" void fn_80347FDC(UnkBowTransformObj* pObj, f32 x, f32 z) {
    nw4r::math::VEC3 pos;
    pos.x = x;
    pos.y = 0.0f;
    pos.z = z;

    PSMTXIdentity(pObj->mMtx);
    PSMTXTransApply(pObj->mMtx, pObj->mMtx, pos.x, pos.y, pos.z);
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_803480FC(UnkBowTransformObj* pObj, int freeFlag) {
    if (pObj != nullptr) {
        RP_DEBUG_STUB_1* pStub = (RP_DEBUG_STUB_1*)pObj;

        if (pStub != nullptr) {
            __dt__15RP_DEBUG_STUB_1Fv(pStub, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
