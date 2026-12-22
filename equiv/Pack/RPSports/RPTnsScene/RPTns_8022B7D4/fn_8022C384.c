#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>

// Extern Data
extern "C" f32 lbl_804A6068[3];
extern "C" Unk804A47AC lbl_804A47AC;
extern "C" const f32 lbl_804C2900;

/**
 * @brief Resets the actor's position, its nine-word block at 0x20 and the float at 0x40.
 *
 * The block is copied whole from lbl_804A47AC and then its first word, which sits at the same
 * address as the float at 0x20, takes lbl_804C2900.
 */
extern "C" void fn_8022C384(Unk803C4390* pObj) {
    pObj->mPos = *(nw4r::math::VEC3*)lbl_804A6068;
    *(Unk804A47AC*)((u8*)pObj + 0x20) = lbl_804A47AC;
    pObj->mUnk20 = lbl_804C2900;
    pObj->mUnk40 = lbl_804C2900;
}
