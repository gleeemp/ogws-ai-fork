// Behaviour-equivalent tier: the field manager's per-frame camera and entry update. It runs the
// tee list handler, selects the field's current tee and pin from the golf config tables, moves the
// selected pin's position into the field's map object, updates the material's projection when the
// field is active, then clears the blend flag and weight and resets the mato-pin list.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

#include <nw4r/math.h>
#include <revolution/MTX/mtx.h>

extern "C" {
void fn_80296F50(void* pObj);
void fn_802B7670(RPGolMapObjBase* pObj, const nw4r::math::VEC3* pSrc);
BOOL fn_8029D970();
f32 fn_802B7450();
void fn_80295520(const nw4r::math::VEC3* pRows,
                 const nw4r::math::VEC3* pPos, Mtx mOut);
void fn_802C71A4(void* pObj);
void fn_801C2368(void* pObj);

extern RPGolConfig* lbl_804BF8C4;
extern const char* lbl_804BE818;
extern nw4r::math::VEC3 lbl_804A89E4;
extern nw4r::math::VEC3 lbl_804A89B4;
extern nw4r::math::VEC3 lbl_804A89CC;
extern const f32 lbl_804C3F00;
extern const f32 lbl_804C3F28;
extern const f32 lbl_804C3F3C;
extern const f32 lbl_804C3F40;
extern const f32 lbl_804C3F44;
extern const f32 lbl_804C3F48;
}

extern "C" void fn_80293978(RPGolFieldManager* pObj) {
    for (s32 i = 0; i < pObj->mUnk48; i++) {
        fn_80296F50(&pObj->mpTees[i]);
    }

    RPGolConfig* pCfg = lbl_804BF8C4;
    s32 entry = pCfg->field_144[pCfg->field_BC][pCfg->field_C0];
    RPGolFieldTeeEntry* pTee = &pObj->mpTees[entry];
    pObj->mpSelectedTee = pTee;
    pTee->mUnk50 = pCfg->field_944[pCfg->field_BC][pCfg->field_C0];

    RPGolFieldPinEntry* pPin =
        &pObj->mpPins[pCfg->field_C4[pCfg->field_BC]];
    pObj->mpSelectedPin = pPin;

    RPGolMapObjBase* pMapObj =
        reinterpret_cast<RPGolMapObjBase*>(pObj->mpUnk54);
    fn_802B7670(pMapObj, pPin->mpUnk4C);

    if (fn_8029D970()) {
        RPGolMapObjBase* pModelObj =
            reinterpret_cast<RPGolMapObjBase*>(pObj->mpUnk70);
        RPGrpModel* pModel = pModelObj->mpModel;
        RPGrpModelMaterial* pMaterial = pModel->GetMaterial(lbl_804BE818);

        f32 f = lbl_804C3F3C * fn_802B7450() / lbl_804C3F40;
        Mtx mProj;
        nw4r::math::VEC3 rows[3];
        Mtx mLight;
        C_MTXLightOrtho(mLight, f, -f, f, -f, lbl_804C3F28, lbl_804C3F28,
                        lbl_804C3F44, lbl_804C3F48);

        rows[0] = lbl_804A89E4;
        rows[1] = lbl_804A89B4;
        rows[2] = lbl_804A89CC;

        fn_80295520(rows, pMapObj->mpUnk4C, mProj);
        Mtx* pMtx = *(Mtx**)((u8*)pMaterial + 0x60); // at 0x60
        PSMTXConcat(mLight, mProj, *pMtx);
        pMaterial->mSyncFlags |= 0x200;
    }

    pObj->mUnk7C = false;
    pObj->mUnk80 = lbl_804C3F00;
    for (s32 i = 0; i < 10; i++) {
        fn_802C71A4(&pObj->mpMatoPins[i]);
    }
    fn_801C2368(pObj->mpUnk58);
}
