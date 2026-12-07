#include <Pack/types_pack.h>
#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_8029BD90(void* pThis, void* pParam);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pThis, int freeFlag);

// Declarations of data defined in other units
extern f32 lbl_804C4110;

// Declarations of data defined in this unit
extern f32 lbl_804BF8F8;

/**
 * @brief Camera tilt controller
 * @details Applies the tilt of the golf camera to the current frame's view.
 */
struct RPGolCameraTilt {
    u32 vtable;      // at 0x0
    u32 unk4;        // at 0x4
    u8 pad8[0x30];   // at 0x8
    f32 mTilt;       // at 0x38
    void* mpView;    // at 0x3C
    f32* mpTarget;   // at 0x40
    void* unk44;     // at 0x44
    f32 unk48;       // at 0x48
    f32 unk4C;       // at 0x4C
    f32 unk50;       // at 0x50
    f32 unk54;       // at 0x54
    f32 unk58;       // at 0x58
    f32 unk5C;       // at 0x5C
    f32 unk60;       // at 0x60
    void* mpCamera;  // at 0x64
};

/**
 * @brief Context of the camera manager, up to its mode
 */
struct Unk802A7868Ctx {
    u8 pad0[0x6C]; // at 0x0
    u16 unk6C;     // at 0x6C
};

/**
 * @brief Root of the camera manager
 */
struct Unk802A7868Root {
    u8 pad0[0x334];             // at 0x0
    Unk802A7868Ctx* pContext;   // at 0x334
};

/**
 * @brief Object allocated by the constructor of this controller
 */
struct Unk802A7930Alloc {
    u8 pad0[0x4C]; // at 0x0
};

extern "C" Unk802A7868Root* lbl_804BF8D0;
extern "C" u8* lbl_804BF890;
extern u32 lbl_803C7DF0[];
extern f32 lbl_804C434C;
extern f32 lbl_804C4380;
extern f32 lbl_804C4384;
extern f32 lbl_804C4338;
extern f32 lbl_804C433C;
extern f32 lbl_804C4340;
extern f32 lbl_804C4344;
extern f32 lbl_804C4348;
extern f32 lbl_804C4350;
extern f32 lbl_804C4354;
extern f32 lbl_804C4358;
extern f32 lbl_804C435C;
extern f32 lbl_804C4360;
extern f32 lbl_804C4364;
extern f32 lbl_804C4368;
extern f32 lbl_804C436C;
extern f32 lbl_804C4370;

struct Unk804BF870Tilt {
    u8 pad_00[0x8]; // at 0x0
    void* unk08;    // at 0x8
};

extern Unk804BF870Tilt* lbl_804BF870;

/**
 * @brief Camera context, as seen by this unit
 */
struct UnkTiltCtx {
    u8 pad_00[0x4C]; // at 0x0
    nw4r::math::VEC3* pVec4C; // at 0x4C
    u8 pad_50[0x8];  // at 0x50
    u8 unk58;       // at 0x58
    u8 pad_59[0x3];  // at 0x59
    u8 unk5C;       // at 0x5C
    u8 pad_5D[0x1B]; // at 0x5D
    nw4r::math::VEC3 unk78; // at 0x78
    u8 pad_84[0x14]; // at 0x84
    u8 unk98;       // at 0x98
    u8 pad_99[0x6F]; // at 0x99
    s32 unk108;     // at 0x108
    s32 unk10C;     // at 0x10C
};

extern "C" void fn_8029792C();
extern "C" void fn_802B6544(void* pObj, void* pArg, f32 value);
extern "C" f32 fn_802B65D0(void* pObj, void* pArg1, void* pArg2);
extern "C" s32 fn_802978F0(void* pObj);
extern "C" s32 fn_80297124(void* pObj);
extern "C" void fn_80295B78(void* pObj);
extern "C" void fn_802A3CF4(void* pObj, f32 a, f32 b);
extern "C" void fn_8029859C(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pIn,
                           f32 scale);
extern "C" void fn_80296E30(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB);
extern "C" f32 fn_8029605C(const nw4r::math::VEC3* pIn,
                          nw4r::math::VEC3* pOut);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);

extern "C" void fn_8029BF54(void* pDst, const void* pSrc);
extern "C" void fn_8029C0A0(RPGolCameraTilt* pThis);
extern "C" void* fn_802B6658(void* pMem);

/**
 * @brief Camera parameters the tilt is applied to
 */
struct RPGolCameraTiltParam {
    u8 pad0[0xCC];    // at 0x0
    u8 dataCC[0x0C];  // at 0xCC
    u8 dataD8[0x34];  // at 0xD8
    s32 mFlags;       // at 0x10C
};

/**
 * @brief Applies the tilt to the camera view
 *
 * @param pThis Camera tilt controller
 * @param pParam Camera parameters
 */
extern "C" void fn_802A7444(RPGolCameraTilt* pThis,
                            RPGolCameraTiltParam* pParam) {
    void* pView = pParam->mFlags >= 0 ? (void*)pParam->dataD8
                                      : (void*)pParam->dataCC;

    fn_8029BD90(pThis, pView);
}

/**
 * @brief Updates the target and tilt values of this controller
 *
 * @param pThis Camera tilt controller
 * @param pSrc Camera state to copy from
 */
extern "C" void fn_802A7868(RPGolCameraTilt* pThis, void* pSrc) {
    fn_8029BF54(pThis, pSrc);

    pThis->unk48 = lbl_804C434C;
    pThis->unk4C = pThis->mpTarget[1];

    bool flag = false;
    u32 idx = lbl_804BF8D0->pContext->unk6C + 0xFFFA;
    if ((u16)idx <= 5 && ((1 << idx) & 0x31) != 0) {
        flag = true;
    }
    f32 f2 = flag ? lbl_804C4380 : lbl_804C4384;

    f32 sum = pThis->mpTarget[1] + f2;
    pThis->unk54 = lbl_804C434C;
    pThis->unk50 = sum;

    f32* pVec = *(f32**)(*(u8**)(lbl_804BF890 + 0x6B4) + 0x4C);
    pThis->unk58 = pVec[0];
    pThis->unk5C = pVec[1];
    pThis->unk60 = pVec[2];
}

/**
 * @brief Constructs this camera tilt controller
 *
 * @param pThis Camera tilt controller
 */
extern "C" RPGolCameraTilt* fn_802A7930(RPGolCameraTilt* pThis) {
    fn_8029C0A0(pThis);

    pThis->unk4 = 2;
    pThis->vtable = (u32)lbl_803C7DF0;

    Unk802A7930Alloc* pMem = new Unk802A7930Alloc;
    if (pMem != NULL) {
        pMem = (Unk802A7930Alloc*)fn_802B6658(pMem);
    }
    pThis->mpCamera = pMem;

    return pThis;
}

/**
 * @brief Destroys this camera tilt controller and optionally frees it
 *
 * @param pThis Camera tilt controller
 * @param freeFlag Whether the controller should be freed
 * @return Destroyed controller
 */
extern "C" void* fn_802A798C(RPGolCameraTilt* pThis, int freeFlag) {
    if (pThis != NULL) {
        // The intermediate base destructors are null-checked by the compiler
        if (pThis != NULL) {
            if (pThis != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv(pThis, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pThis);
        }
    }

    return pThis;
}

/**
 * @brief Initializes the tilt angle of this controller
 */
extern "C" void fn_802A79EC() {
    lbl_804BF8F8 = lbl_804C4110;
}


/**
 * @brief Updates the camera tilt from the current camera context
 *
 * @param pThis Camera tilt controller
 */
extern "C" void fn_802A7460(RPGolCameraTilt* pThis) {
    bool flag = false;
    u32 idx = lbl_804BF8D0->pContext->unk6C + 0xFFFA;
    if ((u16)idx <= 5 && ((1 << idx) & 0x31) != 0) {
        flag = true;
    }

    UnkTiltCtx* pCtx = (UnkTiltCtx*)*(void**)(lbl_804BF890 + 0x6B4);

    fn_802B6544(pThis->mpCamera, lbl_804BF870->unk08, lbl_804C4338);
    void* pArg = pThis->unk44;
    fn_8029792C();
    f32 f31 = fn_802B65D0(pThis->mpCamera, pArg, (u8*)pCtx + 0xFC);

    if (pCtx->unk5C != 0) {
        if (pThis->unk54 < lbl_804C433C) {
            pThis->unk54 += lbl_804C4340;
            if (pThis->unk54 > lbl_804C433C) {
                pThis->unk54 = lbl_804C433C;
            }
        } else {
            pThis->unk54 -= lbl_804C4340;
            if (pThis->unk54 < lbl_804C433C) {
                pThis->unk54 = lbl_804C433C;
            }
        }
    }

    if (pThis->unk50 > pThis->unk4C) {
        pThis->unk4C += pThis->unk54;
        if (pThis->unk4C > pThis->unk50) {
            pThis->unk4C = pThis->unk50;
        }
    } else {
        pThis->unk4C -= pThis->unk54;
        if (pThis->unk4C < pThis->unk50) {
            pThis->unk4C = pThis->unk50;
        }
    }

    f32 rate = flag ? lbl_804C4344 : lbl_804C4348;
    pThis->mpTarget[1] =
        pThis->mpTarget[1] + rate * (pThis->unk4C - pThis->mpTarget[1]);

    if (pCtx->unk98 != 0) {
        return;
    }

    s32 frames = (pCtx->unk10C >= 0 ? pCtx->unk10C : pCtx->unk108) - pCtx->unk58;
    if (frames > 0x3C) {
        frames = 0x3C;
    }
    f32 f30 = (f32)frames;

    nw4r::math::VEC3 vec = *pCtx->pVec4C;
    if (f30 > lbl_804C434C) {
        nw4r::math::VEC3 delta;
        fn_8029859C(&delta, &pCtx->unk78, lbl_804C4350);
        vec.x += delta.x * f30;
        vec.y += delta.y * f30;
        vec.z += delta.z * f30;
    }

    if (flag) {
        if (fn_802978F0(pCtx) == 0 && fn_80297124(pCtx) == 0) {
            pThis->unk58 = vec.x;
            pThis->unk5C = vec.y;
            pThis->unk60 = vec.z;
        } else {
            pThis->unk58 = vec.x;
            pThis->unk60 = vec.z;
        }
    } else {
        pThis->unk58 = vec.x;
        pThis->unk5C = vec.y;
        pThis->unk60 = vec.z;
    }

    nw4r::math::VEC3 diff;
    fn_80296E30(&diff, (nw4r::math::VEC3*)pThis->mpTarget,
                (nw4r::math::VEC3*)&pThis->unk58);
    if (flag) {
        diff.y -= lbl_804C4354;
    }

    f32 len = fn_8029605C(&diff, &diff);
    if (len > lbl_804C434C) {
        f32 step = f31 > lbl_804C434C ? lbl_804C4340 : lbl_804C4358;
        f32 t = pThis->unk48 + step;
        if (t > lbl_804C435C) {
            t = lbl_804C435C;
        }
        pThis->unk48 = t;

        nw4r::math::VEC3Lerp(&diff, &diff,
                             (nw4r::math::VEC3*)((u8*)pThis->mpView + 0x18), t);

        if (fn_8029605C(&diff, &diff) > lbl_804C434C) {
            fn_80295B78(pThis->mpView);
        }
    }

    if (len > lbl_804C434C) {
        fn_802A3CF4(pThis->mpView, lbl_804C4360,
                    *(f32*)((u8*)pThis->mpView + 0x10));
        f32 rate2 = flag ? lbl_804C4364 : lbl_804C4368;
        f32 v = lbl_804BF8F8 * rate2 / (len * f31);
        v = lbl_804C4354 * *(f32*)((u8*)pCtx + 0x84) + v;
        v = fn_8029683C(v, lbl_804C436C, lbl_804BF8F8);

        f32 rate3 = flag ? lbl_804C4344 : lbl_804C4370;
        pThis->mTilt = pThis->mTilt + rate3 * (v - pThis->mTilt);
    }
}
