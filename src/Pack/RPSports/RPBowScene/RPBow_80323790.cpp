#include <Pack/RPUtility/RPSportsUtlModelRigid.h>
#include <types.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <egg/math/eggMatrix.h>
#include <egg/math/eggVector.h>
#include <nw4r/math/math_types.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPBowScene/RPBow_Entry.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <MSL/new>

namespace Bowling {
// The physics tuning block; this unit owns it (retail .bss starts here)
BowlingPhysicsData gBowlingPhysicsData;
}

/**
 * @brief Triangle the ball is tested against, with its edge normals
 */
struct BowBox {
    nw4r::math::VEC3 vertices[3];
    nw4r::math::VEC3 normal;
    nw4r::math::VEC3 edgeNormals[3];
    f32 d;
};

extern "C" BowBox lbl_804AA0B8[4];
BowBox lbl_804AA0B8[4];

// Functions defined in other units
extern "C" void fn_801C3AB8(void);
extern "C" void fn_801C3ABC(void);
extern "C" EGG::Vector3f fn_801C3250(const nw4r::math::MTX34& rMtx, const nw4r::math::VEC3& rVec);
extern "C" f32 fabsf(f32 x);

extern "C" void fn_80323D04(void) {
    fn_801C3AB8();
}

extern "C" void fn_80323D08(f32, f32, f32) {
    fn_801C3ABC();
}

// TODO(fork): 98.16% registers: the sequence matches; retail divides in place into f1 (scale in f3)
// and picks f1/f2 the other way round through both segments.
extern "C" void fn_80323D0C(void* unused, f32 z, Bowling::BowlingPhysicsData* pData, f32* pOut0,
                            f32* pOut1) {
    (void)unused;
    f32 limit = -192.0f;
    if (z > 0.0f) {
        *pOut0 = pData->field_26C[0];
        *pOut1 = pData->field_294[0];
    }
    if (z > 0.0f || z < limit) {
        *pOut0 = 0.0f;
        *pOut1 = 0.0f;
    } else {
        z /= limit;
        f32 position = 9.0f * z;
        s32 i = (s32)position;
        s32 next = i + 1;
        f32 t = position - (f32)i;
        *pOut0 = t * (pData->field_26C[next] - pData->field_26C[i]) + pData->field_26C[i];
        *pOut1 = t * (pData->field_294[next] - pData->field_294[i]) + pData->field_294[i];
    }
}

extern "C" void fn_80323F10(Bowling::PhysicsBody* pBody, f32 value);
extern "C" void fn_80323F18(Bowling::PhysicsBody* pBody, f32 value);
extern "C" void fn_80323F20(Bowling::PhysicsBody* pBody, f32 value);
extern "C" void fn_80323F28(Bowling::PhysicsBody* pBody, f32 value);
extern "C" void fn_80323EC4(Bowling::BallBody* pBall, Bowling::BallMotion* pMotion);
extern "C" u8* fn_80324AC0(u8* p);
extern "C" void fn_80324AA8(Bowling::PinStatus* pStatus);
extern "C" void fn_80324AA0(Bowling::PinStatus* pStatus, u32 value);
extern "C" void fn_80324A54(s32* p, s32 i);
extern "C" s32 fn_803248F0(Bowling::PinPhysicsBody* pPin);
extern "C" s32 fn_8032498C(Bowling::PinPhysicsBody* pPin);

extern "C" void fn_80323EC4(Bowling::BallBody* pBall, Bowling::BallMotion* pMotion) {
    pBall->motion = *pMotion;
}

extern "C" void fn_80323DD0(u8* p) {
    u8* pPhys = (u8*)&Bowling::gBowlingPhysicsData;
    *(f32*)(p + 0x1F7C) = *(f32*)(pPhys + 0x108);
    *(f32*)(p + 0x1F80) = *(f32*)(pPhys + 0x10C);
    *(f32*)(p + 0x1F84) = *(f32*)(pPhys + 0x110);
    *(f32*)(p + 0x1F8C) = *(f32*)(pPhys + 0x114);
    *(f32*)(p + 0x1F90) = *(f32*)(pPhys + 0x118);
    *(f32*)(p + 0x1F58) = *(f32*)(pPhys + 0x11C);
    *(f32*)(p + 0x1F74) = *(f32*)(pPhys + 0x128);
    for (s32 i = 0; i < *(s32*)(p + 0x14); i++) {
        fn_80323F28((Bowling::PhysicsBody*)*(u8**)(*(u8**)(p + 4) + i * 4),
                    *(f32*)(pPhys + 0x74));
        fn_80323F20((Bowling::PhysicsBody*)*(u8**)(*(u8**)(p + 4) + i * 4),
                    *(f32*)(pPhys + 0x78));
        fn_80323F18((Bowling::PhysicsBody*)*(u8**)(*(u8**)(p + 4) + i * 4),
                    *(f32*)(pPhys + 0x7C));
        fn_80323F10((Bowling::PhysicsBody*)*(u8**)(*(u8**)(p + 4) + i * 4),
                    *(f32*)(pPhys + 0x80));
    }
    if (*(u32*)(p + 0x18) != 0) {
        fn_80323EC4(((Bowling::LaneContext*)p)->pBall, &((Bowling::LaneContext*)p)->throwContext.motion);
    }
}

extern "C" void fn_80324994__7BowlingFPQ27Bowling9PinStatusPQ27Bowling11LaneContext(u8* pDst, u8* pLane) {
    Bowling::PinStatus* pStatus = (Bowling::PinStatus*)pDst;

    fn_80324AC0(pDst);
    fn_80324AA8(pStatus);
    fn_80324AA0(pStatus, *(u32*)(pLane + 0x14));
    switch (*(s32*)(pLane + 0x1FFC)) {
    case 0:
        for (s32 i = 0; i < *(s32*)(pLane + 0x14); i++) {
            if (fn_803248F0(*(Bowling::PinPhysicsBody**)(*(u8**)(pLane + 4) + i * 4)) != 0 &&
                fn_8032498C(*(Bowling::PinPhysicsBody**)(*(u8**)(pLane + 4) + i * 4)) == 0) {
                fn_80324A54((s32*)pDst, i);
            }
        }
        break;
    }
}

extern "C" void fn_80323F10(Bowling::PhysicsBody* pBody, f32 value) {
    pBody->angularResponseScale = value;
}

extern "C" void fn_80323F18(Bowling::PhysicsBody* pBody, f32 value) {
    pBody->interactionRadius = value;
}

extern "C" void fn_80323F20(Bowling::PhysicsBody* pBody, f32 value) {
    pBody->angularDamping = value;
}

extern "C" void fn_80323F28(Bowling::PhysicsBody* pBody, f32 value) {
    pBody->linearDamping = value;
}

extern "C" nw4r::math::VEC3* fn_803248E8(Bowling::PinPhysicsBody* pPin) {
    return &pPin->field_0xFC;
}

extern "C" s32 fn_803248F0(Bowling::PinPhysicsBody* pPin) {
    return pPin->isActive;
}

extern "C" s32 fn_8032498C(Bowling::PinPhysicsBody* pPin) {
    return pPin->unkFlag_0x250;
}

extern "C" void fn_80324AA0(Bowling::PinStatus* pStatus, u32 value) {
    pStatus->pinCount = value;
}

extern "C" u8 fn_80324B10__7BowlingFPQ27Bowling11LaneContext(u8* p) {
    return p[0x1F50];
}

extern "C" void fn_803250B4(Bowling::BallBody* pBall, const EGG::Vector3f& rSpin) {
    pBall->spin = rSpin;
}

extern "C" const EGG::Vector3f* fn_803256BC(Bowling::BallBody* pBall) {
    return &pBall->spin;
}

extern "C" RPSysEffect* fn_803267C0(Bowling::PinPhysicsBody* pPin) {
    return pPin->pShadow;
}

extern "C" u32 fn_803267C8(void) {
    return 0;
}

extern "C" s32 fn_803267D0(u8* p) {
    return p[0x2A8];
}

extern "C" s32 fn_803267EC(u8* p) {
    return p[0x29C];
}

extern "C" s32 fn_803267F4(u8* p) {
    return p[0x290];
}

extern "C" void fn_803267FC(u8* p, u8 value) {
    p[0x251] = value;
}

extern "C" u8* fn_80326804(u8* p) {
    return p + 4;
}

extern "C" void fn_8032680C(Bowling::PinPhysicsBody* pPin, const nw4r::math::MTX34* pSrc) {
    pPin->unkMtx_0x138 = *pSrc;
}

extern "C" u32 PSMTXInverse(const f32 (*src)[4], f32 (*dst)[4]);

extern "C" nw4r::math::MTX34 fn_803268F4(const u8* p) {
    return nw4r::math::MTX34(
        *(f32*)(p + 0x5C), *(f32*)(p + 0x68), *(f32*)(p + 0x74), *(f32*)(p + 0x4),
        *(f32*)(p + 0x60), *(f32*)(p + 0x6C), *(f32*)(p + 0x78), *(f32*)(p + 0x8),
        *(f32*)(p + 0x64), *(f32*)(p + 0x70), *(f32*)(p + 0x7C), *(f32*)(p + 0xC));
}

extern "C" u8* fn_803268E4(u8* p) {
    return p + 0x108;
}

extern "C" void fn_803268EC(u8* p, bool value) {
    p[0x250] = value;
}

extern "C" void fn_80326954(void) {}

extern "C" void fn_80326AF0(void) {}

struct M96 {
    u32 w[24];
};

// TODO(fork): 95.70% registers: the member list and the 224-byte array copy match, but mwcc
// stores the two words of every eight-byte member high word first, retail in address order.
extern "C" u8* fn_80327200(u8* p) {
    return p + 0x60;
}

extern "C" u32 fn_80327208(u8* p) {
    return *(u32*)(p + 0x2B0);
}

extern "C" void fn_80327210(u8* p, u32 value) {
    *(u32*)(p + 0x80) = value;
}

extern "C" void fn_8032725C(Bowling::LaneContext* pLane, const nw4r::math::VEC3& rPos) {
    pLane->pHitEffects[pLane->throwContext.field_0xFC]->forceKill();
    pLane->pHitEffects[pLane->throwContext.field_0xFC]->create();
    pLane->pHitEffects[pLane->throwContext.field_0xFC]->setPos(rPos);
    pLane->pHitEffects[pLane->throwContext.field_0xFC]->update();
    if (++pLane->throwContext.field_0xFC >= 16) {
        pLane->throwContext.field_0xFC = 0;
    }
}

extern "C" f32 fn_80327E20(f32 x) {
    return fabsf(x);
}

u8* lbl_804BF9B8[2]; // retail's symbol map has one 8-byte object here; only word 0 is used

extern "C" u8* fn_80327E24(s32 value) {
    u8* p = lbl_804BF9B8[0];
    lbl_804BF9B8[0] = p + ((value / 32 + 1) << 5) / 4 * 4;
    return p;
}

extern "C" void fn_803267D8(Bowling::PinPhysicsBody* pBody, f32 a, f32 b, f32 c,
                            f32 d) {
    pBody->field_0x27C = a;
    pBody->field_0x280 = b;
    pBody->field_0x284 = c;
    pBody->field_0x288 = d;
}

extern "C" void fn_80324AA8(Bowling::PinStatus* pStatus) {
    for (s32 i = 3; i >= 0; i--) {
        pStatus->pinBits[i] = 0;
    }
}

extern "C" void fn_80324AF4(Bowling::PinStatus* pStatus, u32 value);

extern "C" void fn_80324AF4(Bowling::PinStatus* pStatus, u32 value) {
    pStatus->pinCount = value;
    for (s32 i = 3; i >= 0; i--) {
        pStatus->pinBits[i] = 0xFFFFFFFF;
    }
}

extern "C" void fn_80327798(u8* p, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    *(f32*)(p + 0x0) = a;
    *(f32*)(p + 0x4) = b;
    *(f32*)(p + 0x8) = c;
    *(f32*)(p + 0xC) = d;
    *(f32*)(p + 0x10) = e;
    *(f32*)(p + 0x14) = f;
}

extern "C" u8* fn_80324AC0(u8* p) {
    fn_80324AF4((Bowling::PinStatus*)p, 10);
    return p;
}

extern "C" void fn_80326970(Bowling::BallBody* pBall, Bowling::BallState* pState) {
    pBall->motion = pState->motion;
    pBall->field_0x80 = pState->field_0x20;
    pBall->field_0xB0 = pState->field_0x50;
    pBall->spin = pState->spin;
    pBall->field_0xEC = pState->field_0x8C;
    pBall->field_0xF0 = pState->field_0x90;
    pBall->position = pState->position;
    pBall->velocity = pState->velocity;
    pBall->field_0x28 = pState->field_0xB4;
    pBall->axisZ = pState->axisZ;
    pBall->axisY = pState->axisY;
    pBall->axisX = pState->axisX;
    pBall->field_0x58 = pState->field_0xE4;
}

u8 lbl_804AA218[0x12000];

extern "C" void fn_80327E50(void) {
    lbl_804BF9B8[0] = lbl_804AA218;
}

extern "C" f32 fn_80327E60(void) {
    return Bowling::gBowlingPhysicsData.field_90;
}

extern "C" s32 fn_80324548(Bowling::LaneContext* /* pLane */, nw4r::math::VEC3* pPos,
                           nw4r::math::VEC3* pDirection, const nw4r::math::VEC3& rTarget,
                           f32 offset) {
    f32 t = (rTarget.z - pPos->z) * (pDirection->x / pDirection->z);
    f32 v = t + pPos->x;
    return v < (rTarget.x + offset);
}

extern "C" EGG::Vector3f fn_803271D4(Bowling::BallBody* pBall) {
    return fn_801C3250(*(nw4r::math::MTX34*)&pBall->field_0x80, pBall->spin);
}

extern "C" void fn_80326958(u8* p) {
    f32 c = 0.0f;
    *(u32*)(p + 0x40) = 0;
    *(u32*)(p + 0x3C) = 0;
    *(f32*)(p + 0x48) = c;
}

/**
 * @brief Copies the ball's motion and pose into the throw, and times its speed at the pit
 */
extern "C" void fn_803252FC(Bowling::LaneContext* pLane) {
    Bowling::BowlingPhysicsData* pData = &Bowling::gBowlingPhysicsData;
    Bowling::ThrowContext* pThrow = &pLane->throwContext;

    pThrow->velocity = *pLane->pBall->GetVelocity();
    pThrow->field_0x40 = *fn_803256BC(pLane->pBall);
    pThrow->ballMtx = nw4r::math::MTX34(pLane->pBall->GetAxisX()->x, pLane->pBall->GetAxisY()->x, pLane->pBall->GetAxisZ()->x,
                                        pLane->pBall->GetPosition()->x, pLane->pBall->GetAxisX()->y, pLane->pBall->GetAxisY()->y,
                                        pLane->pBall->GetAxisZ()->y, pLane->pBall->GetPosition()->y, pLane->pBall->GetAxisX()->z,
                                        pLane->pBall->GetAxisY()->z, pLane->pBall->GetAxisZ()->z, pLane->pBall->GetPosition()->z);
    if (!pThrow->flag_0xA8 && pLane->pBall->GetPosition()->z < pData->field_30) {
        pThrow->flag_0xA8 = 1;
        pThrow->field_0xA4 = nw4r::math::VEC3Len(&pThrow->velocity);
        pThrow->field_0xA4 /= 4.16665f;
        pThrow->field_0xA4 *= 1000.0f;
        pThrow->field_0xA4 *= 3600.0f;
        pThrow->field_0xA4 /= 10000.0f;
    }
}

/**
 * @brief Marks the throw as finished rolling and grades its direction
 */
extern "C" void fn_80324BA0(Bowling::LaneContext* pLane) {
    Bowling::BowlingPhysicsData* pData = &Bowling::gBowlingPhysicsData;
    Bowling::ThrowContext* pThrow = &pLane->throwContext;

    pThrow->throwState = 2;
    pThrow->field_0x4C = *pLane->pBall->GetVelocity();

    nw4r::math::VEC3 start(pThrow->direction.x, 0.0f, pThrow->direction.z);
    nw4r::math::VEC3 end(pThrow->field_0x4C.x, 0.0f, pThrow->field_0x4C.z);
    nw4r::math::VEC3Normalize(&start, &start);
    nw4r::math::VEC3Normalize(&end, &end);
    f32 dot = nw4r::math::VEC3Dot(&start, &end);

    f32 a = 1.0f - (dot - pData->field_130) / (pData->field_134 - pData->field_130);
    if (a > 1.0f) {
        a = 1.0f;
    }
    if (a < 0.0f) {
        a = 0.0f;
    }
    f32 b = 1.0f - (dot - pData->field_144) / (pData->field_148 - pData->field_144);
    if (b > 1.0f) {
        b = 1.0f;
    }
    if (b < 0.0f) {
        b = 0.0f;
    }
    f32 c = 1.0f - (dot - pData->field_14C) / (pData->field_150 - pData->field_14C);
    if (c > 1.0f) {
        c = 1.0f;
    }
    if (c < 0.0f) {
        c = 0.0f;
    }

    BOOL allStanding = TRUE;
    for (s32 i = 0; i < pLane->pinCount; i++) {
        if (fn_803248F0(pLane->pPinManager->pPinBodies[i]) == 0) {
            allStanding = FALSE;
            break;
        }
    }

    if (pData->flag_06) {
        pThrow->field_0xE0 = a;
        pThrow->field_0xE8 = allStanding ? c : 1.0f;
        pThrow->field_0xEC = b;
    } else {
        pThrow->field_0xE0 = 0.0f;
        pThrow->field_0xE8 = 0.0f;
        pThrow->field_0xEC = 0.0f;
    }
    pThrow->field_0xF0 = pThrow->field_0xEC * (pData->field_13C - pData->field_BC) + pData->field_BC;
    pThrow->field_0xF4 = pThrow->field_0xE8 * (pData->field_140 - pData->field_E0) + pData->field_E0;
}

// The three columns of the throw context's ball matrix, as vectors.
extern "C" nw4r::math::VEC3 fn_803250D8(Bowling::LaneContext* pLane) {
    return nw4r::math::VEC3(pLane->throwContext.ballMtx.m[0][2],
                             pLane->throwContext.ballMtx.m[1][2],
                             pLane->throwContext.ballMtx.m[2][2]);
}

extern "C" nw4r::math::VEC3 fn_803250E8(Bowling::LaneContext* pLane) {
    return nw4r::math::VEC3(pLane->throwContext.ballMtx.m[0][1],
                             pLane->throwContext.ballMtx.m[1][1],
                             pLane->throwContext.ballMtx.m[2][1]);
}

extern "C" nw4r::math::VEC3 fn_803250F8(Bowling::LaneContext* pLane) {
    return nw4r::math::VEC3(pLane->throwContext.ballMtx.m[0][0],
                             pLane->throwContext.ballMtx.m[1][0],
                             pLane->throwContext.ballMtx.m[2][0]);
}

extern "C" nw4r::math::VEC3 fn_80325144(Bowling::LaneContext* pLane) {
    return nw4r::math::VEC3(pLane->throwContext.ballMtx.m[0][3],
                             pLane->throwContext.ballMtx.m[1][3],
                             pLane->throwContext.ballMtx.m[2][3]);
}

extern "C" void fn_80324A54(s32* p, s32 i) {
    p[i / 30] |= 1 << (i % 30);
}

extern "C" void fn_80324B18(u8* p, nw4r::math::VEC3* pSrc) {
    *(nw4r::math::VEC3*)(p + 0x1EE8) = *pSrc;
    *(u32*)(p + 0x1EF4) = *(u32*)(p + 0x1FC4);
}

extern "C" void fn_80324B50(u8* p, nw4r::math::VEC3* pA, nw4r::math::VEC3* pB) {
    *(nw4r::math::VEC3*)(p + 0x1EC8) = *pA;
    *(nw4r::math::VEC3*)(p + 0x1ED4) = *pB;
    *(u32*)(p + 0x1EE0) = *(u32*)(p + 0x1FC4);
}

extern "C" s32 fn_80327504(s32* p, s32 i) {
    return (p[i / 30] & (1 << (i % 30))) != 0;
}

extern "C" s32 UpdatePinSetter__7BowlingFPQ27Bowling11LaneContext(u8* p);
extern "C" void fn_803256C4(Bowling::LaneContext* pLane, Bowling::BowlingPhysicsData* pData);

extern "C" void fn_80327218__7BowlingFPQ27Bowling11LaneContext(u8* p) {
    if (UpdatePinSetter__7BowlingFPQ27Bowling11LaneContext(p) != 0) {
        fn_803256C4((Bowling::LaneContext*)p, &Bowling::gBowlingPhysicsData);
    }
}

extern "C" void fn_80327184(Bowling::BallBody* pBall, const EGG::Vector3f& rSpin) {
    pBall->spin = fn_801C3250(*(nw4r::math::MTX34*)&pBall->field_0xB0, rSpin);
}

extern "C" void fn_803547A4(void* pRecorder, u8 id, const nw4r::math::VEC3& rStart,
                            const nw4r::math::VEC3& rEnd);

extern "C" void fn_8032711C(void* pRecorder, u8 id, const nw4r::math::VEC3& rStart) {
    nw4r::math::VEC3 v(0.0f, 0.0f, 0.0f);
    fn_803547A4(pRecorder, id, rStart, v);
}

// TODO(fork): R4 kept, reading the pins through the lane's typed members drops this
// loop to 67%: retail walks the pin array as a byte offset and reloads the count.
extern "C" s32 fn_803248F8(u8* p) {
    s32 offset = 0;
    s32 count = 0;
    s32 i = 0;
    while (i < *(s32*)(p + 0x14)) {
        if (fn_803248F0(*(Bowling::PinPhysicsBody**)(*(u8**)(p + 4) + offset)) != 0 &&
            fn_8032498C(*(Bowling::PinPhysicsBody**)(*(u8**)(p + 4) + offset)) != 0) {
            count++;
        }
        offset += 4;
        i++;
    }
    return count;
}

extern "C" void fn_80327054(Bowling::BallBody* pBall, Bowling::BallState* pState) {
    pState->motion = pBall->motion;
    pState->field_0x20 = pBall->field_0x80;
    pState->field_0x50 = pBall->field_0xB0;
    pState->spin = pBall->spin;
    pState->field_0x8C = pBall->field_0xEC;
    pState->field_0x90 = pBall->field_0xF0;
    pState->position = pBall->position;
    pState->velocity = pBall->velocity;
    pState->field_0xB4 = pBall->field_0x28;
    pState->axisZ = pBall->axisZ;
    pState->axisY = pBall->axisY;
    pState->axisX = pBall->axisX;
    pState->field_0xE4 = pBall->field_0x58;
}

struct F36 {
    f32 v[36];
};

extern "C" const u8 lbl_80392A80[];

extern "C" void fn_80323790(void) {
    f32 width = 10.0f * Bowling::gBowlingPhysicsData.field_14;
    f32 points[4][9] = {
        {-width, Bowling::gBowlingPhysicsData.field_2C8, Bowling::gBowlingPhysicsData.field_2C0,
         width, 10.0f, Bowling::gBowlingPhysicsData.field_2BC,
         -width, 10.0f, Bowling::gBowlingPhysicsData.field_2BC},
        {width, 10.0f, Bowling::gBowlingPhysicsData.field_2BC,
         -width, Bowling::gBowlingPhysicsData.field_2C8, Bowling::gBowlingPhysicsData.field_2C0,
         width, Bowling::gBowlingPhysicsData.field_2C8, Bowling::gBowlingPhysicsData.field_2C0},
        {-width, Bowling::gBowlingPhysicsData.field_2CC, Bowling::gBowlingPhysicsData.field_2C4,
         width, Bowling::gBowlingPhysicsData.field_2C8, Bowling::gBowlingPhysicsData.field_2C0,
         -width, Bowling::gBowlingPhysicsData.field_2C8, Bowling::gBowlingPhysicsData.field_2C0},
        {width, Bowling::gBowlingPhysicsData.field_2C8, Bowling::gBowlingPhysicsData.field_2C0,
         -width, Bowling::gBowlingPhysicsData.field_2CC, Bowling::gBowlingPhysicsData.field_2C4,
         width, Bowling::gBowlingPhysicsData.field_2CC, Bowling::gBowlingPhysicsData.field_2C4},
    };

    for (s32 i = 0; i < 4; i++) {
        BowBox* pBox = &lbl_804AA0B8[i];
        pBox->vertices[0] = nw4r::math::VEC3(points[i][0], points[i][1], points[i][2]);
        pBox->vertices[1] = nw4r::math::VEC3(points[i][3], points[i][4], points[i][5]);
        pBox->vertices[2] = nw4r::math::VEC3(points[i][6], points[i][7], points[i][8]);
        nw4r::math::VEC3 e1 = pBox->vertices[1] - pBox->vertices[0];
        nw4r::math::VEC3 e2 = pBox->vertices[2] - pBox->vertices[0];
        nw4r::math::VEC3 e3 = pBox->vertices[2] - pBox->vertices[1];
        nw4r::math::VEC3 e4 = pBox->vertices[0] - pBox->vertices[2];
        nw4r::math::VEC3Cross(&pBox->normal, &e1, &e2);
        nw4r::math::VEC3Normalize(&pBox->normal, &pBox->normal);
        nw4r::math::VEC3Cross(&pBox->edgeNormals[0], &e1, &pBox->normal);
        nw4r::math::VEC3Cross(&pBox->edgeNormals[1], &e3, &pBox->normal);
        nw4r::math::VEC3Cross(&pBox->edgeNormals[2], &e4, &pBox->normal);
        nw4r::math::VEC3Normalize(&pBox->edgeNormals[0], &pBox->edgeNormals[0]);
        nw4r::math::VEC3Normalize(&pBox->edgeNormals[1], &pBox->edgeNormals[1]);
        nw4r::math::VEC3Normalize(&pBox->edgeNormals[2], &pBox->edgeNormals[2]);
        nw4r::math::VEC3 side = pBox->vertices[0] - pBox->vertices[1];
        pBox->d = -nw4r::math::VEC3Dot(&side, &pBox->edgeNormals[1]);
    }
}

extern "C" void fn_801C3AD0(u32 color, s32 a, s32 b);

f32 lbl_804BF9C0;
f32 lbl_804BF9C4;
f32 lbl_804BF9C8;
f32 lbl_804BF9CC;
u8 lbl_804BF9D0[8];

extern "C" void* memset(void* pDst, int value, u32 size);

// TODO(fork): 95.10% scheduling: retail stores the first twelve tuning values and then the rest of the
// run, MWCC stores another batch of twelve first here; every store, its width and its value agree.
extern "C" void fn_80323F30(Bowling::LaneContext* pLane) {
    memset(&Bowling::gBowlingPhysicsData, 0, sizeof(Bowling::gBowlingPhysicsData));
    Bowling::gBowlingPhysicsData.field_14 = 10.66f;
    Bowling::gBowlingPhysicsData.field_18 = 182.88f;
    Bowling::gBowlingPhysicsData.field_1C = 20.0f;
    Bowling::gBowlingPhysicsData.field_28 = -208.6f;
    Bowling::gBowlingPhysicsData.field_30 = -120.0f;
    Bowling::gBowlingPhysicsData.field_40 = -210.0f;
    Bowling::gBowlingPhysicsData.field_44 = 8.5f;
    Bowling::gBowlingPhysicsData.field_48 = 7.6f;
    Bowling::gBowlingPhysicsData.field_4C = 6.0f;
    Bowling::gBowlingPhysicsData.field_50 = 11.0f;
    Bowling::gBowlingPhysicsData.field_54 = -1.0f;
    Bowling::gBowlingPhysicsData.field_58 = 3.5f;
    Bowling::gBowlingPhysicsData.field_108 = 4.0f;
    Bowling::gBowlingPhysicsData.field_10C = 0.004f;
    Bowling::gBowlingPhysicsData.field_114 = 0.0001f;
    Bowling::gBowlingPhysicsData.field_118 = 0.0f;
    Bowling::gBowlingPhysicsData.field_11C = 0.3f;
    Bowling::gBowlingPhysicsData.field_124 = 0.1f;
    Bowling::gBowlingPhysicsData.field_128 = 0.0f;
    Bowling::gBowlingPhysicsData.field_12C = 0.8f;
    Bowling::gBowlingPhysicsData.field_120 = 0.1f;
    Bowling::gBowlingPhysicsData.field_70 = -0.0055f;
    Bowling::gBowlingPhysicsData.field_60 = 0.1f;
    Bowling::gBowlingPhysicsData.field_64 = 0.6f;
    Bowling::gBowlingPhysicsData.field_68 = 0.05f;
    Bowling::gBowlingPhysicsData.field_6C = 0.5f;
    Bowling::gBowlingPhysicsData.field_74 = 0.995f;
    Bowling::gBowlingPhysicsData.field_78 = 0.99f;
    Bowling::gBowlingPhysicsData.field_80 = 0.2f;
    Bowling::gBowlingPhysicsData.field_84 = 1.5f;
    Bowling::gBowlingPhysicsData.field_88 = 0.0f;
    Bowling::gBowlingPhysicsData.field_94 = 0.15f;
    Bowling::gBowlingPhysicsData.field_110 = 1.075f;
    Bowling::gBowlingPhysicsData.field_8C = 3.9f;
    Bowling::gBowlingPhysicsData.field_90 = 1.53f;
    Bowling::gBowlingPhysicsData.field_7C = 3.0f;
    Bowling::gBowlingPhysicsData.field_08 = 3.05f;
    Bowling::gBowlingPhysicsData.field_0C = 2.642f;
    Bowling::gBowlingPhysicsData.field_10 = -192.0f;
    Bowling::gBowlingPhysicsData.field_5C = -193.0f;
    Bowling::gBowlingPhysicsData.field_20 = 1.2f;
    Bowling::gBowlingPhysicsData.field_24 = 1.0f;
    Bowling::gBowlingPhysicsData.field_2C = -200.0f;
    Bowling::gBowlingPhysicsData.field_34 = 0.1f;
    Bowling::gBowlingPhysicsData.field_38 = 0.3f;
    Bowling::gBowlingPhysicsData.field_3C = 0.6f;
    Bowling::gBowlingPhysicsData.field_158 = 0.3f;
    Bowling::gBowlingPhysicsData.field_15C = 0.45f;
    Bowling::gBowlingPhysicsData.field_160 = 0.55f;
    Bowling::gBowlingPhysicsData.field_164 = 0.62f;
    Bowling::gBowlingPhysicsData.field_168 = 0.53f;
    Bowling::gBowlingPhysicsData.field_16C = 0.5f;
    Bowling::gBowlingPhysicsData.field_170 = 0.3f;
    Bowling::gBowlingPhysicsData.field_174 = 0.32f;
    Bowling::gBowlingPhysicsData.field_178 = 0.35f;
    Bowling::gBowlingPhysicsData.field_17C = 0.3f;
    Bowling::gBowlingPhysicsData.field_180 = 0.0f;
    Bowling::gBowlingPhysicsData.field_184 = 0.35f;
    Bowling::gBowlingPhysicsData.field_188 = 0.62f;
    Bowling::gBowlingPhysicsData.field_18C = 0.65f;
    Bowling::gBowlingPhysicsData.field_190 = 0.55f;
    Bowling::gBowlingPhysicsData.field_194 = 0.35f;
    Bowling::gBowlingPhysicsData.field_198 = 0.33f;
    Bowling::gBowlingPhysicsData.field_19C = 0.37f;
    Bowling::gBowlingPhysicsData.field_1A0 = 0.4f;
    Bowling::gBowlingPhysicsData.field_1C4 = 0.4f;
    Bowling::gBowlingPhysicsData.field_1C8 = 0.42f;
    Bowling::gBowlingPhysicsData.field_1CC = 0.45f;
    Bowling::gBowlingPhysicsData.field_1D0 = 0.45f;
    Bowling::gBowlingPhysicsData.field_1D4 = 0.42f;
    Bowling::gBowlingPhysicsData.field_1D8 = 0.42f;
    Bowling::gBowlingPhysicsData.field_1DC = 0.4f;
    Bowling::gBowlingPhysicsData.field_1E0 = 0.4f;
    Bowling::gBowlingPhysicsData.field_1E4 = 1.0f;
    Bowling::gBowlingPhysicsData.field_1E8 = 1.0f;
    Bowling::gBowlingPhysicsData.field_1EC = 1.0f;
    Bowling::gBowlingPhysicsData.field_1F0 = 1.0f;
    Bowling::gBowlingPhysicsData.field_1F4 = 1.0f;
    Bowling::gBowlingPhysicsData.field_1F8 = 1.0f;
    Bowling::gBowlingPhysicsData.field_1FC = 1.0f;
    Bowling::gBowlingPhysicsData.field_200 = 1.0f;
    Bowling::gBowlingPhysicsData.field_F8 = 0.3f;
    Bowling::gBowlingPhysicsData.field_98 = 0.002f;
    Bowling::gBowlingPhysicsData.field_9C = 1.2f;
    Bowling::gBowlingPhysicsData.field_A0 = 0.1f;
    Bowling::gBowlingPhysicsData.field_A4 = 1.2f;
    Bowling::gBowlingPhysicsData.field_E8 = 0.8f;
    Bowling::gBowlingPhysicsData.field_EC = 0.0f;
    Bowling::gBowlingPhysicsData.field_E0 = 0.5f;
    Bowling::gBowlingPhysicsData.field_F0 = 0.3f;
    Bowling::gBowlingPhysicsData.field_DC = 1.0f;
    Bowling::gBowlingPhysicsData.field_D0 = 0.4f;
    Bowling::gBowlingPhysicsData.field_D4 = 0.4f;
    Bowling::gBowlingPhysicsData.field_D8 = 1.0f;
    Bowling::gBowlingPhysicsData.field_FC = 0.3f;
    Bowling::gBowlingPhysicsData.field_100 = 0.3f;
    Bowling::gBowlingPhysicsData.field_E4 = 0.1f;
    Bowling::gBowlingPhysicsData.field_BC = 0.35f;
    Bowling::gBowlingPhysicsData.field_A8 = 1.9f;
    Bowling::gBowlingPhysicsData.field_AC = 1.1f;
    Bowling::gBowlingPhysicsData.field_B8 = 0.00015f;
    Bowling::gBowlingPhysicsData.field_104 = 0.01f;
    Bowling::gBowlingPhysicsData.field_B0 = 0.8f;
    Bowling::gBowlingPhysicsData.field_B4 = 0.8f;
    Bowling::gBowlingPhysicsData.field_C0 = 1.3f;
    Bowling::gBowlingPhysicsData.field_C4 = 0.5f;
    Bowling::gBowlingPhysicsData.field_C8 = 0.5f;
    Bowling::gBowlingPhysicsData.field_F4 = 0.5f;
    Bowling::gBowlingPhysicsData.field_CC = 0.6f;
    Bowling::gBowlingPhysicsData.field_154 = 1.0f;
    Bowling::gBowlingPhysicsData.field_204 = 0.001f;
    f32 fps = 120.0f;
    Bowling::gBowlingPhysicsData.field_20C = 0.001f / fps;
    Bowling::gBowlingPhysicsData.field_208 = 0.07f;
    Bowling::gBowlingPhysicsData.field_210 = 0.07f / fps;
    Bowling::gBowlingPhysicsData.field_214 = 0.014722f;
    Bowling::gBowlingPhysicsData.field_218 = 0.27f;
    Bowling::gBowlingPhysicsData.field_21C = 0.01f;
    Bowling::gBowlingPhysicsData.field_220 = 0.3f;
    Bowling::gBowlingPhysicsData.field_224 = 0.01f;
    Bowling::gBowlingPhysicsData.field_228 = 0.1f;
    Bowling::gBowlingPhysicsData.field_22C = 0.01f;
    Bowling::gBowlingPhysicsData.field_230 = 0.1f;
    Bowling::gBowlingPhysicsData.field_234 = 0.01f;
    Bowling::gBowlingPhysicsData.field_238 = 0.3f;
    Bowling::gBowlingPhysicsData.field_23C = 0.6f;
    Bowling::gBowlingPhysicsData.field_244 = 1;
    Bowling::gBowlingPhysicsData.field_245 = 1;
    Bowling::gBowlingPhysicsData.field_26C[0] = 0.0f;
    Bowling::gBowlingPhysicsData.field_294[0] = 0.0f;
    Bowling::gBowlingPhysicsData.field_26C[1] = 0.0f;
    Bowling::gBowlingPhysicsData.field_246 = 1;
    Bowling::gBowlingPhysicsData.field_247 = 1;
    Bowling::gBowlingPhysicsData.field_240 = 60;
    Bowling::gBowlingPhysicsData.field_26C[5] = 0.02f;
    Bowling::gBowlingPhysicsData.field_294[5] = 0.02f;
    Bowling::gBowlingPhysicsData.field_26C[6] = 0.03f;
    Bowling::gBowlingPhysicsData.field_294[6] = 0.03f;
    Bowling::gBowlingPhysicsData.field_26C[7] = 0.03f;
    Bowling::gBowlingPhysicsData.field_294[7] = 0.03f;
    Bowling::gBowlingPhysicsData.field_26C[8] = 0.01f;
    Bowling::gBowlingPhysicsData.field_294[8] = 0.01f;
    Bowling::gBowlingPhysicsData.field_26C[9] = 0.01f;
    Bowling::gBowlingPhysicsData.field_294[9] = 0.01f;
    Bowling::gBowlingPhysicsData.field_26C[0] = 0.007f;
    Bowling::gBowlingPhysicsData.field_294[0] = 0.007f;
    Bowling::gBowlingPhysicsData.field_26C[1] = 0.007f;
    Bowling::gBowlingPhysicsData.field_294[1] = 0.007f;
    Bowling::gBowlingPhysicsData.field_26C[2] = 0.007f;
    Bowling::gBowlingPhysicsData.field_294[2] = 0.007f;
    Bowling::gBowlingPhysicsData.field_26C[3] = 0.008f;
    Bowling::gBowlingPhysicsData.field_294[3] = 0.008f;
    Bowling::gBowlingPhysicsData.field_26C[4] = 0.009f;
    Bowling::gBowlingPhysicsData.field_294[4] = 0.009f;
    Bowling::gBowlingPhysicsData.field_1A0 = 0.39999998f;
    Bowling::gBowlingPhysicsData.field_130 = 0.9978f;
    Bowling::gBowlingPhysicsData.field_134 = 0.9995f;
    Bowling::gBowlingPhysicsData.field_138 = 24;
    Bowling::gBowlingPhysicsData.field_1A8 = 0.62f;
    Bowling::gBowlingPhysicsData.field_1AC = 0.65f;
    Bowling::gBowlingPhysicsData.field_1B0 = 0.55f;
    Bowling::gBowlingPhysicsData.field_1B4 = 0.35f;
    Bowling::gBowlingPhysicsData.field_1B8 = 0.33f;
    Bowling::gBowlingPhysicsData.field_1BC = 0.37f;
    Bowling::gBowlingPhysicsData.field_1A4 = 0.55f;
    Bowling::gBowlingPhysicsData.field_1C0 = 0.8f;
    Bowling::gBowlingPhysicsData.field_144 = 0.9982f;
    Bowling::gBowlingPhysicsData.field_148 = 0.9995f;
    Bowling::gBowlingPhysicsData.field_13C = 0.6f;
    Bowling::gBowlingPhysicsData.field_14C = 0.9982f;
    Bowling::gBowlingPhysicsData.field_150 = 0.9995f;
    Bowling::gBowlingPhysicsData.field_140 = 1.15f;
    lbl_804BF9C8 = 0.5f;
    lbl_804BF9C0 = 0.05f;
    lbl_804BF9C4 = 0.1f;
    lbl_804BF9CC = 0.0f;
    Bowling::gBowlingPhysicsData.field_2BC = -197.0f;
    Bowling::gBowlingPhysicsData.field_2C0 = -197.0f;
    Bowling::gBowlingPhysicsData.field_2C4 = -200.0f;
    Bowling::gBowlingPhysicsData.field_2C8 = 1.7f;
    Bowling::gBowlingPhysicsData.field_2CC = 0.8f;
    Bowling::gBowlingPhysicsData.field_248 = 191.0f;
    Bowling::gBowlingPhysicsData.field_24C = 192.0f;
    Bowling::gBowlingPhysicsData.field_250 = 1.0f;
    Bowling::gBowlingPhysicsData.field_254 = 0.0f;
    Bowling::gBowlingPhysicsData.field_258 = 191.0f;
    Bowling::gBowlingPhysicsData.field_25C = 192.0f;
    Bowling::gBowlingPhysicsData.field_260 = 1.0f;
    Bowling::gBowlingPhysicsData.field_264 = 0.0f;
    Bowling::gBowlingPhysicsData.field_268 = 0.005f;
    Bowling::gBowlingPhysicsData.flag_06 = 1;
    pLane->VF_0x18();
}

extern "C" void fn_80323A60(void* pObj, Bowling::BowlingPhysicsData* pData) {
    if (pData->flag_03) {
        f32 max = 0.0f;
        for (s32 i = 0; i < 10; i++) {
            if (pData->field_26C[i] > max) {
                max = pData->field_26C[i];
            }
            if (pData->field_294[i] > max) {
                max = pData->field_294[i];
            }
        }
        f32 scale = 250.0f / max;
        for (s32 i = 0; i < 32; i++) {
            f32 start = (f32)i / 32.0f * pData->field_10;
            f32 end = (f32)(i + 1) / 32.0f * pData->field_10;
            f32 left;
            f32 right;
            fn_80323D0C(pObj, start, pData, &left, &right);
            s32 red = (s32)(left * scale);
            s32 green = (s32)(right * scale);

            fn_801C3AD0(0xFF000000 | red << 16, 4, 1);
            fn_80323D08(-3.0f, 0.1f, start);
            fn_80323D08(-1.0f, 0.1f, start);
            fn_80323D08(-3.0f, 0.1f, end);
            fn_80323D08(-1.0f, 0.1f, end);
            fn_80323D04();

            fn_801C3AD0(0xFF000000 | green << 8, 4, 1);
            fn_80323D08(1.0f, 0.1f, start);
            fn_80323D08(3.0f, 0.1f, start);
            fn_80323D08(1.0f, 0.1f, end);
            fn_80323D08(3.0f, 0.1f, end);
            fn_80323D04();
        }
    }
}

extern "C" s32 fn_80324584(Bowling::LaneContext* pLane, nw4r::math::VEC3* pPos,
                           nw4r::math::VEC3* pDirection, f32 offset) {
    nw4r::math::VEC3 v;
    f32 max = -9999.0f;
    s32 i;

    for (i = 0; i < pLane->pinCount; i++) {
        if (fn_803248F0(pLane->pPinManager->pPinBodies[i]) != 0 &&
            max < fn_803248E8(pLane->pPinManager->pPinBodies[i])->z) {
            max = fn_803248E8(pLane->pPinManager->pPinBodies[i])->z;
        }
    }
    for (i = 0; i < pLane->pinCount; i++) {
        if (fn_803248F0(pLane->pPinManager->pPinBodies[i]) != 0 &&
            max == fn_803248E8(pLane->pPinManager->pPinBodies[i])->z) {
            s32 idx = -1;
            s32 j;
            s32 n;
            s32 k;
            s32 flag;

            for (j = i + 1; j < pLane->pinCount; j++) {
                if (fn_803248F0(pLane->pPinManager->pPinBodies[j]) != 0 &&
                    max == fn_803248E8(pLane->pPinManager->pPinBodies[j])->z) {
                    idx = j;
                    break;
                }
            }
            n = 0;
            for (k = i + 1; k < pLane->pinCount; k++) {
                if (fn_803248F0(pLane->pPinManager->pPinBodies[k]) != 0 &&
                    max == fn_803248E8(pLane->pPinManager->pPinBodies[k])->z) {
                    n++;
                }
            }
            flag = 0;
            if (n == 1 && idx == i + 1) {
                flag = 1;
            }
            if (flag != 0) {
                v = (*fn_803248E8(pLane->pPinManager->pPinBodies[i]) +
                     *fn_803248E8(pLane->pPinManager->pPinBodies[idx])) *
                    0.5f;
                break;
            } else if (idx == -1) {
                v = *fn_803248E8(pLane->pPinManager->pPinBodies[i]);
                break;
            } else {
                if (fn_80324548(pLane, pPos, pDirection,
                                (*fn_803248E8(pLane->pPinManager->pPinBodies[i]) +
                                 *fn_803248E8(pLane->pPinManager->pPinBodies[idx])) *
                                    0.5f,
                                -offset) != 0) {
                    v = *fn_803248E8(pLane->pPinManager->pPinBodies[i]);
                    break;
                }
            }
        }
    }
    return fn_80324548(pLane, pPos, pDirection, v, offset);
}

extern "C" void fn_80329350(u8* p);
extern "C" void fn_80329658(u8* pPin, s32 a, s32 b, s32 c);

namespace Bowling {
void fn_803345F0(LaneContext* pLane);

void fn_80325154(LaneContext* pLane) {
    BowlingPhysicsData* pData = &gBowlingPhysicsData;

    fn_80329350((u8*)pLane->pLaneBvhData);
    for (s32 i = 0; i < pLane->pinCount; i++) {
        if (fn_803248F0(pLane->pPinManager->pPinBodies[i]) != 0) {
            fn_80329658((u8*)pLane->pPinManager->pPinBodies[i], pData->flag_00 != 0,
                        pData->flag_01 != 0, pData->flag_02 != 0);
        }
    }
    fn_803345F0(pLane);
    fn_80323A60(pLane, pData);
    if (pData->flag_04) {
        f32 width = 10.0f * pData->field_14;
        fn_801C3AD0(0xFF50FF50, 4, 1);
        fn_80323D08(-width, 10.0f, pData->field_2BC);
        fn_80323D08(width, 10.0f, pData->field_2BC);
        fn_80323D08(-width, pData->field_2C8, pData->field_2C0);
        fn_80323D08(width, pData->field_2C8, pData->field_2C0);
        fn_80323D04();
        fn_801C3AD0(0xFF50C050, 4, 1);
        fn_80323D08(-width, pData->field_2C8, pData->field_2C0);
        fn_80323D08(width, pData->field_2C8, pData->field_2C0);
        fn_80323D08(-width, pData->field_2CC, pData->field_2C4);
        fn_80323D08(width, pData->field_2CC, pData->field_2C4);
        fn_80323D04();
    }
}
} // namespace Bowling

extern "C" void fn_8032A7E4(u8* pPin, nw4r::math::VEC3* pPos, f32 a, f32 b,
                           f32 c, f32* d, f32* e, f32* f, f32* h);
extern "C" const f32 lbl_804C6074;

/**
 * @brief Puts the pins on their spots, a triangle of four rows
 */
extern "C" void fn_80327558(Bowling::LaneContext* pLane) {
    Bowling::BowlingPhysicsData* pData = &Bowling::gBowlingPhysicsData;

    for (s32 i = 0; i < pLane->pinCount; i++) {
        f32 headZ = -pData->field_18;
        nw4r::math::VEC3 pos;
        f32 spacing = pData->field_08;
        f32 rowZ = -pData->field_0C;
        f32 rowX = 0.5f * -spacing;

        if (i == 0) {
            pos = nw4r::math::VEC3(pLane->laneXOffset, 0.0f, headZ);
        } else if (i <= 2) {
            pos = nw4r::math::VEC3(pLane->laneXOffset + (spacing * (f32)(i - 1) + rowX), 0.0f,
                                   headZ + rowZ);
        } else if (i <= 5) {
            pos = nw4r::math::VEC3(pLane->laneXOffset + (2.0f * rowX + spacing * (f32)(i - 3)),
                                   0.0f, 2.0f * rowZ + headZ);
        } else if (i <= 9) {
            pos = nw4r::math::VEC3(pLane->laneXOffset + (3.0f * rowX + spacing * (f32)(i - 6)),
                                   0.0f, 3.0f * rowZ + headZ);
        }
        fn_8032A7E4((u8*)pLane->pPinManager->pPinBodies[i], &pos, pData->field_8C, pData->field_90,
                    pData->field_94, &pData->field_184, &pData->field_1C4, &pData->field_158,
                    &pData->field_1A4);
    }
    fn_80327798((u8*)pLane->pLaneBvhData, pData->field_10, pData->field_20, pData->field_24,
                pData->field_28, pData->field_2C, pData->field_34);
}

extern "C" void fn_80327330__7BowlingFPQ27Bowling11LaneContextPQ27Bowling9PinStatus(u8* pLane, u8* pStatus) {
    u8* g = (u8*)&Bowling::gBowlingPhysicsData;
    ((Bowling::LaneContext*)pLane)->VF_0x1C();
    for (s32 i = 0; i < *(s32*)(pLane + 0x14); i++) {
        if (fn_80327504((s32*)pStatus, i) != 0) {
            fn_803267FC(*(u8**)(*(u8**)(pLane + 4) + i * 4), 1);
        } else {
            fn_803267FC(*(u8**)(*(u8**)(pLane + 4) + i * 4), 0);
        }
        (*(Bowling::PinPhysicsBody**)(*(u8**)(pLane + 4) + i * 4))->VF_0x0C();
        fn_803267D8((Bowling::PinPhysicsBody*)*(u8**)(*(u8**)(pLane + 4) + i * 4),
                    *(f32*)(g + 0x204), *(f32*)(g + 0x208), *(f32*)(g + 0x204),
                    *(f32*)(g + 0x208));
    }
    memset(pLane + 0x1EF8, 0, 0x108);
    nw4r::math::MTX34Identity((nw4r::math::MTX34*)(pLane + 0x1EFC));
    *(Bowling::PinStatus*)(pLane + 0x2000) = *(Bowling::PinStatus*)pStatus;
    if (*(u8*)(pLane + 0x2070) != 0) {
        for (s32 i = 0; i < *(s32*)(pLane + 0x14); i++) {
            fn_803267C0(*(Bowling::PinPhysicsBody**)(*(u8**)(pLane + 4) + i * 4))->forceKill();
        }
        *(u8*)(pLane + 0x2070) = 0;
    }
    for (s32 i = 0; i < 0x10; i++) {
        (*(RPSysEffect**)(pLane + 0x2030))->forceKill();
        pLane += 4;
    }
}

extern "C" void ResetPinSetterState__7BowlingFPQ27Bowling11LaneContextUc(u8* pLane, u8 state);
extern "C" void fn_80327330__7BowlingFPQ27Bowling11LaneContextPQ27Bowling9PinStatus(u8* pLane, u8* pStatus);
extern "C" void* memset(void* pDst, int value, u32 size);
extern "C" void fn_8032781C(u8* pLane);

extern "C" void fn_803277B4__7BowlingFPQ27Bowling11LaneContext(u8* pLane) {
    *(u32*)(pLane + 0x1EE0) = 0xFFFFFFFF;
    *(u32*)(pLane + 0x1EE4) = 0xFFFFFFFF;
    *(u32*)(pLane + 0x1EF4) = 0xFFFFFFFF;
    memset(pLane + 0x1EF8, 0, 0x108);
    *(u32*)(pLane + 0x1EC0) = 0;
    *(u32*)(pLane + 0x1EC4) = 0;
    ResetPinSetterState__7BowlingFPQ27Bowling11LaneContextUc(pLane, 0);
    ((void (*)(u8*))fn_8032781C)(pLane);
}

struct Status_8032781C {
    u32 w[9];
};

extern "C" void fn_8032781C(u8* pLane) {
    u32 status[5];

    fn_80324AC0((u8*)status);
    fn_80327330__7BowlingFPQ27Bowling11LaneContextPQ27Bowling9PinStatus(pLane, (u8*)status);
}

extern "C" void fn_80354B2C(void* pRecorder);
extern "C" void fn_80354914(void* pRecorder, void* pBall);
extern "C" void fn_801C5E38(void* pBall);
extern "C" void fn_801C5F04(void* pBall);
extern "C" void fn_801C4FE0(void* pBall, const EGG::Vector3f& rPos, const EGG::Vector3f& rVelocity,
                            f32 arg3, f32 arg4, f32 arg5);
extern "C" void fn_80328C00(Bowling::PinPhysicsBody* pPin);
extern "C" void fn_80329F18(Bowling::PinPhysicsBody* pPin);
extern "C" void fn_8032A0A0(Bowling::PinPhysicsBody* pPin);
extern "C" void fn_8032A0BC(Bowling::PinPhysicsBody* pPin, f32 value);

namespace Bowling {

void UpdateControllerState(u32* pObj);
void TriggerPinSetter(LaneContext* pContext, int spawnNewRack);

/**
 * @brief Starts a throw in the given direction
 *
 * @param pLane Lane context
 * @param pDirection Throw direction
 * @param arg2 Stored in the throw context
 */
void fn_80324DD0(LaneContext* pLane, nw4r::math::VEC3* pDirection, u8 arg2) {
    fn_80354B2C(pLane->pRecorder);
    pLane->pBall->SetPosition(fn_80325144(pLane));
    pLane->pBall->SetAxisX(fn_803250F8(pLane));
    pLane->pBall->SetAxisY(fn_803250E8(pLane));
    pLane->pBall->SetAxisZ(fn_803250D8(pLane));
    pLane->pBall->SetVelocity(nw4r::math::VEC3(0.0f, 0.0f, 0.0f));
    fn_803250B4(pLane->pBall, nw4r::math::VEC3(0.0f, 0.0f, 0.0f));
    fn_801C5E38(pLane->pBall);

    nw4r::math::VEC3 pos =
        fn_80325144(pLane) + -*pDirection * gBowlingPhysicsData.field_110 * 0.25f;
    fn_801C4FE0(pLane->pBall, pos, *pDirection * 0.25f, 1.0f, 0.0f, 0.0f);
    fn_803547A4(pLane->pRecorder, 0, pos, *pDirection * 0.25f);

    pLane->throwContext.throwState = 1;
    pLane->throwContext.flag_0xB4 = arg2;
    pLane->ballEvents.impulseFrame = -1;
    pLane->ballEvents.turnFrame = -1;
    pLane->ballEvents.spinFrame = -1;
    pLane->throwContext.direction = *pDirection;
    fn_803252FC(pLane);
    pLane->field_1EC0 = 0;
    pLane->field_1EC4 = 0;
}

} // namespace Bowling

// TODO(fork): 99.49% registers: the two pin loops hold notStarted and their byte
// offsets in r23/r29 the other way round than retail, and limit takes f28 where
// retail reuses f29.
/**
 * @brief Advances the lane by one frame: ball, pins, history and throw state
 *
 * @param pLane Lane context
 * @param pData Physics constants
 */
extern "C" void fn_803256C4(Bowling::LaneContext* pLane, Bowling::BowlingPhysicsData* pData) {
    Bowling::ThrowContext* pThrow = &pLane->throwContext;

    if (pLane->pBallSound != NULL) {
        fn_80327210((u8*)pLane->pBallSound, pLane->laneStateTarget);
    }
    pLane->VF_0x18();

    BOOL record = false;
    s32 steps = 4;
    s32 mode = pLane->field_0x2028;
    if (pLane->flag_0x2078 && mode != 2) {
        steps = 2;
    } else {
        record = true;
    }
    if ((s32)fn_80327208((u8*)pLane->pPinManager->pPinBodies[0]) != 0) {
        steps = 2;
    }

    for (s32 step = 0; step < steps; step++) {
        if (pLane->pBall != NULL) {
            Bowling::BallEvents* pEvents = &pLane->ballEvents;
            if ((s32)pThrow->field_0xCC == pLane->ballEvents.impulseFrame) {
                nw4r::math::VEC3 pos(
                    *pLane->pBall->GetPosition() +
                    EGG::Vector3f(pEvents->offset *
                                  *(f32*)(fn_80327200((u8*)pLane->pBall) + 0xC)));
                nw4r::math::VEC3 velocity = pEvents->impulse * 0.25f;
                fn_801C4FE0(pLane->pBall, pos, velocity, 0.0f, 1.0f, 0.0f);
                fn_803547A4(pLane->pRecorder, 1, pos, velocity);
            }
            if ((s32)pThrow->field_0xCC == pEvents->turnFrame) {
                nw4r::math::VEC3 spin(fn_803271D4(pLane->pBall).x,
                                      -fn_803271D4(pLane->pBall).y,
                                      -fn_803271D4(pLane->pBall).z);
                fn_80327184(pLane->pBall, spin);
                fn_8032711C(pLane->pRecorder, 2, spin);
            }
            if ((s32)pThrow->field_0xCC == pEvents->spinFrame) {
                fn_803250B4(pLane->pBall, pEvents->spin);
                fn_8032711C(pLane->pRecorder, 3, pEvents->spin);
            }
        }

        if (pThrow->throwState == 1 || pThrow->throwState == 2) {
            fn_80354914(pLane->pRecorder, pLane->pBall);
            f32 friction = pThrow->motion.field_0x18;
            pThrow->motion.field_0x18 = pThrow->flag_0xB4 ? 0.002f : friction;
            fn_80323EC4(pLane->pBall, &pThrow->motion);
            fn_801C5F04(pLane->pBall);
            pThrow->motion.field_0x18 = friction;
        }

        if (step == 0) {
            if (!pThrow->flag_0xA0 && pThrow->throwState == 1 && record &&
                fn_80325144(pLane).z <= 0.0f &&
                (!(pLane->field_0x2074 > -100.0f) || !pThrow->flag_0xC8)) {
                pThrow->flag_0xC8 = 1;
                pLane->field_1EC4++;
                fn_80327054(pLane->pBall, (Bowling::BallState*)&pLane->unk20[pLane->field_1EC0]);
                pLane->unkDB8[pLane->field_1EC0] = pLane->throwContext;
                for (s32 i = 0; i < pLane->pinCount; i++) {
                    pLane->pPinHistory[i][pLane->field_1EC0] = *pLane->pPinManager->pPinBodies[i];
                }
                pLane->VF_0x44();
                if (++pLane->field_1EC0 == 15) {
                    pLane->field_1EC0 = 0;
                }
            }

            if (pThrow->flag_0xAC && record) {
                s32 index = pLane->field_1EC0;
                BOOL tooShort = FALSE;
                if (pLane->field_0x2074 > -100.0f) {
                    if (--index < 0) {
                        index = 14;
                    }
                    if (pLane->field_1EC4 < 1) {
                        tooShort = TRUE;
                    }
                } else if (pLane->field_1EC4 < 16) {
                    tooShort = TRUE;
                }
                if (tooShort) {
                    pThrow->flag_0xAC = 0;
                } else {
                    fn_80327330__7BowlingFPQ27Bowling11LaneContextPQ27Bowling9PinStatus(
                        (u8*)pLane, (u8*)&pLane->pinStatus);
                    fn_80326970(pLane->pBall, (Bowling::BallState*)&pLane->unk20[index]);
                    *pThrow = pLane->unkDB8[index];
                    for (s32 i = 0; i < pLane->pinCount; i++) {
                        *pLane->pPinManager->pPinBodies[i] = pLane->pPinHistory[i][index];
                    }
                    pThrow->throwState = 1;
                    pThrow->flag_0xA0 = 1;
                    pThrow->flag_0xAC = 0;
                    pLane->setterAnm.sequenceFrameCount = 0;
                    fn_80326958((u8*)pLane->pPinSetter);
                    pLane->VF_0x48();
                }
            }

            if (pThrow->throwState == 2 && pThrow->field_0x5C < pThrow->field_0xB0) {
                steps = 1;
            }
            if (pThrow->flag_0xD0) {
                steps = 1;
            }
        }

        BOOL notStarted = !(pLane->setterAnm.animOffsetZ > 0.0f);

        for (s32 i = 0; i < pLane->pinCount; i++) {
            fn_8032A0BC(pLane->pPinManager->pPinBodies[i], pThrow->field_0xE0);
            fn_803268EC((u8*)pLane->pPinManager->pPinBodies[i],
                        pLane->VF_0x40(pLane->pPinManager->pPinBodies[i], pData,
                                       fn_803268F4((u8*)pLane->pPinManager->pPinBodies[i])));
        }

        for (s32 i = 0; i < pLane->pinCount; i++) {
            if (fn_803248F0(pLane->pPinManager->pPinBodies[i]) != 0) {
                nw4r::math::MTX34 mtx = fn_803268F4((u8*)pLane->pPinManager->pPinBodies[i]);
                nw4r::math::MTX34 prevMtx(
                    *(nw4r::math::MTX34*)fn_803268E4((u8*)pLane->pPinManager->pPinBodies[i]));
                nw4r::math::MTX34 invMtx;
                nw4r::math::MTX34Inv(&invMtx, &mtx);
                fn_8032680C(pLane->pPinManager->pPinBodies[i], &invMtx);
                pLane->VF_0x34(pLane->pPinManager->pPinBodies[i], pData);
                pLane->VF_0x30(pLane->pPinManager->pPinBodies[i], &mtx);
                if (((nw4r::math::VEC3*)fn_80326804((u8*)pLane->pPinManager->pPinBodies[i]))->z <
                    pData->field_40) {
                    fn_803267FC((u8*)pLane->pPinManager->pPinBodies[i], 0);
                }
                if (pThrow->throwState == 2) {
                    pLane->VF_0x24(pLane->pPinManager->pPinBodies[i], pData, pThrow, &mtx,
                                   &prevMtx, &invMtx, notStarted);
                }
                pLane->VF_0x20(pLane->pPinManager->pPinBodies[i], pData, pThrow, &mtx, &prevMtx,
                               &invMtx);
                if (pThrow->throwState == 1 || pThrow->throwState == 2) {
                    if (!fn_803267F4((u8*)pLane->pPinManager->pPinBodies[i]) &&
                        !fn_803267EC((u8*)pLane->pPinManager->pPinBodies[i])) {
                        pLane->VF_0x28(pLane->pPinManager->pPinBodies[i], pData, pThrow, &mtx,
                                       &prevMtx, &invMtx, pData->field_B8);
                    } else {
                        pLane->VF_0x2C(pLane->pPinManager->pPinBodies[i], pData, pThrow, &mtx,
                                       &prevMtx, &invMtx);
                    }
                }
            }
        }

        if (pThrow->throwState == 2) {
            pLane->VF_0x38(pData, pThrow);
        }
        if (pThrow->throwState == 1 || pThrow->throwState == 2) {
            pLane->VF_0x3C(pData, pThrow, notStarted);
            fn_803252FC(pLane);
            if (pThrow->throwState == 1) {
                pThrow->flag_0xD1 = 0;
                if (pLane->pBall->GetPosition()->x - pLane->laneXOffset <
                        -pData->field_44 ||
                    pLane->pBall->GetPosition()->x - pLane->laneXOffset >
                        1.0f + pData->field_44) {
                    pThrow->flag_0xD1 = 1;
                }
            }
        }

        for (s32 i = 0; i < pLane->pinCount; i++) {
            fn_80328C00(pLane->pPinManager->pPinBodies[i]);
        }
        if (pThrow->throwState == 2) {
            if (++pThrow->field_0xE4 > pData->field_138 * 4) {
                pThrow->field_0xE0 = 0.0f;
            }
        }
        if (pThrow->throwState == 1) {
            pThrow->field_0xCC++;
        }
    }

    if (pThrow->throwState == 1 && fn_80325144(pLane).z < pData->field_10) {
        pThrow->throwState = 2;
        pThrow->field_0x4C = *pLane->pBall->GetVelocity();
    }
    if (pThrow->throwState == 2) {
        s32 moving = 0;
        s32 standing = 0;
        f32 limit;

        pThrow->field_0x5C++;
        if ((s32)pLane->field_0x2028 == 1) {
            limit = -250.0f;
        } else {
            limit = pData->field_10;
        }
        if (pThrow->field_0x5C > 60 &&
            (nw4r::math::VEC3Len(pLane->pBall->GetVelocity()) < 0.1f ||
             fn_80325144(pLane).z < limit) &&
            fn_80325144(pLane).z < -10.0f) {
            f32 a = pData->field_20C * (f32)(pThrow->field_0x5C - 60) + pData->field_204;
            f32 b = pData->field_210 * (f32)(pThrow->field_0x5C - 60) + pData->field_208;

            for (s32 i = 0; i < pLane->pinCount; i++) {
                if (fn_803248F0(pLane->pPinManager->pPinBodies[i]) != 0) {
                    fn_803267D8(pLane->pPinManager->pPinBodies[i], a, b, pData->field_204,
                                pData->field_208);
                    fn_80329F18(pLane->pPinManager->pPinBodies[i]);
                    if (!fn_803267D0((u8*)pLane->pPinManager->pPinBodies[i])) {
                        moving++;
                    }
                    if (fn_8032498C(pLane->pPinManager->pPinBodies[i]) == 0) {
                        standing++;
                    }
                }
            }

            BOOL done = FALSE;
            if (pThrow->field_0x104 != 0) {
                if (pThrow->field_0x104 < pLane->VF_0x4C()) {
                    done = FALSE;
                    moving = 9999;
                    standing = 9999;
                } else {
                    done = TRUE;
                }
            }
            if (moving == 0 || standing == 0 || done) {
                pThrow->flag_0x58 = 1;
                Bowling::TriggerPinSetter(pLane, standing == 0);
            }
        }
    }

    if ((s32)pLane->field_0x2028 == 1) {
        if (pThrow->throwState == 1 || pThrow->throwState == 2) {
            pThrow->field_0xC4++;
        }
        if (pThrow->throwState == 1 && pThrow->field_0xC4 > 900) {
            pThrow->flag_0x58 = 1;
        }
        if (pThrow->throwState == 2 && pThrow->field_0xC4 > 2400) {
            pThrow->flag_0x58 = 1;
        }
    } else {
        if (pThrow->field_0x5C > 480 && !pThrow->flag_0x58) {
            pThrow->flag_0x58 = 1;
            Bowling::TriggerPinSetter(pLane, 0);
        }
        if (pThrow->throwState == 1 || pThrow->throwState == 2) {
            pThrow->field_0xC4++;
        }
        if (pThrow->throwState == 1 && pThrow->field_0xC4 > 900) {
            pThrow->flag_0x58 = 1;
        }
        if (pThrow->throwState == 2 && pThrow->field_0xC4 > 900) {
            pThrow->flag_0x58 = 1;
        }
    }

    if (pThrow->throwState == 1 && fn_80325144(pLane).z < -10.0f) {
        if (pThrow->velocity.z >= -0.05f) {
            if (++pThrow->field_0xB8 == 5) {
                pThrow->field_0xBC = 1;
            }
        } else {
            pThrow->field_0xB8 = 0;
        }
    }
    if (pThrow->field_0xBC != 0) {
        if (++pThrow->field_0xBC == 60) {
            pThrow->flag_0x58 = 1;
        }
    }
    if (pThrow->throwState == 1 && pThrow->field_0xC4 > 120 &&
        fn_80325144(pLane).z > pData->field_58) {
        pThrow->flag_0xF8 = 1;
        pThrow->flag_0xB4 = 1;
        if ((s32)pLane->field_0x2028 == 1) {
            pThrow->flag_0x58 = 1;
        }
    }

    for (s32 i = 0; i < pLane->pinCount; i++) {
        if (fn_803248F0(pLane->pPinManager->pPinBodies[i]) != 0) {
            fn_8032A0A0(pLane->pPinManager->pPinBodies[i]);
        }
    }
    pLane->pBallSound->set3DPosition(fn_80325144(pLane));

    if (pLane->flag_0x2071) {
        if (!pLane->flag_0x2070) {
            for (s32 i = 0; i < pLane->pinCount; i++) {
                fn_803267C0(pLane->pPinManager->pPinBodies[i])->create();
            }
            pLane->flag_0x2070 = true;
        }
        if (pThrow->throwState == 2) {
            for (s32 i = 0; i < pLane->pinCount; i++) {
                if (fn_803248F0(pLane->pPinManager->pPinBodies[i]) != 0) {
                    nw4r::math::MTX34 mtx = fn_803268F4((u8*)pLane->pPinManager->pPinBodies[i]);
                    f32 depth = -mtx._23;
                    f32 shade;
                    f32 alpha;

                    if (depth <= pData->field_248) {
                        shade = pData->field_250;
                    } else if (depth >= pData->field_24C) {
                        shade = pData->field_254;
                    } else {
                        shade = (pData->field_254 - pData->field_250) *
                                    ((depth - pData->field_248) /
                                     (pData->field_24C - pData->field_248)) +
                                pData->field_250;
                    }
                    if (depth <= pData->field_258) {
                        alpha = pData->field_260;
                    } else if (depth >= pData->field_25C) {
                        alpha = pData->field_264;
                    } else {
                        alpha = (pData->field_264 - pData->field_260) *
                                    ((depth - pData->field_258) /
                                     (pData->field_25C - pData->field_258)) +
                                pData->field_260;
                    }
                    s32 colour = (s32)(255.0f * shade);
                    s32 opacity = (s32)(255.0f * alpha);

                    mtx._03 -= mtx._01 * pData->field_90;
                    mtx._13 -= mtx._11 * pData->field_90;
                    mtx._23 -= mtx._21 * pData->field_90;
                    fn_803267C0(pLane->pPinManager->pPinBodies[i])
                        ->setColor(colour, colour, colour, opacity);
                    fn_803267C0(pLane->pPinManager->pPinBodies[i])->setMtx(mtx);
                    fn_803267C0(pLane->pPinManager->pPinBodies[i])->setDisableCalc(false);
                    fn_803267C0(pLane->pPinManager->pPinBodies[i])->setDisableDraw(false);
                    fn_803267C0(pLane->pPinManager->pPinBodies[i])->update();
                } else {
                    fn_803267C0(pLane->pPinManager->pPinBodies[i])->setDisableCalc(true);
                    fn_803267C0(pLane->pPinManager->pPinBodies[i])->setDisableDraw(true);
                    fn_803267C0(pLane->pPinManager->pPinBodies[i])->update();
                }
            }
        } else {
            for (s32 i = 0; i < pLane->pinCount; i++) {
                fn_803267C0(pLane->pPinManager->pPinBodies[i])->setDisableCalc(true);
                fn_803267C0(pLane->pPinManager->pPinBodies[i])->setDisableDraw(true);
                fn_803267C0(pLane->pPinManager->pPinBodies[i])->update();
            }
        }
    }
    Bowling::UpdateControllerState((u32*)pLane->pRecorder);
}

extern "C" void fn_80329088(Bowling::PinPhysicsBody* pPin, f32 interactionRadius,
                            f32 angularResponseScale, f32 linearDamping, f32 angularDamping);
extern "C" void fn_8032A81C(Bowling::PinPhysicsBody* pPin);
extern "C" void fn_80347FDC(Bowling::PinSetter* pSetter, f32 x, f32 z);
extern "C" void fn_80354B44(Unk803547A4* pRecorder, s32 count);

extern "C" const char lbl_80392B10[12];

/**
 * @brief Sets a lane up: its pins, effects, ball and ball sounds
 *
 * @param pLane Lane context
 * @param kind Kind of lane
 * @param pinCount Number of pins
 * @param laneX Position of the lane across the alley
 * @param pPinSetter Pin setter of the lane
 */
extern "C" void fn_80327858(Bowling::LaneContext* pLane, s32 kind, s32 pinCount, f32 laneX,
                            Bowling::PinSetter* pPinSetter) {
    pLane->laneXOffset = laneX;
    pLane->field_0x2028 = kind;
    pLane->flag_0x2071 = false;
    if (kind == 0 && fn_80327E20(laneX) < 0.01f) {
        pLane->flag_0x2071 = true;
    }
    if (kind == 2) {
        pLane->flag_0x2071 = true;
    }
    Bowling::ThrowContext* pThrow = &pLane->throwContext;
    Bowling::BowlingPhysicsData* pData = &Bowling::gBowlingPhysicsData;
    pLane->flag_0x2070 = false;
    memset(pThrow, 0, sizeof(*pThrow));
    pLane->pBall = NULL;
    pLane->pLaneBvhData = NULL;
    pLane->pinCount = 0;
    fn_80323F30(pLane);

    pLane->pinCount = pinCount;
    pLane->pPinManager = (Bowling::PinManager*)fn_80327E24(pinCount * sizeof(Bowling::PinPhysicsBody*));
    for (s32 i = 0; i < pLane->pinCount; i++) {
        pLane->pPinManager->pPinBodies[i] =
            new (fn_80327E24(sizeof(Bowling::PinPhysicsBody))) Bowling::PinPhysicsBody;
        fn_8032A81C(pLane->pPinManager->pPinBodies[i]);
        fn_80329088(pLane->pPinManager->pPinBodies[i], 10.0f, 0.5f, 1.0f, 0.0f);
    }
    for (s32 i = 0; i < 16; i++) {
        pLane->pHitEffects[i] = new RPSysEffect(lbl_80392B10, 0, 0);
    }

    pLane->flag_0x2078 = !(fn_80327E20(laneX) < 0.01f);
    if (!pLane->flag_0x2078) {
        for (s32 i = 0; i < pLane->pinCount; i++) {
            pLane->pPinHistory[i] = new Bowling::PinPhysicsBody[15];
        }
    }

    pLane->pRecorder = new Unk803547A4;
    fn_80354B44(pLane->pRecorder, 0);
    pLane->pLaneBvhData = new Bowling::LaneBvhData;
    pLane->VF_0x1C();
    pLane->pBall = reinterpret_cast<Bowling::BallBody*>(new RPSportsUtlModelRigid(
        reinterpret_cast<const RPSportsUtlModelRigid::Param&>(pThrow->motion)));
    fn_8032781C((u8*)pLane);
    pLane->pBallSound = new RPBowBallSndObject;
    pLane->field_1EC0 = 0;
    pLane->pPinSetter = pPinSetter;
    fn_80347FDC(pPinSetter, laneX, -pData->field_18);
    fn_80323790();
    pLane->unkPtr_0x202C = NULL;
    pLane->field_0x2074 = -9999.0f;
    pLane->laneStateTarget = 0;
}

// .rodata: the effect name fn_80327858 passes to RPSysEffect, then the 4 zero
// bytes retail keeps after it at the split boundary
extern "C" const char lbl_80392B10[12] = "Bow_pin_hit";
__declspec(section ".rodata") const u32 gap_07_80392B1C_rodata[1] = {0};
