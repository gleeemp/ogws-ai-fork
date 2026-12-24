#include <Pack/types_pack.h>

#include <math.h>

#include <string.h>

#include <revolution/MTX.h>

#include <Pack/RPUtility/RPUtlSplineEval.h>

// Forward declarations
struct UnkMgr;

//! Manager owning the frame cursor and the big animated object
struct UnkMgr {
    u8 pad0[0x30]; // at 0x0
    void* m30;     // at 0x30
    UnkBig* m34;   // at 0x34
};

extern "C" UnkBig* fn_801C71F4(UnkBig* p, int arg);

extern "C" void fn_801C72E8(UnkMgr* p, void* pArg) {
    p->m30 = pArg;
    UnkBig* pBig = (UnkBig*)::operator new(0x1B8);
    if (pBig != NULL) {
        pBig = fn_801C71F4(pBig, 0x100);
    }
    p->m34 = pBig;
    f32 gearScale = 1.0f;
    f32 wheelScale = 0.8f;
    pBig->m1A4 = wheelScale;
    pBig->m1A8 = wheelScale;
    UnkBig* pGear = p->m34;
    pGear->m1AC = gearScale;
    pGear->m1B0 = gearScale;
}

extern "C" void fn_801C72A0(u8* p) {
    memset(p + 0x10, 0, 0x20);
    memset(p + 0x4, 0, 0xC);
}
