#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>

// Extern Data
extern "C" f32 lbl_804A4770[3];
extern "C" f32 lbl_804C2508;

/**
 * @brief Resets the aim actor: zeroes its counters, puts the three default vectors in place and clears the state
 */
extern "C" void fn_8021B8B8(u8* pObj) {
    Unk803C3D08* self = (Unk803C3D08*)pObj;
    f32* head = (f32*)self->unk18;

    self->mUnk0C = 0;
    self->mUnk10 = 0;
    self->mUnk14 = 0;

    head[0] = lbl_804A4770[0];
    head[1] = lbl_804A4770[1];
    head[2] = lbl_804A4770[2];

    self->mUnk24.x = lbl_804A4770[0];
    self->mUnk24.y = lbl_804A4770[1];
    self->mUnk24.z = lbl_804C2508;

    self->mUnk30.x = lbl_804A4770[0];
    self->mUnk30.y = lbl_804A4770[1];
    self->mUnk30.z = lbl_804A4770[2];

    self->mUnk3C.x = lbl_804A4770[0];
    self->mUnk3C.y = lbl_804A4770[1];
    self->mUnk3C.z = lbl_804A4770[2];

    self->mUnk48.x = lbl_804A4770[0];
    self->mUnk48.y = lbl_804A4770[1];
    self->mUnk48.z = lbl_804A4770[2];

    self->mUnk54.x = lbl_804A4770[0];
    self->mUnk54.y = lbl_804A4770[1];
    self->mUnk54.z = lbl_804A4770[2];

    self->mUnk60.x = lbl_804A4770[0];
    self->mUnk60.y = lbl_804A4770[1];
    self->mUnk60.z = lbl_804A4770[2];

    self->mUnk6C = -1;
    self->mUnk70 = 0;
    self->mUnk74 = -1;
}
