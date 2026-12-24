#include <Pack/RPSports/RPBoxScene/RPBox_803001ECPriv.h>
#include <Pack/RPUtility/RPUtlFrameStep.h>
#include <Pack/RPSports/RPBoxScene/RPBox_80303DB4.h>

DECL_DTOR_TWIN(fn_8030487C)
//! Curve with a static destructor

extern "C" void fn_80304488(Unk80304488* pObj, u8 idx,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rUp, f32 width) {
    pObj->mPos[idx] = rPos;
    pObj->mUp[idx] = rUp;
    pObj->mWidth[idx] = width;
}

extern u8 lbl_804BF6B4;

/**
 * @brief Moves the glove trail towards one setting and reads how far it lags
 */
// TODO(fork): 81.29% registers: the wall is the frame. Retail's is 0x30 larger
// because it copies each of the two setting vectors twice into 0xc stack slots
// that nothing reads back (0x08, 0x14, 0x68, 0x74), which puts every other
// local 0x30 higher and rotates the float registers. A setting pair taken by
// value gives word copies worth 0x20 and 74.15%, so it is not that; the copies
// are per-vector, written component by component
extern "C" void fn_80303DB4(Unk80304488* pObj, int idx, f32 step) {
    f32 rate = pObj->mUnkC0 * GetFrameStep();
    f32 keepRate = 1.0f - rate;
    pObj->mUnk74.x = pObj->mUnk74.x * keepRate + pObj->mUnkC4[idx].mValue[1].x * rate;
    pObj->mUnk74.y = pObj->mUnk74.y * keepRate + pObj->mUnkC4[idx].mValue[1].y * rate;
    pObj->mUnk74.z = pObj->mUnk74.z * keepRate + pObj->mUnkC4[idx].mValue[1].z * rate;
    pObj->mUnk68.x = pObj->mUnk68.x * keepRate + pObj->mUnkC4[idx].mValue[0].x * rate;
    pObj->mUnk68.y = pObj->mUnk68.y * keepRate + pObj->mUnkC4[idx].mValue[0].y * rate;
    pObj->mUnk68.z = pObj->mUnk68.z * keepRate + pObj->mUnkC4[idx].mValue[0].z * rate;

    nw4r::math::VEC3 first(nw4r::math::FAbs(pObj->mPos[0].x), pObj->mPos[0].y,
                           pObj->mPos[0].z);
    nw4r::math::VEC3 second(nw4r::math::FAbs(pObj->mPos[1].x), pObj->mPos[1].y,
                            pObj->mPos[1].z);
    nw4r::math::VEC3 sum = pObj->mPos[0] + pObj->mPos[1];

    f32 lean = Ratio(sum.y, -0.8f, 1.0f);
    sum.y = Lerp(-1.0f, 1.0f, lean);
    nw4r::math::VEC3 diff = first - second;

    f32 spreadX = Ratio(nw4r::math::FAbs(diff.x), 0.0f, pObj->mUnkA8);
    f32 spreadY = Ratio(nw4r::math::FAbs(diff.y), 0.0f, pObj->mUnkAC);
    nw4r::math::VEC3 keep(1.0f - spreadX, 1.0f - spreadY, 0.0f);
    nw4r::math::VEC3 look(sum.y * keep.y * 0.5f, diff.y * 0.5f,
                          sum.x * keep.x * 0.5f);

    f32 nearX = Ratio(nw4r::math::FAbs(diff.x), 0.0f, pObj->mUnkB4);
    f32 nearY = Ratio(nw4r::math::FAbs(diff.y), 0.0f, pObj->mUnkB8);
    nw4r::math::VEC3 rest(1.0f - nearX, 1.0f - nearY, 0.0f);
    nw4r::math::VEC3 move(0.5f * sum.x * rest.x, 0.0f,
                          0.5f * -sum.y * rest.y);

    pObj->mUnk5C.x = Lerp(pObj->mUnk5C.x, look.x, 1.0f);
    pObj->mUnk5C.y = Lerp(pObj->mUnk5C.y, look.y, 1.0f);
    pObj->mUnk5C.z = Lerp(pObj->mUnk5C.z, look.z, 1.0f);
    pObj->mUnk50.x = Lerp(pObj->mUnk50.x, move.x, step);
    pObj->mUnk50.z = Lerp(pObj->mUnk50.z, move.z, step);

    f32 side = pObj->mUnk38.z > 0.0f ? pObj->mUnkA0 : pObj->mUnkA4;
    pObj->mUnk50.y = pObj->mUnk9C * nw4r::math::FAbs(pObj->mUnk50.x) +
                     pObj->mUnk50.z * side;

    pObj->mUnk44.x = pObj->mUnk5C.x * pObj->mUnk74.x;
    pObj->mUnk44.y = pObj->mUnk5C.y * pObj->mUnk74.y;
    pObj->mUnk44.z = pObj->mUnk5C.z * pObj->mUnk74.z;
    pObj->mUnk38.x = pObj->mUnk50.x * pObj->mUnk68.x;
    pObj->mUnk38.y = pObj->mUnk50.y * pObj->mUnk68.y;
    pObj->mUnk38.z = pObj->mUnk50.z * pObj->mUnk68.z;

    if (lbl_804BF6B4) {
        pObj->mpDraw->unk10(&pObj->mUnk38);
    }

    nw4r::math::VEC3Sub(&pObj->mUnk80, &pObj->mUnk38,
                        pObj->mpDraw->unk20(pObj->mUnk13C));

    pObj->mUnk80.x = (pObj->mUnk80.x > 0.0f ? 1.0f : -1.0f) *
                     Ratio(nw4r::math::FAbs(pObj->mUnk80.x), pObj->mUnk140.x,
                           pObj->mUnk14C.x);
    pObj->mUnk80.y = (pObj->mUnk80.y > 0.0f ? 1.0f : -1.0f) *
                     Ratio(nw4r::math::FAbs(pObj->mUnk80.y), pObj->mUnk140.y,
                           pObj->mUnk14C.y);
    pObj->mUnk80.z = (pObj->mUnk80.z > 0.0f ? 1.0f : -1.0f) *
                     Ratio(nw4r::math::FAbs(pObj->mUnk80.z), pObj->mUnk140.z,
                           pObj->mUnk14C.z);

    pObj->mUnk94 = Ratio(nw4r::math::VEC3Len(&pObj->mUnk80), 0.5f, 2.0f);

    if (pObj->mWidth[0] > pObj->mWidth[1]) {
        pObj->mUnk8C = pObj->mWidth[0];
    } else {
        pObj->mUnk8C = -pObj->mWidth[1];
    }
    f32 width = Ratio(nw4r::math::FAbs(pObj->mUnk8C), 0.0f, 1.0f);
    pObj->mUnk8C = (pObj->mUnk8C > 0.0f ? 1.0f : -1.0f) * width;
}

extern u32 lbl_803C9BF8[];
extern "C" void* fn_801BB57C(void* pObj, s32 num);

/**
 * @brief Builds a glove trail with its drawing object
 */
extern "C" Unk80304488* fn_80304604(Unk80304488* pObj) {
    pObj->mpUnkVtbl = lbl_803C9BF8;
    pObj->mUnk9C = 0.5f;
    pObj->mUnkA0 = 0.8f;
    pObj->mUnkA4 = 0.6f;
    pObj->mUnkA8 = 0.8f;
    pObj->mUnkAC = 1.0f;
    pObj->mUnkB0 = 1.0f;
    pObj->mUnkB4 = 1.2f;
    pObj->mUnkB8 = 1.0f;
    pObj->mUnkBC = 1.0f;
    pObj->mUnkC0 = 0.05f;
    pObj->mUnk13C = 6;

    const Vec unk140 = {0.6f, 0.0f, 0.6f};
    pObj->mUnk140.x = unk140.x;
    pObj->mUnk140.y = unk140.y;
    pObj->mUnk140.z = unk140.z;
    const Vec unk14C = {0.1f, 4.0f, 1.0f};
    pObj->mUnk14C.x = unk14C.x;
    pObj->mUnk14C.y = unk14C.y;
    pObj->mUnk14C.z = unk14C.z;

    const Unk80304604Pair unkC4 = {{{1.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 1.0f}}};
    pObj->mUnkC4[0] = unkC4;
    const Unk80304604Pair unkDC = {{{0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
    pObj->mUnkC4[1] = unkDC;
    const Unk80304604Pair unkF4 = {{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}};
    pObj->mUnkC4[2] = unkF4;
    const Unk80304604Pair unk10C = {{{0.0f, 0.4f, 0.0f}, {0.05f, 2.0f, 0.05f}}};
    pObj->mUnkC4[3] = unk10C;
    const Unk80304604Pair unk124 = {{{0.5f, 1.0f, 0.5f}, {0.5f, 1.0f, 0.5f}}};
    pObj->mUnkC4[4] = unk124;

    void* pDraw = ::operator new(0x14);
    if (pDraw != NULL) {
        pDraw = fn_801BB57C(pDraw, 0x3C);
    }
    pObj->mpDraw = static_cast<Unk803044D0Draw*>(pDraw);
    return pObj;
}

extern "C" void fn_803044D0(Unk80304488* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->mPos[i] = RPUtlDohMath::VEC3_ZERO;
        pObj->mUp[i] = RPUtlDohMath::AXIS_YP;
        pObj->mWidth[i] = 0.0f;
    }

    pObj->mUnk38 = pObj->mUnk44 = pObj->mUnk50 = pObj->mUnk5C = pObj->mUnk80 =
        RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk68.x = pObj->mUnk68.y = pObj->mUnk68.z = 1.0f;
    pObj->mUnk74.x = pObj->mUnk74.y = pObj->mUnk74.z = 1.0f;

    pObj->mpDraw->unk0C();

    pObj->mUnk8C = pObj->mUnk90 = 0.0f;
}
