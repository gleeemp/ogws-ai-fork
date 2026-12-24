#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

#include <nw4r/lyt.h>
#include <Pack/RPUtility/RPUtl_801CBB98.h>

/**
 * @brief One pane's set of layout animations
 * @details TODO(fork): placeholder name; the class is not named in
 * symbols.txt. It is built by fn_801CBB00 (0xBC bytes) and shared by the menu
 * units, which set the animation slot at 0x30 to 2 or 6 and then bind the
 * chosen animation (fn_801E51B4, RPSports_801CDD90).
 */
class Unk801CB500Obj {
public:
    Unk801CB500Obj();

    //! Virtual functions: all five are empty in retail, and its table sits at
    //! 0x803C1B88. TODO(fork): placeholder names, the class is not in symbols.txt
    virtual void vfn_08(); // at 0x8
    virtual void vfn_0C(); // at 0xC
    virtual void vfn_10(); // at 0x10
    virtual void vfn_14(); // at 0x14
    virtual void vfn_18(); // at 0x18

public:
    //! Pane tested for a cursor position
    nw4r::lyt::Pane* mpUnk4; // at 0x4
    //! Pane the animations are bound to
    nw4r::lyt::Pane* mpPane; // at 0x8
    //! Current animation, or -1 when none plays
    s32 mAnmIndex; // at 0xC
    //! Layout animations
    RPSysLytAnmObj* mAnmObjs[8]; // at 0x10
    //! Animation the object starts with
    s32 mDefaultAnmIndex; // at 0x30
    //! Frames of the current player's animations
    Unk801CCB70Table mFrames34; // at 0x34
    //! Frames of the other player's animations
    Unk801CCB70Table mFrames74; // at 0x74
    //! Whether the pane takes its place in the child order when bound
    u8 mUnkB4; // at 0xB4
    //! Whether the animations are force-bound to the pane
    u8 mUnkB5; // at 0xB5
    //! Whether the frames of the previous animation are kept
    u8 mUnkB6; // at 0xB6
    u8 mUnkB7; // at 0xB7
    //! Frame the object starts with
    s32 mUnkB8; // at 0xB8
};

/**
 * @brief Fields of a layout animation object read by this unit
 * @details TODO(fork): view of RPSysLytAnmObj, whose frame controller is
 * private; 0x4..0x18 is its RPSysFrameCtrl.
 */
struct AnmObjFields {
    u8 pad00[0x4];  // at 0x0
    u8 unk4;        // at 0x4
    u8 unk5;        // at 0x5
    u16 unk6;       // at 0x6
    s16 unk8;       // at 0x8
    s16 unkA;       // at 0xA
    u16 unkC;       // at 0xC
    u8 pad0E[0x6];  // at 0xE
    f32 frame;      // at 0x14
};

extern "C" {
int fn_801CCB70(Unk801CCB70Table* pTable, int index);
int fn_801CCB94(Unk801CCB70Table* pTable, int index);
void fn_801CCBA0(Unk801CCB70Table* pTable, int index, u32 value);
void fn_801CCBB8(Unk801CCB70Table* pTable);
void fn_801BD9F4(f32* pOut, const f32* m, f32* v);
}Unk801CB500Obj::Unk801CB500Obj() {
    fn_801CCBB8(&mFrames34);
    fn_801CCBB8(&mFrames74);
    mAnmObjs[0] = NULL;
    mAnmObjs[1] = NULL;
    mAnmObjs[2] = NULL;
    mAnmObjs[3] = NULL;
    mAnmObjs[4] = NULL;
    mAnmObjs[5] = NULL;
    mAnmObjs[6] = NULL;
    mAnmObjs[7] = NULL;
    mpUnk4 = NULL;
    mpPane = NULL;
    mAnmIndex = -1;
    mUnkB6 = 0;
    mUnkB4 = 1;
    mUnkB5 = 1;
    mDefaultAnmIndex = 2;
    mUnkB8 = 0;
}

void Unk801CB500Obj::vfn_08() {}

void Unk801CB500Obj::vfn_0C() {}

void Unk801CB500Obj::vfn_10() {}

void Unk801CB500Obj::vfn_14() {}

extern "C" void fn_801CBA0C(Unk801CB500Obj* pObj, RPSysLayout* pLayout) {
    if (pObj->mAnmObjs[pObj->mDefaultAnmIndex] != NULL) {
        pObj->mAnmIndex = pObj->mDefaultAnmIndex;
        pLayout->unbindAnmObj(pObj->mAnmObjs[pObj->mDefaultAnmIndex]);
        ((AnmObjFields*)pObj->mAnmObjs[pObj->mDefaultAnmIndex])->frame =
            (f32)pObj->mUnkB8;
        ((AnmObjFields*)pObj->mAnmObjs[pObj->mDefaultAnmIndex])->unk6 = 0;
        if (pObj->mUnkB5) {
            RPSysLayout::forceBindAnmObjToPane(
                pObj->mAnmObjs[pObj->mDefaultAnmIndex], pObj->mpPane, true);
        } else {
            RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[pObj->mDefaultAnmIndex],
                                          pObj->mpPane, true);
        }
    }
}

extern "C" bool fn_801CB9A0(Unk801CB500Obj* pObj, EGG::Vector2f* pPoint,
                           RPSysLayout* pLayout) {
    if (pLayout == NULL) {
        return false;
    }
    nw4r::lyt::Pane* pPane = pObj->mpUnk4;
    if (pPane == NULL) {
        return false;
    }
    return pLayout->isInsideBounding(RPSysLayout::castToBounding(pPane),
                                     *pPoint);
}

extern "C" bool fn_801CB58C(Unk801CB500Obj* p, s32 anim, RPSysLayout* pLayout) {
    if (p->mAnmIndex != anim) {
        for (int i = 0; i < 8; i++) {
            if (p->mAnmObjs[i] != NULL) {
                p->mAnmObjs[i]->setFrame(0.0f);
                p->mAnmObjs[i]->stop();
            }
        }
        s32 previous = p->mAnmIndex;
        p->mAnmIndex = anim;
        if (anim == 2 || anim == 6) {
            pLayout->unbindAnmObj(p->mAnmObjs[anim]);
            p->mAnmObjs[anim]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
            RPSysLytAnmObj* pObj = p->mAnmObjs[anim];
            pObj->play(pObj->getFrameMax() - 1.0f);
            p->mAnmObjs[anim]->setRate(-1.0f);
            if (p->mUnkB6 == 1) {
                s32 frame = p->mAnmObjs[anim]->getFrameCtrl().getFrame();
                if (previous == 1) {
                    frame = p->mAnmObjs[1]->getFrameCtrl().getFrame();
                } else if (previous == 5) {
                    frame = p->mAnmObjs[5]->getFrameCtrl().getFrame();
                }
                p->mAnmObjs[anim]->setFrame(frame);
            } else if (fn_801CCB94(&p->mFrames74, anim)) {
                p->mAnmObjs[anim]->setFrame(
                    (f32)fn_801CCB70(&p->mFrames74, anim));
            }
            if (p->mUnkB5) {
                RPSysLayout::forceBindAnmObjToPane(p->mAnmObjs[anim], p->mpPane,
                                                   true);
            } else {
                RPSysLayout::bindAnmObjToPane(p->mAnmObjs[anim], p->mpPane,
                                              true);
            }
            return true;
        } else {
            pLayout->unbindAnmObj(p->mAnmObjs[anim]);
            if (fn_801CCB94(&p->mFrames34, anim)) {
                p->mAnmObjs[anim]->getFrameCtrl().setLoopFrame(
                    (s16)fn_801CCB70(&p->mFrames34, anim));
                p->mAnmObjs[anim]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);
            } else {
                p->mAnmObjs[anim]->setPlayMode(
                    RPSysFrameCtrl::EPlayMode_OneTime);
            }
            p->mAnmObjs[anim]->restart();
            if (p->mUnkB6 == 1) {
                s32 frame = 0;
                if (previous == 2 && anim == 1) {
                    frame = p->mAnmObjs[2]->getFrameCtrl().getFrame();
                } else if (previous == 6 && anim == 5) {
                    frame = p->mAnmObjs[6]->getFrameCtrl().getFrame();
                }
                p->mAnmObjs[anim]->setFrame(frame);
            } else if (fn_801CCB94(&p->mFrames74, anim)) {
                p->mAnmObjs[anim]->setFrame(
                    (f32)fn_801CCB70(&p->mFrames74, anim));
            } else {
                p->mAnmObjs[anim]->setFrame(0.0f);
            }
            if (p->mUnkB5) {
                RPSysLayout::forceBindAnmObjToPane(p->mAnmObjs[anim], p->mpPane,
                                                   true);
            } else {
                RPSysLayout::bindAnmObjToPane(p->mAnmObjs[anim], p->mpPane,
                                              true);
            }
            if (p->mUnkB4 == 1) {
                RPSysLayout::becomeYoungestChild(p->mpPane);
            }
            return true;
        }
    }
    return false;
}

extern "C" void fn_801CB57C(Unk801CB500Obj* pObj, int index,
                           RPSysLytAnmObj* pAnmObj) {
    pObj->mAnmObjs[index] = pAnmObj;
}

extern "C" void fn_801CB574(Unk801CB500Obj* pObj, nw4r::lyt::Pane* pPane) {
    pObj->mpPane = pPane;
}

extern "C" void fn_801CB56C(Unk801CB500Obj* pObj, nw4r::lyt::Pane* pPane) {
    pObj->mpUnk4 = pPane;
}

extern "C" nw4r::lyt::Pane* fn_801CB564(Unk801CB500Obj* pObj) {
    return pObj->mpPane;
}

extern "C" nw4r::lyt::Pane* fn_801CB55C(Unk801CB500Obj* pObj) {
    return pObj->mpUnk4;
}

extern "C" s32 fn_801CB52C(Unk801CB500Obj* pObj) {
    s32 index = pObj->mAnmIndex;
    if (index != -1) {
        AnmObjFields* pAnmObj = (AnmObjFields*)pObj->mAnmObjs[index];
        return pAnmObj->unkA - pAnmObj->unk8;
    }
    return 0;
}

extern "C" void fn_801CB524(Unk801CB500Obj* pObj, int index, u32 value) {
    fn_801CCBA0(&pObj->mFrames34, index, value);
}

extern "C" void fn_801CB51C(Unk801CB500Obj* pObj, int index, u32 value) {
    fn_801CCBA0(&pObj->mFrames74, index, value);
}

extern "C" void fn_801CB504(Unk801CB500Obj* pObj, u32 flag) {
    // TODO(fork): writes Pane::mFlag (at 0xB7) directly; SetVisible() masks
    // the value through a bool and drops the match to 43%.
    u8* pFlag = (u8*)pObj->mpPane;
    pFlag[0xB7] = (pFlag[0xB7] & 0xFE) | flag;
}

void Unk801CB500Obj::vfn_18() {}
