#include <Pack/RPKernel.h>

#include <egg/core.h>

extern "C" void __dl__FPv(void* pBlock);

extern "C" void* fn_801A1FE0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

extern "C" bool fn_801A20F4(void* pThis, RPSysCursorDrawMgr::EPlayer player) {
    u8* p = (u8*)pThis;
    p[0xB1] = 1;
    p[0xB2] = 0;
    *(u32*)(p + 0xB4) = player;
    *(u32*)(p + 0xB8) =
        RPSysCursorDrawMgr::instance()->getPlayerCursorChannel(player);
    p[0xB3] = 1;
    return true;
}

extern "C" bool fn_801A214C(void* pThis) {
    u8* p = (u8*)pThis;
    p[0xB1] = 1;
    p[0xB2] = 1;
    *(u32*)(p + 0xB4) = 4;
    *(u32*)(p + 0xB8) =
        RPSysCursorDrawMgr::instance()->getActiveCursorPlayer();
    p[0xB3] = 1;
    return true;
}

extern "C" void fn_801A3D64(void* pThis);

extern "C" void fn_801A3AAC(void* pThis) {
    *(u32*)((u8*)pThis + 0x8C) = 0;
    *(u32*)((u8*)pThis + 0x80) = 0;
    *(u16*)((u8*)pThis + 0x96) = 0;
    *(u32*)((u8*)pThis + 0x90) = 0;
    *(u32*)((u8*)pThis + 0xA0) = 0;
    *(u8*)((u8*)pThis + 0xB3) = 0;
    *(u8*)((u8*)pThis + 0xA8) = 0;
    *(u8*)((u8*)pThis + 0xA9) = 0;
    *(u8*)((u8*)pThis + 0xAA) = 0;
    fn_801A3D64(pThis);
}

extern "C" void draw__11RPSysLayoutFv(void* pLayout);

/**
 * @brief Dummy view of a vtable
 */
class UnkVirtual {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(); // at 0x14
};

extern "C" void fn_801A2EA0(void* pThis) {
    if (*(u32*)((u8*)pThis + 0x8C) != 0 && *(u32*)((u8*)pThis + 0x8) != 0) {
        draw__11RPSysLayoutFv(*(void**)((u8*)pThis + 0xC));
        ((UnkVirtual*)*(void**)((u8*)pThis + 0xA4))->v3();
    }
}

extern "C" void fn_801A3D64(void* pThis) {
    u8* p = (u8*)pThis;
    p[0x28] = 0;
    p[0x29] = 0;
    p[0x44] = 0;
    p[0x45] = 0;
    *(u32*)(p + 0x88) = 0;
    *(u16*)(p + 0x84) = 0;
    p[0xB2] = 1;
    p[0xB1] = 0;
    p[0xB3] = 0;
    ((UnkVirtual*)*(void**)(p + 0xA4))->v1();
    if (*(u16*)(p + 0x96) != 0 && *(u16*)(p + 0x96) != 0x378) {
        p[0xAA] = 1;
    } else {
        p[0xAA] = 0;
    }
    p[0xD6] = 0;
    *(f32*)(p + 0xD8) = 0.0f;
    *(f32*)(p + 0xDC) = 0.0f;
}







extern "C" void fn_801A2738(void* pThis);

extern "C" void fn_801A3F08(void* pThis) {
    u8* p = (u8*)pThis;
    if (*(u32*)(p + 0x8C) == 0) {
        return;
    }
    *(u32*)(p + 0x8C) = 5;
    for (u8 i = 0; i < p[0xB3]; i++) {
        if (p[0xB2] != 0) {
            RPSysCursorDrawMgr::instance()->fadeActiveCursor();
        } else {
            RPSysCursorDrawMgr::instance()->setPlayerCursorOutOfScreen(
                (RPSysCursorDrawMgr::EPlayer) * (u32*)(p + i * 8 + 0xB4));
        }
    }
    RPSysCursorDrawMgr::instance()->finishDpdCheck();
    ((RPSysLayout*)*(void**)(p + 0xC))
        ->unbindAnmObj((RPSysLytAnmObj*)*(void**)(p + 0x7C));
    u8* anm1 = *(u8**)(p + 0x7C);
    anm1[4] = 0;
    u8* anm2 = *(u8**)(p + 0x7C);
    *(f32*)(anm2 + 0x14) = (f32)*(s16*)(anm2 + 8);
    anm2[5] = 0;
    *(u16*)(anm2 + 6) = 1;
    RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)*(void**)(p + 0x7C),
                                 (nw4r::lyt::Pane*)*(void**)(p + 0x64), true);
    u8* anm3 = *(u8**)(p + 0x7C);
    *(u32*)(p + 0x80) = (s16) * (s16*)(anm3 + 0xA) - (s16) * (s16*)(anm3 + 8);
    fn_801A2738(pThis);
}



extern "C" bool fn_801A28A8(void* pThis, u16 player) {
    u8* p = (u8*)pThis;
    s32 controller = *(s32*)(p + 0xB8 + player * 8);
    if (controller < 0) {
        return false;
    }
    EGG::CoreController* pCtrl;
    pCtrl = EGG::CoreControllerMgr::instance()->getNthController(controller);
    if (pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_FSSTICK_LEFT |
        pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_BUTTON_LEFT) {
        if (p[0xB0] != 0) {
            p[0xAF] = p[0xB0] - 1;
        }
        return true;
    }
    pCtrl = EGG::CoreControllerMgr::instance()->getNthController(controller);
    if (pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_FSSTICK_RIGHT |
        pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_BUTTON_RIGHT) {
        if (p[0xB0] < 1) {
            p[0xAF] = p[0xB0] + 1;
        }
        return true;
    }
    pCtrl = EGG::CoreControllerMgr::instance()->getNthController(controller);
    if (pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_FSSTICK_UP |
        pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_BUTTON_UP) {
        return true;
    }
    pCtrl = EGG::CoreControllerMgr::instance()->getNthController(controller);
    return pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_FSSTICK_DOWN |
           pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_BUTTON_DOWN;
}

extern "C" void* __nw__FUlPQ23EGG4Heapi(u32 size, void* pHeap, int align);
extern "C" void* fn_801A2020(void* pObj, void* pHeap);
extern "C" void* lbl_804BF5A0;

extern "C" void* fn_801A48D0(void* pHeap) {
    if (lbl_804BF5A0 == NULL) {
        u8* pObj = (u8*)__nw__FUlPQ23EGG4Heapi(0xE0, pHeap, 4);
        if (pObj != NULL) {
            pObj = (u8*)fn_801A2020(pObj, pHeap);
        }
        lbl_804BF5A0 = pObj;
        return pObj;
    }
    return NULL;
}
