#include <Pack/types_pack.h>

#include <math.h>
#include <string.h>

#include <revolution/MTX.h>
#include <Pack/RPUtility/RPUtlFrameArray.h>

//! Float/counter pair
struct UnkFloatState {
    f32 mValue; // at 0x0
    u16 mCount; // at 0x4
};

extern "C" void fn_801C74C4(UnkFrameEntry* p) {
    p->m0 = 0xFFFF;
    p->m5 = 0;
    p->m4 = 0;
    p->m3 = 0;
    p->m2 = 0;
    p->mA = 0;
    p->m8 = 0;
    p->m6 = 0;
    p->mC = 0;
}

extern "C" UnkArray* fn_801C7484(UnkArray* p, int mode) {
    if (p != NULL && mode > 0) {
        ::operator delete(p);
    }
    return p;
}

extern "C" void fn_801C7414(UnkArray* p, UnkFrameEntry** ppDst, UnkFrameEntry** ppSrc) {
    s32 i = p->mEntryCount - 1;
    do {
        (*ppDst)[i] = (*ppSrc)[i];
    } while (--i >= 0);
}

extern "C" void fn_801C7404(UnkVirtualHolder* p) {
    ((UnkOuterVirt*)p)->e4();
}

extern "C" void fn_801C73B4(UnkArray* p, UnkFrameEntry** ppEntries) {
    s32 i = p->mEntryCount - 1;

    do {
        UnkFrameEntry* pCur = &(*ppEntries)[i];
        pCur->m0 = 0xFFFF;
        pCur->m5 = 0;
        pCur->m4 = 0;
        pCur->m3 = 0;
        pCur->m2 = 0;
        pCur->mA = 0;
        pCur->m8 = 0;
        pCur->m6 = 0;
        pCur->mC = 0;
    } while (--i >= 0);
}

extern "C" void fn_801C73B0() {}

extern "C" void fn_801C739C(UnkFloatState* p) {
    p->mCount = 0;
    p->mValue = 0.0f;
}

extern "C" void fn_801C734C(UnkFloatState* p, f32* pTarget, f32 threshold,
                            f32 rateUp, f32 rateDown) {
    f32 delta = *pTarget - p->mValue;
    f32 c = 1.0f;

    if (fabs(delta) < threshold) {
        p->mCount++;
        p->mValue += delta * (rateUp * c);
    } else {
        p->mCount = 0;
        p->mValue += delta * (rateDown * c);
    }
}
