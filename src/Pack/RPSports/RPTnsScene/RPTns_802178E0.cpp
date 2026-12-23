#include <types.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>

#include <egg/core.h>
#include <decomp/decomp.h>
#include <nw4r/math.h>

// Data left in the retail binary, not yet reproduced from source
extern "C" f32 lbl_804C2440;
extern "C" void* lbl_803C3950[];
extern "C" void* lbl_803C39C8[];
extern "C" void* lbl_803C3C78[];

// Functions defined in other units
extern "C" void fn_80217328();
extern "C" void* fn_80218F34(void* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_8021BE50(void* pObj, u32 arg, u32 flag);
extern "C" void fn_8024B728(void* pObj);
// TODO(fork): R13 kept in the four constructors below: a base constructor has no
// C++ spelling outside its class's own body, `new (p) T` adds a null check (72% on
// fn_80218F34), and the class constructors are called by name from other units
// (RPTns_8021A5E4, RPTns_8022B7D4, RPTns_8022C4A4...), so they cannot be renamed.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);

/**
 * @brief 3D vector
 */
struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

/**
 * @brief One axis of the interpolation: the two grid indices around the sample
 */
struct GridCell {
    s32 idx[2]; // at 0x0: the lower and the upper grid index
};

/**
 * @brief 12-byte block copied verbatim
 */
struct Unk12 {
    u32 words[3];
};

extern "C" Vec2 lbl_803C39F0[3][3][3][3];
extern "C" const f32 lbl_804C2430;

/**
 * @brief Four-dimensional interpolation over the 3x3x3x3 table at lbl_803C39F0
 *
 * @param t0 Value of the first axis
 * @param t1 Value of the second axis
 * @param t2 Value of the third axis
 * @param t3 Value of the fourth axis
 */
// TODO(fork): 91.92% registers: the body has retail's loop structure (four
// nested two-trip countdown loops, four blend passes on a 4D work array), and
// the blend passes address their pair through pointers; what is left is the
// colouring of the gather loop's offsets and its store form.
extern "C" Vec2 fn_8021958C(Unk803C38F8*, f32 t0, f32 t1, f32 t2, f32 t3) {
    Vec2 work[2][2][2][2];
    GridCell cell[4];
    f32 t[4] = {t0, t1, t2, t3};
    f32 frac[4];

    s32 k = 3;
    do {
        f32 value = t[k];
        if (value > 0.5f) {
            cell[k].idx[0] = 1;
            cell[k].idx[1] = 2;
            frac[k] = 2.0f * (value - 0.5f);
        } else {
            cell[k].idx[0] = 0;
            cell[k].idx[1] = 1;
            frac[k] = 2.0f * value;
        }
    } while (--k >= 0);

    s32 a = 1;
    do {
        s32 b = 1;
        do {
            s32 c = 1;
            do {
                s32 d = 1;
                do {
                    work[d][c][b][a] =
                        lbl_803C39F0[cell[0].idx[d]][cell[1].idx[c]]
                                    [cell[2].idx[b]][cell[3].idx[a]];
                } while (--d >= 0);
            } while (--c >= 0);
        } while (--b >= 0);
    } while (--a >= 0);

    {
        s32 c = 1;
        do {
            s32 b = 1;
            do {
                s32 a = 1;
                do {
                    Vec2* p0 = &work[a][b][c][0];
                    Vec2* p1 = &work[a][b][c][1];
                    f32 f = frac[3];
                    p0->x += (p1->x - p0->x) * f;
                    p0->y += (p1->y - p0->y) * f;
                } while (--a >= 0);
            } while (--b >= 0);
        } while (--c >= 0);
    }
    {
        s32 b = 1;
        do {
            s32 a = 1;
            do {
                Vec2* p0 = &work[a][b][0][0];
                Vec2* p1 = &work[a][b][1][0];
                f32 f = frac[2];
                p0->x += (p1->x - p0->x) * f;
                p0->y += (p1->y - p0->y) * f;
            } while (--a >= 0);
        } while (--b >= 0);
    }
    {
        s32 a = 1;
        do {
            work[a][0][0][0].x +=
                (work[a][1][0][0].x - work[a][0][0][0].x) * frac[1];
            work[a][0][0][0].y +=
                (work[a][1][0][0].y - work[a][0][0][0].y) * frac[1];
        } while (--a >= 0);
    }
    work[0][0][0][0].x +=
        (work[1][0][0][0].x - work[0][0][0][0].x) * frac[0];
    work[0][0][0][0].y +=
        (work[1][0][0][0].y - work[0][0][0][0].y) * frac[0];
    return work[0][0][0][0];
}

// Functions defined in other units
extern "C" int fn_801BE1A8(f32* pDst, f32* pSrc);

// Data left in the retail binary
extern "C" const f32 lbl_804C244C;
extern "C" const f32 lbl_804C2458;

/**
 * @brief Argument of fn_80219968, the entry the direction is blended towards
 * (fabricated: only the float at 0x8 is read)
 */
struct Unk80219968Arg {
    char unk00[0x8]; // at 0x0
    f32 mUnk08;      // at 0x8
};

// Data left in the retail binary

// Functions defined in other units
extern "C" void fn_8021D26C(RPTnsSndObject* pObj, nw4r::math::VEC3* pOut,
                            const nw4r::math::VEC3* pIn);
extern "C" void fn_80223F88(void* pObj, nw4r::math::VEC3* pVec, void* pArg);

/**
 * @brief Blends the entry's height and position into a direction vector and
 * places it on the sound object
 *
 * @param pObj Object holding the sound object
 * @param pEntry Sound entry whose position is blended
 * @param pIn Direction vector scaled by the interpolation
 * @param a Height weight
 * @param b Side weight
 */
// TODO(fork): 99.66% registers: only v.x is coloured f2 where retail has f3.
extern "C" void fn_80219840(Unk803C38F8* pObj, RPTnsSndEntry* pEntry,
                           nw4r::math::VEC3* pIn, f32 a, f32 b) {
    f32 blend1 = a * (pObj->mpSound->mUnk90 - pObj->mpSound->mUnk94) +
                 pObj->mpSound->mUnk94;
    f32 blend2 = b * (pObj->mpSound->mUnk98 - pObj->mpSound->mUnk9C) +
                 pObj->mpSound->mUnk9C;
    f32 t0 = (nw4r::math::FAbs(pEntry->mVec08.z) - 10.0f) / 115.0f;
    if (t0 < 0.0f) {
        t0 = 0.0f;
    } else if (t0 > 1.15f) {
        t0 = 1.15f;
    }

    f32 t3 = pEntry->mVec08.y / 20.0f;
    if (t3 < 0.0f) {
        t3 = 0.0f;
    } else if (t3 > 1.0f) {
        t3 = 1.0f;
    }

    Vec2 v = fn_8021958C(pObj, t0, blend2, blend1, t3);

    Vec3 out;
    f32 sx = v.x;
    f32 y = v.y;
    f32 x = pIn->x * sx;
    f32 z = pIn->z * sx;
    out.x = x;
    out.y = y;
    out.z = z;

    fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&out, (nw4r::math::VEC3*)&out);
    fn_80223F88(pEntry, (nw4r::math::VEC3*)&out, pObj->mpSound);
}

/**
 * @brief Builds a unit direction vector from an angle and a height, then
 * projects it onto the entry's plane
 *
 * @param pOut Direction vector written
 * @param arg Whether the entry is on the back side of the ring
 * @param p Entry the height comes from
 * @param a Angle
 * @param b Side angle
 */
extern "C" void fn_80219968(void*, nw4r::math::VEC3* pOut, s32 arg,
                            Unk80219968Arg* p, f32 a, f32 b) {
    s32 flip = 0;
    pOut->y = 0.0f;
    if (b < (-1.5707964f) || 1.5707964f < b) {
        flip = 1;
    }
    if (arg == 0) {
        pOut->x = -nw4r::math::CosFIdx(40.743664f * a);
        pOut->z = -nw4r::math::SinFIdx(40.743664f * a);
    } else {
        pOut->x = nw4r::math::CosFIdx(40.743664f * a);
        pOut->z = nw4r::math::SinFIdx(40.743664f * a);
        b = -b;
    }
    if (flip) {
        pOut->x = -pOut->x;
    }

    f32 t = nw4r::math::FAbs(p->mUnk08) / 60.0f;
    if (b > 0.0f) {
        f32 c = nw4r::math::CosFIdx(40.743664f * b);
        t = 0.1f * (1.0f - c) + t;
    }
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    pOut->z -= 0.1f + 1.4f * t;
    if (fn_801BE1A8(&pOut->x, &pOut->x) == 0) {
        f32 zero = 0.0f;
        pOut->y = zero;
        pOut->x = zero;
        pOut->z = -1.0f;
    }
}

extern "C" void fn_80219AFC(Unk803C3C78* pObj, RPTnsSndEntry* pEntry);
extern "C" f32* fn_8021CB54(void* pObj);
extern "C" void* lbl_803C38F8[];
extern "C" void* lbl_803C3998[];
extern "C" f32 lbl_804A4770[];
extern "C" u32 lbl_804A47AC[];
extern "C" f32 lbl_804C2404;
extern "C" u8* lbl_804BF768;
extern "C" void fn_8021701C(Unk803C38F8* pObj);
extern "C" void fn_80217748(Unk803C38F8* pObj);
extern "C" void fn_80217B88(Unk803C38F8* pObj, void* pArg);
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" void* fn_8021CAB4(void* pObj);
extern "C" void* lbl_804BF770;

/**
 * @brief Object at lbl_804BF770, as seen by fn_802181D8
 */
struct Unk804BF770 {
    u8 pad00[8]; // at 0x0
    s32 mUnk08;  // at 0x8
};

/**
 * @brief Unused stub
 */
extern "C" void fn_80217B80() {}

/**
 * @brief Tail-calls a function of the previous unit
 */
extern "C" void fn_80217B84() {
    fn_80217328();
}

// fabricated: the context at lbl_804BF768, only the field this unit reads as a
// v-object list owner; the list itself sits at its 0x4C (fn_80232A84)
struct Unk804BF768Ctx {
    char unk00[0x28]; // at 0x0
    void* mpUnk28;    // at 0x28
};

extern "C" void fn_8021D26C(RPTnsSndObject* pObj, nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pIn);
extern "C" s32 fn_8021C480(RPTnsSndObject* pObj);
class Unk803C4B10;
extern "C" void fn_802190E0(Unk803C4B10* pObj, f32 t, nw4r::math::VEC3* pOut,
                            f32* pOutW);
extern "C" void fn_80232A84(void* pObj, f32 value, void* p1, void* p2, void* p3,
                           void* p4);

/**
 * @brief Emits the trail points and applies the accumulated offsets
 */
extern "C" void fn_80217B88(Unk803C38F8* pObj, void* pArg) {
    Vec3 vec;
    Vec3 offset;

    pObj->mUnk310[0] = pObj->mUnk310[1] = pObj->mUnk310[2] = 0.0f;
    pObj->mUnk310[3] = pObj->mUnk310[4] = pObj->mUnk310[5] = 0.0f;
    pObj->mUnk310[6] = pObj->mUnk310[7] = pObj->mUnk310[8] = 0.0f;
    pObj->mUnk310[9] = pObj->mUnk310[10] = pObj->mUnk310[11] = 0.0f;
    pObj->mUnk310[12] = pObj->mUnk310[13] = pObj->mUnk310[14] = 0.0f;
    pObj->mUnk310[15] = pObj->mUnk310[16] = pObj->mUnk310[17] = 0.0f;

    void* pListOwner = ((Unk804BF768Ctx*)lbl_804BF768)->mpUnk28;

    vec.x = pObj->mUnk4C.x;
    vec.y = pObj->mUnk4C.y;
    vec.z = pObj->mUnk4C.z;
    vec.y += 5.75f;
    fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&vec, (nw4r::math::VEC3*)&vec);
    fn_80232A84(pListOwner, 5.75f, (void*)pObj, (void*)&vec, (void*)0, pArg);

    vec.x = pObj->mPos.x;
    vec.y = pObj->mPos.y;
    vec.z = pObj->mPos.z;
    vec.y += 5.75f;
    fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&vec, (nw4r::math::VEC3*)&vec);
    fn_80232A84(pListOwner, 5.75f, (void*)pObj, (void*)&vec, (void*)1, pArg);

    vec.x = pObj->mPos.x;
    vec.y = pObj->mPos.y;
    vec.z = pObj->mPos.z;
    vec.x = vec.x + 11.5f * pObj->mRow2C.x;
    vec.y = vec.y + 11.5f * pObj->mRow2C.y;
    vec.z = vec.z + 11.5f * pObj->mRow2C.z;
    fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&vec, (nw4r::math::VEC3*)&vec);
    fn_80232A84(pListOwner, 4.0f, (void*)pObj, (void*)&vec, (void*)1, pArg);

    offset.x = lbl_804A4770[0];
    offset.y = lbl_804A4770[1];
    offset.z = lbl_804A4770[2];
    offset.x += pObj->mUnk310[0] + pObj->mUnk310[3];
    offset.y += pObj->mUnk310[1] + pObj->mUnk310[4];
    offset.z += pObj->mUnk310[2] + pObj->mUnk310[5];
    fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&offset, (nw4r::math::VEC3*)&offset);
    nw4r::math::VEC3Add((nw4r::math::VEC3*)&pObj->mUnk4C,
                       (nw4r::math::VEC3*)&pObj->mUnk4C, (nw4r::math::VEC3*)&offset);

    offset.x = lbl_804A4770[0];
    offset.y = lbl_804A4770[1];
    offset.z = lbl_804A4770[2];
    offset.x += pObj->mUnk310[6] + pObj->mUnk310[9];
    offset.y += pObj->mUnk310[7] + pObj->mUnk310[10];
    offset.z += pObj->mUnk310[8] + pObj->mUnk310[11];
    fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&offset, (nw4r::math::VEC3*)&offset);
    nw4r::math::VEC3Add((nw4r::math::VEC3*)&pObj->mUnk2DC,
                       (nw4r::math::VEC3*)&pObj->mUnk2DC, (nw4r::math::VEC3*)&offset);

    offset.x = lbl_804A4770[0];
    offset.y = lbl_804A4770[1];
    offset.z = lbl_804A4770[2];
    offset.x += pObj->mUnk310[12] + pObj->mUnk310[15];
    offset.y += pObj->mUnk310[13] + pObj->mUnk310[16];
    offset.z += pObj->mUnk310[14] + pObj->mUnk310[17];
    fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&offset, (nw4r::math::VEC3*)&offset);
    nw4r::math::VEC3Add((nw4r::math::VEC3*)&pObj->mPos,
                       (nw4r::math::VEC3*)&pObj->mPos, (nw4r::math::VEC3*)&offset);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218664() {}

/**
 * @brief Returns the state of the current trail entry
 */
extern "C" u32 fn_80218E68(Unk803C38F8* pObj) {
    return pObj->mpTrail->state;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218E74() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218E78() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218E7C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218E80() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F30() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F70() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F74() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F78() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F7C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F80() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F84() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F88() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F8C() {}

/**
 * @brief Returns zero
 */
extern "C" int fn_80218F90() {
    return 0;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F98() {}

/**
 * @brief Unused slot of Unk803C3998
 */
void Unk803C3998::unk0C() {}

/**
 * @brief Unused slot of Unk803C3998
 */
void Unk803C3998::unk10() {}

/**
 * @brief Unused slot of Unk803C3998
 */
void Unk803C3998::unk14() {}

/**
 * @brief Unused slot of Unk803C3998
 */
void Unk803C3998::unk18() {}

/**
 * @brief Unused slot of Unk803C3998
 */
void Unk803C3998::unk1C() {}

/**
 * @brief Unused slot of Unk803C3998
 */
void Unk803C3998::unk20() {}

/**
 * @brief Unused slot of Unk803C3998
 */
void Unk803C3998::unk24() {}

/**
 * @brief Unused slot of Unk803C3998
 */
void Unk803C3998::unk28() {}

/**
 * @brief Empty virtual slot at 0xC
 */
void Unk803C3C78::unk0C() {}

/**
 * @brief Constructor
 */
extern "C" void* fn_80219CD8(Unk803C3C78* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    f32 value = 0.0f;
    *(void**)pObj = lbl_803C3C78;
    pObj->mpUnk04 = NULL;
    pObj->mUnk08 = value;
    return pObj;
}

/**
 * @brief Calls the virtual function at vtable offset 0xC
 */
extern "C" void fn_80219D80(Unk803C3C78* pObj) {
    pObj->unk0C();
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219D90() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219D94() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219D98() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219D9C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219DA0() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219DA4() {}

/**
 * @brief Clears the aim target
 */
extern "C" void fn_80219DA8(Unk803C3CA8* pObj) {
    pObj->mpTarget = NULL;
}

// fabricated: the ring buffer fn_802194E0 fills sits past the end of
// Unk803C38F8, which is 0x358 bytes (RPTns_8023A7D4 allocates its own derived
// class at 0x35C), so the functions that reach it take a larger sibling of it.
// Nothing names the class; the offsets are the ones the function stores to.
class Unk803C4B10 : public Unk803C38F8 {
public:
    char unk358[0x4B04 - 0x358]; // at 0x358
    u8* mpRing;                  // at 0x4B04
    u32 mUnk4B08;                // at 0x4B08
    u32 mUnk4B0C;                // at 0x4B0C
};

/**
 * @brief One entry of the ring buffer fn_802191E0 fills
 */
struct UnkRingEntry {
    f32 x;     // at 0x0
    f32 y;     // at 0x4
    f32 z;     // at 0x8
    s32 state; // at 0xC
};

// fabricated: the argument object fn_802191E0 reads, only the fields it uses
struct UnkRingArg {
    char unk00[0x8];        // at 0x0
    f32 mUnk08;             // at 0x8
    f32 mUnk0C;             // at 0xC
    f32 mUnk10;             // at 0x10
    char unk14[0x1BC - 0x14]; // at 0x14
    f32 mUnk1BC;            // at 0x1BC
    char unk1C0[0x1E4 - 0x1C0]; // at 0x1C0
    u32 mFlags;             // at 0x1E4
};

extern "C" void fn_802232D0(void* pObj, u32 arg);
extern "C" s32 fn_80232FFC(void* pObj, u32 arg);
extern "C" void fn_8022359C(void* pObj, u32 arg);
extern "C" void fn_802232BC(void* pObj, u32 arg);

// TODO(fork): 97.76% registers: pEnd and the three parameters land in different
// callee-saved GPRs than retail's; the rest of the function matches.
/**
 * @brief Fills the ring buffer from the argument object and tracks its marks
 */
extern "C" void fn_802191E0(Unk803C4B10* pObj, UnkRingArg* pArg, u32 arg) {
    fn_802232D0(pArg, 0);

    u32 count = 0;
    s32 mode = 0;
    u8* pFound = NULL;
    bool active = true;

    pObj->mpRing = (u8*)&pObj->mpSound;
    pObj->mUnk4B08 = 0;
    pObj->mUnk4B0C = 0;

    s32 result = fn_80232FFC(((Unk804BF768Ctx*)lbl_804BF768)->mpUnk28, 2);
    if (result != 0) {
        arg = 0;
    }

    bool flag = result == 0;

    f32 f31 = 20.0f;
    f32 f30 = -160.0f;
    f32 f29 = 160.0f;
    f32 f28 = 6.25f;
    f32 f27 = 15.0f;
    f32 f26 = 0.0f;

    u8* pEnd = (u8*)pObj + 0x4AF4;

    do {
        bool moved = false;
        count++;

        if (arg != 0) {
            if (pArg->mUnk10 > f26) {
                moved = true;
            }
        } else {
            if (pArg->mUnk10 < f26) {
                moved = true;
            }
        }

        fn_8022359C(pArg, 0);

        u32 flags = pArg->mFlags;
        if ((flags & 0xC) != 0 && !moved) {
            mode++;
            if (mode == 2) {
                break;
            }
        }
        if ((flags & 0x11) != 0) {
            flag = true;
        }

        if (!moved && flag) {
            if (pObj->mUnk4B08 == 0 && pArg->mUnk0C < f27) {
                pObj->mUnk4B08 = (u32)pObj->mpRing;
            }
            if (pFound == NULL && mode == 1 && pArg->mUnk0C > f28 &&
                pArg->mUnk1BC > f26) {
                pFound = pObj->mpRing;
                if (pObj->mUnk4B08 == 0) {
                    pObj->mUnk4B08 = (u32)pFound;
                }
            }
            if (active && pObj->mUnk4B0C == 0) {
                if (pArg->mUnk10 > f29 || pArg->mUnk10 < f30) {
                    if (pArg->mUnk0C < f31) {
                        u32 old = pObj->mUnk4B08;
                        pObj->mUnk4B0C = (u32)pObj->mpRing;
                        if (old == 0) {
                            pObj->mUnk4B08 = (u32)pObj->mpRing;
                        }
                    } else {
                        active = false;
                    }
                } else if (mode == 1 && pArg->mUnk0C < f28 &&
                           pArg->mUnk1BC < f26) {
                    pObj->mUnk4B0C = (u32)pObj->mpRing;
                }
            }
        }

        UnkRingEntry* pEntry = (UnkRingEntry*)pObj->mpRing;
        pEntry->x = pArg->mUnk08;
        pEntry->y = pArg->mUnk0C;
        pEntry->z = pArg->mUnk10;
        pEntry->state = count;
        pObj->mpRing += sizeof(UnkRingEntry);
    } while (pObj->mpRing <= pEnd);

    if (pObj->mUnk4B08 == 0) {
        u8* p = pObj->mpRing - sizeof(UnkRingEntry);
        pObj->mUnk4B08 = (u32)p;
        if (p < (u8*)pObj + 4) {
            pObj->mUnk4B08 = (u32)((u8*)pObj + 4);
        }
    }
    if (pObj->mUnk4B0C == 0) {
        if (pFound != NULL) {
            pObj->mUnk4B0C = (u32)pFound;
        } else {
            u8* p = pObj->mpRing - sizeof(UnkRingEntry);
            pObj->mUnk4B0C = (u32)p;
            if (p < (u8*)pObj + 4) {
                pObj->mUnk4B0C = (u32)((u8*)pObj + 4);
            }
        }
    }

    fn_802232BC(pArg, 0);
}

/**
 * @brief Initializes the ring buffer fields
 */
extern "C" void fn_802194E0(Unk803C4B10* pObj) {
    pObj->mpRing = (u8*)&pObj->mpSound;
    pObj->mUnk4B08 = 0;
    pObj->mUnk4B0C = 0;
}

// Data left in the retail binary

/**
 * @brief Interpolates the ring buffer entry at the normalised position t
 *
 * @param pObj Object holding the ring buffer
 * @param t Position in the buffer, 0 to 1
 * @param pOut Entry position written
 * @param pOutW Entry state written, as a float
 */
extern "C" void fn_802190E0(Unk803C4B10* pObj, f32 t, nw4r::math::VEC3* pOut,
                            f32* pOutW) {
    UnkRingEntry* pBase = (UnkRingEntry*)pObj->mUnk4B08;
    UnkRingEntry* pEnd = (UnkRingEntry*)pObj->mUnk4B0C;
    s32 count = ((u8*)pEnd - (u8*)pBase) / 16;
    if (count < 0) {
        count = 0;
    }

    f32 fidx = (f32)count * t;
    s32 idx = (s32)fidx;
    f32 inv;
    f32 frac = fidx - (f32)idx;
    inv = 1.0f - frac;
    UnkRingEntry* pCur = pBase + idx;
    UnkRingEntry* pNext = pCur + 1;
    if (pNext > pEnd) {
        pNext = pEnd;
    }
    pOut->x = pCur->x * frac + pNext->x * inv;
    pOut->y = pCur->y * frac + pNext->y * inv;
    pOut->z = pCur->z * frac + pNext->z * inv;
    *pOutW = (f32)pCur->state * frac + (f32)pNext->state * inv;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_80218F34(void* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(void**)pObj = lbl_803C3950;
    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_802194F8(void* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(void**)pObj = lbl_803C39C8;
    return pObj;
}

/**
 * @brief Decrements the timer and clamps it at zero
 */
extern "C" void fn_802188FC(Unk803C38F8* pObj) {
    pObj->mUnk308 = 0.0f;
    if (--pObj->mUnk30C < 0) {
        pObj->mUnk30C = 0;
    }
}

/**
 * @brief Chooses which of the three trail angles applies
 *
 * @param pObj Object
 * @param pAngle Angle to classify
 * @return 0 above the upper bound, 1 below the lower bound, else the
 * comparison with the object's own angle
 */
// TODO(fork): 84.67% scheduling: retail hoists both lfs ahead of the LR save; only
// the prologue save order differs.
extern "C" int fn_80218920(Unk803C38F8* pObj, f32* pAngle) {
    if (*pAngle >= 30.0f) {
        return 0;
    }
    if (*pAngle <= -30.0f) {
        return 1;
    }
    return *fn_8021CB54(pObj->mpSound) > *pAngle;
}

/**
 * @brief Emits the trail entries from the ring buffer of a sound entry
 *
 * @param pObj Object
 * @param pEntry Sound entry holding the ring buffer
 */
extern "C" void fn_80218998(Unk803C38F8* pObj, RPTnsSndEntry* pEntry) {
    Unk803C4B10* pRing;
    TrailEntry* pTrail;
    s32 i;

    pRing = (Unk803C4B10*)pEntry->mpUnk1E0;
    bool hasRange = pRing->mUnk4B08 != 0 && pRing->mUnk4B0C != 0;
    if (hasRange) {
        i = 0;
        pTrail = &pObj->mTrail[31];
        do {
            nw4r::math::VEC3 vIn;
            nw4r::math::VEC3 vOut;
            f32 w;
            fn_802190E0(pRing, (f32)i / 31.0f, &vIn, &w);
            f32 trailW = w;
            fn_8021D26C(pObj->mpSound, &vOut, &vIn);
            f32 offset;
            if (pObj->unk50(&vOut.x) != 0) {
                pTrail->state = 1;
                offset = 10.0f;
            } else {
                offset = -10.0f;
                pTrail->state = 0;
            }
            pTrail->x = vOut.x + offset;
            pTrail->y = vOut.y;
            pTrail->z = vOut.z;
            pTrail->w = trailW;
            i++;
        } while (--pTrail >= pObj->mTrail);
    }
}

/**
 * @brief Initializes the object's transform fields and trail buffer
 *
 * @param pObj Object
 */
// TODO(fork): 97.90% registers: the instruction sequence is complete, but the
// six constants kept live are coloured differently from retail.
extern "C" void fn_80218AE4(Unk803C38F8* pObj) {
    f32 x = lbl_804A4770[0];
    f32 k = -1.0f;
    pObj->mPos.x = x;
    f32 h = 0.25f;
    f32 y = lbl_804A4770[1];
    f32 zero = 0.0f;
    pObj->mPos.y = y;
    f32 z = lbl_804A4770[2];
    pObj->mPos.z = z;
    *(Unk12*)&pObj->mRow20 = *(Unk12*)&lbl_804A47AC[0];
    *(Unk12*)&pObj->mRow2C = *(Unk12*)&lbl_804A47AC[3];
    *(Unk12*)&pObj->mRow38 = *(Unk12*)&lbl_804A47AC[6];
    pObj->mRow20.x = k;
    pObj->mRow38.z = k;
    pObj->mUnk2DC.x = lbl_804A4770[0];
    pObj->mUnk2DC.y = lbl_804A4770[1];
    pObj->mUnk2DC.z = lbl_804A4770[2];
    pObj->mUnk4C.x = x;
    pObj->mUnk4C.y = y;
    pObj->mUnk4C.z = z;
    pObj->mUnk2E8 = h;
    pObj->mUnk2EC.x = lbl_804A4770[0];
    pObj->mUnk2EC.y = lbl_804A4770[1];
    pObj->mUnk2EC.z = lbl_804A4770[2];
    pObj->mUnk2F8 = 0;
    pObj->mUnk300 = 0;
    pObj->mUnk304 = 0;
    pObj->mUnk30C = 0;

    TrailEntry* pEntry = &pObj->mTrail[31];
    do {
        pEntry->x = pObj->mPos.x;
        pEntry->y = pObj->mPos.y;
        pEntry->z = pObj->mPos.z;
        pEntry->w = zero;
        pEntry->state = 3;
    } while (--pEntry >= pObj->mTrail);
    pObj->mpTrail = &pObj->mTrail[0];

    if (pObj->mpSound->mUnk30 != 0) {
        return;
    }
    pObj->mUnk48 += 0.05f;
    if (pObj->mUnk48 > 1.0f) {
        pObj->mUnk48 = 1.0f;
    }
}

/**
 * @brief Resets the object's transform, trail and interpolation state
 *
 * @param pObj Object
 */
extern "C" void fn_80218C28(Unk803C38F8* pObj) {
    const f32 zero = 0.0f;
    pObj->mUnk4C.x = pObj->mPos.x;
    pObj->mUnk4C.y = pObj->mPos.y;
    pObj->mUnk4C.z = pObj->mPos.z;
    pObj->mUnk2DC.x = lbl_804A4770[0];
    pObj->mUnk2DC.y = lbl_804A4770[1];
    pObj->mUnk2DC.z = lbl_804A4770[2];

    TrailEntry* pEntry = &pObj->mTrail[31];
    do {
        pEntry->x = pObj->mPos.x;
        pEntry->y = pObj->mPos.y;
        pEntry->z = pObj->mPos.z;
        pEntry->w = zero;
        pEntry->state = 3;
    } while (--pEntry >= pObj->mTrail);

    pObj->mUnk2E8 = 0.25f;
    pObj->mpTrail = pObj->mTrail;
    pObj->mUnk2EC.x = lbl_804A4770[0];
    pObj->mUnk2EC.y = lbl_804A4770[1];
    pObj->mUnk2EC.z = lbl_804A4770[2];
    pObj->mUnk2F8 = 0;
    pObj->mUnk2FC = 0;
    pObj->mUnk300 = 0;
    pObj->mUnk304 = 0;
    pObj->mUnk310[0] = pObj->mUnk310[1] = pObj->mUnk310[2] = zero;
    pObj->mUnk310[3] = pObj->mUnk310[4] = pObj->mUnk310[5] = zero;
    pObj->mUnk310[6] = pObj->mUnk310[7] = pObj->mUnk310[8] = zero;
    pObj->mUnk310[9] = pObj->mUnk310[10] = pObj->mUnk310[11] = zero;
    pObj->mUnk310[12] = pObj->mUnk310[13] = pObj->mUnk310[14] = zero;
    pObj->mUnk310[15] = pObj->mUnk310[16] = pObj->mUnk310[17] = zero;
    pObj->mUnk30C = 0;
}

/**
 * @brief Calls a virtual function and forwards to another unit
 */
extern "C" void fn_80217B2C(Unk803C38F8* pObj, u32 arg) {
    pObj->unk4C();
    fn_8021BE50(pObj->mpSound, arg, 1);
}

/**
 * @brief Destructor
 */
Unk803C3950::~Unk803C3950() {}

/**
 * @brief Destructor
 */
Unk803C39C8::~Unk803C39C8() {}

/**
 * @brief Destructor
 */
Unk803C38F8::~Unk803C38F8() {}

/**
 * @brief Starts a rumble on the controller of the player
 */
/**
 * @brief Data at lbl_804BDDD0 read by fn_80219AFC (fabricated)
 */
struct Unk804BDDD0 {
    f32 mUnk00; // at 0x0
    f32 mUnk04; // at 0x4
    s32 mUnk08; // at 0x8
};

// Data left in the retail binary
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
extern "C" u8* lbl_804BDDD0;
extern "C" const f32 lbl_804C246C;
extern "C" const f32 lbl_804C2470;
extern "C" const f32 lbl_804C2474;
extern "C" const f32 lbl_804C2478;
extern "C" const f32 lbl_804C247C;
extern "C" const f32 lbl_804C2480;
extern "C" const f32 lbl_804C2484;
extern "C" const f32 lbl_804C2488;
extern "C" const f32 lbl_804C1A20;

// Functions defined in other units
extern "C" void fn_80224030(void* pObj, const nw4r::math::VEC3* pVec,
                            void* pArg);

/**
 * @brief Places a sound entry on the trail from a random angle and the
 * entry's height
 *
 * @param pObj Object holding the sound object
 * @param pEntry Sound entry whose position and flags are used
 */
extern "C" void fn_80219AFC(Unk803C3C78* pObj, RPTnsSndEntry* pEntry) {
    f32 f31 = pEntry->mVec08.y / lbl_804C246C;
    if (f31 > lbl_804C244C) {
        f31 = lbl_804C244C;
    } else if (f31 < lbl_804C2440) {
        f31 = lbl_804C2440;
    }

    lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
    if ((lbl_804BF67C & 1) != 0) {
        lbl_804BF67C ^= 0x11020;
    }
    lbl_804BF67C >>= 1;
    u32 r = lbl_804BF678 ^ lbl_804BF67C;
    s32 rnd = ((s32)(r >> 1) & 0x7FFF) - 0x4000;
    f32 angle = (f32)rnd / lbl_804C2470;
    f32 blend = ((Unk804BDDD0*)lbl_804BDDD0)->mUnk04 * angle +
                ((Unk804BDDD0*)lbl_804BDDD0)->mUnk00;
    f32 f30 = blend * lbl_804C1A20;

    RPTnsSndInfoArray* pInfo =
        ((RPTnsSndMgr*)lbl_804BF768)->mpInfoHolder->mpInfo;
    nw4r::math::VEC3 vec;
    if (pInfo->mUnk0C == 0) {
        f32 s = nw4r::math::SinFIdx(lbl_804C2458 * f30);
        vec.x = -s;
    } else {
        vec.x = nw4r::math::SinFIdx(lbl_804C2458 * f30);
    }
    vec.z = -nw4r::math::CosFIdx(lbl_804C2458 * f30);

    f32 y;
    f32 scale;
    if (((Unk804BDDD0*)lbl_804BDDD0)->mUnk08 != 0 && f31 > lbl_804C2474) {
        pEntry->mUnk1C8 |= 0xC;
        y = lbl_804C2478;
        scale = lbl_804C247C;
    } else {
        y = lbl_804C2484 * f31 + lbl_804C2480;
        scale = lbl_804C2430 * f31 + lbl_804C2488;
    }
    vec.x *= scale;
    vec.y = y;
    vec.z *= scale;

    fn_8021D26C(pObj->mpUnk04, &vec, &vec);
    fn_80224030(pEntry, &vec, pObj->mpUnk04);
}

// Data left in the retail binary, not yet reproduced from source

// Functions defined in other units
extern "C" void fn_802232F0(void* p, f32 f);

// TODO(fork): the shared sound owner: Unk803C3CA8 and Unk803C38F8 both hold
// the sound object at 0x4, but there is no common base for it yet.
/**
 * @brief Aims the trail direction at the field object's sample and rumbles
 *
 * @param pObj Actor
 * @param pEntry Sound entry the direction is written to
 */
extern "C" void fn_80219DE8(Unk803C3CA8* pObj, RPTnsSndEntry* pEntry) {
    f32 f = (pObj->mpUnk0C->mUnk4434 - 0.4f) / 0.70000005f;
    if (f > 1.0f) {
        f = 1.0f;
    } else if (f < 0.0f) {
        f = 0.0f;
    }

    nw4r::math::VEC3 local;
    RPTnsSndSub* pSub = pObj->mpUnk04->mpUnk14;
    f32 weight = pSub->mUnk14f;
    f32 angle = pSub->mUnk0C;
    fn_80219968(pObj, &local, pSub->mUnk8, (Unk80219968Arg*)&pEntry->mVec08,
                angle, weight);

    f32 f2 = (pObj->mpUnk0C->mUnk4418 - (-0.3f)) / 1.1f;
    if (f2 > 1.0f) {
        f2 = 1.0f;
    } else if (f2 < 0.0f) {
        f2 = 0.0f;
    }

    fn_80219840((Unk803C38F8*)pObj, pEntry, &local, f, f2);
    fn_802232F0(pEntry, pObj->mUnk1C);
    EGG::CoreController* pController =
        EGG::CoreControllerMgr::instance()->getNthController(
            pObj->mpUnk04->mpUnk38->mUnk8);
    pController->startPowerFrameRumble(1.0f, 8, false);
}

extern "C" void fn_80219F0C(Unk803C3C78* pObj, RPTnsSndEntry* pEntry) {
    fn_80219AFC(pObj, pEntry);
    EGG::CoreController* pController =
        EGG::CoreControllerMgr::instance()->getNthController(
            pObj->mpUnk04->mpUnk38->mUnk8);
    pController->startPowerFrameRumble(1.0f, 8, false);
}

/**
 * @brief Constructor
 */
extern "C" void* fn_80218D2C(Unk803C38F8* pObj) {
    fn_80218F34(pObj);
    f32 zero = 0.0f;
    *(void**)pObj = lbl_803C38F8;
    pObj->mUnk310[0] = zero;
    pObj->mUnk310[1] = zero;
    pObj->mUnk310[2] = zero;
    pObj->mUnk310[3] = zero;
    pObj->mUnk310[4] = zero;
    pObj->mUnk310[5] = zero;
    pObj->mUnk310[6] = zero;
    pObj->mUnk310[7] = zero;
    pObj->mUnk310[8] = zero;
    pObj->mUnk310[9] = zero;
    pObj->mUnk310[10] = zero;
    pObj->mUnk310[11] = zero;
    pObj->mUnk310[12] = zero;
    pObj->mUnk310[13] = zero;
    pObj->mUnk310[14] = zero;
    pObj->mUnk310[15] = zero;
    pObj->mUnk310[16] = zero;
    pObj->mUnk310[17] = zero;
    return pObj;
}

/**
 * @brief Updates the state and shrinks the distance value
 */
extern "C" void fn_80218668(Unk803C38F8* pObj) {
    s32 state = pObj->mpTrail->state;
    if (state == 0) {
        pObj->mpSound->mUnk80 = 0;
    } else if (state == 1) {
        pObj->mpSound->mUnk80 = 1;
    } else {
        pObj->mpSound->mUnk80 = 2;
    }

    fn_8021701C(pObj);

    if (pObj->mpSound->mUnk30 == 0) {
        RPTnsSndInfoHolder* pA = ((RPTnsSndMgr*)lbl_804BF768)->mpInfoHolder;
        RPTnsSndInfoArray* pB = pA->mpInfo;
        if ((s32)pB->mUnk04 == 2) {
            f32 dist = pObj->mPos2.x * pObj->mPos2.x +
                       pObj->mPos2.z * pObj->mPos2.z;
            pObj->mUnk48 -= 0.001f * nw4r::math::FSqrt(dist);
            if (pObj->mUnk48 < 0.0f) {
                pObj->mUnk48 = 0.0f;
            }
        }
    }
}

/**
 * @brief Emits the trail entries from the ring buffer of the current sound entry
 *
 * @param pObj Object
 */
extern "C" void fn_80218764(Unk803C38F8* pObj) {
    s32 i;
    TrailEntry* pTrail;
    Unk803C4B10* pRing;

    if (fn_8021C480(pObj->mpSound) != 0) {
        RPTnsSndEntryList* pList = pObj->mpSound->mpUnkC4;
        if (pList->mpHead != pList->mpTail) {
            RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpSound);
            if (pEntry != NULL) {
                pRing = (Unk803C4B10*)pEntry->mpUnk1E0;
                bool hasRange = pRing->mUnk4B08 != 0 && pRing->mUnk4B0C != 0;
                if (hasRange) {
                    i = 0;
                    pTrail = &pObj->mTrail[31];
                    do {
                        nw4r::math::VEC3 vIn;
                        nw4r::math::VEC3 vOut;
                        f32 w;
                        fn_802190E0(pRing, (f32)i / 31.0f, &vIn, &w);
                        f32 trailW = w;
                        fn_8021D26C(pObj->mpSound, &vOut, &vIn);
                        f32 offset;
                        if (pObj->unk50(&vOut.x) != 0) {
                            pTrail->state = 1;
                            offset = 10.0f;
                        } else {
                            offset = -10.0f;
                            pTrail->state = 0;
                        }
                        pTrail->x = vOut.x + offset;
                        pTrail->y = vOut.y;
                        pTrail->z = vOut.z;
                        pTrail->w = trailW;
                        i++;
                    } while (--pTrail >= pObj->mTrail);
                }
            }
        }
    }
    pObj->unk24((void*)1);
}

/**
 * @brief 36-byte block copied verbatim
 */
struct Unk36 {
    u32 words[9];
};

/**
 * @brief Initializes the object's transform fields
 */
extern "C" void fn_80218E84(Unk803C38F8* pObj) {
    *(u32*)((u8*)pObj + 0x4) = 0;
    const f32 f44 = 0.0f;
    f32 posX = lbl_804A4770[0];
    const f32 f48 = 1.0f;
    *(f32*)((u8*)pObj + 0x8) = posX;
    *(f32*)((u8*)pObj + 0xC) = lbl_804A4770[1];
    *(f32*)((u8*)pObj + 0x10) = lbl_804A4770[2];
    *(f32*)((u8*)pObj + 0x14) = lbl_804A4770[0];
    *(f32*)((u8*)pObj + 0x18) = lbl_804A4770[1];
    *(f32*)((u8*)pObj + 0x1C) = lbl_804A4770[2];
    *(Unk12*)((u8*)pObj + 0x20) = *(Unk12*)&lbl_804A47AC[0];
    *(Unk12*)((u8*)pObj + 0x2C) = *(Unk12*)&lbl_804A47AC[3];
    *(Unk12*)((u8*)pObj + 0x38) = *(Unk12*)&lbl_804A47AC[6];
    pObj->mUnk44 = f44;
    pObj->mUnk48 = f48;
    pObj->unk0C();
}

/**
 * @brief Constructor
 */
extern "C" void* fn_80218F9C(Unk803C3998* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(void**)pObj = lbl_803C3998;
    *(u32*)((u8*)pObj + 0x4) = 0;
    *(Vec3*)((u8*)pObj + 0xC) = *(Vec3*)lbl_804A4770;
    *(Unk12*)((u8*)pObj + 0x18) = *(Unk12*)&lbl_804A47AC[0];
    *(Unk12*)((u8*)pObj + 0x24) = *(Unk12*)&lbl_804A47AC[3];
    *(Unk12*)((u8*)pObj + 0x30) = *(Unk12*)&lbl_804A47AC[6];
    *(Vec3*)((u8*)pObj + 0x3C) = *(Vec3*)lbl_804A4770;
    *(u32*)((u8*)pObj + 0x8) = 0;
    return pObj;
}

extern "C" void fn_80219DB4(Unk803C3CA8* pObj, RPTnsSndEntry* pTarget) {
    s32 state = pObj->mpUnk04->mpUnk14->mUnk8;
    if (!(state != 0 && state != 1)) {
        pObj->mpTarget = pTarget;
    } else {
        pObj->mpTarget = NULL;
    }
    fn_8024B728(pObj->mpUnk0C);
}

// TODO(fork): 97.19% registers: the trail walk is right (do-while from &trail[31]);
// what is left is the colouring of pos.x/pCur->x across the loop, retail keeps
// them in f5/f3 where MWCC picks f3/f2.
// 0x802178E0
extern "C" void fn_802178E0(Unk803C38F8* pObj, f32 t, Vec3* pOffset) {
    Vec3 pos = *(Vec3*)fn_8021CB54(pObj->mpSound);
    if (pOffset != NULL) {
        pos.x += pOffset->x;
        pos.z += pOffset->z;
    }
    TrailEntry* pCur = pObj->mpTrail;
    f32 zero = 0.0f;
    f32 x = pos.x + t * (pCur->x - pos.x);
    f32 z = pos.z + t * (pCur->z - pos.z);
    pos.x = x;
    pos.y = zero;
    pos.z = z;
    TrailEntry* pEntry = &pObj->mTrail[31];
    do {
        pEntry->x = pos.x;
        pEntry->y = zero;
        pEntry->z = pos.z;
        pEntry->w = zero;
        pEntry->state = 3;
    } while (--pEntry >= pObj->mTrail);
    pObj->mpTrail = &pObj->mTrail[0];
}

/**
 * @brief Emits the trail entries from the ring buffer of a sound entry
 *
 * @param pObj Object
 * @param pEntry Sound entry holding the ring buffer
 */
extern "C" void fn_802179E0(Unk803C38F8* pObj, RPTnsSndEntry* pEntry) {
    s32 i;
    TrailEntry* pTrail;
    Unk803C4B10* pRing;

    pRing = (Unk803C4B10*)pEntry->mpUnk1E0;
    bool hasRange = pRing->mUnk4B08 != 0 && pRing->mUnk4B0C != 0;
    if (hasRange) {
        i = 0;
        pTrail = &pObj->mTrail[31];
        do {
            nw4r::math::VEC3 vIn;
            nw4r::math::VEC3 vOut;
            f32 w;
            fn_802190E0(pRing, (f32)i / 31.0f, &vIn, &w);
            f32 trailW = w;
            fn_8021D26C(pObj->mpSound, &vOut, &vIn);
            f32 offset;
            if (pObj->unk50(&vOut.x) != 0) {
                pTrail->state = 1;
                offset = 10.0f;
            } else {
                offset = -10.0f;
                pTrail->state = 0;
            }
            pTrail->x = vOut.x + offset;
            pTrail->y = vOut.y;
            pTrail->z = vOut.z;
            pTrail->w = trailW;
            i++;
        } while (--pTrail >= pObj->mTrail);
    }
}

// TODO(fork): 99.59% registers: the body is instruction-complete; the contact
// block still colors its float temporaries differently from retail.
/**
 * @brief Widens the bounds of one trail vector and, for the first one, resolves
 * its contact point
 *
 * @param pObj Object
 * @param pVec Direction vector
 * @param f1 Scale of the direction
 * @param f2 Contact radius
 * @param f3 Extra reach of the contact
 * @param idx Which vector pair to update
 */
extern "C" void fn_80217EC4(Unk803C38F8* pObj, Vec3* pVec, f32 f1, f32 f2, f32 f3,
                            s32 idx) {
    Vec3 v;
    Vec3 pos;
    switch (idx) {
    case 0: {
        v.x = pVec->x * f1;
        v.y = pVec->y * f1;
        v.z = pVec->z * f1;

        if (v.x < pObj->mUnk310[0]) {
            pObj->mUnk310[0] = v.x;
        } else if (v.x > pObj->mUnk310[3]) {
            pObj->mUnk310[3] = v.x;
        }
        if (v.y < pObj->mUnk310[1]) {
            pObj->mUnk310[1] = v.y;
        } else if (v.y > pObj->mUnk310[4]) {
            pObj->mUnk310[4] = v.y;
        }
        if (v.z < pObj->mUnk310[2]) {
            pObj->mUnk310[2] = v.z;
        } else if (v.z > pObj->mUnk310[5]) {
            pObj->mUnk310[5] = v.z;
        }

        f32 py;
        f32 pz;
        f32 px;
        px = pVec->x;
        py = pVec->y;
        pz = pVec->z;
        f32 len = -px * pObj->mUnk2DC.x - py * pObj->mUnk2DC.y -
                  pz * pObj->mUnk2DC.z;
        if (len > 0.0f) {
            pos.x = pObj->mUnk2DC.x + px * len;
            pos.y = pObj->mUnk2DC.y + py * len;
            pos.z = pObj->mUnk2DC.z + pz * len;

            f32 mag = PSVECMag((Vec*)&pos);
            f32 limit = len * f2;
            if (mag > limit) {
                f32 s = limit / mag;
                pos.x *= s;
                pos.y *= s;
                pos.z *= s;
                mag = limit;
            }
            if (mag > pObj->mUnk308) {
                pObj->mUnk308 = mag;
            }

            len *= (1.0f + f3);
            v.x = pVec->x * len - pos.x;
            v.y = pVec->y * len - pos.y;
            v.z = pVec->z * len - pos.z;

            if (v.x < pObj->mUnk310[6]) {
                pObj->mUnk310[6] = v.x;
            } else if (v.x > pObj->mUnk310[9]) {
                pObj->mUnk310[9] = v.x;
            }
            if (v.y < pObj->mUnk310[7]) {
                pObj->mUnk310[7] = v.y;
            } else if (v.y > pObj->mUnk310[10]) {
                pObj->mUnk310[10] = v.y;
            }
            if (v.z < pObj->mUnk310[8]) {
                pObj->mUnk310[8] = v.z;
            } else if (v.z > pObj->mUnk310[11]) {
                pObj->mUnk310[11] = v.z;
            }
        }
        break;
    }
    case 1: {
        v.x = pVec->x * f1;
        v.y = pVec->y * f1;
        v.z = pVec->z * f1;

        if (v.x < pObj->mUnk310[12]) {
            pObj->mUnk310[12] = v.x;
        } else if (v.x > pObj->mUnk310[15]) {
            pObj->mUnk310[15] = v.x;
        }
        if (v.y < pObj->mUnk310[13]) {
            pObj->mUnk310[13] = v.y;
        } else if (v.y > pObj->mUnk310[16]) {
            pObj->mUnk310[16] = v.y;
        }
        if (v.z < pObj->mUnk310[14]) {
            pObj->mUnk310[14] = v.z;
        } else if (v.z > pObj->mUnk310[17]) {
            pObj->mUnk310[17] = v.z;
        }
        pObj->mUnk304 = 0;
        break;
    }
    }
}

// TODO(fork): 99.71% other: every instruction matches but the compiler-generated
// int->float magic double relocates to a local @ label instead of lbl_804C23C8.
/**
 * @brief Advances the object's velocity and position one frame
 *
 * @param pObj Object
 * @param pArg Argument forwarded to fn_80217B88
 */
extern "C" void fn_802181D8(Unk803C38F8* pObj, void* pArg) {
    pObj->unk48();
    if (--pObj->mUnk2F8 < -1) {
        pObj->mUnk2F8 = -1;
    }
    fn_80217748(pObj);

    Vec3 norm;
    Vec3 diff;
    diff.x = pObj->mpTrail->x - pObj->mUnk4C.x;
    diff.y = 0.0f;
    diff.z = pObj->mpTrail->z - pObj->mUnk4C.z;

    RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpSound);
    s32 entryVal = pEntry != NULL ? pEntry->mUnk1D0 : 0;
    f32 limit = pObj->mpTrail->w - (f32)entryVal - 180.0f;
    if (limit < 1.0f) {
        limit = 1.0f;
    }
    if (pObj->mUnk300 != 0) {
        limit = 1.0f;
    }

    f32 distSq = diff.x * diff.x + diff.z * diff.z;
    f32 dist = distSq <= 0.0f ? 0.0f : distSq * nw4r::math::FrSqrt(distSq);
    f32 scale = dist / limit;
    if (scale > pObj->mUnk2E8) {
        scale = pObj->mUnk2E8;
    }

    if (0.0f == dist) {
        norm = *(Vec3*)lbl_804A4770;
    } else {
        f32 t = scale / dist;
        norm.x = diff.x * t;
        norm.y = 0.0f;
        norm.z = diff.z * t;
    }

    f32 damp = 0.995f;
    pObj->mUnk2DC.y *= damp;
    pObj->mUnk2DC.x *= damp;
    pObj->mUnk2DC.z *= damp;
    pObj->mUnk2DC.y += -0.005f;
    pObj->mUnk4C.x += norm.x + pObj->mUnk2DC.x;
    pObj->mUnk4C.y += norm.y + pObj->mUnk2DC.y;
    pObj->mUnk4C.z += norm.z + pObj->mUnk2DC.z;

    Vec3 oldPos = *(Vec3*)&pObj->mPos;
    pObj->mPos.x += pObj->mUnk2DC.x;
    pObj->mPos.y += pObj->mUnk2DC.y;
    pObj->mPos.z += pObj->mUnk2DC.z;
    fn_80217B88(pObj, pArg);

    if (pObj->mUnk4C.z < 8.0f) {
        pObj->mUnk4C.z = 8.0f;
    }
    if (pObj->mPos.z < 8.0f) {
        pObj->mPos.z = 8.0f;
    }

    if (fn_8021CAD4(pObj->mpSound) != 0) {
        if (((Unk804BF770*)lbl_804BF770)->mUnk08 == 0) {
            Vec3 pos = *(Vec3*)fn_8021CB54(fn_8021CAB4(pObj->mpSound));
            f32 half = 0.5f * pos.z;
            if (pObj->mUnk4C.z > half) {
                pObj->mUnk4C.z = half;
            }
            if (pObj->mPos.z > half) {
                // @bug the second clamp stores to mUnk4C.z again, not mPos.z
                pObj->mUnk4C.z = half;
            }
        }
    }

    Vec3 delta;
    delta.x = pObj->mUnk4C.x - pObj->mPos.x;
    delta.y = pObj->mUnk4C.y - pObj->mPos.y;
    delta.z = pObj->mUnk4C.z - pObj->mPos.z;

    Vec3 scaled;
    scaled.x = 0.01f * delta.x;
    scaled.y = delta.y;
    scaled.z = 0.01f * delta.z;

    f32 lenSq = scaled.x * scaled.x + scaled.z * scaled.z;
    f32 len = lenSq <= 0.0f ? 0.0f : lenSq * nw4r::math::FrSqrt(lenSq);
    if (len < 0.075f) {
        f32 len2Sq = delta.x * delta.x + delta.z * delta.z;
        f32 len2 = len2Sq <= 0.0f ? 0.0f : len2Sq * nw4r::math::FrSqrt(len2Sq);
        if (0.075f >= len2) {
            scaled.x = pObj->mUnk4C.x - pObj->mPos.x;
            scaled.z = pObj->mUnk4C.z - pObj->mPos.z;
        } else {
            f32 t = 0.075f / len;
            scaled.x *= t;
            scaled.z *= t;
        }
    }

    f32 mag = PSVECMag((Vec*)&scaled);
    if (mag > 0.4f) {
        f32 t = 0.4f / mag;
        scaled.x *= t;
        scaled.y *= t;
        scaled.z *= t;
    }

    pObj->mPos.x += scaled.x;
    pObj->mPos.y += scaled.y;
    pObj->mPos.z += scaled.z;
    pObj->mPos2.x = pObj->mPos.x - oldPos.x;
    pObj->mPos2.y = pObj->mPos.y - oldPos.y;
    pObj->mPos2.z = pObj->mPos.z - oldPos.z;
}

