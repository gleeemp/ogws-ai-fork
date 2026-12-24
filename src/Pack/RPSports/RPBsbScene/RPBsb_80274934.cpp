#include <Pack/RPSports/RPBsbScene/RPBsb_80274934.h>

// Extern Functions
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 flags, s32 arg);
extern "C" void fn_8027BF34(Unk8027BE84Obj* pObj, int idx);
extern "C" void fn_8027BF9C(Unk8027BE84Obj* pObj, int idx);
extern "C" void fn_8027C000(Unk8027BE84Obj* pObj, int idx);
extern "C" void fn_8027C028(Unk8027BE84Obj* pObj);
extern "C" void fn_8027C034(Unk8027BE84Obj* pObj);

//! Request that shows the layout
s32 lbl_804BE380 = 10;

RPBsbState::RPBsbState() : mpUnk14(NULL), mMode(0), mFrame(0.0f), mRequest(0) {}

RPBsbState::~RPBsbState() {}

void RPBsbState::create() {}

void RPBsbState::init() {}

void RPBsbState::reset() {
    mMode = 0;
    mRequest = 0;
    mFrame = 0.0f;
}

/**
 * @brief Starts a request when the object is not in use
 */
extern "C" void fn_80274A74(RPBsbState* pObj, s32 request) {
    pObj->reset();

    if (fn_801BFD0C(pObj) == 0) {
        pObj->mRequest = request;
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

extern "C" void fn_80274A58(RPBsbState* pObj, s32 idx) {
    if (pObj->mRequest == lbl_804BE380) {
        fn_8027C000(pObj->mpUnk14, idx);
    }
}

extern "C" void fn_80274A24(RPBsbState* pObj, s32 arg, s32 idx) {
    if (pObj->mRequest == lbl_804BE380) {
        if (arg == 0) {
            fn_8027BF9C(pObj->mpUnk14, idx);
        } else {
            fn_8027BF34(pObj->mpUnk14, idx);
        }
    }
}

extern "C" void fn_80274A18(RPBsbState* pObj) {
    pObj->mMode = 2;
}

int RPBsbState::calc() {
    static f32 sFadeSpeed = 0.1f;

    switch (mMode) {
    case 0:
        if (mRequest == lbl_804BE380) {
            fn_8027C034(mpUnk14);
        }
        mMode++;
        break;
    case 2:
        if (mRequest == lbl_804BE380) {
            fn_8027C028(mpUnk14);
        }
        mFrame = 1.0f;
        mMode++;
        break;
    case 3:
        mFrame -= sFadeSpeed;
        if (mFrame < 0.0f) {
            mFrame = 0.0f;
            mMode++;
            fn_801BFD20(this);
        }
        break;
    }
    return 0;
}

int RPBsbState::draw() {
    return 0;
}

void RPBsbState::VF_0x24() {
    fn_801BFD20(this);
}
