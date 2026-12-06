#include <Pack/RPSports/RPSportsCommon.h>

// Declarations of functions defined in other units
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub, int freeFlag);

/**
 * @brief Object operated on by this unit
 */
class Unk801E4F60 : public RP_DEBUG_STUB_1 {
public:
    // total size: 0x7C
    u8 pad_04[0xC];                // offset 0x4, size 0xC
    f32 field_0x10;                // offset 0x10, size 0x4
    f32 field_0x14;                // offset 0x14, size 0x4
    f32 field_0x18;                // offset 0x18, size 0x4
    u8 pad_1C[0x5C - 0x1C];        // offset 0x1C, size 0x40
    void* field_0x5C;              // offset 0x5C, size 0x4
    u8 field_0x60;                 // offset 0x60, size 0x1
    u8 field_0x61;                 // offset 0x61, size 0x1
    u8 field_0x62;                 // offset 0x62, size 0x1
    u8 pad_63[0x70 - 0x63];        // offset 0x63, size 0xD
    RPGrpModel* pModel;            // offset 0x70, size 0x4
    u8 pad_74[0x78 - 0x74];        // offset 0x74, size 0x4
    RPGrpCamera* pCamera;          // offset 0x78, size 0x4
};

// Declarations of data defined in this unit
extern "C" Unk801E4F60* lbl_804BF6F8;
extern "C" f32 lbl_804C1EC8;

// Declarations of functions defined in this unit
extern "C" void fn_801E4828(Unk801E4F60* pObj);

extern "C" Unk801E4F60* fn_801E4F60(Unk801E4F60* pObj, u8 a, u8 b, u8 c);

/**
 * @brief Creates the object of this unit
 *
 * @param a Unknown
 * @param b Unknown
 * @param c Unknown
 */
extern "C" void fn_801E5140(u8 a, u8 b, u8 c) {
    Unk801E4F60* pObj = (Unk801E4F60*)::operator new(0x7C);

    if (pObj != NULL) {
        pObj = fn_801E4F60(pObj, a, b, c);
    }

    lbl_804BF6F8 = pObj;
}

/**
 * @brief Draws the background model on the camera of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801E49D8(Unk801E4F60* pObj) {
    pObj->pCamera->CalcMatrix();

    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx._03 = pObj->field_0x10;
    mtx._13 = pObj->field_0x14;
    mtx._23 = pObj->field_0x18;

    nw4r::g3d::ScnObj* pScnObj = pObj->pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    nw4r::math::VEC3& rScale =
        const_cast<nw4r::math::VEC3&>(pObj->pModel->GetBaseScale());
    f32 one = lbl_804C1EC8;

    rScale.z = one;
    rScale.y = one;
    rScale.x = one;

    pObj->pModel->UpdateFrame();
    pObj->pModel->Calc();
    pObj->pModel->Entry();

    if (pObj->field_0x62 != 0) {
        fn_801E4828(pObj);
    }
}

/**
 * @brief Destroys the object of this unit
 */
extern "C" void fn_801E5090() {
    delete lbl_804BF6F8;
    lbl_804BF6F8 = NULL;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk801E4F60* fn_801E50D4(Unk801E4F60* pObj,
                                    int freeFlag) DECOMP_DONT_INLINE;
extern "C" Unk801E4F60* fn_801E50D4(Unk801E4F60* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__18IRPSysHostIOSocketFv((IRPSysHostIOSocket*)((u8*)pObj + 0x4),
                                         0);
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the object owning the specified socket
 *
 * @param pSocket Socket held by the owning object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk801E4F60* fn_801E51A4(IRPSysHostIOSocket* pSocket,
                                    int freeFlag) DECOMP_DONT_INLINE;
extern "C" Unk801E4F60* fn_801E51A4(IRPSysHostIOSocket* pSocket, int freeFlag) {
    return fn_801E50D4((Unk801E4F60*)((u8*)pSocket - 0x4), freeFlag);
}

/**
 * @brief Destroys the object at the second base of the specified object
 *
 * @param pObj Second base of the owning object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk801E4F60* fn_801E51AC(void* pObj, int freeFlag) DECOMP_DONT_INLINE;
extern "C" Unk801E4F60* fn_801E51AC(void* pObj, int freeFlag) {
    return fn_801E50D4((Unk801E4F60*)((u8*)pObj - 0x8), freeFlag);
}
