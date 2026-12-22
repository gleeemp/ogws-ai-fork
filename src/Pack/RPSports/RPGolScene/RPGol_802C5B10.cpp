#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C5B10.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

#include <nw4r/math.h>

// Declarations of functions defined in other units
extern "C" {
void fn_8029C0A0(void* pObj);
nw4r::math::VEC3* fn_80292294(void* pArg);
f32 fn_80295D74(const nw4r::math::VEC3* pArg1, const nw4r::math::VEC3* pArg2,
                void* pArg3);
nw4r::math::VEC3* fn_80296E30(nw4r::math::VEC3* pOut,
                              const nw4r::math::VEC3* pA,
                              const nw4r::math::VEC3* pB);
void fn_8029BF54(void* pObj, void* pSrc);
void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);
}

// Declarations of data defined in other units
extern "C" u32 lbl_803C88D8[];
extern "C" Unk8029C180Root* lbl_804BF8D0;
extern "C" void* lbl_804BF868;
extern "C" u8 lbl_804A89CC[];

/**
 * @brief Maps a value from one range to another
 * @details fabricated: a local helper whose inlining leaves the zero offset
 * subtractions in the result.
 */
static inline f32 MapRange(f32 value, f32 inMin, f32 inMax, f32 outMin,
                           f32 outMax) {
    f32 range = inMax - inMin;

    return range == 0.0f
               ? outMin
               : outMin + (outMax - outMin) * (value - inMin) / range;
}

/**
 * @brief Camera object operated on by this unit
 */
struct Unk802C5B10 {
    u32* pVtbl;      // at 0x0
    u32 field_0x04;  // at 0x4
    u8 pad_08[0x34]; // at 0x8
};

/**
 * @brief Returns the distance this unit keeps from the ball
 */
extern "C" f32 fn_802C5B10() {
    return 1000.0f;
}

/**
 * @brief Constructor
 *
 * @param pObj Camera object
 * @return Camera object
 */
extern "C" Unk802C5B10* fn_802C6800(Unk802C5B10* pObj) {
    fn_8029C0A0(pObj);

    pObj->field_0x04 = 5;
    pObj->pVtbl = lbl_803C88D8;

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified camera object
 *
 * @param pObj Camera object
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802C6844(Unk802C5B10* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Tests whether a position is close enough to the ball
 *
 * @param pArg1 First position
 * @param pArg2 Subtracted position
 * @param radius Radius of the ball
 * @param span Span of the allowed range
 */
extern "C" u32 fn_802C68A4(const nw4r::math::VEC3* pArg1,
                           const nw4r::math::VEC3* pArg2, f32 radius, f32 span) {
    nw4r::math::VEC2 flat;
    nw4r::math::VEC3 pos;
    f32 dist = radius;

    fn_80296E30(&pos, pArg1, pArg2);

    if (pos.y > span) {
        return 0;
    }

    if (pos.y < 0.0f) {
        return 0;
    }

    dist = MapRange(pos.y, 0.0f, span, dist, 0.0f);

    flat.y = pos.z;
    flat.x = pos.x;

    if (flat.x * flat.x + flat.y * flat.y > dist * dist) {
        return 0;
    }

    return 1;
}

/**
 * @brief Tests whether this unit is in position to hit the ball
 *
 * @param pObj Object
 * @return Result code
 */
extern "C" s32 fn_802C5B18(RPGolCamera* pObj) {
    Unk8029C180Ctx* pWorld = lbl_804BF8D0->pContext;
    nw4r::math::VEC3* pPos;
    nw4r::math::VEC3* pMark;
    u16 state = pWorld->mUnk6C;
    BOOL flag = state == 6 || state == 10 || state == 11;

    if (!flag) {
        return 2;
    }

    RPGolSimulateManagerObj* pGol = lbl_804BF890->pCurrent;

    if (pGol->field_5C == 0) {
        return 0;
    }

    pPos = &pWorld->mPos;
    pMark = fn_80292294(lbl_804BF868);
    nw4r::math::VEC3 v;

    fn_80296E30(&v, pPos, pMark);

    f32 angle = fn_80295D74(pObj->mpRow + 2, &v, &lbl_804A89CC);

    angle = angle > 0.0f ? angle : -angle;

    if (angle > 0.7853982f) {
        return 2;
    }

    struct Vec2 {
        f32 x;
        f32 z;
    } d;

    d.z = pPos->z - pMark->z;
    d.x = pPos->x - pMark->x;

    BOOL near = d.x * d.x + d.z * d.z < 1225.0f;
    if (near) {
        return 2;
    }

    return pGol->field_58 >= 10;
}

/**
 * @brief Updates a tracking object from the ball and world state
 *
 * @param pObj Object
 * @param pSrc Source transform copied into the object
 */
// TODO(fork): 97.14% registers: pWorld and pMark take swapped callee-saved
// registers, and the first VEC2Len block assigns f2/f3 differently.
extern "C" void fn_802C6594(RPGolCameraC5B10* pObj, u8* pSrc) {
    fn_8029BF54(pObj, pSrc);

    Unk8029C180Ctx* pWorld;
    nw4r::math::VEC3* pMark;
    RPGolSimulateManagerObj* pGol;

    pMark = fn_80292294(lbl_804BF868);
    pGol = lbl_804BF890->pCurrent;
    pWorld = lbl_804BF8D0->pContext;

    f32* pTarget = (f32*)pObj->mpPos;

    pObj->mUnk78 = *pGol->mpUnk4C;
    pObj->mUnk84 = 0.0f;

    nw4r::math::VEC2 toTarget;
    nw4r::math::VEC2 toMark;
    nw4r::math::VEC2 matDir;
    nw4r::math::VEC2 toWorld;

    toTarget.y = pObj->mUnk78.z - pTarget[2];
    toTarget.x = pObj->mUnk78.x - pTarget[0];
    pObj->mUnk88 = nw4r::math::VEC2Len(&toTarget);

    toMark.y = pObj->mUnk78.z - pMark->z;
    toMark.x = pObj->mUnk78.x - pMark->x;
    pObj->mUnk8C = nw4r::math::VEC2Len(&toMark);

    matDir.y = pObj->mpRow[2].z;
    matDir.x = pObj->mpRow[2].x;
    f32 horiz = nw4r::math::VEC2Len(&matDir);

    pTarget = (f32*)pObj->mpPos;

    pObj->mUnk90 = pTarget[1] - pWorld->mPos.y;

    toWorld.y = pWorld->mPos.z - pTarget[2];
    toWorld.x = pWorld->mPos.x - pTarget[0];
    f32 dist = nw4r::math::VEC2Len(&toWorld);

    f32 pitch = pObj->mUnk90 - pObj->mpRow[2].y * dist / horiz;

    pObj->mUnk9C = 0.0f;
    pObj->mUnk98 = pObj->mFovY;
    pTarget = (f32*)pObj->mpPos;
    pObj->mUnk94 = pitch;

    pObj->mUnk60.x = pTarget[0];
    pObj->mUnk60.y = pTarget[1];
    pObj->mUnk60.z = pTarget[2];
    pObj->mUnk6C.x = 0.0f;
    pObj->mUnk6C.y = 0.0f;
    pObj->mUnk6C.z = 0.0f;

    pObj->mUnk48.x = pWorld->mPos.x;
    pObj->mUnk48.y = pWorld->mPos.y;
    pObj->mUnk48.z = pWorld->mPos.z;
    pObj->mUnk48.y += pitch;
    pObj->mUnk54.x = 0.0f;
    pObj->mUnk54.y = 0.0f;
    pObj->mUnk54.z = 0.0f;

    pObj->mUnkA0 = 1;
    pObj->mUnkA1 = 0;
    pObj->mUnkA2 = 0;
    pObj->mUnkA4 = 0.0f;
    pObj->mUnkA8 = 0.0f;
    pObj->mUnkAC = 0.0f;
    pObj->mUnkB0 = 0.0f;
    pObj->mUnkB4 = 0.0f;
}
