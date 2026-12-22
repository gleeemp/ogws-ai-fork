// Behaviour-equivalent tier: the boxing ball's per-frame hit and model update of the unit
// RPBoxBall, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <nw4r/math/math_types.h>

// Calls of the unit and of the utility that owns the collision routines
extern "C" void fn_802D0C84(void* pObj, int kind);
extern "C" void fn_802D75B4(void* pObj, s32 mode);
extern "C" int fn_801C01C8(void* pEffect, void* pData, f32 value);
extern "C" void fn_801C0FF4(void* pArg, void* pData, f32 value);

extern f32 lbl_804C54D8;
extern f32 lbl_804C54DC;

// Ball object, only the effect at 0x20 and the flags at 0x53/0x54 this body reads
struct EquivBall {
    char unk00[0x20];        // at 0x0
    void* mpEffect;          // at 0x20
    char unk24[0x53 - 0x24]; // at 0x24
    u8 mUnk53;               // at 0x53
    u8 mUnk54;               // at 0x54
};

// Collision object handed to fn_802D0C84: its vtable at 0x144, its data at 0x154
struct EquivActor {
    char unk00[0x144];          // at 0x0
    void** mpVtbl;              // at 0x144
    char unk148[0x154 - 0x148]; // at 0x148
    void* mpData;               // at 0x154
};

// The object at 0xE0: the effect node at 0x270 that fn_802D75B4 updates
struct EquivSceneObj {
    char unk00[0x270];  // at 0x0
    void* mpEffectNode; // at 0x270
};

// The object at 0xE4: the effect list at 0x4F4
struct EquivEffectHost {
    char unk00[0x4F4]; // at 0x0
    void* mpEffects;   // at 0x4F4
};

// Entry of the scene handed in: one object and one effect host at 0xE0/0xE4, two collision
// objects at 0xE8
struct EquivPair {
    char unk00[0xE0];        // at 0x0
    EquivSceneObj* mpObj;    // at 0xE0
    EquivEffectHost* mpFx;   // at 0xE4
    EquivActor* mpActors[2]; // at 0xE8
};

/**
 * @brief Pushes both collision objects of the pair (with their data) and the pair's own
 * effect node and effect list into this ball's effect, when the ball is enabled
 */
extern "C" void fn_802FA3A4(void* pBall, void* pPair) {
    EquivBall* p = (EquivBall*)pBall;
    EquivPair* q = (EquivPair*)pPair;
    bool paired;

    if (!p->mUnk53 || p->mUnk54) {
        return;
    }

    for (s32 i = 0; i < 2; i++) {
        EquivActor* pActor = q->mpActors[i];

        paired = false;
        fn_802D0C84(pActor, 1);
        if (((bool (*)(void*))pActor->mpVtbl[15])(pActor)) {
            paired = true;
        }

        if (paired) {
            fn_801C01C8(p->mpEffect, pActor->mpData, lbl_804C54DC);
        }
    }

    fn_802D75B4(q->mpObj, 0);
    fn_801C01C8(p->mpEffect, q->mpObj->mpEffectNode, lbl_804C54DC);
    fn_801C0FF4(q->mpFx->mpEffects, p->mpEffect, lbl_804C54D8);
}
