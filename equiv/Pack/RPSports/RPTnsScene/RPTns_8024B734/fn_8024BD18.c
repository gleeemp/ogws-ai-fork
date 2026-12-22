#include <Pack/types_pack.h>

struct Obj {
    u8 pad_00[0x4];
    void* mpActor;
    f32 mValues[0x100];
    f32* mpCursor;
    f32 mUnk40C[0x1000];
    f32* mpUnk440C;
    s32 mUnk4410;
    s32 mUnk4414;
    f32 mUnk4418;
    f32 mUnk441C;
    f32 mUnk4420;
    f32 mUnk4424;
    f32 mUnk4428;
    f32 mUnk442C;
    f32 mUnk4430;
    f32 mUnk4434;
    f32 mUnk4438;
    s32 mUnk443C;
    f32 mUnk4440[6];
    f32 mUnk4458;
    f32 mUnk445C;
    s32 mUnk4460;
    s32 mUnk4464;
    s32 mUnk4468;
    s32 mUnk446C;
    s32 mUnk4470;
};

extern "C" void fn_8021A3A4(void* pActor);
extern const f32 lbl_804C31D0;
extern const f32 lbl_804C31F4;


extern "C" void fn_8024BD18(Obj* pObj) {
    f32* pEnd;
    f32* p;


    pEnd = pObj->mpCursor;
    pEnd -= 10;

    if (pEnd < pObj->mValues) {
        pEnd += 0x100;
    }

    p = pEnd - 30;

    if (p < pObj->mValues) {
        p += 0x100;
    }

    pObj->mpUnk440C = pObj->mUnk40C;
    pObj->mUnk441C = lbl_804C31D0;
    pObj->mUnk4420 = lbl_804C31D0;
    pObj->mUnk4458 = lbl_804C31D0;
    pObj->mUnk445C = lbl_804C31D0;
    pObj->mUnk4460 = 1;
    pObj->mUnk4464 = 1;
    pObj->mUnk4424 = lbl_804C31D0;
    pObj->mUnk4428 = lbl_804C31D0;
    pObj->mUnk442C = lbl_804C31D0;
    pObj->mUnk4430 = lbl_804C31D0;
    pObj->mUnk4434 = lbl_804C31D0;
    pObj->mUnk443C = 2;
    pObj->mUnk4470 = 0;


    while (pEnd - p > 0) {
        pObj->mUnk4418 += *p++;

        if (p == pObj->mValues + 0x100) {
            p = pObj->mValues;
        }
    }

    pObj->mUnk4418 /= lbl_804C31F4;
    pObj->mUnk446C = pObj->mUnk4468;

    fn_8021A3A4(pObj->mpActor);
}
