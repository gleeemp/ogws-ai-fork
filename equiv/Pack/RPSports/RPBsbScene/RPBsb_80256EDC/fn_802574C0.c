// Behaviour-equivalent tier: refills the second shadow texture of a state object
// with the body, face, hand-side and extra models of the other object.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPKernel/RPSysKokeshi.h>

extern "C" f32 lbl_804C336C;
extern "C" f32 lbl_804C338C;

extern "C" RPGrpModel* fn_801C143C(RPSysKokeshi* pKokeshi);

struct Unk80256EDC {
    u8 pad_00[0x50];                  // at 0x0
    RPGrpShadowTexture* mpShadows[2]; // at 0x50
};

/**
 * @brief Holds one model at 0x4
 */
struct UnkModelHolder {
    u8 pad_00[0x4];      // at 0x0
    RPGrpModel* mpModel; // at 0x4
};

struct UnkOther {
    u8 pad_00[0x40];              // at 0x0
    RPSysKokeshi* mpKokeshi;      // at 0x40
    u8 pad_44[0x214];             // at 0x44
    UnkModelHolder* mpHolder258;  // at 0x258
};

extern "C" void fn_802574C0(Unk80256EDC* pObj, UnkOther* pOther) {
    RPSysKokeshi* pKokeshi = pOther->mpKokeshi;
    RPGrpShadowTexture* pShadow = pObj->mpShadows[1];

    pShadow->ResetList();
    pShadow->mUnk74 = lbl_804C338C;
    pShadow->AddModel(pKokeshi->GetBodyModel(), lbl_804C336C);
    pShadow->AddModel(pKokeshi->GetNigaoeModel(), lbl_804C336C);
    pShadow->AddModel(fn_801C143C(pKokeshi), lbl_804C336C);
    pShadow->AddModel(pOther->mpHolder258->mpModel, lbl_804C336C);
}
