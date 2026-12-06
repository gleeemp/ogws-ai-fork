#include <types.h>

struct W12 {
    u32 w[12];
};

// Functions defined in other units
extern "C" void fn_801C3AB8(void);
extern "C" void fn_801C3ABC(void);
extern "C" void fn_801C3250(u8* pA, u8* pB, u8* pC);
struct S20 {
    u32 w;
    f32 f0, f1, f2, f3, f4, f5, f6;
};

extern "C" void fn_80323ECC(S20* pDst, S20* pSrc);
struct F32x3 { f32 x, y, z; };

extern "C" void fn_803250BC(F32x3* pDst, F32x3* pSrc) __attribute__((never_inline));
extern "C" u8* fn_80325608(u8* p, W12* pSrc);
extern "C" f32 fabsf(f32 x);
extern "C" f32 PSVECMag(f32* p);
extern "C" void PSMTXIdentity(u8* p);

// Data from other units
extern "C" u8* spInstance__13RPSndAudioMgr;

extern "C" u8* fn_80326A34(u8* p, s32* pSrc);

extern "C" u8 gBowlingPhysicsData__7Bowling[];

extern "C" u8* fn_80323A58(u8* p) { return p; }

extern "C" f32* fn_80323A5C(f32* p) { return p; }

extern "C" void fn_80323D04(void) {
    fn_801C3AB8();
}

extern "C" void fn_80323D08(void) {
    fn_801C3ABC();
}

extern "C" f32 lbl_804C5EFC;
extern "C" f32 lbl_804C5F28;
extern "C" f32 lbl_804C5F2C;

extern "C" void fn_80323D0C(void* unused, f32 f, u8* p, f32* pOut0, f32* pOut1) {
    (void)unused;
    if (f > 0.0f) {
        *pOut0 = *(f32*)(p + 0x26C);
        *pOut1 = *(f32*)(p + 0x294);
    }
    if (f > 0.0f || f < lbl_804C5F28) {
        *pOut0 = 0.0f;
        *pOut1 = 0.0f;
    } else {
        f32 s = f / lbl_804C5F28 * lbl_804C5F2C;
        s32 i = (s32)s;
        f32 r = s - (f32)i;
        f32 a = *(f32*)(p + 0x26C + i * 4);
        f32 b = *(f32*)(p + 0x26C + (i + 1) * 4);
        *pOut0 = r * (b - a) + a;
        f32 c = *(f32*)(p + 0x294 + i * 4);
        f32 d = *(f32*)(p + 0x294 + (i + 1) * 4);
        *pOut1 = r * (d - c) + c;
    }
}

extern "C" void fn_80323F10(u8* p, f32 value);
extern "C" void fn_80323F18(u8* p, f32 value);
extern "C" void fn_80323F20(u8* p, f32 value);
extern "C" void fn_80323F28(u8* p, f32 value);
extern "C" void fn_80323EC4(u8* pDst, u8* pSrc);
extern "C" u8* fn_80324AC0(u8* p);
extern "C" void fn_80324AA8(u8* p);
extern "C" void fn_80324AA0(u8* p, u32 value);
extern "C" void fn_80324A54(s32* p, s32 i);
extern "C" s32 fn_803248F0(u8* p);
extern "C" s32 fn_8032498C(u8* p);

#pragma dont_inline on
extern "C" void fn_80323EC4(u8* pDst, u8* pSrc) {
    fn_80323ECC((S20*)(pDst + 0x60), (S20*)pSrc);
}

extern "C" void fn_80323DD0(u8* p) {
    *(f32*)(p + 0x1F7C) = *(f32*)(gBowlingPhysicsData__7Bowling + 0x108);
    *(f32*)(p + 0x1F80) = *(f32*)(gBowlingPhysicsData__7Bowling + 0x10C);
    *(f32*)(p + 0x1F84) = *(f32*)(gBowlingPhysicsData__7Bowling + 0x110);
    *(f32*)(p + 0x1F8C) = *(f32*)(gBowlingPhysicsData__7Bowling + 0x114);
    *(f32*)(p + 0x1F90) = *(f32*)(gBowlingPhysicsData__7Bowling + 0x118);
    *(f32*)(p + 0x1F58) = *(f32*)(gBowlingPhysicsData__7Bowling + 0x11C);
    *(f32*)(p + 0x1F74) = *(f32*)(gBowlingPhysicsData__7Bowling + 0x128);
    for (s32 i = 0; i < *(s32*)(p + 0x14); i++) {
        fn_80323F28(*(u8**)(*(u8**)(p + 4) + i * 4),
                    *(f32*)(gBowlingPhysicsData__7Bowling + 0x74));
        fn_80323F20(*(u8**)(*(u8**)(p + 4) + i * 4),
                    *(f32*)(gBowlingPhysicsData__7Bowling + 0x78));
        fn_80323F18(*(u8**)(*(u8**)(p + 4) + i * 4),
                    *(f32*)(gBowlingPhysicsData__7Bowling + 0x7C));
        fn_80323F10(*(u8**)(*(u8**)(p + 4) + i * 4),
                    *(f32*)(gBowlingPhysicsData__7Bowling + 0x80));
    }
    if (*(u32*)(p + 0x18) != 0) {
        fn_80323EC4(*(u8**)(p + 0x18), p + 0x1F78);
    }
}

extern "C" void fn_80324994__7BowlingFPQ27Bowling9PinStatusPQ27Bowling11LaneContext(u8* pDst, u8* pLane) {
    fn_80324AC0(pDst);
    fn_80324AA8(pDst);
    fn_80324AA0(pDst, *(u32*)(pLane + 0x14));
    if (*(u32*)(pLane + 0x1FFC) == 0) {
        for (s32 i = 0; i < *(s32*)(pLane + 0x14); i++) {
            if (fn_803248F0(*(u8**)(*(u8**)(pLane + 4) + i * 4)) != 0 &&
                fn_8032498C(*(u8**)(*(u8**)(pLane + 4) + i * 4)) == 0) {
                fn_80324A54((s32*)pDst, i);
            }
        }
    }
}
#pragma dont_inline off

extern "C" void fn_80323F10(u8* p, f32 value) {
    *(f32*)(p + 0xF0) = value;
}

extern "C" void fn_80323F18(u8* p, f32 value) {
    *(f32*)(p + 0xF4) = value;
}

extern "C" void fn_80323F20(u8* p, f32 value) {
    *(f32*)(p + 0xEC) = value;
}

extern "C" void fn_80323F28(u8* p, f32 value) {
    *(f32*)(p + 0x58) = value;
}

extern "C" u8* fn_803248E8(u8* p) {
    return p + 0xFC;
}

extern "C" s32 fn_803248F0(u8* p) {
    return p[0x251];
}

extern "C" s32 fn_8032498C(u8* p) {
    return p[0x250];
}


extern "C" void fn_80324AA0(u8* p, u32 value) {
    *(u32*)(p + 0x10) = value;
}

extern "C" u8 fn_80324B10__7BowlingFPQ27Bowling11LaneContext(u8* p) {
    return p[0x1F50];
}

#pragma dont_inline on
extern "C" void fn_803250B4(u8* pDst, u8* pSrc) {
    fn_803250BC((F32x3*)(pDst + 0xE0), (F32x3*)pSrc);
}
#pragma dont_inline off

extern "C" u8* fn_803256BC(u8* p) {
    return p + 0xE0;
}

extern "C" u32 fn_803267C0(u8* p) {
    return *(u32*)(p + 0x2A0);
}

extern "C" u32 fn_803267C8(void) {
    return 0;
}

extern "C" u8 fn_803267D0(u8* p) {
    return p[0x2A8];
}

extern "C" u8 fn_803267EC(u8* p) {
    return p[0x29C];
}

extern "C" u8 fn_803267F4(u8* p) {
    return p[0x290];
}

extern "C" void fn_803267FC(u8* p, u8 value) {
    p[0x251] = value;
}

extern "C" u8* fn_80326804(u8* p) {
    return p + 4;
}

extern "C" u8* fn_8032685C(u8* p);

#pragma dont_inline on
extern "C" void fn_8032680C(u8* p, W12* pSrc) {
    fn_80325608(p + 0x138, pSrc);
}

namespace nw4r {
namespace math {
struct MTX34 {
    typedef f32 (*MtxRef)[4];
    typedef const f32 (*MtxRefConst)[4];
    f32 mtx[3][4];
    MTX34(f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
    operator MtxRefConst() const;
};
} // namespace math
} // namespace nw4r

extern "C" u32 PSMTXInverse(const f32 (*src)[4], f32 (*dst)[4]);

extern "C" void fn_80326814(u8* p, nw4r::math::MTX34* mtx) {
    PSMTXInverse(*mtx, (f32 (*)[4])fn_8032685C(p));
}
#pragma dont_inline off

extern "C" u8* fn_8032685C(u8* p);

extern "C" u8* fn_8032685C(u8* p) { return p; }

extern "C" nw4r::math::MTX34 fn_803268F4(u8* p) {
    return nw4r::math::MTX34(
        *(f32*)(p + 0x5C), *(f32*)(p + 0x68), *(f32*)(p + 0x74), *(f32*)(p + 0x4),
        *(f32*)(p + 0x60), *(f32*)(p + 0x6C), *(f32*)(p + 0x78), *(f32*)(p + 0x8),
        *(f32*)(p + 0x64), *(f32*)(p + 0x70), *(f32*)(p + 0x7C), *(f32*)(p + 0xC));
}

extern "C" u8* fn_803268E4(u8* p) {
    return p + 0x108;
}

extern "C" void fn_803268EC(u8* p, u8 value) {
    p[0x250] = value;
}

extern "C" void fn_80326954(void) {}

extern "C" void fn_80326AF0(void) {}

extern "C" u8* fn_80327200(u8* p) {
    return p + 0x60;
}

extern "C" u32 fn_80327208(u8* p) {
    return *(u32*)(p + 0x2B0);
}

extern "C" void fn_80327210(u8* p, u32 value) {
    *(u32*)(p + 0x80) = value;
}

extern "C" f32 fn_80327E20(f32 x) {
    return fabsf(x);
}

extern "C" u32 fn_80327E10(u8* p) {
    return *(u32*)(p + 0x5A4);
}

extern "C" u8* fn_80327E18(void) {
    return spInstance__13RPSndAudioMgr;
}

extern "C" void fn_803267D8(u8* p, f32 a, f32 b, f32 c, f32 d) {
    *(f32*)(p + 0x27C) = a;
    *(f32*)(p + 0x280) = b;
    *(f32*)(p + 0x284) = c;
    *(f32*)(p + 0x288) = d;
}

extern "C" void fn_80324AA8(u8* p) {
    *(u32*)(p + 0xC) = 0;
    *(u32*)(p + 8) = 0;
    *(u32*)(p + 4) = 0;
    *(u32*)(p + 0) = 0;
}

extern "C" void fn_80324AF4(u8* p, u32 value);

extern "C" void fn_80324AF4(u8* p, u32 value) {
    *(u32*)(p + 0x10) = value;
    *(u32*)(p + 0xC) = 0xFFFFFFFF;
    *(u32*)(p + 8) = 0xFFFFFFFF;
    *(u32*)(p + 4) = 0xFFFFFFFF;
    *(u32*)(p + 0) = 0xFFFFFFFF;
}

extern "C" void fn_80327798(u8* p, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    *(f32*)(p + 0x0) = a;
    *(f32*)(p + 0x4) = b;
    *(f32*)(p + 0x8) = c;
    *(f32*)(p + 0xC) = d;
    *(f32*)(p + 0x10) = e;
    *(f32*)(p + 0x14) = f;
}

extern "C" void fn_803250BC(F32x3* pDst, F32x3* pSrc) {
    f32 a = pSrc->x;
    f32 b = pSrc->y;
    f32 c = pSrc->z;
    pDst->x = a;
    pDst->y = b;
    pDst->z = c;
}

extern "C" void fn_803271E4(u32* pDst, u32* pSrc) {
    u32 a, b, c;
    c = pSrc[2];
    b = pSrc[1];
    a = pSrc[0];
    pDst[0] = a;
    pDst[1] = b;
    pDst[2] = c;
}

extern "C" void fn_803274A4(u32* pDst, u32* pSrc) {
    u32 a, b, c, d, e;
    e = pSrc[4];
    d = pSrc[3];
    c = pSrc[2];
    b = pSrc[1];
    a = pSrc[0];
    pDst[0] = a;
    pDst[1] = b;
    pDst[2] = c;
    pDst[3] = d;
    pDst[4] = e;
}

extern "C" f32 fn_80326AD8(u8* p, s32 i) {
    return *(f32*)(p + i * 4);
}

extern "C" u8* fn_80326AE4(u8* p, s32 i) {
    return p + i * 4;
}

extern "C" u8* fn_80327E04(u8* p, s32 i) {
    return p + i * 0x28;
}

extern "C" void fn_80325638(W12* pDst, W12* pSrc);

#pragma dont_inline on
extern "C" u8* fn_80325608(u8* p, W12* pSrc) {
    fn_80325638((W12*)p, pSrc);
    return p;
}

extern "C" u8* fn_80324AC0(u8* p) {
    fn_80324AF4(p, 10);
    return p;
}
#pragma dont_inline off

extern "C" void fn_80326A64(s32* pDst, s32* pSrc);

extern "C" u8* fn_80326A34(u8* p, s32* pSrc) {
    fn_80326A64((s32*)p, pSrc);
    return p;
}

#pragma dont_inline on
extern "C" u8* fn_803274D0(u8* p) {
    PSMTXIdentity(fn_8032685C(p));
    return p;
}

extern "C" void fn_80326970(u8* pDst, u8* pSrc) {
    fn_80323ECC((S20*)(pDst + 0x60), (S20*)pSrc);
    fn_80326A34(pDst + 0x80, (s32*)(pSrc + 0x20));
    fn_80326A34(pDst + 0xB0, (s32*)(pSrc + 0x50));
    fn_803250BC((F32x3*)(pDst + 0xE0), (F32x3*)(pSrc + 0x80));
    *(f32*)(pDst + 0xEC) = *(f32*)(pSrc + 0x8C);
    fn_803250BC((F32x3*)(pDst + 0xF0), (F32x3*)(pSrc + 0x90));
    fn_803250BC((F32x3*)(pDst + 0x10), (F32x3*)(pSrc + 0x9C));
    fn_803250BC((F32x3*)(pDst + 0x1C), (F32x3*)(pSrc + 0xA8));
    fn_803250BC((F32x3*)(pDst + 0x28), (F32x3*)(pSrc + 0xB4));
    fn_803250BC((F32x3*)(pDst + 0x34), (F32x3*)(pSrc + 0xC0));
    fn_803250BC((F32x3*)(pDst + 0x40), (F32x3*)(pSrc + 0xCC));
    fn_803250BC((F32x3*)(pDst + 0x4C), (F32x3*)(pSrc + 0xD8));
    *(f32*)(pDst + 0x58) = *(f32*)(pSrc + 0xE4);
}
#pragma dont_inline off

#pragma dont_inline on
extern "C" f32 fn_803255E4(f32* p) {
    return PSVECMag(fn_80323A5C(p));
}
#pragma dont_inline off

extern "C" u8 lbl_804AA218[0x12000];
extern u8* lbl_804BF9B8;

extern "C" void fn_80327E50(void) {
    lbl_804BF9B8 = lbl_804AA218;
}

extern "C" f32 fn_80327E60(void) {
    return *(f32*)(gBowlingPhysicsData__7Bowling + 0x90);
}

extern "C" void __construct_array(void* p, void* fn, s32 a, s32 b, s32 c);
extern "C" void fn_80327E90(void);
extern "C" u8 lbl_804AA0B8[];

extern "C" void fn_80327E70(void) {
    __construct_array(lbl_804AA0B8, (void*)fn_80327E90, 0, 0x58, 4);
}

extern "C" s32 fn_80324548(u8* unused, u8* p1, u8* p2, u8* p3, f32 f) {
    (void)unused;
    f32 t = (*(f32*)(p3 + 8) - *(f32*)(p1 + 8)) *
            (*(f32*)(p2 + 0) / *(f32*)(p2 + 8));
    f32 v = t + *(f32*)(p1 + 0);
    return v < (*(f32*)(p3 + 0) + f);
}

extern "C" void fn_803271D4(u8* pA, u8* pB) {
    fn_801C3250(pA, pB + 0x80, pB + 0xE0);
}

extern "C" f32 lbl_804C5EFC;

extern "C" void fn_80326958(u8* p) {
    f32 c = lbl_804C5EFC;
    *(u32*)(p + 0x40) = 0;
    *(u32*)(p + 0x3C) = 0;
    *(f32*)(p + 0x48) = c;
}

namespace nw4r {
namespace math {
struct VEC3 {
    f32 x, y, z;
    VEC3();
    VEC3(f32 a, f32 b, f32 c);
    VEC3& operator=(const VEC3& rOther);
};
} // namespace math
} // namespace nw4r

extern "C" nw4r::math::VEC3 fn_803250D8(u8* p) {
    return nw4r::math::VEC3(*(f32*)(p + 0x1F04), *(f32*)(p + 0x1F14),
                           *(f32*)(p + 0x1F24));
}

extern "C" nw4r::math::VEC3 fn_803250E8(u8* p) {
    return nw4r::math::VEC3(*(f32*)(p + 0x1F00), *(f32*)(p + 0x1F10),
                           *(f32*)(p + 0x1F20));
}

extern "C" nw4r::math::VEC3 fn_803250F8(u8* p) {
    return nw4r::math::VEC3(*(f32*)(p + 0x1EFC), *(f32*)(p + 0x1F0C),
                           *(f32*)(p + 0x1F1C));
}

extern "C" nw4r::math::VEC3 fn_80325144(u8* p) {
    return nw4r::math::VEC3(*(f32*)(p + 0x1F08), *(f32*)(p + 0x1F18),
                           *(f32*)(p + 0x1F28));
}

extern "C" nw4r::math::VEC3 fn_80325098(f32* p) {
    return nw4r::math::VEC3(-p[0], -p[1], -p[2]);
}

extern "C" u8* fn_80325108(u8* p, f32* q) {
    new (p) nw4r::math::VEC3(q[0], q[1], q[2]);
    return p;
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

extern "C" void fn_80323ECC(S20* __restrict pDst, S20* __restrict pSrc) {
    *pDst = *pSrc;
}

extern "C" s32 fn_80327504(s32* p, s32 i) {
    return (p[i / 30] & (1 << (i % 30))) != 0;
}

extern "C" s32 UpdatePinSetter__7BowlingFPQ27Bowling11LaneContext(u8* p);
extern "C" void fn_803256C4(u8* p, u8* pPhysics);

extern "C" void fn_80327218__7BowlingFPQ27Bowling11LaneContext(u8* p) {
    if (UpdatePinSetter__7BowlingFPQ27Bowling11LaneContext(p) != 0) {
        fn_803256C4(p, gBowlingPhysicsData__7Bowling);
    }
}

namespace EGG {
struct Vector3f {
    f32 x, y, z;
    ~Vector3f();
};
} // namespace EGG

#pragma dont_inline on
extern "C" void fn_80327184(u8* p, void* pArg) {
    EGG::Vector3f vec;
    fn_801C3250((u8*)&vec, p + 0xB0, (u8*)pArg);
    fn_803250BC((F32x3*)(p + 0xE0), (F32x3*)&vec);
}
#pragma dont_inline off

extern "C" void fn_803248CC(u8* pDst, u8* pSrc, f32 scale);

extern "C" nw4r::math::VEC3 fn_80324878(u8* pSrc, f32 scale) {
    nw4r::math::VEC3 v;
    fn_803248CC((u8*)&v, pSrc, scale);
    return v;
}

extern "C" void PSVECNormalize(f32* pSrc, f32* pDst);
#pragma dont_inline on
extern "C" u8* fn_80323A00(u8* pOut, f32* pVec) {
    u8* p = fn_80323A58(pOut);
    PSVECNormalize(fn_80323A5C(pVec), (f32*)p);
    return pOut;
}
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_80326A64(s32* pDst, s32* pSrc) {
    for (s32 i = 0; i < 12; i++) {
        f32 v = fn_80326AD8((u8*)pSrc, i);
        *(f32*)fn_80326AE4((u8*)pDst, i) = v;
    }
}
#pragma dont_inline off

extern "C" u8* fn_80326FE8(u8* pDst, u8* pSrc) {
    f32 f0 = *(f32*)(pSrc + 8);
    f32 f1 = *(f32*)(pSrc + 4);
    u32 w = *(u32*)(pSrc + 0);
    *(u32*)(pDst + 0) = w;
    *(f32*)(pDst + 4) = f1;
    *(f32*)(pDst + 8) = f0;
    fn_803250BC((F32x3*)(pDst + 0xC), (F32x3*)(pSrc + 0xC));
    f32 t0 = *(f32*)(pSrc + 0x1C);
    f32 t1 = *(f32*)(pSrc + 0x18);
    *(f32*)(pDst + 0x18) = t1;
    *(f32*)(pDst + 0x1C) = t0;
    return pDst;
}

extern "C" void fn_803547A4(u8* a, u8* b, u8* c, nw4r::math::VEC3* pVec);

extern "C" void fn_8032711C(u8* a, u8* b, u8* c) {
    nw4r::math::VEC3 v(lbl_804C5EFC, lbl_804C5EFC, lbl_804C5EFC);
    fn_803547A4(a, b, c, &v);
}

extern "C" void fn_80325638(W12* pDst, W12* __restrict pSrc) {
    *pDst = *pSrc;
}

extern "C" void fn_80326860(W12* pDst, W12* __restrict pSrc) {
    *pDst = *pSrc;
}

#pragma dont_inline on
extern "C" s32 fn_803248F8(u8* p) {
    s32 offset = 0;
    s32 count = 0;
    s32 i = 0;
    while (i < *(s32*)(p + 0x14)) {
        if (fn_803248F0((u8*)*(u32*)(*(u8**)(p + 4) + offset)) != 0 &&
            fn_8032498C((u8*)*(u32*)(*(u8**)(p + 4) + offset)) != 0) {
            count++;
        }
        offset += 4;
        i++;
    }
    return count;
}
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_80327054(u8* pSrc, u8* pDst) {
    fn_80323ECC((S20*)pDst, (S20*)(pSrc + 0x60));
    fn_80326A34(pDst + 0x20, (s32*)(pSrc + 0x80));
    fn_80326A34(pDst + 0x50, (s32*)(pSrc + 0xB0));
    fn_803250BC((F32x3*)(pDst + 0x80), (F32x3*)(pSrc + 0xE0));
    *(f32*)(pDst + 0x8C) = *(f32*)(pSrc + 0xEC);
    fn_803250BC((F32x3*)(pDst + 0x90), (F32x3*)(pSrc + 0xF0));
    fn_803250BC((F32x3*)(pDst + 0x9C), (F32x3*)(pSrc + 0x10));
    fn_803250BC((F32x3*)(pDst + 0xA8), (F32x3*)(pSrc + 0x1C));
    fn_803250BC((F32x3*)(pDst + 0xB4), (F32x3*)(pSrc + 0x28));
    fn_803250BC((F32x3*)(pDst + 0xC0), (F32x3*)(pSrc + 0x34));
    fn_803250BC((F32x3*)(pDst + 0xCC), (F32x3*)(pSrc + 0x40));
    fn_803250BC((F32x3*)(pDst + 0xD8), (F32x3*)(pSrc + 0x4C));
    *(f32*)(pDst + 0xE4) = *(f32*)(pSrc + 0x58);
}
#pragma dont_inline off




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
    fn_8032781C(pLane);
}
