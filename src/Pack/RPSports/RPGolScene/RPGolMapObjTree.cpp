#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene.h>

#include <nw4r/math.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk80296238 {
    // total size: 0x54
    void* vtable;      // offset 0x0, size 0x4
    f32 field_0x4;     // offset 0x4, size 0x4
    f32 field_0x8;     // offset 0x8, size 0x4
    f32 field_0xC;     // offset 0xC, size 0x4
    f32 field_0x10;    // offset 0x10, size 0x4
    f32 field_0x14;    // offset 0x14, size 0x4
    s32 field_0x18;    // offset 0x18, size 0x4
    void* pUnk_0x1C;   // offset 0x1C, size 0x4
    void* pUnk_0x20;   // offset 0x20, size 0x4
    void* pUnk_0x24;   // offset 0x24, size 0x4
    void* pUnk_0x28;   // offset 0x28, size 0x4
    void* pUnk_0x2C;   // offset 0x2C, size 0x4
    nw4r::math::VEC3 pos;      // offset 0x30, size 0xC
    nw4r::math::VEC3 field_0x3C; // offset 0x3C, size 0xC
    u8 field_0x48;     // offset 0x48, size 0x1
    u8 pad_0x49[0x3];  // offset 0x49, size 0x3
    f32 field_0x4C;    // offset 0x4C, size 0x4
    f32 field_0x50;    // offset 0x50, size 0x4
};

//! Vtable of the object handled by this unit
extern u32 lbl_803C78F8[];

//! Distance from the camera, in world units squared
extern const f32 lbl_804C3FE0;

//! Zero
extern const f32 lbl_804C3FE8;

//! Pointer to the current render context
extern u8* lbl_804BF8C4;

//! Pointer to the scene context of the current stage
extern u8* lbl_804BF8D0;

// Declarations of functions defined in other units
extern "C" f32 PSVECSquareDistance(const Vec* pA, const Vec* pB);
// TODO(fork): mangled base-ctor kept: the derived class this constructor belongs to is not
// declared, so only its own constructor gives the base call plus retail's vtable store.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj);
extern "C" void Calc__10RPGrpModelFv(void* pModel);
extern "C" void fn_802902CC(void* pUnk);
extern "C" void fn_80290304();
extern "C" void fn_80291720(s32 arg0, void* pUnk, s32 arg2);
extern "C" void fn_802A39BC(nw4r::math::VEC2* pOut, const nw4r::math::VEC3* pPos,
                            s32 arg2);
extern "C" s32 fn_80296294(Unk80296238* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0);
extern "C" s32 fn_802963E8(Unk80296238* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0);


/**
 * @brief Reads the model data held by the object's first model
 *
 * @param pObj Unknown object
 */
extern "C" s32 fn_80296238(Unk80296238* pObj) {
    return *(s32*)((u8*)pObj->pUnk_0x1C + 0x4C);
}

/**
 * @brief Tests whether the object is close to the current camera
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80296244(Unk80296238* pObj) {
    const Vec* pCameraPos = (const Vec*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x54);

    pObj->field_0x48 = PSVECSquareDistance(pObj->pos, pCameraPos) < lbl_804C3FE0;
}

/**
 * @brief Clamps a value to the given range
 *
 * @param value Value to clamp
 * @param min Minimum value
 * @param max Maximum value
 */
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max) {
    if (value < min) {
        return min;
    }

    if (value > max) {
        return max;
    }

    return value;
}

/**
 * @brief Subtracts one position from another
 *
 * @param pOut Result position
 * @param pA First position
 * @param pB Subtracted position
 */
extern "C" nw4r::math::VEC3* fn_80296E30(nw4r::math::VEC3* pOut,
                                         const nw4r::math::VEC3* pA,
                                         const nw4r::math::VEC3* pB) {
    return nw4r::math::VEC3Sub(pOut, pA, pB);
}

/**
 * @brief Constructs the object
 *
 * @param pObj Unknown object
 */
extern "C" Unk80296238* fn_80296E54(Unk80296238* pObj) {
    __ct__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj);

    pObj->pUnk_0x1C = NULL;
    pObj->vtable = lbl_803C78F8;
    pObj->pUnk_0x20 = NULL;
    pObj->pUnk_0x24 = NULL;
    pObj->pUnk_0x28 = NULL;
    pObj->pUnk_0x2C = NULL;

    return pObj;
}

/**
 * @brief Updates or draws the object's models
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8029661C(Unk80296238* pObj) {
    if (pObj->pUnk_0x24 != NULL && !(pObj->field_0x4C < lbl_804C3FE8)) {
        if (*(s32*)(lbl_804BF8C4 + 0xB4) != 3) {
            void* pModel = pObj->pUnk_0x2C;

            if (pModel != NULL) {
                fn_80291720(1, *(void**)((u8*)pModel + 0x4), 1);
                Calc__10RPGrpModelFv(*(void**)((u8*)pObj->pUnk_0x2C + 0x4));
            }
        }

        if (pObj->pUnk_0x24 == pObj->pUnk_0x20) {
            fn_80290304();
        }

        fn_802902CC(pObj->pUnk_0x24);
    }
}

/**
 * @brief Tests whether the object collides with the given point
 *
 * @param pObj Unknown object
 * @param arg1 First argument
 * @param arg2 Second argument
 * @param arg3 Third argument
 * @param farg0 Additional length
 */
extern "C" s32 fn_8029653C(Unk80296238* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0) {
    nw4r::math::VEC2 pos;

    fn_802A39BC(&pos, &pObj->pos, arg1);

    f32 len = (pObj->field_0x10 * pObj->field_0x3C.x) + farg0;

    if ((pos.x * pos.x + pos.y * pos.y) > (len * len)) {
        return 0;
    }

    if (pObj->field_0x18 == 1) {
        return fn_802963E8(pObj, arg1, arg2, arg3, farg0);
    }

    return fn_80296294(pObj, arg1, arg2, arg3, farg0);
}

extern "C" s32 fn_802B66C4(s32 arg1, nw4r::math::VEC3* pPos, f32 a, f32 b, f32 c,
                           s32 d, s32 e);
extern "C" s32 fn_802B687C(s32 arg1, nw4r::math::VEC3* pPos, f32 a, f32 b, s32 c,
                           s32 d);
extern "C" s32 fn_802C68A4(s32 arg1, nw4r::math::VEC3* pPos, f32 a, f32 b);

//! Length added to the collision radius
extern const f32 lbl_804C3FE4;

/**
 * @brief Tests the object against the given position and updates it
 *
 * @param pObj Unknown object
 * @param arg1 First argument
 * @param arg2 Second argument
 * @param arg3 Third argument
 * @param farg0 Additional length
 */
extern "C" s32 fn_80296294(Unk80296238* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0) __attribute__((never_inline));
extern "C" s32 fn_80296294(Unk80296238* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0) {
    f32 radiusX = pObj->field_0x4 * pObj->field_0x3C.x;
    f32 radiusY = pObj->field_0x8 * pObj->field_0x3C.y;

    if (fn_802B66C4(arg1, &pObj->pos, farg0, lbl_804C3FE4 + radiusX, radiusY, 0,
                    0)) {
        return fn_802B66C4(arg1, &pObj->pos, farg0, radiusX, radiusY, arg2,
                           arg3) != 0;
    }

    nw4r::math::VEC3 pos = pObj->pos;
    pos.y += pObj->field_0xC * pObj->field_0x3C.y;

    switch (fn_802C68A4(arg1, &pos, pObj->field_0x10 * pObj->field_0x3C.x,
                        pObj->field_0x14 * pObj->field_0x3C.y)) {
    default:
        return 3;
    case 0:
        return 0;
    }
}

/**
 * @brief Tests the object against the given position and updates it
 *
 * @param pObj Unknown object
 * @param arg1 First argument
 * @param arg2 Second argument
 * @param arg3 Third argument
 * @param farg0 Additional length
 */
extern "C" s32 fn_802963E8(Unk80296238* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0) __attribute__((never_inline));
extern "C" s32 fn_802963E8(Unk80296238* pObj, s32 arg1, s32 arg2, s32 arg3,
                           f32 farg0) {
    f32 radiusX = pObj->field_0x4 * pObj->field_0x3C.x;
    f32 radiusY = pObj->field_0x8 * pObj->field_0x3C.y;

    if (fn_802B66C4(arg1, &pObj->pos, farg0, lbl_804C3FE4 + radiusX, radiusY, 0,
                    0)) {
        return fn_802B66C4(arg1, &pObj->pos, farg0, radiusX, radiusY, arg2,
                           arg3) != 0;
    }

    nw4r::math::VEC3 pos = pObj->pos;
    pos.y += pObj->field_0xC * pObj->field_0x3C.y;

    switch (fn_802B687C(arg1, &pos, farg0,
                        pObj->field_0x10 * pObj->field_0x3C.x, arg2, arg3)) {
    default:
        return 2;
    case 0:
        return 0;
    }
}


extern "C" s32 fn_8029BDF8(void* pData, nw4r::math::VEC3* pPos, f32 arg);
extern "C" f32 fn_80295D74(nw4r::math::VEC3* pA, nw4r::math::VEC3* pB,
                           void* pData);
extern "C" char* fn_8029D978();
extern "C" int strcmp(const char* s1, const char* s2);
extern "C" u8 lbl_8038E4A0[];
extern "C" u8 lbl_804A89CC[];
extern "C" const f32 lbl_804C400C;
extern "C" const f32 lbl_804C4020;
extern "C" const f32 lbl_804C4024;
extern "C" const f32 lbl_804C4028;

/**
 * @brief Updates the object's collision models from the given data
 *
 * @param pObj Unknown object
 * @param pData Unknown data
 */
extern "C" void fn_80296C7C(Unk80296238* pObj, u8* pData) {
    s32 ret = fn_8029BDF8(pData, &pObj->pos, lbl_804C4020);

    s32 mode = *(s32*)(pData + 4);
    if (mode == 3) {
        nw4r::math::VEC3* pRot =
            (nw4r::math::VEC3*)(*(u8**)(pData + 0x3C) + 0x18);
        nw4r::math::VEC3 vec = *(nw4r::math::VEC3*)*(void**)(pData + 0x40);

        vec.x += pRot->x * lbl_804C400C;
        vec.y += pRot->y * lbl_804C400C;
        vec.z += pRot->z * lbl_804C400C;

        nw4r::math::VEC3 diff;
        fn_80296E30(&diff, &vec, &pObj->pos);

        f32 dist = fn_80295D74(&diff, pRot, lbl_804A89CC);
        dist = dist > lbl_804C3FE8 ? dist : -dist;

        f32 f38 = *(f32*)(pData + 0x38);
        if (dist < lbl_804C4024 * f38) {
            pObj->pUnk_0x24 = pObj->pUnk_0x1C;
            pObj->pUnk_0x2C = pObj->pUnk_0x28;
        } else {
            pObj->pUnk_0x24 = NULL;
            pObj->pUnk_0x2C = NULL;
        }
    } else if (mode == 9) {
        if (strcmp(fn_8029D978(), (const char*)lbl_8038E4A0 + 0x3D) == 0 &&
            pObj->field_0x18 == 1 && pObj->pos.z > lbl_804C4028) {
            pObj->pUnk_0x24 = pObj->pUnk_0x20;
            pObj->pUnk_0x2C = NULL;
        } else {
            pObj->pUnk_0x24 = pObj->pUnk_0x1C;
            pObj->pUnk_0x2C = pObj->pUnk_0x28;
        }
    } else {
        if (ret != 0) {
            pObj->pUnk_0x24 = pObj->pUnk_0x1C;
            pObj->pUnk_0x2C = pObj->pUnk_0x28;
        } else {
            pObj->pUnk_0x24 = pObj->pUnk_0x20;
            pObj->pUnk_0x2C = NULL;
        }
    }
}
