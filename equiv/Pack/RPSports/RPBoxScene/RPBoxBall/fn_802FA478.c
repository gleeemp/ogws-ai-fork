// Behaviour-equivalent tier: the ball's per-frame effect and model update of the boxing
// unit RPBoxBall, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <nw4r/math/math_types.h>
#include <revolution/MTX.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpModel.h>

extern "C" void fn_802ED3F8(void* p, s32 id, f32 value, s32 arg);
extern "C" void fn_802ED628(void* p, s32 arg);
extern "C" void
SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
    void* pScnObj, s32 type, const void* pMtx);

extern u8* lbl_804BF958;
extern u8* lbl_804BF6B8;
extern u8 lbl_80390FE8[];
extern s32 lbl_80391228[];
extern const char* lbl_803C99D0[];
extern f32 lbl_804C54D8;
extern f32 lbl_804C54DC;
extern f32 lbl_804C550C;

// Source object of the ball's effect: its position at 0x68 and its vtable at 0xE4
struct EquivBallSrc {
    u8 pad00[0x68];          // at 0x0
    nw4r::math::VEC3 mPos;   // at 0x68
    u8 pad74[0xE4 - 0x74];   // at 0x74
    void** mpVtbl;           // at 0xE4
};

// Scene the ball reports into: a counter at 0x16 and a mode at 0x224
struct EquivBallScene {
    u8 pad00[0x16];          // at 0x0
    u16 mCount;              // at 0x16
    u8 pad18[0x224 - 0x18];  // at 0x18
    s32 mMode;               // at 0x224
};

// Ball entry, only the fields this body reaches
struct EquivBallEntry {
    u8 pad00[0x4];           // at 0x0
    s32 mIndex;              // at 0x4
    EquivBallScene* mpScene; // at 0x8
    u8 pad0C[0x4];           // at 0xC
    RPGrpModel* mpModelA;    // at 0x10
    RPGrpModel* mpModelB;    // at 0x14
    EquivBallSrc* mpSrc;     // at 0x18
    RPSysEffect* mpEffect;   // at 0x1C
    u8 pad20[0x4];           // at 0x20
    s32 mState;              // at 0x24
    s32 mUnk28;              // at 0x28
    u8 pad2C[0x48 - 0x2C];   // at 0x2C
    f32 mUnk48;              // at 0x48
    u8 pad4C[0x50 - 0x4C];   // at 0x4C
    u16 mFlags;              // at 0x50
    u8 mUnk52;               // at 0x52
    u8 mUnk53;               // at 0x53
    u8 mUnk54;               // at 0x54
    u8 pad55[0x58 - 0x55];   // at 0x55
    s32 mUnk58;              // at 0x58
};

/**
 * @brief Appends a model to the global model list
 */
static void AppendModel(RPGrpModel* pModel) {
    u8* pList = lbl_804BF6B8;
    u16 count = *(u16*)(pList + 4);
    *(RPGrpModel**)(pList + 8 + count * 4) = pModel;
    *(u16*)(pList + 4) = count + 1;
}

/**
 * @brief Updates the ball's effect and models
 */
extern "C" void fn_802FA478(void* pArg) {
    EquivBallEntry* p = (EquivBallEntry*)pArg;
    bool keep = p->mState == 1 || p->mState == 2 || p->mUnk28 == 1;

    if (!keep) {
        return;
    }

    s32 state = p->mUnk58;

    if (state == 0) {
        if (p->mFlags & 1) {
            f32 f3 = p->mUnk48;
            f32 value = lbl_804C550C * (lbl_804C54DC - f3) + lbl_804C54DC * f3;

            fn_802ED3F8(*(void**)(lbl_804BF958 + 0xA4), lbl_80391228[p->mIndex], value, -1);
            fn_802ED628(*(void**)(lbl_804BF958 + 0xA4), 1);

            RPSysEffect effect(lbl_803C99D0[p->mIndex], 0, 0);
            effect.create();
            effect.setPos(p->mpSrc->mPos);
            effect.update();

            p->mUnk58 = 1;
            if (p->mpScene->mMode != 5) {
                p->mpScene->mCount += 1;
            }
        }
    } else if ((p->mFlags & 2) && state != 2) {
        p->mpEffect->fade();
        p->mUnk53 = 0;
        p->mUnk58 = 2;
    }

    if (p->mFlags != 0) {
        p->mUnk54 = 1;
    }

    if (p->mUnk52 != 0) {
        Mtx mtx1;
        Mtx mtx2;

        EquivBallSrc* pSrc = p->mpSrc;
        ((void (*)(void*, Mtx*))pSrc->mpVtbl[6])(pSrc, &mtx1);

        u8* pScnObj = *(u8**)(*(u8**)((u8*)p->mpModelA + 0x40) + 8);
        if (pScnObj != NULL) {
            SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
                pScnObj, 0, mtx1);
        }

        PSMTXIdentity(mtx2);
        mtx2[0][3] = mtx1[0][3];
        mtx2[1][3] = lbl_804C54D8;
        mtx2[2][3] = mtx1[2][3];

        p->mpModelA->Calc();
        AppendModel(p->mpModelA);

        f32 one = lbl_804C54DC;
        f32 scale = ((f32*)lbl_80390FE8)[p->mIndex * 11 + 1];
        p->mpModelB->SetBaseScale(scale, one, scale);

        pScnObj = *(u8**)(*(u8**)((u8*)p->mpModelB + 0x40) + 8);
        if (pScnObj != NULL) {
            SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
                pScnObj, 0, mtx2);
        }

        p->mpModelB->Calc();
        AppendModel(p->mpModelB);

        if (p->mUnk53 != 0) {
            RPSysEffect* pEffect = p->mpEffect;
            pEffect->create();
            pEffect->setPos(p->mpSrc->mPos);
            pEffect->update();
        }
    }
}
