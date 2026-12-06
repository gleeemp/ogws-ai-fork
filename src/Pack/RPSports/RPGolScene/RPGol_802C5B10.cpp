#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <nw4r/math.h>

// Declarations of functions defined in other units
extern "C" {
void fn_8029C0A0(void* pObj);
nw4r::math::VEC3* fn_80296E30(nw4r::math::VEC3* pOut,
                              const nw4r::math::VEC3* pA,
                              const nw4r::math::VEC3* pB);
void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);
}

// Declarations of data defined in other units
extern "C" u32 lbl_803C88D8[];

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
    nw4r::math::VEC3 pos;
    f32 dist = radius;
    f32 range;

    fn_80296E30(&pos, pArg1, pArg2);

    if (pos.y > span) {
        return 0;
    }

    if (pos.y < 0.0f) {
        return 0;
    }

    range = span - 0.0f;

    if (range != 0.0f) {
        dist = dist + (0.0f - dist) * (pos.y - 0.0f) / range;
    }

    if (pos.x * pos.x + pos.z * pos.z > dist * dist) {
        return 0;
    }

    return 1;
}
