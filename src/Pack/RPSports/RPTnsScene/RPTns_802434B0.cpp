#include <Pack/RPSports/RPTnsScene/RPTns_802434B0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802437EC.h>
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>

#include <nw4r/math/math_types.h>
#include <revolution/MTX.h>

// Declarations of functions defined in other units
extern "C" void fn_80228540(void* pObj);
extern "C" void fn_80243A14(Unk803C4D00* pObj);

// Declarations of data defined in other units
extern "C" u32 lbl_803C4CD8[];

/**
 * @brief Unused stub
 */
void Unk803C4CD8::unk14() {}

/**
 * @brief Resets the follow camera of the scene object
 */
void Unk803C4CD8::unk0C() {
    mUnk64 = 40.7f;
    mUnk68 = 0.0f;
    mUnk6C = -20.0f;

    mpUnk60 = NULL;
    mUnk38 = 40.0f;
}

/**
 * @brief Constructor
 *
 * @param pObj Actor
 *
 * @return Object
 */
// TODO(fork): the base constructor and the vtable are kept as a C function:
// fn_80228BA8 builds this actor as `::operator new(0x70)` next to a call of
// this function, so a constructor of the class would store the vtable the
// compiler emits for it instead of the label the retail vtable lives at.
extern "C" void* fn_80243734(Unk803C4CD8* pObj) {
    fn_80228540(pObj);

    *(void**)pObj = lbl_803C4CD8;

    return pObj;
}

/**
 * @brief Destructor
 */
Unk803C4CD8::~Unk803C4CD8() {}

/**
 * @brief Stores a Mii icon over the VS score rows of the object
 *
 * @param pObj VS score display
 * @param index Icon index
 * @param pIcon Mii icon
 */
extern "C" void fn_802437CC(Unk803C4D00* pObj, s32 index,
                            RPSysKokeshiIcon* pIcon) {
    pObj->mpIcon[index] = pIcon;
}

/**
 * @brief Clears both sides of the VS score display and rewrites its messages
 *
 * @param pObj VS score display
 */
extern "C" void fn_802437DC(Unk803C4D00* pObj) {
    pObj->mUnk4C[0] = 0;
    pObj->mUnk4C[1] = 0;

    fn_80243A14(pObj);
}

extern "C" {
f32 lbl_804A477C[3];
f32 lbl_804A4788[3];
s32 fn_801BE1A8(f32* pDst, f32* pSrc);
}

// TODO(fork): 97.32% registers: the frame, the instruction count and the whole
// matrix/vector block match; passing mUnk64 straight to VEC3Scale closed the
// scale/add colouring. What is left is the float-register colouring and load
// order of the head (retail keeps the 0.7111111 scale in f0 and the pitch in
// f2, ours the other way round).
/**
 * @brief Follows the target at 0x60 and drives the depth of field of the frame
 */
void Unk803C4CD8::unk1C() {
    nw4r::math::MTX34 mtx;
    nw4r::math::VEC3 vec = mpUnk60->mUnk44;
    nw4r::math::VEC3 vec2;

    vec.y += 5.3f;

    nw4r::math::MTX34RotXYZFIdx(&mtx, 0.7111111f * mUnk68, 0.7111111f * mUnk6C,
                                0.0f);

    vec2.x = 0.0f;
    vec2.y = 0.0f;
    vec2.z = -1.0f;
    PSMTXMultVec((Mtx&)mtx, (Vec*)&vec2, (Vec*)&vec2);

    mRot.m[2][0] = vec2.x;
    mRot.m[2][1] = vec2.y;
    mRot.m[2][2] = vec2.z;

    mRot.m[1][0] = lbl_804A4788[0];
    mRot.m[1][1] = lbl_804A4788[1];
    mRot.m[1][2] = lbl_804A4788[2];

    PSVECCrossProduct((Vec*)&mRot.m[1][0], (Vec*)&mRot.m[2][0],
                      (Vec*)&mRot.m[0][0]);
    if (fn_801BE1A8((f32*)&mRot.m[0][0], (f32*)&mRot.m[0][0]) == 0) {
        mRot.m[0][0] = lbl_804A477C[0];
        mRot.m[0][1] = lbl_804A477C[1];
        mRot.m[0][2] = lbl_804A477C[2];
    }
    PSVECCrossProduct((Vec*)&mRot.m[2][0], (Vec*)&mRot.m[0][0],
                      (Vec*)&mRot.m[1][0]);

    nw4r::math::VEC3Scale(&mPos, &vec2, mUnk64);
    nw4r::math::VEC3Add(&mPos, &mPos, &vec);

    if (mUnk38 > 40.0f) {
        mUnk38 += -0.03f;
    } else {
        mUnk38 = mUnk38 + -0.03f * (mUnk38 - 30.0f) / 10.0f;
    }

    vec2.x = mPos.x - vec.x;
    vec2.y = mPos.y - vec.y;
    vec2.z = mPos.z - vec.z;
    f32 dot = vec2.x * mRot.m[2][0] + vec2.y * mRot.m[2][1] +
              vec2.z * mRot.m[2][2];

    mUnk50.x = mPos.x - mRot.m[2][0] * dot;
    mUnk50.y = mPos.y - mRot.m[2][1] * dot;
    mUnk50.z = mPos.z - mRot.m[2][2] * dot;

    RPGrpDrawPathDOF* pDrawPath =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF();
    f32 depth = dot;
    if (depth < 0.0001f) {
        depth = 0.0001f;
    }
    pDrawPath->mpDOF->mFocusDepth = depth;
    pDrawPath->mpDOF->mFocusRange = 50.0f;
    pDrawPath->mpDOF->unk90 = 1.8f;
}
