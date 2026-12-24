#include <Pack/RPSports/RPBoxScene/RPBox_80306A8C.h>

#include <Pack/RPUtility/RPUtlFrameStep.h>

Unk803C9D38::Unk803C9D38() {}

extern "C" void fn_80306BFC(Unk803C9D38* pObj) {
    pObj->clear();
}

extern "C" void fn_80306BD4(Unk803C9D38* pObj) {
    pObj->clear();
}

extern "C" void fn_80306B64(Unk803C9D38* pObj) {
    pObj->mTimer -= GetFrameStep();

    if (pObj->mTimer < 0.0f) {
        pObj->mTimer = 0.0f;
    }

    if (pObj->mTimer > 0.0f) {
        pObj->mRate = pObj->mTimer / pObj->mLength;
    } else {
        pObj->mRate = 0.0f;
        pObj->mCount = 0;
    }
}

extern "C" void fn_80306B30(Unk803C9D38* pObj, s32 arg) {
    if (arg != pObj->mUnk14) {
        return;
    }

    pObj->clear();
}

extern "C" void fn_80306A8C(Unk803C9D38* pObj, u32 arg) {
    pObj->mUnk14 = arg;
    pObj->mTotal = pObj->mTotal + 1;
    pObj->mCount = pObj->mCount + 1;

    if (pObj->mCount > 6) {
        pObj->mCount = 6;
    }

    const u16 lengths[] = {40, 20, 8, 8, 4, 2};

    u16 value = lengths[pObj->mCount - 1];
    pObj->mLength = value;
    pObj->mTimer = value;
}
