// Behaviour-equivalent tier: refreshes the two effect pairs of the scene object and
// drives the per-player objects that draw with them. Not a match: see equiv/README.md.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802DAA84.h>

extern "C" {

void fn_802D0C84(void* pObj, s32 arg);
int fn_801C01C8(void* pObj, void* pArg, f32 value);
void fn_801C0FF4(void* pArg, void* pData, f32 value);

extern f32 lbl_804C4E10;
extern f32 lbl_804C4E14;
extern f32 lbl_804C4E1C;

}

/**
 * @brief The scene object's view of the fields this function reads
 */
struct Unk802DAA84Scene {
    u8 unk00[0xD0];
    u8* mpUnkD0;
    u8 unkD4[0xE0 - 0xD4];
    Unk802DAA84Obj* mpUnkE0;
    Unk802DAA84Obj* mpUnkE4;
    Unk802DAA84Obj* mpUnkE8[2];
};

/**
 * @brief Updates the effect pairs of the scene object
 *
 * @param pX Object holding the effect table
 * @param pY Scene object
 * @param flag Whether the paired effects are checked
 */
extern "C" void fn_802DBEE8(Unk802DAA84Scene* pX, Unk802DAA84Scene* pY, s32 flag) {
    Unk802DAA84Obj* pE0 = pY->mpUnkE0;

    for (s32 i = 0; i < 2; i++) {
        Unk802DAA84Obj* pObj = pX->mpUnkE8[i];

        if (pObj->vf13() == 0) {
            continue;
        }

        fn_802D0C84(pObj, 0);

        s32 kind = 2;
        if (*(s32*)&pObj->mUnk148 == 0) {
            kind = 1;
        }

        void* p154 = pObj->mpUnk154;

        if (flag != 0) {
            for (s32 j = 0; j < 2; j++) {
                Unk802DAA84Obj* pOther = pY->mpUnkE8[j];

                if (pOther->vf13() == 0) {
                    continue;
                }

                fn_802D0C84(pOther, 0);

                if (fn_801C01C8(p154, pOther->mpUnk154, lbl_804C4E1C) != 1) {
                    continue;
                }

                pObj->vf18(pOther);
                pOther->vf18(pObj);
            }
        }

        u8* pD0 = pY->mpUnkD0;
        if (*(s32*)pD0 == 3 && pObj->mUnk3E0 == 0) {
            if (fn_801C01C8(p154, *(void**)(pD0 + 0x20), lbl_804C4E10) == 1) {
                pX->mpUnkE8[i]->vf12(8);
            }
        }

        Unk802DAA84Effect* pEffect = pE0->mpUnk270;

        if (pObj->mUnk3E0 == 0) {
            f32 f = pE0->mUnk14C;

            pEffect->mUnk4 = 1;
            pEffect->mUnk44 = f;

            if ((pEffect->mUnk0 & 1) == 0) {
                pEffect->mUnk1C = f;
                pEffect->mUnk18 = f;
                pEffect->mUnk14 = f;
            }

            pE0->mpUnk270->mUnk60 = 2;
            pE0->mpUnk270->mpUnk40->mUnk8 = 2;

            if (fn_801C01C8(p154, pEffect, lbl_804C4E14) == 1) {
                pX->mpUnkE8[i]->vf12(4);
                pE0->vf12(kind);
            }
        }

        f32 f2 = pE0->mUnk148;
        Unk802DAA84Effect* pEffect3 = pE0->mpUnk270;

        pEffect3->mUnk4 = 1;
        pEffect3->mUnk44 = f2;

        if ((pEffect3->mUnk0 & 1) == 0) {
            pEffect3->mUnk1C = f2;
            pEffect3->mUnk18 = f2;
            pEffect3->mUnk14 = f2;
        }

        pE0->mpUnk270->mUnk60 = 0;
        pE0->mpUnk270->mpUnk40->mUnk8 = 0;

        fn_801C01C8(pEffect, p154, lbl_804C4E10);

        if (pObj->mUnk3E0 == 0) {
            for (s32 k = 0; k < 2; k++) {
                void* pArg = *(void**)((u8*)pY->mpUnkE4 + 0x4F8 + k * 4);

                if (fn_801C01C8(p154, pArg, lbl_804C4E14) == 1) {
                    pX->mpUnkE8[i]->vf12(0x10);
                    pY->mpUnkE4->vf12(kind);
                }
            }
        }

        fn_801C0FF4(pY->mpUnkE4->mpUnk4F4, p154, lbl_804C4E10);
    }
}
