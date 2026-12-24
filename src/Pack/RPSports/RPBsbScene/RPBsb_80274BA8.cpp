#include <Pack/RPSports/RPBsbScene/RPBsb_80274BA8.h>

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_8027C7A0(Unk8027C2F0Obj* pObj, int num);
extern "C" void fn_8027C844(Unk8027C2F0Obj* pObj, int num);
extern "C" void fn_8027C8E8(Unk8027C2F0Obj* pObj, int num);
extern "C" void fn_8027C9F8(Unk8027C2F0Obj* pObj, int type, s32 value);
extern "C" void fn_8027CA88(Unk8027C2F0Obj* pObj, int type);
extern "C" s32 fn_8027CB6C(Unk8027C2F0Obj* pObj, int idx);
extern "C" void fn_8027CB74(Unk8027C2F0Obj* pObj, int idx);
extern "C" void fn_8027CB9C(Unk8027C2F0Obj* pObj);
extern "C" void fn_8027CBA8(Unk8027C2F0Obj* pObj);

//! Frames before a changed number is shown
f32 lbl_804BE388 = 60.0f;

RPBsbTimerGroup::RPBsbTimerGroup(RPBsbTimerGroupMgr* pMgr)
    : mUnk14(0),
      mUnk18(0),
      mUnk1C(0),
      mUnk20(0),
      mUnk24(0.0f),
      mpMgr(pMgr),
      mpUnk2C(NULL) {
    mpObjs[0] = NULL;
    mpObjs[1] = NULL;
    mpObjs[2] = NULL;
}

RPBsbTimerGroup::~RPBsbTimerGroup() {}

void RPBsbTimerGroup::create() {
    for (int i = 0; i < 3; i++) {
        mpObjs[i] = new RPBsbTimerState();
        mpObjs[i]->mLimit = lbl_804BE388;
        mpObjs[i]->mMode = i;
    }
}

void RPBsbTimerGroup::init() {}

void RPBsbTimerGroup::reset() {
    mUnk14 = 0;
    mUnk18 = 0;
    mUnk1C = 0;
    mUnk20 = 0;
    mUnk24 = 0.0f;

    for (int i = 0; i < 3; i++) {
        mpObjs[i]->reset();
        fn_801BFD48(mpObjs[i], 0x4000, 0);
    }
}

extern "C" void fn_80274EDC(RPBsbTimerGroup* pObj, Unk8027C2F0Obj* pLayout) {
    pObj->mpUnk2C = pLayout;
    pObj->mpObjs[0]->mpDispatch = pLayout;
    pObj->mpObjs[1]->mpDispatch = pLayout;
    pObj->mpObjs[2]->mpDispatch = pLayout;
}

extern "C" void fn_80274E98(RPBsbTimerGroup* pObj) {
    if (pObj->mUnk14 == 0) {
        fn_8027CBA8(pObj->mpUnk2C);
        pObj->mUnk14 = 1;
    }
}

extern "C" void fn_80274E54(RPBsbTimerGroup* pObj) {
    if (pObj->mUnk14 == 1) {
        fn_8027CB9C(pObj->mpUnk2C);
        pObj->mUnk14 = 0;
    }
}

int RPBsbTimerGroup::calc() {
    switch (mUnk18) {
    case 0:
        break;
    case 1:
        fn_8027CB74(mpUnk2C, mUnk1C);
        mUnk18++;
        break;
    case 2:
        if (fn_8027CB6C(mpUnk2C, mUnk1C) != 0) {
            fn_8027C9F8(mpUnk2C, mUnk1C, mUnk20);
            mUnk18 = 0;
        }
        break;
    }

    mpObjs[0]->setIndex(mpMgr->mUnk08);
    mpObjs[1]->setIndex(mpMgr->mUnk04);
    mpObjs[2]->setIndex(mpMgr->mUnk0C);

    mpObjs[0]->mLimit = lbl_804BE388;
    mpObjs[1]->mLimit = lbl_804BE388;
    mpObjs[2]->mLimit = lbl_804BE388;

    return 0;
}

extern "C" void fn_80274D04(RPBsbTimerGroup* pObj, u32 arg1, u32 arg2) {
    pObj->mUnk1C = arg1;
    pObj->mUnk18 = 1;
    pObj->mUnk20 = arg2;
}

extern "C" void fn_80274CF0(RPBsbTimerGroup* pObj) {
    fn_8027CA88(pObj->mpUnk2C, pObj->mpMgr->mUnk60);
}

int RPBsbTimerGroup::draw() {
    return 0;
}

void RPBsbTimerGroup::VF_0x24() {
    fn_801BFD20(this);
}

RPBsbTimerState::~RPBsbTimerState() {}

void RPBsbTimerState::reset() {
    mState = 0;
    mIndex = 0;
    mTimer = 0.0f;
}

int RPBsbTimerState::calc() {
    switch (mState) {
    case 0:
        mTimer = 0.0f;
        break;
    case 1:
        mTimer += 1.0f;
        if (mTimer > mLimit) {
            switch (mMode) {
            case 0:
                fn_8027C844(mpDispatch, mIndex);
                break;
            case 1:
                fn_8027C8E8(mpDispatch, mIndex);
                break;
            case 2:
                fn_8027C7A0(mpDispatch, mIndex);
                break;
            }
            mState = 0;
        }
        break;
    }
    return 0;
}
