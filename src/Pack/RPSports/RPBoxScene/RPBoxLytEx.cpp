#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>

#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <Pack/RPKernel/RPSysLayout.h>

#include <Pack/RPKernel/RPSysLytTextBox.h>

#include <egg/gfxe.h>

#include <nw4r/lyt.h>

#include <Pack/RPSports/RPBoxScene/RPBoxAvatar.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytEx.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803073D0.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

#include <Pack/RPUtility/RPUtlRandom.h>

#include <Pack/RPUtility/RPUtlFrameStep.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytExFunc.h>

extern Unk803075A4* lbl_804BF990;
const char* lbl_803CA050[8] = {
    "boxEx_00_inBelt_00.brlan",
    "boxEx_00_outBelt_00.brlan",
    "boxEx_00_inPose_00.brlan",
    "boxEx_00_pose_00.brlan",
    "boxEx_00_pose_01.brlan",
    "boxEx_00_pose_02.brlan",
    "boxEx_00_pose_03.brlan",
    "boxEx_00_outPose_00.brlan",
};
const char* lbl_803CA070[8] = {
    "N_exBelt_00",
    "N_exPose_00",
    "P_pose_00",
    "P_pose_00_L",
    "P_belt_00",
    "P_belt_01",
    "P_Glove_00",
    "T_explain_00",
};
const char* lbl_804BE950[2] = {
    "T_explain_00",
    "T_exTitle_00",
};
extern wchar_t lbl_804BE958[2];

extern "C" void fn_8030AADC(Unk803CA120* pObj, int id, int arg2, int arg3,
                            int arg4);

/**
 * @brief Allocates the buffers of the object
 */
void Unk803CA120::unk0C() {
    mppAnmObjs = new RPSysLytAnmObj*[8];
    mppPanes = new nw4r::lyt::Pane*[8];
    mppTextBoxes = new RPSysLytTextBox*[2];
}

/**
 * @brief Loads the screen's layout, animations, panes and text boxes
 *
 * @param pName Name of the layout file
 */
void Unk803CA120::VF_0x14(const char* pName) {
    mpLayout = RPSysLayout::create(NULL, lbl_804BF990->mp08, pName);
    for (u16 i = 0; i < 8; i++) {
        mppAnmObjs[i] = mpLayout->createAnmObj(
            NULL, lbl_804BF990->mp08, lbl_803CA050[i]);
    }
    for (u16 i = 0; i < 8; i++) {
        mppPanes[i] = mpLayout->findPane(lbl_803CA070[i]);
    }
    for (u16 i = 0; i < 2; i++) {
        mppTextBoxes[i] = mpLayout->findTextBox(lbl_804BE950[i]);
        mppTextBoxes[i]->setText(lbl_804BE958, 0);
    }
}

/**
 * @brief Hides the panes of the screen and returns it to the idle state
 */
void Unk803CA120::unk18() {
    mUnk28 = -1.0f;
    mUnk24 = 0;
    for (u8 i = 0; i < 7; i++) {
        mppPanes[i]->SetVisible(false);
    }
    mUnk20 = 0;
}

/**
 * @brief Draws the layout of the object
 */
void Unk803CA120::unk1C() {
    mpLayout->draw();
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

const u16 lbl_80391E38[12] = {25401, 25411, 25421, 25431, 25441, 25551, 25401, 25411, 25421, 25431, 25441, 25551};
const u16 lbl_80391E50[12] = {25400, 25410, 25420, 25430, 25440, 25550, 25400, 25410, 25420, 25430, 25440, 25550};

// fabricated
static inline void StartAnm(RPSysLytAnmObj* pAnm) {
    Unk8030A6E8Anm* p = reinterpret_cast<Unk8030A6E8Anm*>(pAnm);
    p->frame = p->startFrame;
    p->flags = 0;
    p->enabled = 1;
}

// fabricated
//! Helpers that start one of the screen's animations on a pane
static inline void BindExOnce(Unk803CA120* pObj, int anm, int pane) {
    ((Unk8030A6E8Anm*)pObj->mppAnmObjs[anm])->playMode = 1;
    ((Unk8030A6E8Anm*)pObj->mppAnmObjs[anm])->frame = 0.0f;
    ((Unk8030A6E8Anm*)pObj->mppAnmObjs[anm])->enabled = 0;
    RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[anm], pObj->mppPanes[pane],
                                  true);
}
static inline void BindExForce(Unk803CA120* pObj, int anm, int pane,
                               s16 frame) {
    ((Unk8030A6E8Anm*)pObj->mppAnmObjs[anm])->playMode = 2;
    StartAnm(pObj->mppAnmObjs[anm]);
    ((Unk8030A6E8Anm*)pObj->mppAnmObjs[anm])->frame = frame;
    RPSysLayout::forceBindAnmObjToPane(pObj->mppAnmObjs[anm],
                                       pObj->mppPanes[pane], true);
}
static inline void BindExPlay(Unk803CA120* pObj, int anm, int pane) {
    ((Unk8030A6E8Anm*)pObj->mppAnmObjs[anm])->playMode = 0;
    ((Unk8030A6E8Anm*)pObj->mppAnmObjs[anm])->updateRate = 1.0f;
    StartAnm(pObj->mppAnmObjs[anm]);
    RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[anm], pObj->mppPanes[pane],
                                  true);
}

// fabricated
static inline s32 GetAnmLength(RPSysLytAnmObj* pAnm) {
    Unk8030A6E8Anm* p = reinterpret_cast<Unk8030A6E8Anm*>(pAnm);
    return p->endFrame - p->startFrame;
}

//! Hides the panes and ends the animation of the screen
static inline void ResetBoxExScreen(Unk803CA120* pObj) {
    pObj->mUnk25 = 0;
    pObj->mUnk24 = 0;
    pObj->mUnk28 = -1.0f;
    for (u8 i = 0; i < 7; i++) {
        pObj->mppPanes[i]->SetVisible(false);
    }
}

/**
 * @brief Advances the screen's timer and calculates its layout
 */
void Unk803CA120::unk20() {
    if (mUnk28 > 0.0f) {
        mUnk28 = mUnk28 - 1.0f;
        if (mUnk20 == 1) {
            f32 div = 20.0f;
            f32 scale = 255.0f;
            for (u8 i = 0; i < 8; i++) {
                mppPanes[i]->SetAlpha((u8)((scale * mUnk28) / div));
            }
        }
    }

    if (0.0f == mUnk28) {
        if (mUnk20 == 0) {
            if (mUnk25 != 0) {
                ResetBoxExScreen(this);
            } else {
                mUnk25 = 1;
                fn_8030AADC(this, mUnk1C, 0, -1, 0);
            }
        }
        if (mUnk20 == 1) {
            ResetBoxExScreen(this);
        }
    }

    mpLayout->calc();
}

/**
 * @brief Empty function
 */
void Unk803CA120::unk24() {}

/**
 * @brief Starts one of the screen's twelve judgement animations
 *
 * @param pObj Screen
 * @param anm Animation id
 */
extern "C" void fn_8030AADC(Unk803CA120* pObj, int anm, int a2, int a3,
                            int a4) {
    pObj->mUnk1C = anm;
    pObj->mUnk20 = 0;
    if (a2 != 0) {
        pObj->mUnk24 = 1;
        fn_8030A6E8(pObj, 1);
        int flag = 0;
        switch (anm) {
        case 0:
            pObj->mUnk18 = 0;
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[3]);
            BindExOnce(pObj, 3, 2);
            break;
        case 1:
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[3]);
            BindExForce(pObj, 3, 2, 0);
            pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[3]);
            break;
        case 2:
            pObj->mUnk18 = 0;
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[4]);
            BindExOnce(pObj, 4, 2);
            break;
        case 3:
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[4]);
            BindExForce(pObj, 4, 2, 0);
            pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[4]);
            break;
        case 4:
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[5]);
            BindExForce(pObj, 5, 2, 0);
            pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[5]);
            break;
        case 5:
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[6]);
            BindExPlay(pObj, 6, 2);
            pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[6]);
            break;
        case 6:
            pObj->mUnk18 = 0;
            flag = 1;
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[3]);
            BindExOnce(pObj, 3, 3);
            break;
        case 7:
            flag = 1;
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[3]);
            BindExForce(pObj, 3, 3, 0);
            pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[3]);
            break;
        case 8:
            pObj->mUnk18 = 0;
            flag = 1;
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[4]);
            BindExOnce(pObj, 4, 3);
            break;
        case 9:
            flag = 1;
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[4]);
            BindExForce(pObj, 4, 3, 0);
            pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[4]);
            break;
        case 10:
            flag = 1;
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[5]);
            BindExForce(pObj, 5, 3, 0);
            pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[5]);
            break;
        case 11:
            flag = 1;
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[6]);
            BindExPlay(pObj, 6, 3);
            pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[6]);
            break;
        }
        if (flag != 0) {
            pObj->mppPanes[2]->SetVisible(false);
            pObj->mppPanes[3]->SetVisible(true);
        } else {
            pObj->mppPanes[2]->SetVisible(true);
            pObj->mppPanes[3]->SetVisible(false);
        }
        if (a4 == 2) {
            u16 half = (u32)EGG::Screen::GetSizeXMax() >> 1;
            nw4r::math::VEC3 pos = pObj->mppPanes[1]->GetTranslate();
            nw4r::math::VEC3 newPos(
                123.0f + 0.9f * -static_cast<f32>(half), pos.y, 0.0f);
            pObj->mppPanes[1]->SetTranslate(newPos);
        } else {
            nw4r::math::VEC3 pos = pObj->mppPanes[1]->GetTranslate();
            pObj->mppPanes[1]->SetTranslate(nw4r::math::VEC3(0.0f, pos.y, 0.0f));
        }
        pObj->mppTextBoxes[0]->setMessage(
            lbl_804BF990->mp0C, lbl_80391E38[anm], 0, 0);
        pObj->mppTextBoxes[1]->setMessage(
            lbl_804BF990->mp0C, lbl_80391E50[anm], 0, 0);
        if (a3 >= 0) {
            s32 num = (u16)GetAnmLength(pObj->mppAnmObjs[1]);
            if (a3 > num) {
                pObj->mUnk28 = (f32)(a3 - num);
                pObj->mUnk25 = 0;
            } else {
                pObj->mUnk25 = 0;
                pObj->mUnk28 = 0.0f;
            }
        }
    } else {
        if (a3 >= 0) {
            pObj->mUnk25 = 0;
            pObj->mUnk28 = (f32)a3;
        } else {
            int slot;
            switch (anm) {
            case 0:
            case 1:
            case 6:
            case 7:
                slot = 3;
                break;
            case 2:
            case 3:
            case 8:
            case 9:
                slot = 4;
                break;
            case 4:
            case 10:
                slot = 5;
                break;
            case 5:
            case 11:
                slot = 6;
                break;
            }
            s16 frame = (s16)((Unk8030A6E8Anm*)pObj->mppAnmObjs[slot])->frame;
            fn_8030A6E8(pObj, 0);
            pObj->mUnk28 = (f32)pObj->mUnk18;
            switch (anm) {
            case 0:
                pObj->mUnk18 = 0;
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[3]);
                BindExOnce(pObj, 3, 2);
                break;
            case 1:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[3]);
                BindExForce(pObj, 3, 2, frame);
                pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[3]);
                break;
            case 2:
                pObj->mUnk18 = 0;
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[4]);
                BindExOnce(pObj, 4, 2);
                break;
            case 3:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[4]);
                BindExForce(pObj, 4, 2, frame);
                pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[4]);
                break;
            case 4:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[5]);
                BindExForce(pObj, 5, 2, frame);
                pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[5]);
                break;
            case 5:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[6]);
                BindExPlay(pObj, 6, 2);
                pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[6]);
                break;
            case 6:
                pObj->mUnk18 = 0;
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[3]);
                BindExOnce(pObj, 3, 3);
                break;
            case 7:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[3]);
                BindExForce(pObj, 3, 3, frame);
                pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[3]);
                break;
            case 8:
                pObj->mUnk18 = 0;
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[4]);
                BindExOnce(pObj, 4, 3);
                break;
            case 9:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[4]);
                BindExForce(pObj, 4, 3, frame);
                pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[4]);
                break;
            case 10:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[5]);
                BindExForce(pObj, 5, 3, frame);
                pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[5]);
                break;
            case 11:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[6]);
                BindExPlay(pObj, 6, 3);
                pObj->mUnk18 = GetAnmLength(pObj->mppAnmObjs[6]);
                break;
            }
            pObj->mUnk25 = 1;
        }
    }
}

/**
 * @brief Starts the screen's countdown unless it is already running
 *
 * @param pObj Screen
 */
extern "C" void fn_8030AA6C(Unk803CA120* pObj, int) {
    if (pObj->mUnk25 == 0) {
        pObj->mUnk28 = 20.0f;
        pObj->mUnk20 = 1;
        for (u8 i = 0; i < 8; i++) {
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[i]);
        }
    }
}

/**
 * @brief Restarts and rebinds two animations of the layout
 *
 * @param pObj Object to update
 * @param arg Which pair of animations to bind
 */
extern "C" void fn_8030A6E8(Unk803CA120* pObj, int arg) {
    if (arg != 0) {
        for (int i = 0; i < 8; i++) {
            pObj->mppPanes[i]->SetAlpha(0xFF);
        }
        for (int i = 0; i < 7; i++) {
            pObj->mppPanes[i]->SetVisible(true);
        }

        pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[0]);
        ((Unk8030A6E8Anm*)pObj->mppAnmObjs[0])->playMode = 0;
        ((Unk8030A6E8Anm*)pObj->mppAnmObjs[0])->updateRate = 1.0f;
        {
            Unk8030A6E8Anm* pAnm0 =
                (Unk8030A6E8Anm*)pObj->mppAnmObjs[0];
            pAnm0->frame = (f32)pAnm0->startFrame;
            pAnm0->flags = 0;
            pAnm0->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[0],
                                      pObj->mppPanes[0], true);
        RPSysLytAnmObj** pAnmObjs = pObj->mppAnmObjs;
        pObj->mUnk18 = ((Unk8030A6E8Anm*)pAnmObjs[0])->endFrame - ((Unk8030A6E8Anm*)pAnmObjs[0])->startFrame;

        pObj->mpLayout->unbindAnmObj(pAnmObjs[2]);
        ((Unk8030A6E8Anm*)pObj->mppAnmObjs[2])->playMode = 0;
        ((Unk8030A6E8Anm*)pObj->mppAnmObjs[2])->updateRate = 1.0f;
        {
            Unk8030A6E8Anm* pAnm2 =
                (Unk8030A6E8Anm*)pObj->mppAnmObjs[2];
            pAnm2->frame = (f32)pAnm2->startFrame;
            pAnm2->flags = 0;
            pAnm2->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[2],
                                      pObj->mppPanes[1], true);
        pObj->mUnk18 = ((Unk8030A6E8Anm*)pObj->mppAnmObjs[2])->endFrame -
                      ((Unk8030A6E8Anm*)pObj->mppAnmObjs[2])->startFrame;
    } else {
        pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[1]);
        ((Unk8030A6E8Anm*)pObj->mppAnmObjs[1])->playMode = 0;
        ((Unk8030A6E8Anm*)pObj->mppAnmObjs[1])->updateRate = 1.0f;
        {
            Unk8030A6E8Anm* pAnm1 =
                (Unk8030A6E8Anm*)pObj->mppAnmObjs[1];
            pAnm1->frame = (f32)pAnm1->startFrame;
            pAnm1->flags = 0;
            pAnm1->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[1],
                                      pObj->mppPanes[0], true);
        RPSysLytAnmObj** pAnmObjs = pObj->mppAnmObjs;
        pObj->mUnk18 = ((Unk8030A6E8Anm*)pAnmObjs[1])->endFrame - ((Unk8030A6E8Anm*)pAnmObjs[1])->startFrame;

        pObj->mpLayout->unbindAnmObj(pAnmObjs[7]);
        ((Unk8030A6E8Anm*)pObj->mppAnmObjs[7])->playMode = 0;
        ((Unk8030A6E8Anm*)pObj->mppAnmObjs[7])->updateRate = 1.0f;
        {
            Unk8030A6E8Anm* pAnm7 =
                (Unk8030A6E8Anm*)pObj->mppAnmObjs[7];
            pAnm7->frame = (f32)pAnm7->startFrame;
            pAnm7->flags = 0;
            pAnm7->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[7],
                                      pObj->mppPanes[1], true);
        pObj->mUnk18 = ((Unk8030A6E8Anm*)pObj->mppAnmObjs[7])->endFrame -
                      ((Unk8030A6E8Anm*)pObj->mppAnmObjs[7])->startFrame;
    }
}
