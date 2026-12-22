#include <Pack/RPSports/RPBowScene/RPBow_Entry.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

// Declarations of functions defined in other units
extern "C" void fn_8032889C(void* pObj, f32* pVec);

// Declarations of data defined in this unit
extern const f32 lbl_804C62BC;

/**
 * @brief Object operated on by fn_80338724
 */
struct Unk80338724 {
    // total size: 0x74
    u8 pad_00[0x70];  // offset 0x0, size 0x70
    f32 field_0x70;   // offset 0x70, size 0x4
};

// Extern Data
extern const f32 lbl_804C62E4;
extern const f32 lbl_804C6304;

// Extern Functions
extern "C" void fn_8033C3B0(void* p1, void* p2, void* p3, void* p4, void* p5,
                            void* p6, void* p7, f32 f);

/**
 * @brief Object whose virtual method reads a float
 */
class Unk803394C0V {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual f32* get();
};

/**
 * @brief Object operated on by fn_803394C0
 */
struct Unk803394C0 {
    u8 pad_00[0x18];       // at 0x0
    Unk803394C0V* pVtbl;  // at 0x18
};

/**
 * @brief Third argument of fn_803394C0
 */
struct Unk803394C0Arg5 {
    u8 pad_00[0x14];  // at 0x0
    f32 field_0x14;   // at 0x14
    u8 pad_18[0x74];  // at 0x18
    f32 field_0x8C;   // at 0x8C
    f32 field_0x90;   // at 0x90
    u8 pad_94[0x7C];  // at 0x94
    f32 field_0x110;  // at 0x110
};

/**
 * @brief Chooses the easing value from the object's range
 *
 * @param pObj Object
 * @param p2 Second argument
 * @param p5 Object with the range
 * @param p4 Fourth argument
 * @param p5a Fifth argument
 * @param p6 Sixth argument
 * @param p7 Seventh argument
 * @param f Easing value
 */
extern "C" void fn_803394C0(Unk803394C0* pObj, void* p2,
                            Unk803394C0Arg5* pRange, void* p4, void* p5a,
                            void* p6, void* p7, f32 f) {
    f32 span = lbl_804C62E4 * pRange->field_0x14 -
               (pRange->field_0x8C - pRange->field_0x90) - lbl_804C6304 -
               pRange->field_0x110;

    if (*pObj->pVtbl->get() < -span || *pObj->pVtbl->get() > span) {
        fn_8033C3B0(pObj, p2, pRange, p4, p5a, p6, p7, lbl_804C62BC);
    } else {
        fn_8033C3B0(pObj, p2, pRange, p4, p5a, p6, p7, f);
    }
}

/**
 * @brief Empty constructor
 */
UnkA20::UnkA20() {}

/**
 * @brief Passes a vector built around one float of the object to another function
 *
 * @param pUnk Unknown, not read
 * @param pObj Object to pass on
 * @param pData Object the vector reads
 */
extern "C" void fn_80338724(void* /* unused */, void* pObj, Unk80338724* pData) {
    f32 vec[3];

    vec[1] = pData->field_0x70;
    vec[0] = lbl_804C62BC;
    vec[2] = lbl_804C62BC;
    fn_8032889C(pObj, vec);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80338720() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_8033871C() {}

// ---------------------------------------------------------------------------
// fn_803381DC
// ---------------------------------------------------------------------------

#include <egg/gfxe/eggDrawGX.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

extern "C" void fn_80329350(void* pObj);
extern "C" void fn_80329658(Bowling::PinPhysicsBody* pPin, bool b0, bool b1,
                            bool b2);
extern "C" void fn_80323A60(void* pLane, void* pData);
extern "C" void fn_801C3ABC(f32 x, f32 y, f32 z);
extern "C" void fn_801C3AD0(u32 color, s32 num, s32 zMode);
extern "C" void fn_801C3AB8();

extern u8 lbl_804BCE80[];

namespace Bowling {
void fn_803345F0(LaneContext* pLane);
}

/**
 * @brief The global work block lbl_804BCE80, as fn_803381DC reads it
 */
struct Unk804BCE80 {
    u8 flag_00;                // at 0x0
    u8 flag_01;                // at 0x1
    u8 flag_02;                // at 0x2
    u8 pad_03[0x10 - 0x3];      // at 0x3
    f32 field_0x10;            // at 0x10
    f32 field_0x14;            // at 0x14
    u8 pad_18[0x40 - 0x18];     // at 0x18
    f32 field_0x40;            // at 0x40
};

/**
 * @brief Lane object as fn_803381DC sees it
 *
 * TODO(fork): the lane is declared twice in bowling.h (LaneContext and Unk803CA770);
 * this unit needs the second one's fields and the first one's fn_803345F0.
 */
struct Unk803381DC {
    u8 pad_00[0x4];                              // at 0x0
    Bowling::PinManager* pPinManager;            // at 0x4
    Bowling::LaneBvhData* pLaneBvhData;           // at 0x8
    u8 pad_0C[0x8];                              // at 0xC
    int pinCount;                                // at 0x14
    u8 pad_18[0x209C - 0x18];                     // at 0x18
    f32 field_0x209C;                            // at 0x209C
    u8 pad_20A0[0x8];                            // at 0x20A0
    u8 field_0x20A8;                             // at 0x20A8
    u8 pad_20A9[0x3];                            // at 0x20A9
    f32 field_0x20AC;                            // at 0x20AC
    f32 field_0x20B0;                            // at 0x20B0
    u8 pad_20B4[0x14];                           // at 0x20B4
    f32 field_0x20C8;                            // at 0x20C8
    u8 pad_20CC[0x18];                           // at 0x20CC
    f32 field_0x20E4;                            // at 0x20E4
    f32 field_0x20E8;                            // at 0x20E8
    f32 field_0x20EC;                            // at 0x20EC
    f32 field_0x20F0;                            // at 0x20F0
    u8 field_0x20F4;                             // at 0x20F4
    u8 field_0x20F5;                             // at 0x20F5
    u8 field_0x20F6;                             // at 0x20F6
    u8 field_0x20F7;                             // at 0x20F7
    Bowling::CollisionTriangleState field_0x20F8[2][12]; // at 0x20F8
};

/**
 * @brief Draws the lane markers and the pin spheres
 *
 * @param pLane Lane object
 */
extern "C" void fn_803381DC(Unk803381DC* pLane) {
    Unk804BCE80* pData = (Unk804BCE80*)lbl_804BCE80;

    fn_80329350(pLane->pLaneBvhData);

    for (int i = 0; i < pLane->pinCount; i++) {
        Bowling::PinPhysicsBody* pPin = pLane->pPinManager->pPinBodies[i];
        if (pPin->isActive) {
            fn_80329658(pPin, pData->flag_00 != 0, pData->flag_01 != 0,
                        pData->flag_02 != 0);
        }
    }

    Bowling::fn_803345F0((Bowling::LaneContext*)pLane);
    fn_80323A60(pLane, pData);

    if (pLane->field_0x20A8) {
        f32 f28 = pLane->field_0x209C;

        fn_801C3AD0(0x8080FF80, 4, 1);
        fn_801C3ABC(-f28, 0.0f, 0.0f);
        fn_801C3ABC(-f28, 0.0f, -300.0f);
        fn_801C3ABC(-f28, 10.0f, 0.0f);
        fn_801C3ABC(-f28, 10.0f, -300.0f);
        fn_801C3AB8();

        fn_801C3AD0(0x8080FF80, 4, 1);
        fn_801C3ABC(f28, 0.0f, 0.0f);
        fn_801C3ABC(f28, 10.0f, 0.0f);
        fn_801C3ABC(f28, 0.0f, -300.0f);
        fn_801C3ABC(f28, 10.0f, -300.0f);
        fn_801C3AB8();

        f28 = 50.0f;

        fn_801C3AD0(0x8080FF80, 4, 1);
        fn_801C3ABC(-f28, 0.0f, pData->field_0x40);
        fn_801C3ABC(-f28, 5.0f, pData->field_0x40);
        fn_801C3ABC(f28, 0.0f, pData->field_0x40);
        fn_801C3ABC(f28, 5.0f, pData->field_0x40);
        fn_801C3AB8();

        fn_801C3AD0(0x80FF8080, 4, 1);
        fn_801C3ABC(-f28, 0.0f, pData->field_0x10);
        fn_801C3ABC(-f28, 5.0f, pData->field_0x10);
        fn_801C3ABC(f28, 0.0f, pData->field_0x10);
        fn_801C3ABC(f28, 5.0f, pData->field_0x10);
        fn_801C3AB8();

        fn_801C3AD0(0x80FFFF80, 4, 1);
        fn_801C3ABC(-f28, 0.0f, pLane->field_0x20C8);
        fn_801C3ABC(-f28, 5.0f, pLane->field_0x20C8);
        fn_801C3ABC(f28, 0.0f, pLane->field_0x20C8);
        fn_801C3ABC(f28, 5.0f, pLane->field_0x20C8);
        fn_801C3AB8();

    nw4r::math::VEC3 vec(-1.0f, 1.0f, -1.0f);
    nw4r::math::VEC3Normalize(&vec, &vec);

    for (int outer = 0; outer < 2; outer++) {
        for (int inner = 0; inner < 12; inner++) {
            Bowling::CollisionTriangleState* pTri =
                &pLane->field_0x20F8[outer][inner];
            f32 dot = nw4r::math::VEC3Dot(&pTri->cross0, &vec);
            if (dot < 0.0f) {
                dot = 0.0f;
            }
            int c = (int)(255.0f * (0.7f * dot + 0.3f));
            fn_801C3AD0(0x80000000 | c | (c << 8) | (c << 16), 3, 1);
            fn_801C3ABC(pTri->vec0.x, pTri->vec0.y, pTri->vec0.z);
            fn_801C3ABC(pTri->vec1.x, pTri->vec1.y, pTri->vec1.z);
            fn_801C3ABC(pTri->vec2.x, pTri->vec2.y, pTri->vec2.z);
            fn_801C3AB8();
        }
    }

    f32 f = 0.5f * pData->field_0x14 + pLane->field_0x20AC;
    fn_801C3AD0(0x80FFFF80, 4, 1);
    fn_801C3ABC(f, 0.0f, 0.0f);
    fn_801C3ABC(f, 0.0f, -300.0f);
    fn_801C3ABC(f, 10.0f, 0.0f);
    fn_801C3ABC(f, 10.0f, -300.0f);
    fn_801C3AB8();

    f = 0.5f * pData->field_0x14 + pLane->field_0x20B0;
    fn_801C3AD0(0x80FFFF80, 4, 1);
    fn_801C3ABC(f, 0.0f, 0.0f);
    fn_801C3ABC(f, 0.0f, -300.0f);
    fn_801C3ABC(f, 10.0f, 0.0f);
    fn_801C3ABC(f, 10.0f, -300.0f);
    fn_801C3AB8();
    }

    EGG::DrawGX::BeginDrawSphere();

    for (int i = 0; i < 2; i++) {
        nw4r::math::MTX34 mtx;
        PSMTXIdentity(mtx);

        f32 s = pLane->field_0x20F0;
        nw4r::math::VEC3 scale(s, s, s);
        nw4r::math::MTX34Scale(&mtx, &scale, &mtx);

        f32 x = pLane->field_0x20E4;
        if (i != 0) {
            x = -x;
        }
        nw4r::math::VEC3 trans(x, pLane->field_0x20E8, pLane->field_0x20EC);
        nw4r::math::MTX34Trans(&mtx, &trans, &mtx);

        GXColor color;
        color.r = pLane->field_0x20F4;
        color.g = pLane->field_0x20F5;
        color.b = pLane->field_0x20F6;
        color.a = pLane->field_0x20F7;

        EGG::DrawGX::DrawDLWorld(EGG::DrawGX::DL_SPHERE_8X16, mtx, color);
    }
}

// ---------------------------------------------------------------------------
// fn_80339E5C
// ---------------------------------------------------------------------------

extern "C" void fn_80328918(Bowling::PinPhysicsBody* pPin,
                            nw4r::math::VEC3* pVec);
extern "C" void fn_803281C4(Bowling::PinPhysicsBody* pPin,
                           nw4r::math::VEC3* pPoint, nw4r::math::VEC3* pNormal,
                           int arg, int arg2, f32 f);
extern "C" void fn_80316070(void* pSnd, u8 arg, f32 f);

extern u8 lbl_804C62B8;
extern u8 lbl_804C62B9;
extern u8 lbl_804C62BA;

/**
 * @brief Resolves the pin slices against the lane and the ball
 *
 * Called with the lane, one pin body, the physics data and three transforms.
 *
 * TODO(fork): 3D% big: the collision-response part is reconstructed from the
 * assembly, the last block is approximate.
 */
extern "C" void fn_80339E5C(Bowling::LaneContext* pLane,
                           Bowling::PinPhysicsBody* pPin,
                           Bowling::BowlingPhysicsData* pData, void* /* unused */,
                           nw4r::math::MTX34* pMtx, nw4r::math::MTX34* pPrevMtx,
                           nw4r::math::MTX34* pInvMtx) {
    f32 half = 0.5f * pData->field_14;
    f32 cast = pData->field_8C - pData->field_90;

    EGG::Vector3f axes[3];
    axes[0].set(0.0f, 1.0f, 0.0f);
    axes[1].set(1.0f, 0.0f, 0.0f);
    axes[2].set(-1.0f, 0.0f, 0.0f);

    EGG::Vector3f offsets[3];
    offsets[0].set(0.0f, 0.0f, 0.0f);
    offsets[1].set(-half, 0.0f, 0.0f);
    offsets[2].set(half, 0.0f, 0.0f);

    f32 scales[3];
    scales[0] = pData->field_9C;
    scales[1] = pLane->field_0x2094;
    scales[2] = pLane->field_0x2094;

    u8 flags[3];
    flags[0] = lbl_804C62B8;
    flags[1] = lbl_804C62B9;
    flags[2] = lbl_804C62BA;

    if (pPin->position.x < cast - half) {
        flags[1] = 1;
    }
    if (pPin->position.x > half - cast) {
        flags[2] = 1;
    }

    EGG::Vector3f vPin(pPin->position.x, pPin->position.y, pPin->position.z);
    EGG::Vector3f diff = *pLane->pBall->GetPosition() - vPin;
    if (PSVECMag(diff) < 1.5f + (pData->field_110 + cast)) {
        scales[1] = 1.0f;
        scales[2] = 1.0f;
    }

    EGG::Vector3f up(0.0f, 1.0f, 0.0f);

    for (int i = 0; i < 3; i++) {
        if (flags[i] == 0) {
            continue;
        }

        EGG::Vector3f vAxis = axes[i];
        EGG::Vector3f vOffset = offsets[i];

        EGG::Vector3f vNormal;
        VEC3TransformNormal((nw4r::math::VEC3*)&vNormal, pInvMtx,
                            (const nw4r::math::VEC3*)&vAxis);

        EGG::Vector3f vCross;
        if (up.dot(vNormal) < 0.999999f) {
            PSVECCrossProduct(up, vNormal, vCross);
            PSVECNormalize(vCross, vCross);
        } else {
            vCross.set(1.0f, 0.0f, 0.0f);
        }

        EGG::Vector3f vSide;
        PSVECCrossProduct(up, vCross, vSide);
        PSVECNormalize(vSide, vSide);

        for (int k = 0; k < 11; k += 2) {
            int count = (k == 0) ? 2 : 1;

            for (int j = 0; j < count; j++) {
                f32 radius = pPin->unkPtr_0x254[k];

                EGG::Vector3f pos;
                if (j != 0) {
                    pos = pLane->field_0x2954[k] - vSide * radius;
                } else {
                    pos = pLane->field_0x2954[k] + vSide * radius;
                }

                EGG::Vector3f point;
                PSMTXMultVec(*pMtx, pos, point);

                EGG::Vector3f d = point - vOffset;
                f32 dist = -d.dot(vAxis);

                if (dist <= 0.0f) {
                    continue;
                }

                EGG::Vector3f point2;
                PSMTXMultVec(*pPrevMtx, pos, point2);

                EGG::Vector3f delta = point - point2;
                EGG::Vector3f shift = vAxis * dist;
                EGG::Vector3f scaled = shift * pData->field_154;
                fn_80328918(pPin, (nw4r::math::VEC3*)&scaled);

                f32 dist2 = -delta.dot(vAxis);
                if (dist2 < 0.0f) {
                    continue;
                }
                if (dist2 < dist) {
                    dist2 = dist;
                }

                EGG::Vector3f normal =
                    vAxis * (dist2 * scales[i] + pData->field_98);
                fn_803281C4(pPin, (nw4r::math::VEC3*)&point,
                            (nw4r::math::VEC3*)&normal, 1, 1, pData->field_F8);

                if (pPin->flag_0x26A == 0 && pData->field_246 != 0 && k != 0) {
                    f32 ratio = (dist2 - pData->field_22C) /
                                (pData->field_230 - pData->field_22C);
                    if (ratio > 0.0f) {
                        if (ratio > 1.0f) {
                            ratio = 1.0f;
                        }
                        fn_80316070(pPin->unkPtr_0x298, pLane->flag_0x2078,
                                    ratio);
                        pPin->flag_0x26A = 1;
                    }
                }

                if (i == 0) {
                    EGG::Vector3f dir = delta;
                    dir.y = 0.0f;

                    if (dir.x * dir.x + dir.z * dir.z != 0.0f) {
                        EGG::Vector3f n(-dir.x, -dir.y, -dir.z);
                        PSVECNormalize(n, n);

                        f32 f = pData->field_A0 * dist2;
                        EGG::Vector3f push = n * f;

                        if (n.x * n.x + n.y * n.y >
                            dir.x * dir.x + dir.z * dir.z) {
                            EGG::Vector3f raw(-dir.x, -dir.y, -dir.z);
                            fn_803281C4(pPin, (nw4r::math::VEC3*)&point,
                                        (nw4r::math::VEC3*)&raw, 1, 1,
                                        pData->field_A4);
                        } else {
                            fn_803281C4(pPin, (nw4r::math::VEC3*)&point,
                                        (nw4r::math::VEC3*)&push, 1, 1,
                                        pData->field_A4);
                        }
                    }
                }
            }
        }
    }
}
