#include <Pack/RPSystem.h>

extern "C" void __dl__FPv(void* pBlock);

extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;
extern "C" void* lbl_804BF560;
extern "C" void* lbl_804BF5A0;

extern "C" void fn_8018D034(RPSysPauseMgr* pMgr);
extern "C" void fn_8018D220(RPSysPauseMgr* pMgr);
extern "C" void fn_80199B48(void* pObj);
extern "C" void fn_80199BA4(void* pObj);
extern "C" void fn_8019A158(void* pObj);
extern "C" void fn_801A2EA0(void* pObj);
extern "C" void fn_801A2EFC(void* pObj);
extern "C" void fn_801A3AAC(void* pObj);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u32 viewNo,
                           RPGrpScreen* pScreen);

/**
 * @brief Deleting destructor helper
 */
extern "C" void* fn_80187F24(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Renders common objects' state
 */
extern "C" void fn_80187C10() {
    s32 view = lbl_804BF615;
    s32 mode = lbl_804BDC0C;

    if (view == 29) {
        if (mode == 1) {
            RP_GET_INSTANCE(RPSysSceneMgr)->drawSceneFader();
        } else if (mode == 5) {
            fn_80199B48(lbl_804BF560);
            RP_GET_INSTANCE(RPSysPauseMgr)->draw();
            fn_801A2EA0(lbl_804BF5A0);
        }
    } else if (view == 31 && mode == 5) {
        RP_GET_INSTANCE(RPSysHomeMenuMgr)->draw();
    }
}

/**
 * @brief Updates common objects' state after the scene gets to update
 */
void RPSysCommonObject::postUpdate() {
    if (RP_GET_INSTANCE(RPSysSceneMgr)->isNormalState() &&
        !RP_GET_INSTANCE(RPSysHomeMenuMgr)->isActive()) {
        RP_GET_INSTANCE(RPSysCursorDrawMgr)->postUpdate();

        if (RP_GET_INSTANCE(RPSysPauseMgr)->isPause()) {
            RP_GET_INSTANCE(RPSysEffectMgr)
                ->update(RPSysEffectMgr::ECalcSetting_Cursor);
        } else {
            fn_80199BA4(lbl_804BF560);
            fn_801A2EFC(lbl_804BF5A0);
            RP_GET_INSTANCE(RPSysEffectMgr)
                ->update(RPSysEffectMgr::ECalcSetting_All);
            RP_GET_INSTANCE(RPSysSceneMgr)->calcSceneFader();
        }
    }
}

/**
 * @brief Updates common objects' state before the scene gets to update
 */
void RPSysCommonObject::preUpdate() {
    if (RP_GET_INSTANCE(RPSysSceneMgr)->isNormalState() &&
        !RP_GET_INSTANCE(RPSysHomeMenuMgr)->isActive()) {
        RP_GET_INSTANCE(RPSysCursorDrawMgr)->preUpdate();

        if (*(u32*)((u8*)lbl_804BF5A0 + 0x8C) == 0) {
            fn_8018D034(RP_GET_INSTANCE(RPSysPauseMgr));
        }
    }

    RP_GET_INSTANCE(RPSysHomeMenuMgr)->update();
}

/**
 * @brief Initializes common objects' state
 */
void RPSysCommonObject::init() {
    fn_8019A158(lbl_804BF560);
    fn_801A3AAC(lbl_804BF5A0);
    RP_GET_INSTANCE(RPSysCursorDrawMgr)->init();
    RP_GET_INSTANCE(RPSysHomeMenuMgr)->init();
    fn_8018D220(RP_GET_INSTANCE(RPSysPauseMgr));
}

/**
 * @brief Constructor
 */
RPSysCommonObject::RPSysCommonObject() {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    RPGrpScreen* pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(RPGrpScreen::CANVAS_CC);
    fn_801AF58C(pRenderer, EView_2D_Cursor, pScreen);
    RPGrpRenderer::GetCurrent()->GetView(EView_2D_Cursor)->SetDrawScene(15);

    pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(RPGrpScreen::CANVAS_CC);
    fn_801AF58C(pRenderer, EView_2D_31, pScreen);

    RPGrpRenderer::GetCurrent()->AppendDrawObject(this);
}
