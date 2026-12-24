// Behaviour-equivalent tier: the field manager's shadow textures. It creates the field's three
// shadow textures, one per draw path, with their size and flag from the small-data tables, registers
// each one with the draw manager and replaces its model's texture; then it copies the density and
// the two blur parameters into each of them and updates the field's lights.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>

extern "C" {
BOOL fn_8029D970();
void fn_802946C4(void* pObj, u32 index, RPGrpShadowTexture* pTexture);
void fn_80290028(RPGolMapObjBase* pObj, int index, const GXColor* pColor);
void fn_80290DB0(RPGolFieldManager* pObj);

extern void* lbl_804BF870;
extern const u16 lbl_804C3EE0[4];
extern const u8 lbl_804C3EE8[8];
extern const GXColor lbl_804C3ED8;
extern const f32 lbl_804C3EF0;
extern const u8 lbl_804C3EF4;
extern const f32 lbl_804C3EF8;
extern const u8 lbl_804C3EFC;

extern const char* lbl_803C77F8[3];
}

extern "C" void fn_80292068(RPGolFieldManager* pObj) {
    if (fn_8029D970() == 0) {
        return;
    }

    for (s32 i = 0; i < 3; i++) {
        RPGrpShadowTexture* pTex = new RPGrpShadowTexture(lbl_804C3EE0[i], 1, 0x80);
        pObj->mpShadows[i] = pTex;

        pTex->InitList();
        if (lbl_804C3EE8[i] != 0) {
            pObj->mpShadows[i]->SHORT_0x70 |= 2;
        } else {
            pObj->mpShadows[i]->SHORT_0x70 &= ~2;
        }
        fn_802946C4(lbl_804BF870, i, pObj->mpShadows[i]);
        pObj->mpShadows[i]->Replace(pObj->mpUnk70->mpModel, lbl_803C77F8[i]);
    }

    if (fn_8029D970() != 0) {
        fn_80290028(pObj->mpUnk70, 3, &lbl_804C3ED8);

        u8 density = lbl_804C3ED8.a;
        for (s32 i = 0; i < 3; i++) {
            pObj->mpShadows[i]->BYTE_0x72 = density;
            pObj->mpShadows[i]->SetBlurParam(0, lbl_804C3EF0, lbl_804C3EF4);
            pObj->mpShadows[i]->SetBlurParam(1, lbl_804C3EF8, lbl_804C3EFC);
        }
    }

    fn_80290DB0(pObj);
}
