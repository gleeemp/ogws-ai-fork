// Behaviour-equivalent tier: the field manager's shadow-light setup. While the draw state is on, the two
// field models' shadow materials are looked up by name, an orthographic light matrix is built from the
// field's light scale, and once the sun direction is nonzero the light matrix is combined with the field's
// position and concatenated into both materials' effect matrices, which are then marked for sync.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>

#include <revolution/MTX/mtx.h>
#include <revolution/MTX/mtxvec.h>

extern "C" {
BOOL fn_8029D970();
void* fn_802B6F24(void* pObj);
void fn_802A39BC(nw4r::math::VEC2* pOut, const Vec* pFrom, const Vec* pTo);
f32 fn_802A38E0(nw4r::math::VEC2* pVec);
void fn_80295520(const void* pMtx, const void* pVec, Mtx mOut);

void* fn_80292294(RPGolFieldManager* pObj);

extern RPGolField8D0* lbl_804BF8D0;
extern u32 lbl_804BE818;
extern f32 lbl_804BF86C;
extern const f32 lbl_804C3F00;
extern const f32 lbl_804C3F28;
extern const f32 lbl_804C3F38;
}

//! The current mato's position, or the selected pin's when the field has no matos
extern "C" void* fn_80292294(RPGolFieldManager* pObj) {
    if (pObj->mUnk30 > 0) {
        return fn_802B6F24(pObj->mpMatos);
    }
    return pObj->mpSelectedPin->mpUnk4C;
}

extern "C" void fn_802914E4(RPGolFieldManager* pObj) {
    if (!fn_8029D970()) {
        return;
    }

    RPGrpModel* pModelA = pObj->mpUnk70->mpModel;
    RPGrpModelMaterial* pMatA = pModelA->GetMaterial((const char*)lbl_804BE818);
    RPGrpModel* pModelB = pObj->mpUnk74->mpModel;
    RPGrpModelMaterial* pMatB = pModelB->GetMaterial((const char*)lbl_804BE818);

    f32 t = lbl_804BF86C;
    Mtx lightOrtho;
    C_MTXLightOrtho(lightOrtho, t, -t, t, -t, lbl_804C3F28, lbl_804C3F28,
                    lbl_804C3F38, lbl_804C3F38);

    nw4r::math::VEC2 dir;
    fn_802A39BC(&dir, (const Vec*)&lbl_804BF8D0->mpUnk334->mUnk54,
                (const Vec*)fn_80292294(pObj));
    if (fn_802A38E0(&dir) == lbl_804C3F00) {
        return;
    }

    Vec v1;
    v1.x = dir.x;
    v1.y = lbl_804C3F00;
    v1.z = dir.y;
    Vec v2;
    v2.x = lbl_804C3F00;
    v2.y = lbl_804C3F28;
    v2.z = lbl_804C3F00;
    Vec cross;
    PSVECCrossProduct(&v1, &v2, &cross);

    Mtx lightMtx;
    fn_80295520(&cross, (const Vec*)fn_80292294(pObj), lightMtx);
    PSMTXConcat(lightOrtho, lightMtx, *pMatA->mpEffectMtx[0]);
    PSMTXConcat(lightOrtho, lightMtx, *pMatB->mpEffectMtx[0]);
    pMatA->SetSyncFlags(0x200);
    pMatB->SetSyncFlags(0x200);
}
