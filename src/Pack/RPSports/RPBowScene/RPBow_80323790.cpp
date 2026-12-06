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

extern "C" void fn_80323D08(f32, f32, f32) {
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
    VEC3 operator+(const VEC3& rOther) const;
    VEC3 operator-(const VEC3& rOther) const;
};
void VEC3Cross(VEC3* pOut, const VEC3* pA, const VEC3* pB);
f32 VEC3Dot(const VEC3* pA, const VEC3* pB);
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

// ---------------------------------------------------------------------------
// Sound actor constructors. The shape of the classes is the one the retail
// unit uses (Pack/RPAudio/RPSndObject.h); the specialization and the one
// forced template keep the constructors in this unit, where retail has them.
// ---------------------------------------------------------------------------

namespace nw4r {
namespace ut {
class List {
public:
    void* mpFirst;
    void* mpLast;
    u32 mCount;
};
void List_Append(List* pList, void* p);
} // namespace ut

namespace snd {
class SoundArchivePlayer {};
class Sound3DManager {};

class SoundHandle {
public:
    SoundHandle();
    ~SoundHandle();
    void* mpSound;
};

class Sound3DActor {
public:
    Sound3DActor(SoundArchivePlayer& rPlayer, Sound3DManager& rManager);
    u8 pad[0xC4];
};
} // namespace snd
} // namespace nw4r

namespace EGG {
class Disposer {
public:
    Disposer();
    virtual ~Disposer();

private:
    void* mContainHeap;

public:
    void* mpPrev;
    void* mpNext;
};

template <int N> class AudioSoundActorBaseWithCamera {
public:
    static nw4r::snd::Sound3DManager* smCommon3DManager[N];
};
} // namespace EGG

void* operator new(u32 size);

extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);

class RPSndMoveValueF32 {
public:
    RPSndMoveValueF32();
    virtual bool update();
    void (*mpCallback)(f32, void*);
    void* mpUserData;
    u32 mFrame;
    f32 mTarget;
    f32 mValue;
    f32 mDelta;
};

class RPSndAudioActorBase : public EGG::Disposer {
public:
    RPSndAudioActorBase(int arg0);
    virtual ~RPSndAudioActorBase();
    virtual void stopSound(u32 id, int frames) = 0;
    virtual void stopSound(unsigned int id, int frames) = 0;
    virtual void stopSound(const char* pName, int frames) = 0;
    virtual void stopAllSound(int frames) = 0;
    virtual void setActorVolume(f32 volume, int frames) = 0;
    virtual void update() = 0;

protected:
    bool mIsSilenced; // at 0x10
    u32 WORD_0x14;    // at 0x14

public:
    void* mpPrev; // at 0x18
    void* mpNext; // at 0x1C
    static nw4r::ut::List sActorList;

private:
    RPSndMoveValueF32 mVolume; // at 0x20
};

template <int N> class TRPSndAudioHandles {
public:
    TRPSndAudioHandles() {
        mHandleCount = N;
        unkC = N;
    }

    ~TRPSndAudioHandles() {}

    virtual f32 getOuterVolume() {
        return 1.0f;
    }
    virtual f32 getOuterPitch() {
        return 1.0f;
    }

protected:
    s32 mHandleCount;
    s32 unkC;
    nw4r::snd::SoundHandle mSoundHandles[N];
};

template <> class TRPSndAudioHandles<8> {
public:
    TRPSndAudioHandles();
    ~TRPSndAudioHandles();
    virtual f32 getOuterVolume();
    virtual f32 getOuterPitch();

protected:
    s32 mHandleCount;
    s32 unkC;
    nw4r::snd::SoundHandle mSoundHandles[8];
};

template <int N1, int N2>
class TRPSndAudioActorBaseWithHandles : public RPSndAudioActorBase,
                                       public TRPSndAudioHandles<N1 + N2> {
public:
    TRPSndAudioActorBaseWithHandles(int arg0) : RPSndAudioActorBase(arg0) {}
    virtual ~TRPSndAudioActorBaseWithHandles();
    virtual const nw4r::math::VEC3* get3DPosition(int) {
        return NULL;
    }
};

template <> class TRPSndAudioActorBaseWithHandles<4, 4>
    : public RPSndAudioActorBase,
      public TRPSndAudioHandles<8> {
public:
    TRPSndAudioActorBaseWithHandles(int arg0);
    virtual ~TRPSndAudioActorBaseWithHandles();
    virtual const nw4r::math::VEC3* get3DPosition(int);
};

template <int N>
class TRPSndAudio3DActor : public EGG::AudioSoundActorBaseWithCamera<N> {
public:
    TRPSndAudio3DActor(nw4r::snd::SoundArchivePlayer& rPlayer) {
        for (int i = 0; i < N; i++) {
            if (!(smCommon3DManager[i])) {
                system_halt("RPSndObject.h", 375, "smCommon3DManager[i]");
            }
            mSound3DActors[i] =
                new nw4r::snd::Sound3DActor(rPlayer, *smCommon3DManager[i]);
        }
    }

protected:
    nw4r::snd::Sound3DActor* mSound3DActors[N];
};

RPSndAudioActorBase::RPSndAudioActorBase(int arg0) {
    mIsSilenced = false;
    WORD_0x14 = arg0;
    nw4r::ut::List_Append(&sActorList, this);
}

TRPSndAudioHandles<8>::TRPSndAudioHandles() {
    mHandleCount = 8;
    unkC = 8;
}

TRPSndAudioActorBaseWithHandles<4, 4>::TRPSndAudioActorBaseWithHandles(int arg0)
    : RPSndAudioActorBase(arg0), TRPSndAudioHandles<8>() {}

void Force3D(nw4r::snd::SoundArchivePlayer& rPlayer) {
    TRPSndAudio3DActor<4> actor(rPlayer);
}

extern "C" f32 lbl_804C5F50;
extern "C" f32 lbl_804C6048;

struct F36 {
    f32 v[36];
};

struct BowBox {
    nw4r::math::VEC3 v0;
    nw4r::math::VEC3 v1;
    nw4r::math::VEC3 v2;
    nw4r::math::VEC3 n;
    nw4r::math::VEC3 n2;
    nw4r::math::VEC3 n3;
    nw4r::math::VEC3 n4;
    f32 d;
};

extern "C" f32 lbl_804C5EF8;
extern "C" u8 lbl_80392A80[];

extern "C" void fn_80323790(void) {
    F36 tmp = *(F36*)lbl_80392A80;
    f32 scale = lbl_804C5EF8 * *(f32*)(gBowlingPhysicsData__7Bowling + 0x14);
    f32 nscale = -scale;
    f32* p = tmp.v;

    p[0] = nscale;                                    // 0x68
    p[1] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C8);  // 0x6C
    p[2] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C0);  // 0x70
    p[3] = scale;                                     // 0x74
    p[5] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2BC);  // 0x7C
    p[6] = nscale;                                    // 0x80
    p[8] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2BC);  // 0x88
    p[9] = scale;                                     // 0x8C
    p[11] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2BC); // 0x94
    p[12] = nscale;                                   // 0x98
    p[13] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C8); // 0x9C
    p[14] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C0); // 0xA0
    p[15] = scale;                                    // 0xA4
    p[16] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C8); // 0xA8
    p[17] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C0); // 0xAC
    p[18] = nscale;                                   // 0xB0
    p[19] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2CC); // 0xB4
    p[20] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C4); // 0xB8
    p[21] = scale;                                    // 0xBC
    p[22] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C8); // 0xC0
    p[23] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C0); // 0xC4
    p[24] = nscale;                                   // 0xC8
    p[25] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C8); // 0xCC
    p[26] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C0); // 0xD0
    p[27] = scale;                                    // 0xD4
    p[28] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C8); // 0xD8
    p[29] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C0); // 0xDC
    p[30] = nscale;                                   // 0xE0
    p[31] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2CC); // 0xE4
    p[32] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C4); // 0xE8
    p[33] = scale;                                    // 0xEC
    p[34] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2CC); // 0xF0
    p[35] = *(f32*)(gBowlingPhysicsData__7Bowling + 0x2C4); // 0xF4

    BowBox* o = (BowBox*)lbl_804AA0B8;
    for (s32 i = 0; i < 4; i++) {
        o->v0 = nw4r::math::VEC3(p[0], p[1], p[2]);
        o->v1 = nw4r::math::VEC3(p[3], p[4], p[5]);
        o->v2 = nw4r::math::VEC3(p[6], p[7], p[8]);
        nw4r::math::VEC3 e1 = o->v1 - o->v0;
        nw4r::math::VEC3 e2 = o->v2 - o->v0;
        nw4r::math::VEC3 e3 = o->v2 - o->v1;
        nw4r::math::VEC3 e4 = o->v0 - o->v2;
        nw4r::math::VEC3Cross(&o->n, &e1, &e2);
        fn_80323A00((u8*)&o->n, (f32*)&o->n);
        nw4r::math::VEC3Cross(&o->n2, &e1, &o->n);
        nw4r::math::VEC3Cross(&o->n3, &e3, &o->n);
        nw4r::math::VEC3Cross(&o->n4, &e4, &o->n);
        fn_80323A00((u8*)&o->n2, (f32*)&o->n2);
        fn_80323A00((u8*)&o->n3, (f32*)&o->n3);
        fn_80323A00((u8*)&o->n4, (f32*)&o->n4);
        nw4r::math::VEC3 t = o->v0 - o->v1;
        o->d = -nw4r::math::VEC3Dot(&t, &o->n3);
        p += 9;
        o++;
    }
}

extern "C" f32 lbl_804C5F00;
extern "C" f32 lbl_804C5F04;
extern "C" f32 lbl_804C5F0C;
extern "C" f32 lbl_804C5F08;
extern "C" f32 lbl_804C5F10;
extern "C" f32 lbl_804C5F14;
extern "C" f32 lbl_804C5F18;
extern "C" void fn_801C3AD0(u32 color, s32 a, s32 b);

extern "C" f32 lbl_804BF9C0;
extern "C" f32 lbl_804BF9C4;
extern "C" f32 lbl_804BF9C8;
extern "C" f32 lbl_804BF9CC;
extern "C" f32 lbl_804C5EFC;
extern "C" f32 lbl_804C5F0C;
extern "C" f32 lbl_804C5F10;
extern "C" f32 lbl_804C5F14;
extern "C" f32 lbl_804C5F18;
extern "C" f32 lbl_804C5F28;
extern "C" f32 lbl_804C5F30;
extern "C" f32 lbl_804C5F34;
extern "C" f32 lbl_804C5F38;
extern "C" f32 lbl_804C5F3C;
extern "C" f32 lbl_804C5F40;
extern "C" f32 lbl_804C5F44;
extern "C" f32 lbl_804C5F48;
extern "C" f32 lbl_804C5F4C;
extern "C" f32 lbl_804C5F50;
extern "C" f32 lbl_804C5F54;
extern "C" f32 lbl_804C5F58;
extern "C" f32 lbl_804C5F5C;
extern "C" f32 lbl_804C5F60;
extern "C" f32 lbl_804C5F64;
extern "C" f32 lbl_804C5F68;
extern "C" f32 lbl_804C5F6C;
extern "C" f32 lbl_804C5F70;
extern "C" f32 lbl_804C5F74;
extern "C" f32 lbl_804C5F78;
extern "C" f32 lbl_804C5F7C;
extern "C" f32 lbl_804C5F80;
extern "C" f32 lbl_804C5F84;
extern "C" f32 lbl_804C5F88;
extern "C" f32 lbl_804C5F8C;
extern "C" f32 lbl_804C5F90;
extern "C" f32 lbl_804C5F94;
extern "C" f32 lbl_804C5F98;
extern "C" f32 lbl_804C5F9C;
extern "C" f32 lbl_804C5FA0;
extern "C" f32 lbl_804C5FA4;
extern "C" f32 lbl_804C5FA8;
extern "C" f32 lbl_804C5FAC;
extern "C" f32 lbl_804C5FB0;
extern "C" f32 lbl_804C5FB4;
extern "C" f32 lbl_804C5FB8;
extern "C" f32 lbl_804C5FBC;
extern "C" f32 lbl_804C5FC0;
extern "C" f32 lbl_804C5FC4;
extern "C" f32 lbl_804C5FC8;
extern "C" f32 lbl_804C5FCC;
extern "C" f32 lbl_804C5FD0;
extern "C" f32 lbl_804C5FD4;
extern "C" f32 lbl_804C5FD8;
extern "C" f32 lbl_804C5FDC;
extern "C" f32 lbl_804C5FE0;
extern "C" f32 lbl_804C5FE4;
extern "C" f32 lbl_804C5FE8;
extern "C" f32 lbl_804C5FEC;
extern "C" f32 lbl_804C5FF0;
extern "C" f32 lbl_804C5FF4;
extern "C" f32 lbl_804C5FF8;
extern "C" f32 lbl_804C5FFC;
extern "C" f32 lbl_804C6000;
extern "C" f32 lbl_804C6004;
extern "C" f32 lbl_804C6008;
extern "C" f32 lbl_804C600C;
extern "C" f32 lbl_804C6010;
extern "C" f32 lbl_804C6014;
extern "C" f32 lbl_804C6018;
extern "C" f32 lbl_804C601C;
extern "C" f32 lbl_804C6020;
extern "C" f32 lbl_804C6024;
extern "C" f32 lbl_804C6028;
extern "C" f32 lbl_804C602C;
extern "C" f32 lbl_804C6030;
extern "C" f32 lbl_804C6034;
extern "C" f32 lbl_804C6038;
extern "C" f32 lbl_804C603C;
extern "C" f32 lbl_804C6040;
extern "C" f32 lbl_804C6044;

extern "C" void* memset(void* pDst, int value, u32 size);

class RPBowCall {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v18(s32, s32, u8*, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
};

extern "C" void fn_80323F30(u8* arg0) {
    memset(gBowlingPhysicsData__7Bowling, 0, 0x2D0);
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x14) = lbl_804C5F80;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x18) = lbl_804C5F84;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1c) = lbl_804C5F88;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x28) = lbl_804C5F90;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x30) = lbl_804C5F98;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x40) = lbl_804C5F9C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x44) = lbl_804C5FA0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x48) = lbl_804C5FA4;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x4c) = lbl_804C5FA8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x50) = lbl_804C5FAC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x54) = lbl_804C5F10;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x58) = lbl_804C5FB0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x108) = lbl_804C5F30;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x10c) = lbl_804C5F34;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x114) = lbl_804C5F38;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x118) = lbl_804C5EFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x11c) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x124) = lbl_804C5F0C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x128) = lbl_804C5EFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x12c) = lbl_804C5F40;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x120) = lbl_804C5F0C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x70) = lbl_804C5F44;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x60) = lbl_804C5F0C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x64) = lbl_804C5F48;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x68) = lbl_804C5F4C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x6c) = lbl_804C5F50;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x74) = lbl_804C5F54;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x78) = lbl_804C5F58;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x80) = lbl_804C5F5C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x84) = lbl_804C5F60;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x88) = lbl_804C5EFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x94) = lbl_804C5F64;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x110) = lbl_804C5F68;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x8c) = lbl_804C5F6C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x90) = lbl_804C5F70;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x7c) = lbl_804C5F18;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x8) = lbl_804C5F74;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xc) = lbl_804C5F78;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x10) = lbl_804C5F28;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x5c) = lbl_804C5F7C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x20) = lbl_804C5F8C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x24) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2c) = lbl_804C5F94;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x34) = lbl_804C5F0C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x38) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x3c) = lbl_804C5F48;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x158) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x15c) = lbl_804C5FB4;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x160) = lbl_804C5FB8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x164) = lbl_804C5FBC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x168) = lbl_804C5FC0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x16c) = lbl_804C5F50;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x170) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x174) = lbl_804C5FC4;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x178) = lbl_804C5FC8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x17c) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x180) = lbl_804C5EFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x184) = lbl_804C5FC8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x188) = lbl_804C5FBC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x18c) = lbl_804C5FCC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x190) = lbl_804C5FB8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x194) = lbl_804C5FC8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x198) = lbl_804C5FD0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x19c) = lbl_804C5FD4;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1a0) = lbl_804C5FD8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1c4) = lbl_804C5FD8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1c8) = lbl_804C5FDC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1cc) = lbl_804C5FB4;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1d0) = lbl_804C5FB4;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1d4) = lbl_804C5FDC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1d8) = lbl_804C5FDC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1dc) = lbl_804C5FD8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1e0) = lbl_804C5FD8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1e4) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1e8) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1ec) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1f0) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1f4) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1f8) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1fc) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x200) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xf8) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x98) = lbl_804C5FE0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x9c) = lbl_804C5F8C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xa0) = lbl_804C5F0C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xa4) = lbl_804C5F8C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xe8) = lbl_804C5F40;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xec) = lbl_804C5EFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xe0) = lbl_804C5F50;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xf0) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xdc) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xd0) = lbl_804C5FD8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xd4) = lbl_804C5FD8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xd8) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xfc) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x100) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xe4) = lbl_804C5F0C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xbc) = lbl_804C5FC8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xa8) = lbl_804C5FE4;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xac) = lbl_804C5FE8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xb8) = lbl_804C5FEC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x104) = lbl_804C5FF0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xb0) = lbl_804C5F40;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xb4) = lbl_804C5F40;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xc0) = lbl_804C5FF4;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xc4) = lbl_804C5F50;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xc8) = lbl_804C5F50;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xf4) = lbl_804C5F50;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0xcc) = lbl_804C5F48;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x154) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x204) = lbl_804C5FF8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x20c) = lbl_804C5FF8 / lbl_804C5FFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x208) = lbl_804C6000;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x210) = lbl_804C6000 / lbl_804C5FFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x214) = lbl_804C6004;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x218) = lbl_804C6008;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x21c) = lbl_804C5FF0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x220) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x224) = lbl_804C5FF0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x228) = lbl_804C5F0C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x22c) = lbl_804C5FF0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x230) = lbl_804C5F0C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x234) = lbl_804C5FF0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x238) = lbl_804C5F3C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x23c) = lbl_804C5F48;
    *(u8*)(gBowlingPhysicsData__7Bowling + 0x244) = 1;
    *(u8*)(gBowlingPhysicsData__7Bowling + 0x245) = 1;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x26c) = lbl_804C5EFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x294) = lbl_804C5EFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x270) = lbl_804C5EFC;
    *(u8*)(gBowlingPhysicsData__7Bowling + 0x246) = 1;
    *(u8*)(gBowlingPhysicsData__7Bowling + 0x247) = 1;
    *(u32*)(gBowlingPhysicsData__7Bowling + 0x240) = 60;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x280) = lbl_804C600C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2a8) = lbl_804C600C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x284) = lbl_804C6010;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2ac) = lbl_804C6010;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x288) = lbl_804C6010;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2b0) = lbl_804C6010;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x28c) = lbl_804C5FF0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2b4) = lbl_804C5FF0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x290) = lbl_804C5FF0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2b8) = lbl_804C5FF0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x26c) = lbl_804C6014;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x294) = lbl_804C6014;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x270) = lbl_804C6014;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x298) = lbl_804C6014;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x274) = lbl_804C6014;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x29c) = lbl_804C6014;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x278) = lbl_804C6018;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2a0) = lbl_804C6018;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x27c) = lbl_804C601C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2a4) = lbl_804C601C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1a0) = lbl_804C6020;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x130) = lbl_804C6024;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x134) = lbl_804C6028;
    *(u32*)(gBowlingPhysicsData__7Bowling + 0x138) = 24;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1a8) = lbl_804C5FBC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1ac) = lbl_804C5FCC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1b0) = lbl_804C5FB8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1b4) = lbl_804C5FC8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1b8) = lbl_804C5FD0;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1bc) = lbl_804C5FD4;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1a4) = lbl_804C5FB8;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x1c0) = lbl_804C5F40;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x144) = lbl_804C602C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x148) = lbl_804C6028;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x13c) = lbl_804C5F48;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x14c) = lbl_804C602C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x150) = lbl_804C6028;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x140) = lbl_804C6030;
    lbl_804BF9C8 = lbl_804C5F50;
    lbl_804BF9C0 = lbl_804C5F4C;
    lbl_804BF9C4 = lbl_804C5F0C;
    lbl_804BF9CC = lbl_804C5EFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2bc) = lbl_804C6034;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2c0) = lbl_804C6034;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2c4) = lbl_804C5F94;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2c8) = lbl_804C6038;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x2cc) = lbl_804C5F40;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x248) = lbl_804C603C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x24c) = lbl_804C6040;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x250) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x254) = lbl_804C5EFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x258) = lbl_804C603C;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x25c) = lbl_804C6040;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x260) = lbl_804C5F14;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x264) = lbl_804C5EFC;
    *(f32*)(gBowlingPhysicsData__7Bowling + 0x268) = lbl_804C6044;
    *(u8*)(gBowlingPhysicsData__7Bowling + 0x6) = 1;
    ((RPBowCall*)arg0)->v18(0x3C, 1, gBowlingPhysicsData__7Bowling,
        lbl_804C5F4C, lbl_804C5F48, lbl_804C5F40, lbl_804C5F0C, lbl_804C6044,
        lbl_804C5EFC, lbl_804C5FF0, lbl_804C6040, lbl_804C603C, lbl_804C5FD4,
        lbl_804C5FD0, lbl_804C5FCC, lbl_804C5FC8);
}

extern "C" void fn_80323A60(u8* arg0, u8* arg1) {
    if (arg1[3] != 0) {
        f32 max = lbl_804C5EFC;
        u8* p = arg1;
        for (s32 i = 0; i < 2; i++) {
            for (s32 k = 0; k < 5; k++) {
                f32 v = *(f32*)(p + 0x26C + k * 4);
                if (v > max) max = v;
                v = *(f32*)(p + 0x294 + k * 4);
                if (v > max) max = v;
            }
            p += 0x14;
        }
        f32 step = lbl_804C5F04;
        f32 scale = lbl_804C5F00 / max;
        for (s32 j = 0; j < 0x20; j++) {
            f32 f2 = *(f32*)(arg1 + 0x10);
            f32 f28 = (f32)j * step * f2;
            f32 f27 = (f32)(j + 1) * step * f2;
            f32 out0;
            f32 out1;
            fn_80323D0C(arg0, f28, arg1, &out0, &out1);
            fn_801C3AD0(((s32)(out0 * scale) << 16) | 0xFF000000, 4, 1);
            fn_80323D08(lbl_804C5F08, lbl_804C5F0C, f28);
            fn_80323D08(lbl_804C5F10, lbl_804C5F0C, f28);
            fn_80323D08(lbl_804C5F08, lbl_804C5F0C, f27);
            fn_80323D08(lbl_804C5F10, lbl_804C5F0C, f27);
            fn_80323D04();
            fn_801C3AD0(((s32)(out1 * scale) << 8) | 0xFF000000, 4, 1);
            fn_80323D08(lbl_804C5F14, lbl_804C5F0C, f28);
            fn_80323D08(lbl_804C5F18, lbl_804C5F0C, f28);
            fn_80323D08(lbl_804C5F14, lbl_804C5F0C, f27);
            fn_80323D08(lbl_804C5F18, lbl_804C5F0C, f27);
            fn_80323D04();
        }
    }
}


extern "C" void fn_80324584(u8* pLane, u8* p1, u8* p2, f32 f) {
    nw4r::math::VEC3 v;
    f32 max = lbl_804C6048;
    s32 i;

    for (i = 0; i < *(s32*)(pLane + 0x14); i++) {
        if (fn_803248F0(*(u8**)(*(u8**)(pLane + 4) + i * 4)) != 0 &&
            max < *(f32*)(fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + i * 4)) + 8)) {
            max = *(f32*)(fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + i * 4)) + 8);
        }
    }
    for (i = 0; i < *(s32*)(pLane + 0x14); i++) {
        if (fn_803248F0(*(u8**)(*(u8**)(pLane + 4) + i * 4)) != 0 &&
            max == *(f32*)(fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + i * 4)) + 8)) {
            s32 idx = -1;
            s32 j;
            s32 n;
            s32 k;
            s32 flag;

            for (j = i + 1; j < *(s32*)(pLane + 0x14); j++) {
                if (fn_803248F0(*(u8**)(*(u8**)(pLane + 4) + j * 4)) != 0 &&
                    max == *(f32*)(fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + j * 4)) + 8)) {
                    idx = j;
                    break;
                }
            }
            n = 0;
            for (k = i + 1; k < *(s32*)(pLane + 0x14); k++) {
                if (fn_803248F0(*(u8**)(*(u8**)(pLane + 4) + k * 4)) != 0 &&
                    max == *(f32*)(fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + k * 4)) + 8)) {
                    n++;
                }
            }
            flag = 0;
            if (n == 1 && idx == i + 1) {
                flag = 1;
            }
            if (flag != 0) {
                nw4r::math::VEC3 sum =
                    *(nw4r::math::VEC3*)fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + i * 4)) +
                    *(nw4r::math::VEC3*)fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + idx * 4));
                v = fn_80324878((u8*)&sum, lbl_804C5F50);
                break;
            } else if (idx == -1) {
                v = *(nw4r::math::VEC3*)fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + i * 4));
                break;
            } else {
                nw4r::math::VEC3 sum =
                    *(nw4r::math::VEC3*)fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + i * 4)) +
                    *(nw4r::math::VEC3*)fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + idx * 4));
                nw4r::math::VEC3 scaled = fn_80324878((u8*)&sum, lbl_804C5F50);
                if (fn_80324548(pLane, p1, p2, (u8*)&scaled, -f) != 0) {
                    v = *(nw4r::math::VEC3*)fn_803248E8(*(u8**)(*(u8**)(pLane + 4) + i * 4));
                    break;
                }
            }
        }
    }
    fn_80324548(pLane, p1, p2, (u8*)&v, f);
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


