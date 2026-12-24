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
    //! Virtual function table
    void* mpVTable; // at 0x0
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

// This object's table of virtual functions
extern "C" char lbl_803C1B88[];

extern "C" {
int fn_801CCB70(Unk801CCB70Table* pTable, int index);
int fn_801CCB94(Unk801CCB70Table* pTable, int index);
void fn_801CCBA0(Unk801CCB70Table* pTable, int index, u32 value);
void fn_801CCBB8(Unk801CCB70Table* pTable);
void fn_801BD9F4(f32* pOut, const f32* m, f32* v);
}extern "C" Unk801CB500Obj* fn_801CBB00(Unk801CB500Obj* pObj) {
    pObj->mpVTable = lbl_803C1B88;
    fn_801CCBB8(&pObj->mFrames34);
    fn_801CCBB8(&pObj->mFrames74);
    pObj->mAnmObjs[0] = NULL;
    pObj->mAnmObjs[1] = NULL;
    pObj->mAnmObjs[2] = NULL;
    pObj->mAnmObjs[3] = NULL;
    pObj->mAnmObjs[4] = NULL;
    pObj->mAnmObjs[5] = NULL;
    pObj->mAnmObjs[6] = NULL;
    pObj->mAnmObjs[7] = NULL;
    pObj->mpUnk4 = NULL;
    pObj->mpPane = NULL;
    pObj->mAnmIndex = -1;
    pObj->mUnkB6 = 0;
    pObj->mUnkB4 = 1;
    pObj->mUnkB5 = 1;
    pObj->mDefaultAnmIndex = 2;
    pObj->mUnkB8 = 0;

    return pObj;
}

extern "C" void fn_801CBAFC() {}

extern "C" void fn_801CBAF8() {}

extern "C" void fn_801CBAF4() {}

extern "C" void fn_801CBAF0() {}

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

extern "C" bool fn_801CB58C(void* self, s32 index, RPSysLayout* pLayout) {
    Unk801CB500Obj* p = (Unk801CB500Obj*)self;
    if (p->mAnmIndex == index) {
        return false;
    }
    for (int i = 0; i < 8; i++) {
        if (p->mAnmObjs[i] != NULL) {
            ((AnmObjFields*)p->mAnmObjs[i])->frame = 0.0f;
            ((AnmObjFields*)p->mAnmObjs[i])->unk6 = 0;
        }
    }
    s32 old = p->mAnmIndex;
    p->mAnmIndex = index;
    if (index == 2 || index == 6) {
        pLayout->unbindAnmObj(p->mAnmObjs[index]);
        ((AnmObjFields*)p->mAnmObjs[index])->unk4 = 1;
        ((AnmObjFields*)p->mAnmObjs[index])->frame = -1.0f;
        p->mAnmObjs[index]->play(
            (s16)(int)(p->mAnmObjs[index]->getFrameMax() - 1.0f));
        if (p->mUnkB6 == 1) {
            s32 frame;
            if (old == 1) {
                frame = (s32)((AnmObjFields*)p->mAnmObjs[1])->frame;
            } else if (old == 5) {
                frame = (s32)((AnmObjFields*)p->mAnmObjs[5])->frame;
            }
            ((AnmObjFields*)p->mAnmObjs[index])->frame = (f32)frame;
        } else if (fn_801CCB94((Unk801CCB70Table*)((u8*)self + 0x74), index)) {
            ((AnmObjFields*)p->mAnmObjs[index])->frame =
                (f32)fn_801CCB70((Unk801CCB70Table*)((u8*)self + 0x74), index);
        }
        if (p->mUnkB5) {
            RPSysLayout::forceBindAnmObjToPane(p->mAnmObjs[index], p->mpPane,
                                               true);
        } else {
            RPSysLayout::bindAnmObjToPane(p->mAnmObjs[index], p->mpPane, true);
        }
        return true;
    }
    pLayout->unbindAnmObj(p->mAnmObjs[index]);
    if (fn_801CCB94((Unk801CCB70Table*)((u8*)self + 0x34), index)) {
        ((AnmObjFields*)p->mAnmObjs[index])->unkC =
            (u16)fn_801CCB70((Unk801CCB70Table*)((u8*)self + 0x34), index);
        ((AnmObjFields*)p->mAnmObjs[index])->unk4 = 2;
    } else {
        ((AnmObjFields*)p->mAnmObjs[index])->unk4 = 0;
    }
    ((AnmObjFields*)p->mAnmObjs[index])->frame =
        (f32)((AnmObjFields*)p->mAnmObjs[index])->unk8;
    ((AnmObjFields*)p->mAnmObjs[index])->unk5 = 0;
    ((AnmObjFields*)p->mAnmObjs[index])->unk6 = 1;
    if (p->mUnkB6 == 1) {
        s32 frame;
        if (old == 2 && index == 1) {
            frame = (s32)((AnmObjFields*)p->mAnmObjs[2])->frame;
        } else if (old == 6 && index == 5) {
            frame = (s32)((AnmObjFields*)p->mAnmObjs[6])->frame;
        }
        ((AnmObjFields*)p->mAnmObjs[index])->frame = (f32)frame;
    } else if (fn_801CCB94((Unk801CCB70Table*)((u8*)self + 0x74), index)) {
        ((AnmObjFields*)p->mAnmObjs[index])->frame =
            (f32)fn_801CCB70((Unk801CCB70Table*)((u8*)self + 0x74), index);
    } else {
        ((AnmObjFields*)p->mAnmObjs[index])->frame = 0.0f;
    }
    if (p->mUnkB5) {
        RPSysLayout::forceBindAnmObjToPane(p->mAnmObjs[index], p->mpPane, true);
    } else {
        RPSysLayout::bindAnmObjToPane(p->mAnmObjs[index], p->mpPane, true);
    }
    if (p->mUnkB4 == 1) {
        RPSysLayout::becomeYoungestChild(p->mpPane);
    }
    return true;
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

extern "C" void fn_801CB500() {}
