// Behaviour-equivalent tier: shows the icons of the object. It resets the fade state, copies the two icon
// layouts' words into the icon objects at 0x20 and 0x24, then calls the show slots of the three attached
// objects that are set.
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8027A510.h>

// Extern Data
extern u32 lbl_804A4830[];

// The object at 0x2C carries its vtable pointer at 0x28 (its node sits at 0x2C); slot 0x48 shows it
struct BsbShowNode {
    char unk00[0x28];  // at 0x0
    void** mpVtbl;     // at 0x28
};

extern "C" void fn_8027A61C(Unk8027A510Obj* pObj) {
    pObj->mUnk14 = 0;

    // Icon objects take the two word pairs of the table
    Unk8026E5E0* pIcon = pObj->mpUnk20;
    pIcon->unk30 = lbl_804A4830[0];
    pIcon->unk34 = lbl_804A4830[2];

    pIcon = pObj->mpUnk24;
    pIcon->unk30 = lbl_804A4830[1];
    pIcon->unk34 = lbl_804A4830[3];

    if (pObj->mpUnk2C != NULL) {
        void** vtbl = ((BsbShowNode*)pObj->mpUnk2C)->mpVtbl;
        ((void (*)(void*))vtbl[0x48 / 4])(pObj->mpUnk2C);
    }

    if (pObj->mpUnk28 != NULL) {
        pObj->mpUnk28->unk14();
    }

    if (pObj->mpUnk30 != NULL) {
        pObj->mpUnk30->unk14();
    }
}
