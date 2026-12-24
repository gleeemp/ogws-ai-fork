#include <Pack/RPSports/RPBsbScene/RPBsb_80275104.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_80254AD0(RPUtlVec3* pOut, Unk8026F128Inner* pIn);
extern "C" void fn_801BF1CC(RPUtlVec3* pOut,
                            const RPUtlVec3* pA,
                            const RPUtlVec3* pB);
extern "C" f32 fn_8020634C(f32 value);
extern "C" void fn_8027B970(Unk8027B9C0Obj* pObj);
extern "C" void fn_8027B998(Unk8027B9C0Obj* pObj);
extern "C" void fn_8027BB94(Unk8027B9C0Obj* pObj, s32 text);

Unk803C66A8::Unk803C66A8(Unk8026F128* pMotion, const RPUtlVec3& rPos,
                         f32 scale)
    : mpUnk14(NULL),
      mUnk18(0),
      mUnk1C(0.0f),
      mUnk20(scale),
      mUnk24(0),
      mpUnk28(pMotion),
      mUnk2C(rPos) {}

Unk803C66A8::~Unk803C66A8() {}

void Unk803C66A8::create() {}

void Unk803C66A8::init() {}

void Unk803C66A8::reset() {
    mUnk18 = 0;
    mUnk1C = 0.0f;
    mUnk24 = 0;
}

extern "C" void fn_802752AC(Unk803C66A8* pObj) {
    pObj->reset();
    if (fn_801BFD0C(pObj) == 0) {
        fn_8027B998(pObj->mpUnk14);
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

extern "C" void fn_8027529C(Unk803C66A8* pObj, s32 value) {
    pObj->mUnk24 = value;
    pObj->mUnk18 = 1;
}

extern "C" void fn_8027524C(Unk803C66A8* pObj) {
    if (fn_801BFD0C(pObj) != 0) {
        if (pObj->mUnk18 != 2) {
            fn_8027B970(pObj->mpUnk14);
        }
        pObj->mUnk18 = 2;
    }
}

int Unk803C66A8::calc() {
    static f32 sFadeSpeed = 0.1f;

    RPUtlVec3 pos;
    fn_80254AD0(&pos, mpUnk28->mpUnk08);

    switch (mUnk18) {
    case 0: {
        pos.y = 0.0f;
        RPUtlVec3 vec;
        RPUtlVec3 dir;
        fn_801BF1CC(&dir, &pos, &mUnk2C);
        vec.x = dir.x;
        vec.y = dir.y;
        vec.z = dir.z;

        mUnk24 = mUnk20 * PSVECMag(vec);
        mUnk24 = fn_8020634C(mUnk24);

        mUnk1C += sFadeSpeed;
        if (mUnk1C > 1.0f) {
            mUnk1C = 1.0f;
        }
        break;
    }
    case 2:
        mUnk1C -= sFadeSpeed;
        if (mUnk1C < 0.0f) {
            mUnk1C = 0.0f;
            fn_801BFD20(this);
        }
        break;
    }

    fn_8027BB94(mpUnk14, mUnk24);
    return 0;
}

int Unk803C66A8::draw() {
    return 0;
}

void Unk803C66A8::VF_0x24() {
    fn_801BFD20(this);
}
