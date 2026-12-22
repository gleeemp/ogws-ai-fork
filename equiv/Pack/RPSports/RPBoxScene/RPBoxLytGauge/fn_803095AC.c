// Behaviour-equivalent tier: the boxing HUD's time display, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

// Extern Data
extern const f32 lbl_804C58F0;
extern const f32 lbl_804C58F4;
extern const f32 lbl_804C58F8;
extern const f64 lbl_804C58E8;
extern "C" u16 lbl_80391CD0[];

// Object operated on by this function (layout of the unit's own struct)
struct Unk8030A198 {
    char unk00[0x4];             // at 0x00
    RPSysLayout* unk04;          // at 0x04
    RPSysLytAnmObj** unk08;      // at 0x08
    nw4r::lyt::Pane** unk0C;     // at 0x0C
    char unk10[0x18 - 0x10];     // at 0x10
    s32 unk18;                   // at 0x18
    char unk1C[0x2A - 0x1C];     // at 0x1C
    u16 unk2A;                   // at 0x2A
    u16 unk2C;                   // at 0x2C
    u16 unk2E;                   // at 0x2E
};

// Signed s16 to f32 as the retail code does it: 2^52 bias with the sign bit flipped.
static f32 startFrameAsF32(s16 v) {
    union {
        f64 d;
        u32 w[2];
    } u;
    u.w[0] = 0x43300000;
    u.w[1] = (u32)(s32)v ^ 0x80000000;
    return (f32)(u.d - lbl_804C58E8);
}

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
        RPSysLayout::bindAnmObjToPane(pObj->unk08[7], pObj->unk0C[1], true);

        RPSysLytAnmObj* pAnm = pObj->unk08[7];
        pAnm->mFrameCtrl.mFrame = startFrameAsF32(pAnm->mFrameCtrl.mStartFrame);
        pAnm->mFrameCtrl.mFlags = 0;

        pObj->unk08[7]->init(start, start, RPSysFrameCtrl::EPlayMode_OneTime);
        RPSysLayout::forceBindAnmObjToPane(pObj->unk08[7], pObj->unk0C[1], true);
    }

    if (sec != pObj->unk2C) {
        pObj->unk18 = 0;
        u16 start = lbl_80391CD0[sec];

        pObj->unk04->unbindAnmObj(pObj->unk08[8]);
        RPSysLayout::bindAnmObjToPane(pObj->unk08[8], pObj->unk0C[2], true);

        RPSysLytAnmObj* pAnm = pObj->unk08[8];
        pAnm->mFrameCtrl.mFrame = startFrameAsF32(pAnm->mFrameCtrl.mStartFrame);
        pAnm->mFrameCtrl.mFlags = 0;

        pObj->unk08[8]->init(start, start, RPSysFrameCtrl::EPlayMode_OneTime);
        RPSysLayout::forceBindAnmObjToPane(pObj->unk08[8], pObj->unk0C[2], true);
    }

    if (frame != pObj->unk2E) {
        pObj->unk18 = 0;
        u16 start = lbl_80391CD0[frame];

        pObj->unk04->unbindAnmObj(pObj->unk08[9]);
        RPSysLayout::bindAnmObjToPane(pObj->unk08[9], pObj->unk0C[3], true);

        RPSysLytAnmObj* pAnm = pObj->unk08[9];
        pAnm->mFrameCtrl.mFrame = startFrameAsF32(pAnm->mFrameCtrl.mStartFrame);
        pAnm->mFrameCtrl.mFlags = 0;

        pObj->unk08[9]->init(start, start, RPSysFrameCtrl::EPlayMode_OneTime);
        RPSysLayout::forceBindAnmObjToPane(pObj->unk08[9], pObj->unk0C[3], true);
    }

    pObj->unk2A = min;
    pObj->unk2C = sec;
    pObj->unk2E = frame;
}
