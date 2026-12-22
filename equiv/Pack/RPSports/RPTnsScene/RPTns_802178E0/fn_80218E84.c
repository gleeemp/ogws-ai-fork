// Behaviour-equivalent tier: the scene object's initial state, written from
// the disassembly; certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>

extern "C" f32 lbl_804A4770[3];
extern "C" nw4r::math::MTX33 lbl_804A47AC;
extern "C" f32 lbl_804C2400;
extern "C" f32 lbl_804C2404;

/**
 * @brief Initializes the object's position, matrix rows and constants, then
 * calls its vtable slot at 0xC
 */
extern "C" void fn_80218E84(Unk803C38F8* pObj) {
    pObj->mpSound = NULL;
    pObj->mPos = *(nw4r::math::VEC3*)lbl_804A4770;
    pObj->mPos2 = *(nw4r::math::VEC3*)lbl_804A4770;
    pObj->mRow20 = *(nw4r::math::VEC3*)&lbl_804A47AC._00;
    pObj->mRow2C = *(nw4r::math::VEC3*)&lbl_804A47AC._10;
    pObj->mRow38 = *(nw4r::math::VEC3*)&lbl_804A47AC._20;
    pObj->mUnk44 = lbl_804C2400;
    pObj->mUnk48 = lbl_804C2404;
    pObj->unk0C();
}
