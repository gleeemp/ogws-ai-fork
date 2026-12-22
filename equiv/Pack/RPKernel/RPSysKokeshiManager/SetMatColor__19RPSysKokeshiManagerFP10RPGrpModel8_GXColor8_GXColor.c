// Behaviour-equivalent tier: writes the body and skin colors into the two TEV color
// registers of the model's main material, then asks the material to sync them.
#include <types.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>

extern const char* lbl_804BDBA8; // "mt_main"

typedef RPGrpModelMaterial::ETevColor ETevColor;

extern "C" void SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
    void* /* pThis */, RPGrpModel* pModel, GXColor body, GXColor skin) {

    RPGrpModelMaterial* pMaterial = pModel->GetMaterial(lbl_804BDBA8);

    static const ETevColor TEV_REGS[] = {
        RPGrpModelMaterial::ETevColor_Reg0, // body color
        RPGrpModelMaterial::ETevColor_Reg1  // skin color
    };

    pMaterial->SetTevColor(TEV_REGS[0], body);
    pMaterial->SetTevColor(TEV_REGS[1], skin);

    pMaterial->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
}
