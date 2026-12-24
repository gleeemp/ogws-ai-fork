#include <Pack/RPSports/RPBsbScene/RPBsb_80275710.h>

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_8027B9C0(Unk8027B9C0Obj* pObj, u32 id, int arg);
extern "C" void fn_8027BA5C(Unk8027B9C0Obj* pObj, u32 id, int arg);
extern "C" void fn_8027BAF8(Unk8027B9C0Obj* pObj, u32 id, int arg);
extern "C" void fn_8027BC08(Unk8027B9C0Obj* pObj);
extern "C" void fn_8027BC30(Unk8027B9C0Obj* pObj, s32 value, int flag);

// Extern Data
extern "C" u8* spInstance__17RPSysProjectLocal;

Unk803C66F8::Unk803C66F8()
    : mpUnk14(NULL),
      mUnk18(0),
      mUnk1C(0),
      mUnk20(0.0f),
      mUnk24(0),
      mUnk28(0),
      mUnk2C(0) {}

Unk803C66F8::~Unk803C66F8() {}

void Unk803C66F8::create() {}

void Unk803C66F8::init() {}

void Unk803C66F8::reset() {
    mUnk18 = 0;
    mUnk1C = 0;
    mUnk20 = 0.0f;
    mUnk24 = 0;
    mUnk28 = 0;
    mUnk2C = 0;
    fn_8027B9C0(mpUnk14, 0x5687, 0);
    fn_8027BA5C(mpUnk14, 0x5686, 0);
}

/**
 * @brief Shows a speed, in the unit the console language uses
 */
extern "C" void fn_80275810(Unk803C66F8* pObj, s32 index, f32 scale) {
    static f32 sSpeedScale = 1.6f;
    static s32 sDuration = 120;

    f32 speed = 3.6f * (6.0f * scale);
    speed = (0.5f + speed) * sSpeedScale;
    if (*(s32*)(spInstance__17RPSysProjectLocal + 8) == 1) {
        speed = 0.62137f * speed;
    }
    s32 value = (s32)speed;
    pObj->start(index, value, sDuration, 0.0f);

    u32 table[4][2] = {
        {0x567C, 0},
        {0x567C, 3},
        {0x567C, 1},
        {0x567C, 2},
    };
    fn_8027BAF8(pObj->mpUnk14, table[index][0], table[index][1]);
    fn_801BFD48(pObj, 0x4000, 0);
}

int Unk803C66F8::calc() {
    static f32 sFadeSpeed = 0.1f;

    switch (mUnk18) {
    case 0: {
        const float limit = 1.0f;
        float timer = mUnk20 + sFadeSpeed;
        mUnk20 = timer;
        if (timer > limit) {
            fn_8027BC30(mpUnk14, mUnk24, mUnk2C);
            mUnk18++;
            mUnk20 = 1.0f;
        }
        break;
    }
    case 1:
        if (mUnk1C >= 0) {
            if (--mUnk1C < 0) {
                fn_8027BC08(mpUnk14);
                mUnk18++;
            }
        }
        break;
    case 2: {
        const float limit = 0.0f;
        float timer = mUnk20 - sFadeSpeed;
        mUnk20 = timer;
        if (timer < limit) {
            mUnk20 = limit;
            mUnk18++;
            fn_801BFD20(this);
        }
        break;
    }
    }
    return 0;
}

int Unk803C66F8::draw() {
    return 0;
}

void Unk803C66F8::VF_0x24() {
    fn_801BFD20(this);
}
