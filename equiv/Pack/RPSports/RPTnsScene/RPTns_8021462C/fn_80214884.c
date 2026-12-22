#include <Pack/RPSports/RPTnsScene.h>

#include <egg/core/eggController.h>

/**
 * @brief Object stepped by this function
 */
struct Unk80214884 {
    u8 unk00[0x8];      // at 0x0
    s32 unk08;          // at 0x8
    s32 unk0C;          // at 0xC
    u8 unk10[0x4];      // at 0x10
    void* unk14;        // at 0x14
    void* unk18;        // at 0x18
    void* unk1C;        // at 0x1C
    void* unk20;        // at 0x20
    void* unk24;        // at 0x24
    void* unk28;        // at 0x28
    void* unk2C;        // at 0x2C
    void* unk30;        // at 0x30
};

// Extern Data
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;

// Extern Functions
extern "C" void fn_80234280(void* pObj);
extern "C" void fn_80232088(void* pObj);
extern "C" void fn_8023F7F4(void* pObj);
extern "C" void fn_80232F78(void* pObj);
extern "C" void fn_8022CCF0(void* pObj);
extern "C" void fn_80220EEC(void* pObj);

/**
 * @brief Steps this object's update and frees its resources when the counter runs out
 *
 * @param pObj Object
 */
extern "C" void fn_80214884(Unk80214884* pObj) {
    for (int i = 3; i >= 0; i--) {
        EGG::CoreController* pCtrl = EGG::CoreControllerMgr::instance()->getNthController(i);

        if ((pCtrl->getCoreStatus()->getHold() & 0xF0F) != 0) {
            u32 seed = lbl_804BF678;
            u32 x = lbl_804BF67C;

            lbl_804BF678 = seed * 0x41C64E6D + 0x3039;
            if ((x & 1) != 0) {
                x ^= 0x11020;
            }
            lbl_804BF67C = x >> 1;
        }
    }

    fn_80234280(pObj->unk24);
    fn_80232088(pObj->unk14);

    if (pObj->unk0C > 0) {
        pObj->unk08 = pObj->unk0C + 1;
        pObj->unk0C = 0;
    }

    if (--pObj->unk08 <= 0) {
        pObj->unk08 = 0;
        fn_8023F7F4(pObj->unk30);
        fn_80232F78(pObj->unk28);
        fn_8022CCF0(pObj->unk1C);
        fn_80220EEC(pObj->unk18);
    }
}
