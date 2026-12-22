// Behaviour-equivalent tier: the avatar's joint matrices copied into its two hand models and the
// destination model, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysKokeshi.h>

#include <egg/math/eggMatrix.h>
#include <revolution/MTX.h>

// The unit's model transform object, as RPGolAvatar.cpp declares it (only the fields this body reaches)
struct Unk802B0F94Model {
    void* pVtbl;   // at 0x0
    void* pModel;  // at 0x4
    u8 pad_08[4];  // at 0x8
    f32 mtx[4][3]; // at 0xC
    f32 unk3C;     // at 0x3C
    f32 unk40;     // at 0x40
    f32 unk44;     // at 0x44
    u8 pad_48[8];  // at 0x48
};

// Functions and data used by fn_802B0F94
extern "C" void fn_802904BC(void* pObj);
extern "C" void fn_80291720(s32 arg0, void* pObj, s32 arg2);
extern "C" void fn_802902CC(void* pObj);
extern "C" void fn_802A9840(void* pObj, Vec* pVec);
extern void* lbl_804BF900;
extern f32 lbl_804C461C;
extern f32 lbl_804C4620;

/**
 * @brief Copies the joint matrices into the avatar models
 *
 * @param pThis Object to update
 * @param pDst Destination model
 * @param flag Whether to mirror the matrices
 */
extern "C" void fn_802B0F94(u8* pThis, Unk802B0F94Model* pDst, s32 flag) {
    Unk802B0F94Model* pRoot = *(Unk802B0F94Model**)(pThis + 0xBC);
    EGG::Matrix34f mtx;
    Unk802B0F94Model* pModel;
    Vec vec;
    Vec copy;
    s32 i;
    s32 j;

    fn_802904BC(pRoot);
    fn_80291720(0, pRoot->pModel, 0);
    fn_802902CC(pRoot);

    ((RPSysKokeshi*)(pThis + 4))->GetHeadJointMtx(&mtx);

    if (flag != 0) {
        mtx.m[0][2] = -mtx.m[0][2];
        mtx.m[1][2] = -mtx.m[1][2];
        mtx.m[2][2] = -mtx.m[2][2];
    }

    pModel = *(Unk802B0F94Model**)(pThis + 0xC0);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            pModel->mtx[i][j] = mtx.m[j][i];
        }
    }
    fn_802904BC(pModel);
    fn_80291720(0, pModel->pModel, 0);
    fn_802902CC(pModel);

    ((RPSysKokeshi*)(pThis + 4))->GetLeftHandJointMtx(&mtx);

    if (flag != 0) {
        mtx.m[0][0] = -mtx.m[0][0];
        mtx.m[1][0] = -mtx.m[1][0];
        mtx.m[2][0] = -mtx.m[2][0];
    }

    pModel = *(Unk802B0F94Model**)(pThis + 0xC4);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            pModel->mtx[i][j] = mtx.m[j][i];
        }
    }
    fn_802904BC(pModel);
    fn_80291720(0, pModel->pModel, 0);
    fn_802902CC(pModel);

    // The destination takes the left hand again, with its first column restored and its last column mirrored
    if (flag != 0) {
        mtx.m[0][0] = -mtx.m[0][0];
        mtx.m[1][0] = -mtx.m[1][0];
        mtx.m[2][0] = -mtx.m[2][0];
        mtx.m[0][2] = -mtx.m[0][2];
        mtx.m[1][2] = -mtx.m[1][2];
        mtx.m[2][2] = -mtx.m[2][2];
    }

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            pDst->mtx[i][j] = mtx.m[j][i];
        }
    }
    fn_802904BC(pDst);
    fn_80291720(0, pDst->pModel, 0);
    fn_802902CC(pDst);

    vec.x = lbl_804C461C;
    vec.y = lbl_804C4620;
    vec.z = lbl_804C461C;
    PSMTXMultVec(mtx.m, &vec, &vec);

    copy = vec;
    fn_802A9840(lbl_804BF900, &copy);
}
