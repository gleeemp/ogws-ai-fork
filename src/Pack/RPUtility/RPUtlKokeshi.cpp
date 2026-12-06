#include <Pack/RPKernel/RPSysKokeshi.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelBoundingInfo.h>

// Declarations of functions defined in other units
extern "C" void
__ct__12RPSysKokeshiFPC19RPSysKokeshiGenInfo(RPSysKokeshi* pKokeshi,
                                             const RPSysKokeshiGenInfo* pGenInfo);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__12RPSysKokeshiFv(RPSysKokeshi* pKokeshi, int freeFlag);
extern "C" void LoadResource__12RPSysKokeshiFPC24RPSysKokeshiOverloadInfo(
    RPSysKokeshi* pKokeshi, const RPSysKokeshiOverloadInfo* pOverloadInfo);

// Vtable of the class implemented by this unit
extern void* lbl_803C1848[];

/**
 * @brief Model of the avatar, as seen by this unit
 */
struct RPGrpModelView {
    u8 pad_00[0x34];                        // offset 0x0, size 0x34
    RPGrpModelBoundingInfo* mpBoundingInfo; // offset 0x34, size 0x4
};

/**
 * @brief Bounding information, as seen by this unit
 */
struct RPGrpModelBoundingInfoView {
    u8 pad_00[0x4];   // offset 0x0, size 0x4
    f32 field_0x04;   // offset 0x4, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801C141C {
    u8 pad_00[0xA4];         // offset 0x0, size 0xA4
    RPGrpModel* field_0xA4;  // offset 0xA4, size 0x4
    RPGrpModel* field_0xA8;  // offset 0xA8, size 0x4
    RPGrpModel* field_0xAC;  // offset 0xAC, size 0x4
    RPGrpModel* field_0xB0;  // offset 0xB0, size 0x4
};

/**
 * @brief Sets the reverse culling of the body model
 *
 * @param pObj Unknown object
 * @param reverse Reverse culling value
 */
extern "C" void fn_801C141C(Unk801C141C* pObj, int reverse) {
    pObj->field_0xA8->SetReverseCulling(reverse != 0);
}

/**
 * @brief Gets the right-hand model
 *
 * @param pObj Unknown object
 */
extern "C" RPGrpModel* fn_801C143C(Unk801C141C* pObj) {
    return pObj->field_0xB0;
}

/**
 * @brief Gets the left-hand model
 *
 * @param pObj Unknown object
 */
extern "C" RPGrpModel* fn_801C1444(Unk801C141C* pObj) {
    return pObj->field_0xAC;
}

/**
 * @brief Creates the bounding information of all four models
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801C144C(Unk801C141C* pObj) {
    RPGrpModel* pModel;

    pModel = pObj->field_0xA8;
    pModel->CreateBoundingInfo(1);
    ((RPGrpModelBoundingInfoView*)((RPGrpModelView*)pModel)->mpBoundingInfo)
        ->field_0x04 = 1.0f;

    pModel = pObj->field_0xA4;
    pModel->CreateBoundingInfo(1);
    ((RPGrpModelBoundingInfoView*)((RPGrpModelView*)pModel)->mpBoundingInfo)
        ->field_0x04 = 1.0f;

    pModel = pObj->field_0xAC;
    pModel->CreateBoundingInfo(1);
    ((RPGrpModelBoundingInfoView*)((RPGrpModelView*)pModel)->mpBoundingInfo)
        ->field_0x04 = 1.0f;

    pModel = pObj->field_0xB0;
    pModel->CreateBoundingInfo(1);
    ((RPGrpModelBoundingInfoView*)((RPGrpModelView*)pModel)->mpBoundingInfo)
        ->field_0x04 = 1.0f;
}

/**
 * @brief Loads the resources of this avatar and applies its light textures
 *
 * @param pObj Unknown object
 * @param pOverloadInfo Overload parameters
 */
extern "C" void fn_801C14EC(RPSysKokeshi* pObj,
                            const RPSysKokeshiOverloadInfo* pOverloadInfo) {
    LoadResource__12RPSysKokeshiFPC24RPSysKokeshiOverloadInfo(pObj,
                                                              pOverloadInfo);
    pObj->ApplyLightTexture(0);
}

/**
 * @brief Destructor
 *
 * @param pObj Unknown object
 * @param freeFlag Whether to free the object
 */
extern "C" RPSysKokeshi* fn_801C1530(RPSysKokeshi* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__12RPSysKokeshiFv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructor
 *
 * @param pObj Unknown object
 * @param pGenInfo Mii generation parameters
 */
extern "C" RPSysKokeshi* fn_801C1588(RPSysKokeshi* pObj,
                                     const RPSysKokeshiGenInfo* pGenInfo) {
    __ct__12RPSysKokeshiFPC19RPSysKokeshiGenInfo(pObj, pGenInfo);
    *(void***)pObj = lbl_803C1848;
    return pObj;
}
