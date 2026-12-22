#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int free);
extern "C" RPGrpScreen* fn_801CEFC4();

// Extern Data
extern "C" const char* lbl_803C9FC8[];
extern "C" const char* lbl_803CA000[];
extern "C" const char* lbl_804BE948[2];
extern const f32 lbl_804C590C;
extern "C" u16 lbl_80391CD0[];

/**
 * @brief Boxing HUD singleton, as seen by this unit
 * @details Created by fn_803075A4 (0x8C bytes, vtable lbl_803C9E08); the same
 * object is Unk80306C74 in RPBoxLytMessage.cpp, which proves the accessor at
 * 0x8 and the float at 0x6C.
 */
struct Unk803075A4 {
    char unk00[0x8];            // at 0x00
    RPSysLytResAccessor* unk08; // at 0x08
    char unk0C[0x6C - 0x0C];    // at 0x0C
    f32 m6C;                    // at 0x6C
};

extern Unk803075A4* lbl_804BF990;

/**
 * @brief Object of the functions of this unit
 */
struct Unk8030A198 {
    char unk00[0x4];             // at 0x00
    RPSysLayout* unk04;          // at 0x04
    RPSysLytAnmObj** unk08;      // at 0x08
    nw4r::lyt::Pane** unk0C;     // at 0x0C
    RPSysLytTextBox** unk10;     // at 0x10
    u8 unk14;                    // at 0x14
    char unk15[0x18 - 0x15];     // at 0x15
    s32 unk18;                   // at 0x18
    RPSysKokeshiIcon* unk1C;     // at 0x1C
    RPSysKokeshiIcon* unk20;     // at 0x20
    s32 unk24;                   // at 0x24
    u8 unk28;                    // at 0x28
    char unk29;                  // at 0x29
    u16 unk2A;                   // at 0x2A
    u16 unk2C;                   // at 0x2C
    u16 unk2E;                   // at 0x2E
    f32 unk30;                   // at 0x30
};

// ---- retry: fn_80309884 ----
extern const f32 lbl_804C5908;

/**
 * @brief Object the animation objects of fn_80309884 are bound to
 */
struct Unk80309884Arg {
    u8 pad00[0x30];              // at 0x00
    RPSysKokeshiIcon* unk30;     // at 0x30
    RPSysKokeshiIcon* unk34;     // at 0x34
    const wchar_t* unk38[2]; // at 0x38
    u8 pad40[0x4];           // at 0x40
    s32 unk44;               // at 0x44
};

// ---- retry: fn_803095AC ----
extern const f32 lbl_804C58F0;
extern const f32 lbl_804C58F4;
extern const f32 lbl_804C58F8;

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_8030A68C(RP_DEBUG_STUB_1* pObj, int size) {
    // TODO(fork): R13 kept, no honest form keeps the bytes: this is the
    // generated deleting destructor (returns this, base dtor with freeFlag 0,
    // frees on a positive flag); `p->~T()` passes -1 and `delete` passes 1,
    // and MWCC's generated deleting destructor lacks retail's second null
    // check (88 vs 92 bytes, as in RPBoxLytFTest fn_80308590).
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

/**
 * @brief Allocates the buffers of the object
 *
 * @param pObj Object to set up
 */
extern "C" void fn_8030A640(Unk8030A198* pObj) {
    pObj->unk08 = new RPSysLytAnmObj*[13];
    pObj->unk0C = new nw4r::lyt::Pane*[10];
    pObj->unk10 = new RPSysLytTextBox*[2];
}

/**
 * @brief Creates the layout, its animation objects, panes and text boxes
 *
 * @param pObj Object to set up
 * @param pName Name of the layout resource
 */
extern "C" void fn_8030A550(Unk8030A198* pObj, const char* pName) {
    pObj->unk04 = RPSysLayout::create(NULL, lbl_804BF990->unk08, pName);

    for (u16 i = 0; i < 13; i++) {
        pObj->unk08[i] =
            pObj->unk04->createAnmObj(NULL, lbl_804BF990->unk08,
                                      lbl_803C9FC8[i]);
    }

    for (u16 i = 0; i < 10; i++) {
        pObj->unk0C[i] = pObj->unk04->findPane(lbl_803CA000[i]);
    }

    for (u16 i = 0; i < 2; i++) {
        pObj->unk10[i] = pObj->unk04->findTextBox(lbl_804BE948[i]);
    }
}

// ---- retry: fn_8030A278 ----
/**
 * @brief Resets the animation objects of the object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8030A278(Unk8030A198* pObj) {
    pObj->unk0C[0]->SetVisible(false);

    pObj->unk1C = 0;
    pObj->unk20 = 0;
    pObj->unk24 = 0;
    pObj->unk28 = 3;

    for (u8 i = 0; i < 3; i++) {
        u16 index = (u16)i + 4;

        pObj->unk18 = pObj->unk08[index]->mFrameCtrl.mEndFrame -
                      pObj->unk08[index]->mFrameCtrl.mStartFrame;

        pObj->unk04->unbindAnmObj(pObj->unk08[index]);

        pObj->unk08[index]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->unk08[index]->setRate(lbl_804C590C);
        pObj->unk08[index]->restart();

        RPSysLayout::forceBindAnmObjToPane(
            pObj->unk08[index],
            pObj->unk0C[index], true);
    }

    pObj->unk18 = 0;
    pObj->unk04->unbindAnmObj(pObj->unk08[7]);
    RPSysLayout::bindAnmObjToPane(pObj->unk08[7],
                                  pObj->unk0C[1], true);

    u16 start = lbl_80391CD0[0];

    {
        RPSysLytAnmObj* pAnm = pObj->unk08[7];
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
    }
    pObj->unk08[7]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        pObj->unk08[7],
        pObj->unk0C[1], true);

    pObj->unk18 = 0;
    pObj->unk04->unbindAnmObj(pObj->unk08[8]);
    RPSysLayout::bindAnmObjToPane(pObj->unk08[8],
                                  pObj->unk0C[2], true);

    {
        RPSysLytAnmObj* pAnm = pObj->unk08[8];
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
    }
    pObj->unk08[8]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        pObj->unk08[8],
        pObj->unk0C[2], true);

    pObj->unk18 = 0;
    pObj->unk04->unbindAnmObj(pObj->unk08[9]);
    RPSysLayout::bindAnmObjToPane(pObj->unk08[9],
                                  pObj->unk0C[3], true);

    {
        RPSysLytAnmObj* pAnm = pObj->unk08[9];
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
    }
    pObj->unk08[9]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        pObj->unk08[9],
        pObj->unk0C[3], true);

    pObj->unk14 = 0;
    pObj->unk2E = 10;
    pObj->unk2C = 10;
    pObj->unk2A = 10;
}

/**
 * @brief Draws the layout and the Mii icons of the object
 *
 * @param pObj Object to draw
 */
extern "C" void fn_8030A1DC(Unk8030A198* pObj) {
    if (pObj->unk14 == 0) {
        return;
    }

    pObj->unk04->draw();

    if (pObj->unk1C != NULL && pObj->unk14 != 0) {
        RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), pObj->unk0C[7],
                                     pObj->unk1C);
    }

    if (pObj->unk20 != NULL && pObj->unk14 != 0) {
        RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), pObj->unk0C[8],
                                     pObj->unk20);
    }
}

/**
 * @brief Updates the layout of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_8030A198(Unk8030A198* pObj) {
    if (!pObj->unk14) {
        return;
    }

    pObj->unk30 = lbl_804BF990->m6C;

    if (pObj->unk24 > 0) {
        if (--pObj->unk24 == 0) {
            pObj->unk14 = 0;
        }
    }

    pObj->unk04->calc();
}

/**
 * @brief Empty virtual function
 */
extern "C" void fn_8030A194() {}

// ---- retry: fn_80309B84 ----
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

        pObj->unk18 = pObj->unk08[index]->mFrameCtrl.mEndFrame -
                      pObj->unk08[index]->mFrameCtrl.mStartFrame;

        pObj->unk04->unbindAnmObj(pObj->unk08[index]);

        pObj->unk08[index]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->unk08[index]->setRate(lbl_804C590C);
        pObj->unk08[index]->restart();

        RPSysLayout::forceBindAnmObjToPane(
            pObj->unk08[index],
            pObj->unk0C[index], true);
    }

    if (mode >= 0 && mode < 3) {
        pObj->unk18 =
            pObj->unk08[(u16)(mode + 1)]->mFrameCtrl.mEndFrame -
            pObj->unk08[(u16)(mode + 1)]->mFrameCtrl.mStartFrame;

        pObj->unk04->unbindAnmObj(
            pObj->unk08[(u16)(mode + 1)]);

        pObj->unk08[(u16)(mode + 1)]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->unk08[(u16)(mode + 1)]->setRate(
            lbl_804C590C);
        pObj->unk08[(u16)(mode + 1)]->restart();

        RPSysLayout::forceBindAnmObjToPane(
            pObj->unk08[(u16)(mode + 1)],
            pObj->unk0C[(u16)(mode + 4)], true);
    }

    pObj->unk18 = 0;
    u16 start = lbl_80391CD0[pObj->unk2A];
    pObj->unk04->unbindAnmObj(pObj->unk08[7]);
    RPSysLayout::bindAnmObjToPane(pObj->unk08[7],
                                  pObj->unk0C[1], true);
    {
        RPSysLytAnmObj* pAnm = pObj->unk08[7];
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
    }
    pObj->unk08[7]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        pObj->unk08[7],
        pObj->unk0C[1], true);

    pObj->unk18 = 0;
    start = lbl_80391CD0[pObj->unk2C];
    pObj->unk04->unbindAnmObj(pObj->unk08[8]);
    RPSysLayout::bindAnmObjToPane(pObj->unk08[8],
                                  pObj->unk0C[2], true);
    {
        RPSysLytAnmObj* pAnm = pObj->unk08[8];
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
    }
    pObj->unk08[8]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        pObj->unk08[8],
        pObj->unk0C[2], true);

    pObj->unk18 = 0;
    start = lbl_80391CD0[pObj->unk2E];
    pObj->unk04->unbindAnmObj(pObj->unk08[9]);
    RPSysLayout::bindAnmObjToPane(pObj->unk08[9],
                                  pObj->unk0C[3], true);
    {
        RPSysLytAnmObj* pAnm = pObj->unk08[9];
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
    }
    pObj->unk08[9]->init(
        start, start, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(
        pObj->unk08[9],
        pObj->unk0C[3], true);

    if (reset != 0) {
        pObj->unk0C[0]->SetVisible(true);

        pObj->unk04->unbindAnmObj(pObj->unk08[0]);
        pObj->unk08[0]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->unk08[0]->setRate(lbl_804C590C);
        pObj->unk08[0]->restart();

        RPSysLayout::bindAnmObjToPane(pObj->unk08[0],
                                      pObj->unk0C[0],
                                      true);

        s32 mode2 = pObj->unk28;
        pObj->unk18 = pObj->unk08[0]->mFrameCtrl.mEndFrame -
                      pObj->unk08[0]->mFrameCtrl.mStartFrame;

        for (u8 i = 0; i < 3; i++) {
            u16 index = i + 4;

            pObj->unk18 = pObj->unk08[index]->mFrameCtrl.mEndFrame -
                          pObj->unk08[index]->mFrameCtrl.mStartFrame;

            pObj->unk04->unbindAnmObj(pObj->unk08[index]);

            pObj->unk08[index]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_OneTime);
            pObj->unk08[index]->setRate(lbl_804C590C);
            pObj->unk08[index]->restart();

            RPSysLayout::forceBindAnmObjToPane(
                pObj->unk08[index],
                pObj->unk0C[index], true);
        }

        if (mode2 >= 0 && mode2 < 3) {
            pObj->unk18 =
                pObj->unk08[(u16)(mode2 + 1)]->mFrameCtrl.mEndFrame -
                pObj->unk08[(u16)(mode2 + 1)]->mFrameCtrl.mStartFrame;

            pObj->unk04->unbindAnmObj(
                pObj->unk08[(u16)(mode2 + 1)]);

            pObj->unk08[(u16)(mode2 + 1)]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_OneTime);
            pObj->unk08[(u16)(mode2 + 1)]->setRate(
                lbl_804C590C);
            pObj->unk08[(u16)(mode2 + 1)]->restart();

            RPSysLayout::forceBindAnmObjToPane(
                pObj->unk08[(u16)(mode2 + 1)],
                pObj->unk0C[(u16)(mode2 + 4)], true);
        }

        pObj->unk14 = 1;
        return;
    }

    pObj->unk04->unbindAnmObj(pObj->unk08[12]);
    pObj->unk08[12]->setPlayMode(
        RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->unk08[12]->setRate(lbl_804C590C);
    pObj->unk08[12]->restart();

    RPSysLayout::bindAnmObjToPane(pObj->unk08[12],
                                  pObj->unk0C[0], true);

    pObj->unk18 = pObj->unk08[12]->mFrameCtrl.mEndFrame -
                  pObj->unk08[12]->mFrameCtrl.mStartFrame;
    pObj->unk24 = pObj->unk18;
}

// ---- retry: fn_803099C8 ----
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

        pObj->unk18 = pObj->unk08[index]->mFrameCtrl.mEndFrame -
                      pObj->unk08[index]->mFrameCtrl.mStartFrame;

        pObj->unk04->unbindAnmObj(pObj->unk08[index]);

        pObj->unk08[index]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->unk08[index]->setRate(lbl_804C590C);
        pObj->unk08[index]->restart();

        RPSysLayout::forceBindAnmObjToPane(
            pObj->unk08[index],
            pObj->unk0C[index], true);
    }

    if (mode >= 0 && mode < 3) {
        pObj->unk18 = pObj->unk08[(u16)(mode + 1)]->mFrameCtrl.mEndFrame -
                      pObj->unk08[(u16)(mode + 1)]->mFrameCtrl.mStartFrame;

        pObj->unk04->unbindAnmObj(
            pObj->unk08[(u16)(mode + 1)]);

        pObj->unk08[(u16)(mode + 1)]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->unk08[(u16)(mode + 1)]->setRate(
            lbl_804C590C);
        pObj->unk08[(u16)(mode + 1)]->restart();

        RPSysLayout::forceBindAnmObjToPane(
            pObj->unk08[(u16)(mode + 1)],
            pObj->unk0C[(u16)(mode + 4)], true);
    }
}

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
        pObj->unk04->unbindAnmObj(pObj->unk08[11]);

        pObj->unk08[11]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_Reset);
        pObj->unk08[11]->setFrame(lbl_804C5908);
        pObj->unk08[11]->stop();

        RPSysLayout::bindAnmObjToPane(pObj->unk08[11],
                                      pObj->unk0C[9],
                                      true);
    } else {
        pObj->unk18 = 0;
        pObj->unk04->unbindAnmObj(pObj->unk08[10]);

        pObj->unk08[10]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_Reset);
        pObj->unk08[10]->setFrame(lbl_804C5908);
        pObj->unk08[10]->stop();

        RPSysLayout::bindAnmObjToPane(pObj->unk08[10],
                                      pObj->unk0C[9],
                                      true);
    }

    for (u8 i = 0; i < 2; i++) {
        pObj->unk10[i]->setText(pArg->unk38[i], 0);
    }
}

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

        pObj->unk04->unbindAnmObj(pObj->unk08[7]);
        RPSysLayout::bindAnmObjToPane(
            pObj->unk08[7],
            pObj->unk0C[1], true);

        RPSysLytAnmObj* pAnm = pObj->unk08[7];
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;

        pObj->unk08[7]->init(
            start, start, RPSysFrameCtrl::EPlayMode_OneTime);
        RPSysLayout::forceBindAnmObjToPane(
            pObj->unk08[7],
            pObj->unk0C[1], true);
    }

    if (sec != pObj->unk2C) {
        pObj->unk18 = 0;
        const u16 start = lbl_80391CD0[sec];

        pObj->unk04->unbindAnmObj(pObj->unk08[8]);
        RPSysLayout::bindAnmObjToPane(
            pObj->unk08[8],
            pObj->unk0C[2], true);

        RPSysLytAnmObj* pAnm = pObj->unk08[8];
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;

        pObj->unk08[8]->init(
            start, start, RPSysFrameCtrl::EPlayMode_OneTime);
        RPSysLayout::forceBindAnmObjToPane(
            pObj->unk08[8],
            pObj->unk0C[2], true);
    }

    if (frame != pObj->unk2E) {
        pObj->unk18 = 0;
        u16 start = lbl_80391CD0[frame];

        pObj->unk04->unbindAnmObj(pObj->unk08[9]);
        RPSysLayout::bindAnmObjToPane(
            pObj->unk08[9],
            pObj->unk0C[3], true);

        RPSysLytAnmObj* pAnm = pObj->unk08[9];
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;

        pObj->unk08[9]->init(
            start, start, RPSysFrameCtrl::EPlayMode_OneTime);
        RPSysLayout::forceBindAnmObjToPane(
            pObj->unk08[9],
            pObj->unk0C[3], true);
    }

    pObj->unk2A = min;
    pObj->unk2C = sec;
    pObj->unk2E = frame;
}
