// Behaviour-equivalent tier: the batting sub-object's bat aim update, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <revolution/MTX/vec.h>
#include <nw4r/math/math_types.h>

extern "C" void fn_801BEC2C(Vec* pOut, const void* pMtx, s32 idx);
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF1CC(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF3E8(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF32C(Vec* pOut, const Vec* pA, f32 scale);
extern "C" void fn_80258978(Vec* pOut, void* pObj);
extern "C" void fn_80253060(Vec* pOut, RPBsbFieldData* pData);
extern "C" void fn_802548BC(RPBsbFieldData* pData, f32 value, Vec* pVec);
extern "C" void fn_801BEA7C();
extern "C" void __register_global_object(void* pObj, void* pDtor,
                                         void* pNode);

extern u32 lbl_804BE184;
extern f32 lbl_804BE188;
extern f32 lbl_804BE18C;
extern f32 lbl_804C3660;
extern f32 lbl_804C3664;
extern f32 lbl_804C3668;
extern f32 lbl_804C366C;
extern f32 lbl_804C3674;
extern f32 lbl_804C3678;
extern s8 lbl_804BF7D1;
extern Vec lbl_804A73A4;
extern Vec lbl_804A7398;

extern "C" void fn_80261658(Unk80260314Obj* pObj) {
    Vec a4;
    Vec b98;
    Vec c8c;
    Vec d80;
    Vec e74;
    Vec f68;
    Vec g5c;
    Vec h50;
    Vec i44;
    Vec j38;
    Vec k2c;
    Vec l20;
    Vec m14;
    Vec n08;

    fn_801BEC2C(&a4, &pObj->mMtx25C, lbl_804BE184);

    if (pObj->mUnkF5 != 0) {
        a4.x *= lbl_804C366C;
        a4.y *= lbl_804C366C;
        a4.z *= lbl_804C366C;
    }

    if (lbl_804C3660 != a4.x || lbl_804C3660 != a4.y ||
        lbl_804C3660 != a4.z) {
        PSVECNormalize(&a4, &a4);
    }

    fn_801BEC2C(&h50, &pObj->mMtx7C, 0);
    fn_801BEC2C(&i44, &pObj->mMtx7C, 1);
    fn_801BF308(&b98, &h50, &i44);
    b98.y = lbl_804C3660;

    fn_80258978(&c8c, pObj);
    d80.x = pObj->mMtx25C.m[0][3];
    d80.y = pObj->mMtx25C.m[1][3];
    d80.z = pObj->mMtx25C.m[2][3];
    fn_801BF1CC(&e74, &d80, &c8c);

    fn_801BF3E8(&j38, &e74, &b98);
    e74 = j38;
    if (lbl_804C3660 != j38.x || lbl_804C3660 != j38.y ||
        lbl_804C3660 != j38.z) {
        PSVECNormalize(&e74, &e74);
    }

    fn_801BF32C(&k2c, &e74, lbl_804BE188);

    a4.x += k2c.x;
    a4.y += k2c.y;
    a4.z += k2c.z;

    if (!lbl_804BF7D1) {
        lbl_804A73A4.x = lbl_804C3660;
        lbl_804A73A4.y = lbl_804C3674;
        lbl_804A73A4.z = lbl_804C3660;
        __register_global_object(&lbl_804A73A4, (void*)fn_801BEA7C,
                                 &lbl_804A7398);
        lbl_804BF7D1 = 1;
    }

    a4.x += lbl_804A73A4.x;
    a4.y += lbl_804A73A4.y;
    a4.z += lbl_804A73A4.z;

    f32 len = a4.x * a4.x + a4.y * a4.y + a4.z * a4.z;
    bool shortVec = len <= lbl_804C3668;
    if (shortVec) {
        a4.x = lbl_804C3660;
        a4.y = lbl_804C3664;
        a4.z = lbl_804C3660;
    } else {
        PSVECNormalize(&a4, &a4);
    }

    RPBsbFieldData* pData =
        reinterpret_cast<RPBsbFieldData*>(pObj->mpUnk54->mpUnk08);

    fn_80253060(&f68, pData);
    fn_801BF3E8(&l20, &f68, &a4);
    g5c = l20;
    fn_801BF32C(&m14, &g5c, lbl_804C3678);

    f68.x -= m14.x;
    f68.y -= m14.y;
    f68.z -= m14.z;

    f32 len2 = f68.x * f68.x + f68.y * f68.y + f68.z * f68.z;
    bool shortDir = len2 <= lbl_804C3668;
    if (shortDir) {
        fn_801BF32C(&n08, &a4, lbl_804BE18C);
        f68 = n08;
    } else {
        PSVECNormalize(&f68, &f68);
        f68.x *= lbl_804BE18C;
        f68.y *= lbl_804BE18C;
        f68.z *= lbl_804BE18C;
    }

    pData->mUnk6C = f68.x;
    pData->mUnk70 = f68.y;
    pData->mUnk74 = f68.z;
    fn_802548BC(pData, lbl_804C3664, &a4);
}
