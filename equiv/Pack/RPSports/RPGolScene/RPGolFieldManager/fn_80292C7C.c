// Behaviour-equivalent tier: the field manager's per-frame update of the two lit texture pair and the
// sub-object lists. While the camera manager is busy the field fades a 0..1 weight toward the rest value,
// the three colour bytes of the table are blended by it and written into the two texture headers; the
// tree, mato, tee and mato-pin lists are then stepped, and the last three sub-objects are refreshed.
#include <Pack/types_pack.h>

extern "C" {
void fn_80290580(void* pObj);
BOOL fn_8029D970();
void fn_802966B4(void* pObj, void* pArg);
void fn_802AE444(void* pObj);
void fn_802B6F30(void* pObj);
void fn_802C6F64(void* pObj);
void fn_802926EC(void* pObj);
void fn_80294184(void* pObj);
void fn_802B8920(void* pObj);
}

extern "C" const f32 lbl_804C3F00;
extern "C" const f32 lbl_804C3F24;
extern "C" const f32 lbl_804C3F28;
extern "C" const f32 lbl_804C3F2C;
extern "C" const u8 lbl_804C3EDC[3];
extern "C" void* lbl_804BE818;
extern "C" void* lbl_804BF860;
extern "C" void* lbl_804BF870;

//! Golf main state; the state word sits at 0x94
struct RPGolMainState {
    u8 pad_0x00[0x94];
    s32 mState;
};
extern "C" RPGolMainState* lbl_804BF8C4;

//! Texture-list sub-object: the table at 0x30, the vtable pointer at 0x44 (its index lookup is slot 0x64)
struct RPGolFieldTexList {
    u8 unk00[0x30];
    u8** mppTable; // at 0x30
    u8 unk34[0x44 - 0x34];
    void* mpVtable; // at 0x44
};

extern "C" void fn_80292C7C(void* pObj) {
    u8* p = (u8*)pObj;

    fn_80290580(*(void**)(p + 0x70));
    if (*(void**)(p + 0x38) != NULL) {
        fn_80290580(*(void**)(p + 0x38));
    }

    if (fn_8029D970() != 0) {
        f32 weight = *(f32*)(p + 0x80);
        if (*(u8*)(p + 0x7C) != 0) {
            f32 v = weight + lbl_804C3F24;
            weight = (v > lbl_804C3F28) ? lbl_804C3F28 : v;
        } else {
            f32 v = weight - lbl_804C3F24;
            weight = (v < lbl_804C3F00) ? lbl_804C3F00 : v;
        }
        *(f32*)(p + 0x80) = weight;

        f32 bias = lbl_804C3F2C;
        s32 c[3];
        for (s32 i = 0; i < 3; i++) {
            f32 channel = (f32)lbl_804C3EDC[i];
            c[i] = (s32)((channel - bias) * weight + bias);
        }

        // Both texture lists take the same blended colour, the alpha is opaque.
        RPGolFieldTexList* pList = *(RPGolFieldTexList**)(*(u8**)(p + 0x70) + 4);
        typedef u16 (*IndexFn)(void*, void*);
        u16 index = ((IndexFn)(*(void**)((u8*)pList->mpVtable + 0x64)))(pList, lbl_804BE818);
        u8* pTex = pList->mppTable[index];
        pTex[0x28] = (u8)c[0];
        pTex[0x29] = (u8)c[1];
        pTex[0x2A] = (u8)c[2];
        pTex[0x2B] = 0xFF;
        *(u32*)pTex |= 0x10;

        RPGolFieldTexList* pList2 = *(RPGolFieldTexList**)(*(u8**)(p + 0x74) + 4);
        u16 index2 = ((IndexFn)(*(void**)((u8*)pList2->mpVtable + 0x64)))(pList2, lbl_804BE818);
        u8* pTex2 = pList2->mppTable[index2];
        pTex2[0x28] = (u8)c[0];
        pTex2[0x29] = (u8)c[1];
        pTex2[0x2A] = (u8)c[2];
        pTex2[0x2B] = 0xFF;
        *(u32*)pTex2 |= 0x10;
    }

    u8* pOther = *(u8**)((u8*)lbl_804BF860 + 0xC);
    for (s32 i = 0; i < *(s32*)(p + 0x1C); i++) {
        fn_802966B4((u8*)*(void**)(p + 0x20) + i * 0x54, pOther);
    }

    fn_802AE444(*(void**)(p + 0x44));

    s32 state = lbl_804BF8C4->mState;
    if (state == 5 || state == 8) {
        for (s32 i = 0; i < *(s32*)(p + 0x30); i++) {
            fn_802B6F30((u8*)*(void**)(p + 0x34) + i * 0x50);
        }
        for (s32 i = 0; i < 10; i++) {
            fn_802C6F64((u8*)*(void**)(p + 0x84) + i * 0x70);
        }
    }

    fn_802926EC(pObj);
    fn_80294184(lbl_804BF870);
    fn_802B8920(*(void**)(p + 0x68));
}
