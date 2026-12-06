#include <Pack/RPKernel.h>

extern "C" {
// Extern Functions
void fn_801FFC74(void* pArg);

// Extern Data
void* lbl_804BF730;
}

/**
 * @brief Object operated on by this unit
 */
struct Unk801CED10 {
    // total size: 0x118
    u8 pad_0x00[0x10];          // offset 0x0, size 0x10
    RPSysLayout* pLayout;       // offset 0x10, size 0x4
    u8 pad_0x14[0x114 - 0x14];  // offset 0x14, size 0x100
    u32 field_0x114;            // offset 0x114, size 0x4
};

/**
 * @brief Tests whether the layout entry of this object is unbound
 *
 * @param pObj Object
 */
extern "C" bool fn_801CED10(Unk801CED10* pObj) {
    return pObj->field_0x114 == 0;
}

/**
 * @brief Gets the screen currently being rendered to
 */
extern "C" RPGrpScreen* fn_801CEFC4() {
    return RPGrpRenderer::GetCurrentScreen();
}

/**
 * @brief Resets the layout of this object
 *
 * @param pObj Object
 */
extern "C" void fn_801CF7BC(Unk801CED10* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    fn_801FFC74(*(void**)((u8*)lbl_804BF730 + 0x7C));
    pObj->field_0x114 = 0;
}

/**
 * @brief Object holding the Kokeshi icon pointers
 */
struct Unk801CFBAC {
    u8 pad_0x00[0xF8];          // offset 0x0
    RPSysKokeshiIcon* arr[4];   // offset 0xF8
};

/**
 * @brief Creates the four Kokeshi icons of this object
 *
 * @param pObj Object
 */
extern "C" void fn_801CFBAC(Unk801CFBAC* pObj) {
    for (s32 i = 0; i < 4; i++) {
        RPSysKokeshiGenInfo info;
        GXColor color = {0, 0, 0, 0};

        info.SetGenType(RPSysKokeshiManager::GenType_Player);
        info.SetPlayerNo((u8)i);
        info.SetIconWidth(0x50);
        info.SetIconHeight(0x50);
        info.SetIconBGType((RFLIconBGType)1);
        info.SetIconBGColor(color);
        info.SetIconMipMap(true);

        pObj->arr[i] = new RPSysKokeshiIcon(&info);
    }
}
