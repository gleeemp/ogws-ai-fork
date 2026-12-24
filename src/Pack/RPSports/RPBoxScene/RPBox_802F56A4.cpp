#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>

#include <Pack/types_pack.h>

#include <egg/gfxe/eggScreen.h>

#include <Pack/RPGraphics/RPGrpCaptureTexture.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>

#include <Pack/RPGraphics/RPGrpTexture.h>

#include <nw4r/math.h>

#include <Pack/RPUtility/RPUtlRandom.h>

#include <Pack/RPGraphics/RPGrpRenderer.h>

#include <egg/gfxe/eggDrawGX.h>

#include <egg/gfxe/eggStateGX.h>

#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>

#include <Pack/RPKernel/RPSysKokeshiIcon.h>

#include <Pack/RPKernel/RPSysKokeshiLocation.h>

#include <Pack/RPKernel/RPSysMiddleDB.h>

#include <Pack/RPKernel/RPSysMiddleDBGenInfo.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <Pack/RPSports/RPBoxScene/RPBoxAvatar.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>

#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>

#include <Pack/RPGraphics/RPGrpDrawPathManager.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

// Extern Data
extern u8 lbl_803C9860[];

struct Unk80390D00 {
    f32 unk0;  // at 0x0
    u16 unk4;  // at 0x4
    u16 unk6;  // at 0x6
    u16 unk8;  // at 0x8
    u16 unkA;  // at 0xA
};

extern const Unk80390D00 lbl_80390D00[];
extern f32 lbl_804BDC30;

//! @brief Restarts an object with the given end value and frame numbers
static inline void Play(Unk802F57A0Obj* pObj, f32 end, u16 a, u16 b, u16 c) {
    pObj->mUnk0C = 2;
    pObj->mUnk10 = 0;
    pObj->mUnk04 = pObj->mUnk00;
    pObj->mUnk08 = end;
    pObj->mUnk12 = a;
    pObj->mUnk14 = b;
    pObj->mUnk16 = c;
}

/**
 * @brief Fills an object from the entry of the table at the given index
 */
extern "C" void fn_802F57CC(Unk802F57A0Obj* pObj, s32 index) {
    Play(pObj, lbl_80390D00[index].unk0, lbl_80390D00[index].unk4,
         lbl_80390D00[index].unk6, lbl_80390D00[index].unk8);
}

extern "C" void fn_802F57A0(Unk802F57A0Obj* pObj, f32 f1, u16 a, u16 b, u16 c) {
    f32 value = pObj->mUnk00;
    pObj->mUnk0C = 2;
    pObj->mUnk10 = 0;
    pObj->mUnk04 = value;
    pObj->mUnk08 = f1;
    pObj->mUnk12 = a;
    pObj->mUnk14 = b;
    pObj->mUnk16 = c;
}

extern "C" void* fn_802F5760(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_802F574C(Unk802F573CObj* pObj, s32 value) {
    pObj->mUnk0 = value;
    pObj->mpVtbl = lbl_803C9860;
}
extern "C" void fn_802F5748() {}

extern "C" void fn_802F573C(Unk802F573CObj* pObj) {
    pObj->mUnk4 = 0.0f;
}

/**
 * @brief Advances the value of a small object and clamps it by its state
 */
extern "C" void fn_802F56A4(Unk802F573CObj* pObj, f32 delta) {
    pObj->mUnk4 += delta * lbl_804BDC30;

    switch (pObj->mUnk0) {
    case 0:
        if (pObj->mUnk4 > 1.0f) {
            pObj->mUnk4 = 1.0f;
        } else if (pObj->mUnk4 < 0.0f) {
            pObj->mUnk4 = 0.0f;
        }
        return;
    case 1:
        while (pObj->mUnk4 > 1.0f) {
            pObj->mUnk4 -= 1.0f;
        }
        while (pObj->mUnk4 < 0.0f) {
            pObj->mUnk4 += 1.0f;
        }
        return;
    }
}
extern f32 lbl_804BDC30;
