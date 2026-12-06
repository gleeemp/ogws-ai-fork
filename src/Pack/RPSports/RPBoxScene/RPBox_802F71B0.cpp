#include <types.h>
#include <nw4r/math/math_types.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

// Extern Functions
extern "C" void* __nw__FUl(u32 size);

// Extern Data
extern "C" f32 lbl_804C5400;

/**
 * @brief Object referenced by the fields at 0x64 and 0x68
 */
struct UnkPtrlF7320 {
    u8 pad_00[0x8];   // at 0x0
    u8 mUnk08;        // at 0x8
};

/**
 * @brief Object created by fn_802F7320
 */
struct UnkF7320 {
    s32 mUnk00;             // at 0x0
    u16 mUnk04;             // at 0x4
    u8 pad_06[0x2];         // at 0x6
    u16 mUnk08;             // at 0x8
    u8 pad_0A[0x2];         // at 0xA
    UnkPtrlF7320* mUnk0C;   // at 0xC
};

// Forward declarations
struct UnkF7378;

/**
 * @brief Object operated on by this unit
 */
struct UnkF71B0 {
    u8 pad_00[0x40];        // at 0x0
    UnkF7320* mUnk40;       // at 0x40
    u8 pad_44[0x20];        // at 0x44
    UnkPtrlF7320* mUnk64;   // at 0x64
    u8 mUnk68;              // at 0x68
    u8 pad_69[0x1F];        // at 0x69
    UnkF7378* mUnk88;       // at 0x88
};

/**
 * @brief Creates the object held at 0x40 and fills it from the fields at 0x64
 *
 * @param pObj Object
 */
extern "C" void fn_802F7320(UnkF71B0* pObj) {
    UnkF7320* p = (UnkF7320*)__nw__FUl(0x10);

    p->mUnk00 = 2;
    p->mUnk04 = pObj->mUnk64->mUnk08;
    p->mUnk08 = pObj->mUnk68;
    p->mUnk0C = pObj->mUnk64;
    pObj->mUnk40 = p;
}

/**
 * @brief Point referenced by the entries at 0xEC
 */
struct UnkF7378Point {
    u8 pad_00[0x8];            // at 0x0
    nw4r::math::VEC3 mVec;     // at 0x8
};

/**
 * @brief Table entry of UnkF7378
 */
struct UnkF7378Entry {
    UnkF7378Point* mpPoint;   // at 0x0
    u8 pad_04[0x38];          // at 0x4
};

struct UnkF7378 {
    u8 pad_00[0xEC];          // at 0x0
    UnkF7378Entry* mpEntries; // at 0xEC
};

extern "C" void fn_802F7378(UnkF71B0* pObj, Vec* pOut, const Vec* pPos,
                            const Vec* pRef) {
    f32 best = lbl_804C5400;
    f32 limit = best;
    nw4r::math::VEC3 result;
    s32 i;

    for (i = 1; i < 4; i++) {
        UnkF7378Point* pPoint = pObj->mUnk88->mpEntries[(u8)i].mpPoint;

        nw4r::math::VEC3 diff;
        nw4r::math::VEC3Sub(&diff, &pPoint->mVec, (const nw4r::math::VEC3*)pPos);

        f32 dot =
            nw4r::math::VEC3Dot((const nw4r::math::VEC3*)pRef, &diff) - limit;

        Vec tmp;
        tmp.x = diff.x - dot * pRef->x;
        tmp.y = diff.y - dot * pRef->y;
        tmp.z = diff.z - dot * pRef->z;

        f32 mag = PSVECMag(&tmp);

        if (mag < best) {
            best = mag;
            result = diff;
        }
    }

    pOut->x = result.x;
    pOut->y = result.y;
    pOut->z = result.z;
}

/**
 * @brief Object at 0xC of UnkF74B4
 */
class UnkF74B4A {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual s32 v16();

    u8 pad_04[0xC];   // at 0x4
    f32 mUnk10;       // at 0x10
    u16 mUnk14;       // at 0x14
    u8 pad_16[0x2];   // at 0x16
    u16 mUnk18;       // at 0x18
    u8 pad_1A[0x62];  // at 0x1A
    u16 mUnk7C;       // at 0x7C
};

/**
 * @brief Sub-object at 0x88 of UnkF74B4
 */
struct UnkF74B4B {
    u8 pad_00[0x68];  // at 0x0
    f32 mUnk68;       // at 0x68
    f32 mUnk6C;       // at 0x6C
    f32 mUnk70;       // at 0x70
    u8 pad_74[0x18];  // at 0x74
    f32 mUnk8C;       // at 0x8C
    f32 mUnk90;       // at 0x90
    f32 mUnk94;       // at 0x94
};

/**
 * @brief Argument object of fn_802F74B4
 */
struct UnkF74B4Arg {
    u8 pad_00[0x28];  // at 0x0
    f32 mUnk28;       // at 0x28
    u8 pad_2C[0xA4];  // at 0x2C
    f32 mUnkD0;       // at 0xD0
    u8 pad_D4[0xC];   // at 0xD4
    f32 mUnkE0;       // at 0xE0
    u8 pad_E4[0xC];   // at 0xE4
    f32 mUnkF0;       // at 0xF0
    u8 pad_F4[0x24];  // at 0xF4
    f32 mUnk118;      // at 0x118
    f32 mUnk11C;      // at 0x11C
    f32 mUnk120;      // at 0x120
    f32 mUnk124;      // at 0x124
    f32 mUnk128;      // at 0x128
    f32 mUnk12C;      // at 0x12C
};

/**
 * @brief Object operated on by fn_802F74B4
 */
struct UnkF74B4 {
    u8 pad_00[0xC];      // at 0x0
    UnkF74B4A* mUnk0C;   // at 0xC
    u8 pad_10[0x20];     // at 0x10
    s32 mUnk30;          // at 0x30
    u8 pad_34[0x8];      // at 0x34
    f32 mUnk3C;          // at 0x3C
    u8 pad_40[0x48];     // at 0x40
    UnkF74B4B* mUnk88;   // at 0x88
    u8 pad_8C[0x8];      // at 0x8C
    u32 mUnk94;          // at 0x94
    u8 pad_98[0x4];      // at 0x98
    f32 mUnk9C;          // at 0x9C
    u8 pad_A0[0x4];      // at 0xA0
    f32 mUnkA4;          // at 0xA4
};

// Extern Data
extern "C" f32 lbl_80390E14[];

// Extern Functions
extern "C" void fn_801BA41C(UnkF74B4B* pObj, Vec* pOut, Vec* pIn, f32 a);

// Forward declarations
struct UnkF77C8Sub;

// Extern Data
extern "C" f32 lbl_80390DFC[];
extern "C" f32 lbl_80390E08[];

// Extern Functions
extern "C" void fn_801BA6B0(UnkF77C8Sub* pObj, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_801C1220(UnkF77C8Sub* pObj, u8 idx, Vec* pVec, f32 a);
extern "C" void fn_802FD1A4(void* pObj);
extern "C" void fn_802FCE9C(void* pObj);
extern "C" void fn_801C116C(UnkF77C8Sub* pObj, Mtx mtx);

/**
 * @brief Sub-object at 0x54/0x88 of UnkF77C8
 */
struct UnkF77C8Sub {
    f32 mUnk00;            // at 0x0
    f32 mUnk04;            // at 0x4
    f32 mUnk08;            // at 0x8
    f32 mUnk0C;            // at 0xC
    f32 mUnk10;            // at 0x10
    f32 mUnk14;            // at 0x14
    f32 mUnk18;            // at 0x18
    f32 mUnk1C;            // at 0x1C
    u8 pad_20[0x14];       // at 0x20
    f32 mUnk34;            // at 0x34
    u8 pad_38[0x1C];       // at 0x38
    f32 mUnk54;            // at 0x54
    f32 mUnk58;            // at 0x58
    f32 mUnk5C;            // at 0x5C
    u8 pad_60[0x8];        // at 0x60
    nw4r::math::VEC3 mPos; // at 0x68
    u8 pad_74[0x18];       // at 0x74
    f32 mUnk8C;            // at 0x8C
    f32 mUnk90;            // at 0x90
    f32 mUnk94;            // at 0x94
    u8 pad_98[0xC];        // at 0x98
    u8 mUnkA4[0x40];       // at 0xA4
    void** mpVtbl;         // at 0xE4
    u8 pad_E8[0x4];        // at 0xE8
    void* mUnkEC;          // at 0xEC
};

/**
 * @brief One entry of the array at 0xBC
 */
struct UnkF77C8Entry {
    nw4r::math::VEC3 mPos;   // at 0x0
    nw4r::math::VEC3 mUnk0C; // at 0xC
    f32 mUnk18;             // at 0x18
};

/**
 * @brief Object operated on by fn_802F77C8
 */
struct UnkF77C8 {
    u8 pad_00[0x30];          // at 0x0
    s32 mUnk30;              // at 0x30
    u8 pad_34[0x18];         // at 0x34
    UnkF77C8Sub* mUnk4C[2];  // at 0x4C
    UnkF77C8Sub* mUnk54;     // at 0x54
    u8 pad_58[0x30];         // at 0x58
    UnkF77C8Sub* mUnk88;     // at 0x88
    u16 mUnk8C;              // at 0x8C
    u16 mUnk8E;              // at 0x8E
    f32 mUnk90;              // at 0x90
    s32 mUnk94;              // at 0x94
    s32 mUnk98;              // at 0x98
    f32 mUnk9C;              // at 0x9C
    f32 mUnkA0;              // at 0xA0
    f32 mUnkA4;              // at 0xA4
    f32 mUnkA8;              // at 0xA8
    u8 pad_AC[0xC];          // at 0xAC
    f32 mUnkB8;              // at 0xB8
    UnkF77C8Entry mEntries[3]; // at 0xBC
};

/**
 * @brief Argument object of fn_802F77C8
 */
struct UnkF77C8Arg {
    u16 mUnk00;       // at 0x0
    u16 mUnk02;       // at 0x2
    f32 mUnk04;       // at 0x4
    s32 mUnk08;       // at 0x8
};
