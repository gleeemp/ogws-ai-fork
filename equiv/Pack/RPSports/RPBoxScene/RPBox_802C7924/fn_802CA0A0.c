// Behaviour-equivalent tier: the per-frame update of the boxing scene's two player
// entries (0x414, 0x418) and of the shared objects at 0x40C, 0x42C and 0x430.
//
// For every frame of lbl_804BDC28 it runs each object's begin, update and end steps
// in order, each step guarded by bit 0 of the object's flag word at 0xC. The loop
// does nothing while the global state at lbl_804BF958->unkB0->unk1C is 1.
#include <Pack/RPSports/RPBoxScene/RPBox_802C7924.h>

extern Unk804BF958_Mgr* lbl_804BF958;
extern "C" s32 lbl_804BDC28;

extern "C" void fn_801C2BEC();
extern "C" void fn_802DBE4C(Unk802C9BCC_Sub* pEntry);
extern "C" void fn_802DBEE8(Unk802C9BCC_Sub* pEntry, Unk802C9BCC_Sub* pOther,
                           int arg);
extern "C" void fn_802DBC2C(Unk802C9BCC_Sub* pEntry);
extern "C" void fn_802DC1C4(Unk802C9BCC_Sub* pEntry);
extern "C" void fn_802DC27C(Unk802C9BCC_Sub* pEntry);
extern "C" void fn_802DC458(Unk802C9BCC_Sub* pEntry);
extern "C" void fn_802DFD4C(void* pObj);
extern "C" void fn_802E02E8(void* pObj);
extern "C" void fn_802F90D0(Unk802C9BCC_EntryHolder* pSub);
extern "C" void fn_802F917C(Unk802C9BCC_EntryHolder* pSub);
extern "C" void fn_802F9260(Unk802C9BCC_EntryHolder* pSub);
extern "C" void fn_802F9354(Unk802C9BCC_EntryHolder* pSub);
extern "C" void fn_802F9404(Unk802C9BCC_EntryHolder* pSub);
extern "C" void fn_802FB720(Unk802C9BCC_EntryHolder* pSub);
extern "C" void fn_802FB7E8(Unk802C9BCC_EntryHolder* pSub);
extern "C" void fn_802FB884(Unk802C9BCC_EntryHolder* pSub,
                           Unk802C9BCC_Sub* pEntry);
extern "C" void fn_802FB8EC(Unk802C9BCC_EntryHolder* pSub, void* pObj);
extern "C" void fn_802FB958(Unk802C9BCC_EntryHolder* pSub);

/**
 * @brief Updates the shadow objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802CA0A0(Unk802C7924Obj* pObj) {
    fn_801C2BEC();

    if (lbl_804BF958->unkB0->unk1C == 1) {
        return;
    }

    for (s32 n = 0; n < lbl_804BDC28; n++) {
        // The 0x40C object's class is not described; only its flag word is known.
        Unk802C9BCC_Sub* pSub = (Unk802C9BCC_Sub*)pObj->unk40C;

        for (int i = 0; i < 2; i++) {
            Unk802C9BCC_Sub* pEntry = i == 0 ? pObj->unk414 : pObj->unk418;

            if (pEntry->unkC & 1) {
                fn_802DC27C(pEntry);
                fn_802DC458(pEntry);
            }
        }

        if (pObj->unk42C->unkC & 1) {
            fn_802FB958(pObj->unk42C);
        }

        if (pObj->unk430->unkC & 1) {
            fn_802F9404(pObj->unk430);
        }

        if (pSub->unkC & 1) {
            fn_802E02E8(pObj->unk40C);
        }

        if ((pObj->unk414->unkC & 1) && (pObj->unk418->unkC & 1)) {
            fn_802DBEE8(pObj->unk414, pObj->unk418, 1);
            fn_802DBEE8(pObj->unk418, pObj->unk414, 0);
        }

        for (int i = 0; i < 2; i++) {
            Unk802C9BCC_Sub* pEntry = i == 0 ? pObj->unk414 : pObj->unk418;

            if (!(pEntry->unkC & 1)) {
                continue;
            }

            if (pEntry->unk14 == 0) {
                if (pObj->unk430->unkC & 1) {
                    fn_802F9260(pObj->unk430);
                }

                if (pObj->unk42C->unkC & 1) {
                    fn_802FB884(pObj->unk42C, pEntry);
                }
            }

            if (pSub->unkC & 1) {
                fn_802DBE4C(pEntry);
            }

            fn_802DBC2C(pEntry);
        }

        if (pObj->unk430->unkC & 1) {
            fn_802F917C(pObj->unk430);
        }

        if ((pObj->unk42C->unkC & 1) && n == lbl_804BDC28 - 1) {
            fn_802FB7E8(pObj->unk42C);
        }

        if (pSub->unkC & 1) {
            if (pObj->unk430->unkC & 1) {
                fn_802F9354(pObj->unk430);
            }

            if (pObj->unk42C->unkC & 1) {
                fn_802FB8EC(pObj->unk42C, pObj->unk40C);
            }
        }

        for (int i = 0; i < 2; i++) {
            Unk802C9BCC_Sub* pEntry = i == 0 ? pObj->unk414 : pObj->unk418;

            if (pEntry->unkC & 1) {
                fn_802DC1C4(pEntry);
            }
        }

        if (pSub->unkC & 1) {
            fn_802DFD4C(pObj->unk40C);
        }

        if (pObj->unk42C->unkC & 1) {
            fn_802FB720(pObj->unk42C);
        }

        if (pObj->unk430->unkC & 1) {
            fn_802F90D0(pObj->unk430);
        }
    }
}
