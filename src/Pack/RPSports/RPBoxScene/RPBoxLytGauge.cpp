#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int free);
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void* fn_801CEFC4();
extern "C" void
drawKokeshiIcon__11RPSysLayoutFP11RPGrpScreenPQ34nw4r3lyt4PaneP16RPSysKokeshiIcon(
    void* pScreen, void* pPane, void* pIcon);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void*
createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout,
                                                const char* pName);

// Extern Data
extern void* lbl_804BF990;
extern "C" const char* lbl_803C9FC8[];
extern "C" const char* lbl_803CA000[];
extern "C" const char* lbl_804BE948[2];
extern const f32 lbl_804C590C;
extern "C" u16 lbl_80391CD0[];

/**
 * @brief Object of the functions of this unit
 */
struct Unk8030A198 {
    u8 pad00[0x4];      // at 0x00
    RPSysLayout* unk04; // at 0x04
    void** unk08;       // at 0x08
    void** unk0C;       // at 0x0C
    void** unk10;       // at 0x10
    u8 unk14;           // at 0x14
    u8 pad15[0x3];      // at 0x15
    s32 unk18;          // at 0x18
    u32 unk1C;          // at 0x1C
    u32 unk20;          // at 0x20
    s32 unk24;          // at 0x24
    u8 unk28;           // at 0x28
    u8 pad29;           // at 0x29
    u16 unk2A;          // at 0x2A
    u16 unk2C;          // at 0x2C
    u16 unk2E;          // at 0x2E
    f32 unk30;          // at 0x30
};

/**
 * @brief Raw frame controller fields of a layout animation object
 */
struct LytAnmFields {
    u8 pad00[0x4];  // at 0x00
    u8 playMode;    // at 0x04
    u8 flags;       // at 0x05
    s16 enabled;    // at 0x06
    s16 startFrame; // at 0x08
    s16 endFrame;   // at 0x0A
    s16 loopFrame;  // at 0x0C
    u8 pad0E[0x2];  // at 0x0E
    f32 rate;       // at 0x10
    f32 frame;      // at 0x14
};

// ---- retry T2147: fn_803099C8 ----
/**
 * @brief Binds the three animation objects of the mode to their panes
 *
 * @param pObj Object to update
 * @param mode Mode to bind, or a negative value
 */
extern "C" void fn_803099C8(Unk8030A198* pObj, s32 mode) {
    pObj->unk28 = mode;

    for (u8 i = 0; i < 3; i++) {
        u16 index = (u16)i + 4;

        pObj->unk18 = ((LytAnmFields*)pObj->unk08[index])->endFrame -
                      ((LytAnmFields*)pObj->unk08[index])->startFrame;

        pObj->unk04->unbindAnmObj((RPSysLytAnmObj*)pObj->unk08[index]);

        ((RPSysLytAnmObj**)pObj->unk08)[index]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        ((RPSysLytAnmObj**)pObj->unk08)[index]->setRate(lbl_804C590C);
        ((RPSysLytAnmObj**)pObj->unk08)[index]->restart();

        RPSysLayout::forceBindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[index],
            ((nw4r::lyt::Pane**)pObj->unk0C)[index], true);
    }

    if (mode >= 0 && mode < 3) {
        pObj->unk18 = ((LytAnmFields*)pObj->unk08[(u16)(mode + 1)])->endFrame -
                      ((LytAnmFields*)pObj->unk08[(u16)(mode + 1)])->startFrame;

        pObj->unk04->unbindAnmObj(
            (RPSysLytAnmObj*)pObj->unk08[(u16)(mode + 1)]);

        ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode + 1)]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode + 1)]->setRate(
            lbl_804C590C);
        ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode + 1)]->restart();

        RPSysLayout::forceBindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode + 1)],
            ((nw4r::lyt::Pane**)pObj->unk0C)[(u16)(mode + 4)], true);
    }
}

// ---- retry T2147: fn_80309B84 ----
/**
 * @brief Rebinds every animation object of the object
 *
 * @param pObj Object to update
 * @param reset Whether to reset the layout state
 */
extern "C" void fn_80309B84(Unk8030A198* pObj, s32 reset) {
    s32 mode = pObj->unk28;
    pObj->unk28 = mode;

    for (u8 i = 0; i < 3; i++) {
        u16 index = i + 4;

        pObj->unk18 = ((LytAnmFields*)pObj->unk08[index])->endFrame -
                      ((LytAnmFields*)pObj->unk08[index])->startFrame;

        pObj->unk04->unbindAnmObj((RPSysLytAnmObj*)pObj->unk08[index]);

        ((RPSysLytAnmObj**)pObj->unk08)[index]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        ((RPSysLytAnmObj**)pObj->unk08)[index]->setRate(lbl_804C590C);
        ((RPSysLytAnmObj**)pObj->unk08)[index]->restart();

        RPSysLayout::forceBindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[index],
            ((nw4r::lyt::Pane**)pObj->unk0C)[index], true);
    }

    if (mode >= 0 && mode < 3) {
        pObj->unk18 =
            ((LytAnmFields*)pObj->unk08[(u16)(mode + 1)])->endFrame -
            ((LytAnmFields*)pObj->unk08[(u16)(mode + 1)])->startFrame;

        pObj->unk04->unbindAnmObj(
            (RPSysLytAnmObj*)pObj->unk08[(u16)(mode + 1)]);

        ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode + 1)]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode + 1)]->setRate(
            lbl_804C590C);
        ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode + 1)]->restart();

        RPSysLayout::forceBindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode + 1)],
            ((nw4r::lyt::Pane**)pObj->unk0C)[(u16)(mode + 4)], true);
    }

    pObj->unk18 = 0;
    u16 start = lbl_80391CD0[pObj->unk2A];
    pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[7]);
    RPSysLayout::bindAnmObjToPane(((RPSysLytAnmObj**)pObj->unk08)[7],
                                  ((nw4r::lyt::Pane**)pObj->unk0C)[1], true);
    {
        LytAnmFields* pFields = (LytAnmFields*)pObj->unk08[7];
        pFields->frame = (f32)pFields->startFrame;
        pFields->flags = 0;
    }
    ((RPSysLytAnmObj**)pObj->unk08)[7]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        ((RPSysLytAnmObj**)pObj->unk08)[7],
        ((nw4r::lyt::Pane**)pObj->unk0C)[1], true);

    pObj->unk18 = 0;
    start = lbl_80391CD0[pObj->unk2C];
    pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[8]);
    RPSysLayout::bindAnmObjToPane(((RPSysLytAnmObj**)pObj->unk08)[8],
                                  ((nw4r::lyt::Pane**)pObj->unk0C)[2], true);
    {
        LytAnmFields* pFields = (LytAnmFields*)pObj->unk08[8];
        pFields->frame = (f32)pFields->startFrame;
        pFields->flags = 0;
    }
    ((RPSysLytAnmObj**)pObj->unk08)[8]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        ((RPSysLytAnmObj**)pObj->unk08)[8],
        ((nw4r::lyt::Pane**)pObj->unk0C)[2], true);

    pObj->unk18 = 0;
    start = lbl_80391CD0[pObj->unk2E];
    pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[9]);
    RPSysLayout::bindAnmObjToPane(((RPSysLytAnmObj**)pObj->unk08)[9],
                                  ((nw4r::lyt::Pane**)pObj->unk0C)[3], true);
    {
        LytAnmFields* pFields = (LytAnmFields*)pObj->unk08[9];
        pFields->frame = (f32)pFields->startFrame;
        pFields->flags = 0;
    }
    ((RPSysLytAnmObj**)pObj->unk08)[9]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        ((RPSysLytAnmObj**)pObj->unk08)[9],
        ((nw4r::lyt::Pane**)pObj->unk0C)[3], true);

    if (reset != 0) {
        ((nw4r::lyt::Pane**)pObj->unk0C)[0]->SetVisible(true);

        pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[0]);
        ((RPSysLytAnmObj**)pObj->unk08)[0]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        ((RPSysLytAnmObj**)pObj->unk08)[0]->setRate(lbl_804C590C);
        ((RPSysLytAnmObj**)pObj->unk08)[0]->restart();

        RPSysLayout::bindAnmObjToPane(((RPSysLytAnmObj**)pObj->unk08)[0],
                                      ((nw4r::lyt::Pane**)pObj->unk0C)[0],
                                      true);

        s32 mode2 = pObj->unk28;
        pObj->unk18 = ((LytAnmFields*)pObj->unk08[0])->endFrame -
                      ((LytAnmFields*)pObj->unk08[0])->startFrame;

        for (u8 i = 0; i < 3; i++) {
            u16 index = i + 4;

            pObj->unk18 = ((LytAnmFields*)pObj->unk08[index])->endFrame -
                          ((LytAnmFields*)pObj->unk08[index])->startFrame;

            pObj->unk04->unbindAnmObj((RPSysLytAnmObj*)pObj->unk08[index]);

            ((RPSysLytAnmObj**)pObj->unk08)[index]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_OneTime);
            ((RPSysLytAnmObj**)pObj->unk08)[index]->setRate(lbl_804C590C);
            ((RPSysLytAnmObj**)pObj->unk08)[index]->restart();

            RPSysLayout::forceBindAnmObjToPane(
                ((RPSysLytAnmObj**)pObj->unk08)[index],
                ((nw4r::lyt::Pane**)pObj->unk0C)[index], true);
        }

        if (mode2 >= 0 && mode2 < 3) {
            pObj->unk18 =
                ((LytAnmFields*)pObj->unk08[(u16)(mode2 + 1)])->endFrame -
                ((LytAnmFields*)pObj->unk08[(u16)(mode2 + 1)])->startFrame;

            pObj->unk04->unbindAnmObj(
                (RPSysLytAnmObj*)pObj->unk08[(u16)(mode2 + 1)]);

            ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode2 + 1)]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_OneTime);
            ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode2 + 1)]->setRate(
                lbl_804C590C);
            ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode2 + 1)]->restart();

            RPSysLayout::forceBindAnmObjToPane(
                ((RPSysLytAnmObj**)pObj->unk08)[(u16)(mode2 + 1)],
                ((nw4r::lyt::Pane**)pObj->unk0C)[(u16)(mode2 + 4)], true);
        }

        pObj->unk14 = 1;
        return;
    }

    pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[12]);
    ((RPSysLytAnmObj**)pObj->unk08)[12]->setPlayMode(
        RPSysFrameCtrl::EPlayMode_OneTime);
    ((RPSysLytAnmObj**)pObj->unk08)[12]->setRate(lbl_804C590C);
    ((RPSysLytAnmObj**)pObj->unk08)[12]->restart();

    RPSysLayout::bindAnmObjToPane(((RPSysLytAnmObj**)pObj->unk08)[12],
                                  ((nw4r::lyt::Pane**)pObj->unk0C)[0], true);

    pObj->unk18 = ((LytAnmFields*)pObj->unk08[12])->endFrame -
                  ((LytAnmFields*)pObj->unk08[12])->startFrame;
    pObj->unk24 = pObj->unk18;
}

/**
 * @brief Empty virtual function
 */
extern "C" void fn_8030A194() {}

/**
 * @brief Updates the layout of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_8030A198(Unk8030A198* pObj) {
    if (!pObj->unk14) {
        return;
    }

    pObj->unk30 = *(f32*)((char*)lbl_804BF990 + 0x6C);

    if (pObj->unk24 > 0) {
        if (--pObj->unk24 == 0) {
            pObj->unk14 = 0;
        }
    }

    pObj->unk04->calc();
}

/**
 * @brief Draws the layout and the Mii icons of the object
 *
 * @param pObj Object to draw
 */
extern "C" void fn_8030A1DC(u8* pObj) {
    if (*(u8*)(pObj + 0x14) == 0) {
        return;
    }

    draw__11RPSysLayoutFv(*(void**)(pObj + 0x4));

    if (*(void**)(pObj + 0x1C) != NULL && *(u8*)(pObj + 0x14) != 0) {
        drawKokeshiIcon__11RPSysLayoutFP11RPGrpScreenPQ34nw4r3lyt4PaneP16RPSysKokeshiIcon(
            fn_801CEFC4(), *(void**)((u8*)*(void**)(pObj + 0xC) + 0x1C),
            *(void**)(pObj + 0x1C));
    }

    if (*(void**)(pObj + 0x20) != NULL && *(u8*)(pObj + 0x14) != 0) {
        drawKokeshiIcon__11RPSysLayoutFP11RPGrpScreenPQ34nw4r3lyt4PaneP16RPSysKokeshiIcon(
            fn_801CEFC4(), *(void**)((u8*)*(void**)(pObj + 0xC) + 0x20),
            *(void**)(pObj + 0x20));
    }
}

// ---- retry T2147: fn_8030A278 ----
/**
 * @brief Resets the animation objects of the object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8030A278(Unk8030A198* pObj) {
    ((nw4r::lyt::Pane**)pObj->unk0C)[0]->SetVisible(false);

    pObj->unk1C = 0;
    pObj->unk20 = 0;
    pObj->unk24 = 0;
    pObj->unk28 = 3;

    for (u8 i = 0; i < 3; i++) {
        u16 index = (u16)i + 4;

        pObj->unk18 = ((LytAnmFields*)pObj->unk08[index])->endFrame -
                      ((LytAnmFields*)pObj->unk08[index])->startFrame;

        pObj->unk04->unbindAnmObj((RPSysLytAnmObj*)pObj->unk08[index]);

        ((RPSysLytAnmObj**)pObj->unk08)[index]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        ((RPSysLytAnmObj**)pObj->unk08)[index]->setRate(lbl_804C590C);
        ((RPSysLytAnmObj**)pObj->unk08)[index]->restart();

        RPSysLayout::forceBindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[index],
            ((nw4r::lyt::Pane**)pObj->unk0C)[index], true);
    }

    pObj->unk18 = 0;
    pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[7]);
    RPSysLayout::bindAnmObjToPane(((RPSysLytAnmObj**)pObj->unk08)[7],
                                  ((nw4r::lyt::Pane**)pObj->unk0C)[1], true);

    u16 start = lbl_80391CD0[0];

    {
        LytAnmFields* pFields = (LytAnmFields*)pObj->unk08[7];
        pFields->frame = (f32)pFields->startFrame;
        pFields->flags = 0;
    }
    ((RPSysLytAnmObj**)pObj->unk08)[7]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        ((RPSysLytAnmObj**)pObj->unk08)[7],
        ((nw4r::lyt::Pane**)pObj->unk0C)[1], true);

    pObj->unk18 = 0;
    pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[8]);
    RPSysLayout::bindAnmObjToPane(((RPSysLytAnmObj**)pObj->unk08)[8],
                                  ((nw4r::lyt::Pane**)pObj->unk0C)[2], true);

    {
        LytAnmFields* pFields = (LytAnmFields*)pObj->unk08[8];
        pFields->frame = (f32)pFields->startFrame;
        pFields->flags = 0;
    }
    ((RPSysLytAnmObj**)pObj->unk08)[8]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        ((RPSysLytAnmObj**)pObj->unk08)[8],
        ((nw4r::lyt::Pane**)pObj->unk0C)[2], true);

    pObj->unk18 = 0;
    pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[9]);
    RPSysLayout::bindAnmObjToPane(((RPSysLytAnmObj**)pObj->unk08)[9],
                                  ((nw4r::lyt::Pane**)pObj->unk0C)[3], true);

    {
        LytAnmFields* pFields = (LytAnmFields*)pObj->unk08[9];
        pFields->frame = (f32)pFields->startFrame;
        pFields->flags = 0;
    }
    ((RPSysLytAnmObj**)pObj->unk08)[9]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        ((RPSysLytAnmObj**)pObj->unk08)[9],
        ((nw4r::lyt::Pane**)pObj->unk0C)[3], true);

    pObj->unk14 = 0;
    pObj->unk2E = 10;
    pObj->unk2C = 10;
    pObj->unk2A = 10;
}

/**
 * @brief Creates the layout, its animation objects, panes and text boxes
 *
 * @param pObj Object to set up
 * @param pName Name of the layout resource
 */
extern "C" void fn_8030A550(Unk8030A198* pObj, const char* pName) {
    pObj->unk04 = (RPSysLayout*)
        create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            NULL, *(void**)((char*)lbl_804BF990 + 0x8), pName);

    for (u16 i = 0; i < 13; i++) {
        pObj->unk08[i] =
            createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
                pObj->unk04, NULL, *(void**)((char*)lbl_804BF990 + 0x8),
                lbl_803C9FC8[i]);
    }

    for (u16 i = 0; i < 10; i++) {
        pObj->unk0C[i] =
            findPane__11RPSysLayoutFPCc(pObj->unk04, lbl_803CA000[i]);
    }

    for (u16 i = 0; i < 2; i++) {
        pObj->unk10[i] =
            findTextBox__11RPSysLayoutFPCc(pObj->unk04, lbl_804BE948[i]);
    }
}

/**
 * @brief Allocates the buffers of the object
 *
 * @param pObj Object to set up
 */
extern "C" void fn_8030A640(Unk8030A198* pObj) {
    *(void**)((char*)pObj + 0x8) = ::operator new[](0x34);
    *(void**)((char*)pObj + 0xC) = ::operator new[](0x28);
    *(void**)((char*)pObj + 0x10) = ::operator new[](0x8);
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_8030A68C(RP_DEBUG_STUB_1* pObj, int size) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

// ---- retry T2122: fn_80309884 ----
extern const f32 lbl_804C5908;

/**
 * @brief Object the animation objects of fn_80309884 are bound to
 */
struct Unk80309884Arg {
    u8 pad00[0x30];          // at 0x00
    u32 unk30;               // at 0x30
    u32 unk34;               // at 0x34
    const wchar_t* unk38[2]; // at 0x38
    u8 pad40[0x4];           // at 0x40
    s32 unk44;               // at 0x44
};

/**
 * @brief Binds one of the two animation objects of the mode to a pane
 *
 * @param pObj Object to update
 * @param pArg Object the animation objects belong to
 */
extern "C" void fn_80309884(Unk8030A198* pObj, Unk80309884Arg* pArg) {
    s32 mode = pArg->unk44;

    pObj->unk1C = pArg->unk30;
    pObj->unk20 = pArg->unk34;

    if (mode == 2) {
        pObj->unk18 = 0;
        pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[11]);

        ((RPSysLytAnmObj**)pObj->unk08)[11]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_Reset);
        ((RPSysLytAnmObj**)pObj->unk08)[11]->setFrame(lbl_804C5908);
        ((RPSysLytAnmObj**)pObj->unk08)[11]->stop();

        RPSysLayout::bindAnmObjToPane(((RPSysLytAnmObj**)pObj->unk08)[11],
                                      ((nw4r::lyt::Pane**)pObj->unk0C)[9],
                                      true);
    } else {
        pObj->unk18 = 0;
        pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[10]);

        ((RPSysLytAnmObj**)pObj->unk08)[10]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_Reset);
        ((RPSysLytAnmObj**)pObj->unk08)[10]->setFrame(lbl_804C5908);
        ((RPSysLytAnmObj**)pObj->unk08)[10]->stop();

        RPSysLayout::bindAnmObjToPane(((RPSysLytAnmObj**)pObj->unk08)[10],
                                      ((nw4r::lyt::Pane**)pObj->unk0C)[9],
                                      true);
    }

    for (u8 i = 0; i < 2; i++) {
        ((RPSysLytTextBox**)pObj->unk10)[i]->setText(pArg->unk38[i], 0);
    }
}

// ---- retry T2122: fn_803095AC ----
extern const f32 lbl_804C58F0;
extern const f32 lbl_804C58F4;
extern const f32 lbl_804C58F8;


/**
 * @brief Updates the time display of the object
 *
 * @param pObj Object to update
 * @param time Time value to display
 */
extern "C" void fn_803095AC(Unk8030A198* pObj, s32 time) {
    if (time != 0 && time != 0xE10) {
        time += 0x14;
    }

    u16 total = (s32)(lbl_804C58F0 * (f32)time);
    u16 min = (s32)((f32)total / lbl_804C58F4);
    s32 rem = total - min * 0x3C;
    u16 sec = (s32)((f32)rem / lbl_804C58F8);
    u16 frame = rem - sec * 0xA;

    if (min != pObj->unk2A) {
        pObj->unk18 = 0;
        u16 start = lbl_80391CD0[min];

        pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[7]);
        RPSysLayout::bindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[7],
            ((nw4r::lyt::Pane**)pObj->unk0C)[1], true);

        LytAnmFields* pFields = (LytAnmFields*)pObj->unk08[7];
        pFields->frame = (f32)pFields->startFrame;
        pFields->flags = 0;

        ((RPSysLytAnmObj**)pObj->unk08)[7]->init(
            start, start, RPSysFrameCtrl::EPlayMode_OneTime);
        RPSysLayout::forceBindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[7],
            ((nw4r::lyt::Pane**)pObj->unk0C)[1], true);
    }

    if (sec != pObj->unk2C) {
        pObj->unk18 = 0;
        u16 start = lbl_80391CD0[sec];

        pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[8]);
        RPSysLayout::bindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[8],
            ((nw4r::lyt::Pane**)pObj->unk0C)[2], true);

        LytAnmFields* pFields = (LytAnmFields*)pObj->unk08[8];
        pFields->frame = (f32)pFields->startFrame;
        pFields->flags = 0;

        ((RPSysLytAnmObj**)pObj->unk08)[8]->init(
            start, start, RPSysFrameCtrl::EPlayMode_OneTime);
        RPSysLayout::forceBindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[8],
            ((nw4r::lyt::Pane**)pObj->unk0C)[2], true);
    }

    if (frame != pObj->unk2E) {
        pObj->unk18 = 0;
        u16 start = lbl_80391CD0[frame];

        pObj->unk04->unbindAnmObj(((RPSysLytAnmObj**)pObj->unk08)[9]);
        RPSysLayout::bindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[9],
            ((nw4r::lyt::Pane**)pObj->unk0C)[3], true);

        LytAnmFields* pFields = (LytAnmFields*)pObj->unk08[9];
        pFields->frame = (f32)pFields->startFrame;
        pFields->flags = 0;

        ((RPSysLytAnmObj**)pObj->unk08)[9]->init(
            start, start, RPSysFrameCtrl::EPlayMode_OneTime);
        RPSysLayout::forceBindAnmObjToPane(
            ((RPSysLytAnmObj**)pObj->unk08)[9],
            ((nw4r::lyt::Pane**)pObj->unk0C)[3], true);
    }

    pObj->unk2A = min;
    pObj->unk2C = sec;
    pObj->unk2E = frame;
}
