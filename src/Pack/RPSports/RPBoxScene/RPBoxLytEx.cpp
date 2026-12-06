#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysLayout.h>

// Extern Functions
extern "C" void* __nwa__FUl(u32 size);
extern "C" void __dl__FPv(void* pObj);
extern "C" void* __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int flag);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);

// Extern Data
extern f32 lbl_804C5990;
extern f32 lbl_804C59B4;
extern u32 lbl_803C90AC[];
extern u32 lbl_804A9DC0[];
extern f32 lbl_804A9DCC[];

extern "C" void fn_802DE5E4();

/**
 * @brief State of the layout object reset by fn_80310FA8
 */
struct Unk80310FA8 {
    u8 pad00[0xC];              // at 0x00
    void* unk0C;                // at 0x0C
    s32 unk10, unk14, unk18, unk1C; // at 0x10
    f32 unk20, unk24;           // at 0x20
    s32 unk28;                  // at 0x28
    u8 pad2C[0x4];              // at 0x2C
    s32 unk30, unk34, unk38, unk3C; // at 0x30
    f32 unk40, unk44;           // at 0x40
    s32 unk48;                  // at 0x48
    u8 pad4C[0x3C];             // at 0x4C
    u16 unk88;                  // at 0x88
    u8 pad8A[0x2];              // at 0x8A
    f32 unk8C;                  // at 0x8C
};

/**
 * @brief Object of the functions of this unit
 */
struct Unk8030BDB8 {
    u8 pad00[0x4];     // at 0x00
    RPSysLayout* unk04; // at 0x04
};

/**
 * @brief Empty function
 */
extern "C" void fn_8030BAA0() {}

/**
 * @brief Draws the layout of the object
 *
 * @param pObj Object to draw
 */
extern "C" void fn_8030BDB8(Unk8030BDB8* pObj) {
    pObj->unk04->draw();
}

/**
 * @brief Clears the state field of the held object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80310058(Unk8030BDB8* pObj) {
    *(s32*)(*(u32*)((char*)pObj + 0xC) + 4) = 0;
}

/**
 * @brief Sets the state field of the held object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80310068(Unk8030BDB8* pObj) {
    *(s32*)(*(u32*)((char*)pObj + 0xC) + 4) = 3;
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80311154(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80311194(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_803111D4(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Allocates the buffers of the object
 *
 * @param pObj Object to set up
 */
extern "C" void fn_8030BF6C(Unk8030BDB8* pObj) {
    *(void**)((char*)pObj + 0x8) = __nwa__FUl(0x20);
    *(void**)((char*)pObj + 0xC) = __nwa__FUl(0x20);
    *(void**)((char*)pObj + 0x10) = __nwa__FUl(0x8);
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_8030BFB8(RP_DEBUG_STUB_1* pObj, int size) {
    if (pObj != NULL) {
        // The deleting destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (size > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Registers the global object of this unit
 */
extern "C" void fn_80311214() {
    *(u32*)((char*)lbl_804A9DCC + 0x18) = (u32)lbl_803C90AC;

    lbl_804A9DCC[0] = lbl_804C59B4;
    lbl_804A9DCC[1] = lbl_804C59B4;
    lbl_804A9DCC[2] = lbl_804C59B4;
    lbl_804A9DCC[3] = lbl_804C5990;
    lbl_804A9DCC[4] = lbl_804C5990;
    lbl_804A9DCC[5] = lbl_804C59B4;

    __register_global_object(lbl_804A9DCC, (void*)fn_802DE5E4, lbl_804A9DC0);
}

extern "C" void fn_802FFB2C(void* pBlock);
extern "C" void fn_80310E40(void* pObj);

/**
 * @brief Resets the state of the layout object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_80310FA8(Unk80310FA8* pObj) {
    f32 zero = lbl_804C59B4;
    s32 minusOne = -1;
    s32 zeroInt = 0;
    void* pBlock = pObj->unk0C;

    pObj->unk1C = minusOne;
    pObj->unk18 = minusOne;
    pObj->unk24 = zero;
    pObj->unk20 = zero;
    pObj->unk28 = zeroInt;
    pObj->unk14 = zeroInt;
    pObj->unk10 = zeroInt;
    pObj->unk3C = minusOne;
    pObj->unk38 = minusOne;
    pObj->unk44 = zero;
    pObj->unk40 = zero;
    pObj->unk48 = zeroInt;
    pObj->unk34 = zeroInt;
    pObj->unk30 = zeroInt;

    if (pBlock != NULL) {
        fn_802FFB2C(pBlock);
    }

    pObj->unk88 = 0;
    pObj->unk8C = lbl_804C59B4;
    fn_80310E40(pObj);
}

/**
 * @brief Animation object state set by fn_8030A6E8
 */
struct Unk8030A6E8Anm {
    u8 pad00[0x4];   // at 0x00
    u8 playMode;     // at 0x04
    u8 flags;        // at 0x05
    s16 enabled;     // at 0x06
    s16 startFrame;  // at 0x08
    s16 endFrame;    // at 0x0A
    s16 loopFrame;   // at 0x0C
    u8 pad0E[0x2];   // at 0x0E
    f32 updateRate;  // at 0x10
    f32 frame;       // at 0x14
};
/**
 * @brief Object of fn_8030A6E8
 */
struct Unk8030A6E8 {
    u8 pad00[0x4];               // at 0x00
    RPSysLayout* mpLayout;       // at 0x04
    Unk8030A6E8Anm** mppAnmObjs; // at 0x08
    nw4r::lyt::Pane** mppPanes;   // at 0x0C
    u8 pad10[0x8];               // at 0x10
    s32 unk18;                   // at 0x18
};
// sdata2 constants of this unit
extern "C" const f32 lbl_804C5910 = 1.0f;
extern "C" const double lbl_804C5918 = 4503601774854144.0;

/**
 * @brief Restarts and rebinds two animations of the layout
 *
 * @param pObj Object to update
 * @param arg Which pair of animations to bind
 */
extern "C" void fn_8030A6E8(Unk8030A6E8* pObj, int arg) {
    if (arg != 0) {
        for (int i = 0; i < 8; i++) {
            pObj->mppPanes[i]->SetAlpha(0xFF);
        }
        for (int i = 0; i < 7; i++) {
            pObj->mppPanes[i]->SetVisible(true);
        }

        pObj->mpLayout->unbindAnmObj((RPSysLytAnmObj*)pObj->mppAnmObjs[0]);
        pObj->mppAnmObjs[0]->playMode = 0;
        pObj->mppAnmObjs[0]->updateRate = lbl_804C5910;
        {
            Unk8030A6E8Anm* pAnm0 = pObj->mppAnmObjs[0];
            pAnm0->frame = (f32)pAnm0->startFrame;
            pAnm0->flags = 0;
            pAnm0->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pObj->mppAnmObjs[0],
                                      pObj->mppPanes[0], true);
        Unk8030A6E8Anm** pAnmObjs = pObj->mppAnmObjs;
        pObj->unk18 = pAnmObjs[0]->endFrame - pAnmObjs[0]->startFrame;

        pObj->mpLayout->unbindAnmObj((RPSysLytAnmObj*)pAnmObjs[2]);
        pObj->mppAnmObjs[2]->playMode = 0;
        pObj->mppAnmObjs[2]->updateRate = lbl_804C5910;
        {
            Unk8030A6E8Anm* pAnm2 = pObj->mppAnmObjs[2];
            pAnm2->frame = (f32)pAnm2->startFrame;
            pAnm2->flags = 0;
            pAnm2->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pObj->mppAnmObjs[2],
                                      pObj->mppPanes[1], true);
        pObj->unk18 = pObj->mppAnmObjs[2]->endFrame -
                      pObj->mppAnmObjs[2]->startFrame;
    } else {
        pObj->mpLayout->unbindAnmObj((RPSysLytAnmObj*)pObj->mppAnmObjs[1]);
        pObj->mppAnmObjs[1]->playMode = 0;
        pObj->mppAnmObjs[1]->updateRate = lbl_804C5910;
        {
            Unk8030A6E8Anm* pAnm1 = pObj->mppAnmObjs[1];
            pAnm1->frame = (f32)pAnm1->startFrame;
            pAnm1->flags = 0;
            pAnm1->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pObj->mppAnmObjs[1],
                                      pObj->mppPanes[0], true);
        Unk8030A6E8Anm** pAnmObjs = pObj->mppAnmObjs;
        pObj->unk18 = pAnmObjs[1]->endFrame - pAnmObjs[1]->startFrame;

        pObj->mpLayout->unbindAnmObj((RPSysLytAnmObj*)pAnmObjs[7]);
        pObj->mppAnmObjs[7]->playMode = 0;
        pObj->mppAnmObjs[7]->updateRate = lbl_804C5910;
        {
            Unk8030A6E8Anm* pAnm7 = pObj->mppAnmObjs[7];
            pAnm7->frame = (f32)pAnm7->startFrame;
            pAnm7->flags = 0;
            pAnm7->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pObj->mppAnmObjs[7],
                                      pObj->mppPanes[1], true);
        pObj->unk18 = pObj->mppAnmObjs[7]->endFrame -
                      pObj->mppAnmObjs[7]->startFrame;
    }
}
