// Behaviour-equivalent tier: the model setup of the golf map object base, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

// Functions and globals of other units, as the unit declares them
extern "C" void fn_80290658(void* pObj, void* pArg);
extern "C" void* Construct__10RPGrpModelFUsPCcUcUlUl(u16 model, const char* pName, u8 viewNo,
                                                      u32 typeOption, u32 bufferOption);
extern "C" void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
    void* pScnObj, int type, const void* pMtx);
extern "C" u8 lbl_804C3F77;
extern "C" u8 lbl_804C3F7B;

// The model's draw fields and transform, as the constructed model is laid out (only what this writes)
struct Unk80290778Scn {
    u8 mPad0[0x8];
    void* mpScnObj; // at 0x8
};

struct Unk80290778Model {
    u8 mPad0;
    u8 mUnk1;       // at 0x1, argument 7
    u8 mDrawGroup;  // at 0x2, from the mode
    u8 mUnk3;       // at 0x3, global lbl_804C3F77
    u8 mUnk4;       // at 0x4, global lbl_804C3F7B
    u8 mPad5[0x1B];
    f32 mPos[3];    // at 0x20, copied from the map object's scale
    u8 mPad2C[0x14];
    Unk80290778Scn* mpScn; // at 0x40
};

// The model the map object holds now, read from the object at each use: a store through the model can
// overwrite the object's model pointer when the two alias
static Unk80290778Model* modelOf(RPGolMapObjBase* pObj) {
    return (Unk80290778Model*)pObj->mpModel;
}

/**
 * @brief Creates the model of the map object, sets its draw group and transform, and applies the matrix
 *
 * @param pObj Map object
 * @param pArg1 Source object data
 * @param pArg2 Unused
 * @param model Model handle
 * @param pName Model name
 * @param mode Draw group selection mode
 * @param arg7 Draw scene number
 * @param arg8 View number
 * @param arg9 First creation option
 * @param arg10 Second creation option
 */
extern "C" void fn_80290778(void* pObj, void* pArg1, void* pArg2, u16 model, const char* pName,
                            int mode, u32 arg7, u32 arg8, u32 arg9, u32 arg10) {
    RPGolMapObjBase* pThis = (RPGolMapObjBase*)pObj;
    (void)pArg2;

    fn_80290658(pObj, pArg1);

    pThis->mpModel = (RPGrpModel*)Construct__10RPGrpModelFUsPCcUcUlUl(model, pName, (u8)arg8, arg10, arg9);

    u8 drawGroup;
    switch (mode) {
    case 0:
        drawGroup = 2;
        break;
    case 1:
        drawGroup = 0;
        break;
    case 2:
        drawGroup = 1;
        break;
    default:
        drawGroup = 0;
        break;
    }
    modelOf(pThis)->mDrawGroup = drawGroup;
    modelOf(pThis)->mUnk1 = (u8)arg7;
    modelOf(pThis)->mUnk3 = lbl_804C3F77;
    modelOf(pThis)->mUnk4 = lbl_804C3F7B;

    // The map object's 3x4 matrix, transposed into the 4x3 layout the scene object takes
    f32 mtx[12];
    for (int a = 0; a < 3; a++) {
        for (int b = 0; b < 4; b++) {
            mtx[4 * a + b] = pThis->mMtx[3 * b + a];
        }
    }

    void* pScnObj = modelOf(pThis)->mpScn->mpScnObj;
    if (pScnObj != NULL) {
        SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(pScnObj, 0, mtx);
    }

    Unk80290778Model* pModel = modelOf(pThis);
    pModel->mPos[0] = pThis->mScale.x;
    pModel->mPos[1] = pThis->mScale.y;
    pModel->mPos[2] = pThis->mScale.z;
}
