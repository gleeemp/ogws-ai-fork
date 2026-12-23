#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

// Extern Functions
extern "C" int fn_801C4900(Unk8026F108* pObj, Unk803C69B0* pState);
extern "C" void fn_801C4914(Unk8026F108* pObj);
extern "C" void fn_801C48F4(Unk8026F108* pObj, Unk803C69B0* pState);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut,
                            const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB);
extern "C" void fn_801BF308(nw4r::math::VEC3* pOut,
                            const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB);
extern "C" void fn_801BF32C(nw4r::math::VEC3* pOut,
                            const nw4r::math::VEC3* pIn, f32 scale);
extern "C" void fn_80254AD0(Vec* pOut, const Unk8026F128Inner* pIn);
extern "C" void fn_80253060(Vec* pOut, const Unk8026F128Inner* pIn);
extern "C" s32 fn_80275AB8(Unk8026F108* pThis, const Vec* pPos);
extern "C" void fn_8025C0AC(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB, f32 t);
extern "C" void fn_8024F0E4(Unk803C6148* pObj);
extern "C" void fn_8026E440(Unk8026E440* pObj, f32 f);

// Extern Data
extern "C" u8 lbl_804A7EB0[];
extern "C" float lbl_804C3918;
extern "C" float lbl_804C391C;
u8 lbl_804BE3B0 = 1;
float lbl_804BE3B4 = 20.0f;
u8 lbl_804BE3CC = 1;
u8 lbl_804BE3E0 = 1;
u8 lbl_804BE400 = 1;
float lbl_804BE3B8 = 30.0f;
float lbl_804BE3BC = 0.05f;
float lbl_804BE3C0 = 0.015f;
float lbl_804BE3C4 = 0.05f;
float lbl_804BE3C8 = 2.0f;
float lbl_804BE3D0 = 100.0f;
float lbl_804BE3D4 = 400.0f;
float lbl_804BE3D8 = 600.0f;
float lbl_804BE3DC = 800.0f;
float lbl_804BE3E4 = 50.0f;
float lbl_804BE3E8 = 250.0f;
float lbl_804BE3EC = 350.0f;
float lbl_804BE3F0 = 140.0f;
float lbl_804BE3F4 = 400.0f;
float lbl_804BE3F8 = 0.001f;
float lbl_804BE3FC = 0.01f;
float lbl_804BE404 = 0.2f;
float lbl_804BE408 = 6.0f;
float lbl_804BE40C = 10000.0f;
float lbl_804BE410 = 60.0f;
float lbl_804BE414 = 20.0f;
float lbl_804BE418 = 12.0f;
float lbl_804BE41C = 0.3f;
float lbl_804BE420 = 1.5f;
float lbl_804BE424 = 0.1f;
float lbl_804BE428 = 60.0f;
float lbl_804BE42C = 30.0f;
float lbl_804BE430 = 200.0f;
float lbl_804BE434 = 0.001f;
float lbl_804BE438 = 1.0f;
float lbl_804BE43C = 14.0f;
float lbl_804BE440 = 0.0001f;
float lbl_804BE4D0 = 200.0f;
float lbl_804BE4F0 = 21.0f;
float lbl_804BE4F4 = 1.8f;
float lbl_804BE4F8 = 16.0f;
float lbl_804BE4FC = 200.0f;
float lbl_804BE500 = 200.0f;
float lbl_804BE504 = 1.0f;
extern "C" const float lbl_804BE508;

/**
 * @brief Updates the shot aim state machine
 */
extern "C" void fn_80277D0C(Unk8026F108* pThis) {
    nw4r::math::VEC3 pos;    // at 0xc8
    nw4r::math::VEC3 vecBC;  // at 0xbc
    nw4r::math::VEC3 vecB0;  // at 0xb0
    nw4r::math::VEC3 vecA4;  // at 0xa4
    nw4r::math::VEC3 tmp;    // at 0x98
    nw4r::math::VEC3 v8C;    // at 0x8c
    nw4r::math::VEC3 v80;    // at 0x80
    nw4r::math::VEC3 v74;    // at 0x74
    nw4r::math::VEC3 v68;    // at 0x68
    nw4r::math::VEC3 v5C;    // at 0x5c
    nw4r::math::VEC3 v50;    // at 0x50
    nw4r::math::VEC3 v44;    // at 0x44
    nw4r::math::VEC3 v38;    // at 0x38
    nw4r::math::VEC3 v2C;    // at 0x2c
    nw4r::math::VEC3 v20;    // at 0x20
    nw4r::math::VEC3 v14;    // at 0x14
    nw4r::math::VEC3 v8;     // at 0x8

    fn_80254AD0((Vec*)&pos, pThis->mpUnk270->mpUnk08);
    fn_80253060((Vec*)&vecBC, pThis->mpUnk270->mpUnk08);

    vecB0 = pThis->mpUnk26C->mUnk08;
    vecA4 = pThis->mpUnk26C->mUnk20;
    float var = pThis->mpUnk26C->mUnk2C;

    fn_801BF1CC(&tmp, &pos, &vecB0);

    switch (pThis->mUnk2AC) {
    case 0:
        if (pThis->mUnk2B0 > lbl_804BE414) {
            float zero = 0.0f;
            pThis->mUnk2AC++;
            pThis->mUnk28C = zero;
            pThis->mUnk288 = zero;
            pThis->mUnk284 = zero;
        }
        if (fn_80275AB8(pThis, (Vec*)&pos) == 0) {
            fn_801C48F4(pThis, &pThis->mStates[0]);
        }
        break;
    case 1:
        fn_801BF1CC(&v8C, &pos, &pThis->mUnk290);
        v8C.y = 0.0f;
        PSVECNormalize((const Vec*)&v8C, (Vec*)&v8C);
        fn_801BF32C(&v74, &v8C, lbl_804BE418);
        fn_801BF1CC(&v68, &pThis->mUnk290, &v74);
        pThis->mUnk2B4 = v68;
        pThis->mUnk2B4.y = lbl_804BE420;
        v80 = v8C;
        v80.y = lbl_804BE41C;
        fn_801BF32C(&v5C, &v80, lbl_804BE430);
        fn_801BF308(&v50, &pThis->mUnk2B4, &v5C);
        pThis->mUnk2C0 = v50;
        pThis->mUnk268 = lbl_804BE428;
        pThis->mUnk2B0 = 0.0f;
        pThis->mUnk2AC++;
        // fallthrough
    case 2: {
        float t = pThis->mUnk2B0 / lbl_804BE42C;
        if (t < 1.0f) {
            t = 1.0f;
        }
        fn_801BF1CC(&v44, &pThis->mUnk2B4, &vecB0);
        fn_801BF32C(&v38, &v44, lbl_804BE424);
        fn_801BF308(&v2C, &vecB0, &v38);
        vecB0 = v2C;
        fn_801BF1CC(&v20, &pThis->mUnk2C0, &vecA4);
        fn_801BF32C(&v14, &v20, lbl_804BE424);
        fn_801BF308(&v8, &vecA4, &v14);
        vecA4 = v8;
        var = lbl_804BE424 * (pThis->mUnk268 - var) + var;
        if (lbl_804BE400 != 0) {
            if (pThis->mUnk204 == 6) {
                if (pThis->mUnk2B0 > lbl_804BE410) {
                    fn_801C48F4(pThis, &pThis->mStates[8]);
                }
            } else if ((vecBC.y < 0.0f && pos.y < lbl_804BE40C) ||
                       pThis->mUnk20D != 0) {
                pThis->mUnk2A8 = 1;
                pThis->mUnk210 = 0.0f;
                pThis->mUnk2AC++;
            }
        }
        break;
    }
    case 3: {
        float time = pThis->mUnk210 + lbl_804BE440;
        pThis->mUnk210 = time;
        if (time > lbl_804BE3FC) {
            pThis->mUnk210 = lbl_804BE3FC;
        }
        vecB0.y = pThis->mUnk210 * (lbl_804BE43C - vecB0.y) + vecB0.y;
        var = lbl_804BE434 * (pThis->mUnk23C * lbl_804BE438 - var) + var;
        break;
    }
    }

    pThis->mpUnk26C->mUnk08 = vecB0;
    pThis->mpUnk26C->mUnk20 = vecA4;
    pThis->mpUnk26C->mUnk2C = var;
    pThis->mUnk2B0 = pThis->mUnk2B0 + lbl_804BE504;
}

/**
 * @brief Resets the shot state
 */
extern "C" void fn_802780D0(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
}

/**
 * @brief Updates the shot pitch state machine
 */
// TODO(fork): 99.96% registers: the y factor's final fmadds swaps its two multiply operands.
// An inline ratio (value - min) / (max - min) there matches it, but the same inline breaks the first
// ramp (py), so the original helper is a different one.
extern "C" void fn_802780E4(Unk8026F108* pThis) {
    nw4r::math::VEC3 pos;    // at 0x8c
    nw4r::math::VEC3 vec80;  // at 0x80
    nw4r::math::VEC3 vec74;  // at 0x74
    nw4r::math::VEC3 v68;    // at 0x68
    nw4r::math::VEC3 v5C;    // at 0x5c
    nw4r::math::VEC3 v50;    // at 0x50
    nw4r::math::VEC3 v44;    // at 0x44
    nw4r::math::VEC3 v38;    // at 0x38
    nw4r::math::VEC3 v2C;    // at 0x2c
    nw4r::math::VEC3 v20;    // at 0x20
    nw4r::math::VEC3 v14;    // at 0x14
    nw4r::math::VEC3 v8;     // at 0x8

    fn_80254AD0((Vec*)&pos, pThis->mpUnk270->mpUnk08);
    vec80 = pThis->mpUnk26C->mUnk08;
    vec74 = pThis->mpUnk26C->mUnk20;
    float var = pThis->mpUnk26C->mUnk2C;

    switch (pThis->mUnk2AC) {
    case 0:
        fn_801BF1CC(&v5C, &pos, &vec74);
        fn_801BF32C(&v50, &v5C, lbl_804BE3BC);
        fn_801BF308(&v44, &vec74, &v50);
        vec74 = v44;
        if (pThis->mpUnk270->mpUnk08->mUnkB8 > lbl_804BE3B8) {
            pThis->mUnk2A8 = 1;
            pThis->mUnk210 = 0.0f;
            pThis->mUnk2AC++;
        }
        break;
    case 1:
        if (pThis->mpUnk270->mpUnk08->mUnkAA != 0) {
            s32 kind = pThis->mpUnk270->mpUnk7C->mUnk0C;
            if (kind == 9 || kind == 0xC || kind == 0xA) {
                pThis->mUnk2A8 = 0;
            }
        }
        if (pThis->mUnk2A8 != 0) {
            fn_80254AD0((Vec*)&v38, pThis->mpUnk270->mpUnk08);
            pThis->mUnk29C = v38;
        }
        pos = pThis->mUnk29C;
        fn_801BF1CC(&v2C, &pos, &vec74);
        fn_801BF32C(&v20, &v2C, lbl_804BE3BC);
        fn_801BF308(&v14, &vec74, &v20);
        vec74 = v14;
        fn_801BF1CC(&v8, &pos, &pThis->mUnk290);
        v68 = v8;
        float mag = PSVECMag((const Vec*)&v68);
        float target = vec80.y;
        if (mag > lbl_804BE3F4) {
            target = lbl_804BE3EC;
        } else if (mag > lbl_804BE3F0) {
            f32 t = (mag - lbl_804BE3F0) / (lbl_804BE3F4 - lbl_804BE3F0);
            target = (lbl_804BE3EC - target) * t + target;
        }
        float time = pThis->mUnk210 + lbl_804BE3F8;
        pThis->mUnk210 = time;
        if (time > lbl_804BE3FC) {
            pThis->mUnk210 = lbl_804BE3FC;
        }
        vec80.y = pThis->mUnk210 * (target - vec80.y) + vec80.y;
        float factorY = 1.0f;
        float py = pos.y;
        if (py <= lbl_804BE3D0) {
            factorY = lbl_804BE3C4;
        } else if (py <= lbl_804BE3D4) {
            factorY = ((py - lbl_804BE3D0) / (lbl_804BE3D4 - lbl_804BE3D0)) *
                          (1.0f - lbl_804BE3C4) + lbl_804BE3C4;
        } else if (py > lbl_804BE3DC) {
            factorY = lbl_804BE3C8;
        } else if (py > lbl_804BE3D8) {
            f32 t = (factorY - lbl_804BE3D8) / (lbl_804BE3DC - lbl_804BE3D8);
            factorY = (lbl_804BE3C8 - factorY) * t + factorY;
        }
        float factorMag = 1.0f;
        if (mag > lbl_804BE3E8) {
            factorMag = lbl_804BE3C4;
        } else if (mag > lbl_804BE3E4) {
            f32 t = (mag - lbl_804BE3E4) / (lbl_804BE3E8 - lbl_804BE3E4);
            factorMag = 1.0f - (1.0f - lbl_804BE3C4) * t;
        }
        float factor = factorY > factorMag ? factorY : factorMag;
        if (lbl_804BE3CC == 0) {
            factor = factorMag;
        }
        if (lbl_804BE3E0 == 0) {
            factor = factorY;
        }
        if (lbl_804BE3E0 == 0 && lbl_804BE3CC == 0) {
            factor = 1.0f;
        }
        float pitch = pThis->mUnk23C;
        var = lbl_804BE3C0 * (pitch * factor - var) + var;
        float max = pitch * lbl_804BE3C8;
        float min = pitch * lbl_804BE3C4;
        if (var > max) {
            var = max;
        } else if (var < min) {
            var = min;
        }
        break;
    }

    pThis->mpUnk26C->mUnk08 = vec80;
    pThis->mpUnk26C->mUnk20 = vec74;
    pThis->mpUnk26C->mUnk2C = var;
    pThis->mUnk2B0 = pThis->mUnk2B0 + lbl_804BE504;
}

/**
 * @brief Resets the shot state and the aim angles
 */
extern "C" void fn_80278508(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk28C = zero;
    pThis->mUnk288 = zero;
    pThis->mUnk284 = zero;
    pThis->mUnk2B0 = zero;
}

/**
 * @brief Updates the shot aim from the controller
 */
extern "C" void fn_80278528(Unk8026F108* pThis) {
    Vec pos;
    Vec dir;
    fn_80254AD0(&pos, pThis->mpUnk270->mpUnk08);
    fn_80253060(&dir, pThis->mpUnk270->mpUnk08);
    float mag = PSVECMag(&dir);
    float zero = 0.0f;
    if (zero != dir.x || zero != dir.y || zero != dir.z) {
        PSVECNormalize(&dir, &dir);
    }
    if (pThis->mUnk208 == 0) {
        if (dir.y > lbl_804BE404 && mag > lbl_804BE408) {
            fn_801C48F4(pThis, &pThis->mStates[3]);
        } else if (pThis->mUnk2B0 > lbl_804BE3B4) {
            fn_801C48F4(pThis, &pThis->mStates[8]);
        } else if (fn_80275AB8(pThis, &pos) == 0) {
            fn_801C48F4(pThis, &pThis->mStates[0]);
        }
    } else if (pThis->mUnk2B0 > lbl_804BE3B4) {
        fn_801C48F4(pThis, &pThis->mStates[8]);
    }
    pThis->mUnk2B0 += lbl_804BE504;
}

/**
 * @brief Resets the shot state
 */
extern "C" void fn_80278668(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
}

/**
 * @brief Interpolates the shot aim angles
 */
extern "C" void fn_8027867C(Unk8026F108* pThis) {
    switch (pThis->mUnk2AC) {
    case 0:
        pThis->mUnk2AC++;
        break;
    case 1: {
        Unk8026E440* pObj = pThis->mpUnk26C;
        pObj->mUnk08.x = pThis->mUnk218.x;
        pObj->mUnk08.y = pThis->mUnk218.y;
        pObj->mUnk08.z = pThis->mUnk218.z;
        pObj = pThis->mpUnk26C;
        pObj->mUnk14.x = pThis->mUnk224.x;
        pObj->mUnk14.y = pThis->mUnk224.y;
        pObj->mUnk14.z = pThis->mUnk224.z;
        pObj = pThis->mpUnk26C;
        pObj->mUnk20.x = pThis->mUnk230.x;
        pObj->mUnk20.y = pThis->mUnk230.y;
        pObj->mUnk20.z = pThis->mUnk230.z;
        pThis->mpUnk26C->mUnk2C = pThis->mUnk23C;
        nw4r::math::VEC3 out1;
        fn_8025C0AC(&out1, &pThis->mpUnk26C->mUnk08, &pThis->mUnk218,
                    lbl_804BE508);
        pObj = pThis->mpUnk26C;
        pObj->mUnk08.x = out1.x;
        pObj->mUnk08.y = out1.y;
        pObj->mUnk08.z = out1.z;
        nw4r::math::VEC3 out2;
        fn_8025C0AC(&out2, &pThis->mpUnk26C->mUnk20, &pThis->mUnk230,
                    lbl_804BE508);
        pObj = pThis->mpUnk26C;
        pObj->mUnk20.x = out2.x;
        pObj->mUnk20.y = out2.y;
        pObj->mUnk20.z = out2.z;
        pObj = pThis->mpUnk26C;
        float pitch = pObj->mUnk2C;
        float rate = lbl_804BE508;
        float target = pThis->mUnk23C;
        pObj->mUnk2C = (target - pitch) * rate + pitch;
        break;
    }
    }
}

/**
 * @brief Applies the current shot parameters
 */
extern "C" void fn_802787B0(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
    u8* pFound;
    s32 i = 0;
    u8* pEntry = lbl_804A7EB0;
    for (;; i++) {
        if (*(s32*)(pEntry + 4) == 0) {
            pFound = lbl_804A7EB0 + i * 0x38;
            break;
        }
        pEntry += 0x38;
    }
    switch (pThis->mUnk208) {
    case 0:
        pThis->mUnk3AC = lbl_804BE4FC;
        i = 0;
        for (;; i++) {
            if (*(s32*)(pEntry + 4) == 0) {
                pFound = lbl_804A7EB0 + i * 0x38;
                break;
            }
            pEntry += 0x38;
        }
        break;
    case 1:
        pThis->mUnk3AC = lbl_804BE500;
        if (pThis->mUnk20F != 0) {
            i = 0;
            for (;; i++) {
                if (*(s32*)(pEntry + 4) == 8) {
                    pFound = lbl_804A7EB0 + i * 0x38;
                    break;
                }
                pEntry += 0x38;
            }
        } else {
            i = 0;
            for (;; i++) {
                if (*(s32*)(pEntry + 4) == 0xA) {
                    pFound = lbl_804A7EB0 + i * 0x38;
                    break;
                }
                pEntry += 0x38;
            }
        }
        break;
    }
    float f08 = *(float*)(pFound + 0x08);
    Unk8026F120* p274 = pThis->mpUnk274;
    pThis->mUnk218.x = f08;
    pThis->mUnk218.y = *(float*)(pFound + 0x0C);
    float f10 = *(float*)(pFound + 0x10);
    pThis->mUnk218.z = f10;
    pThis->mUnk224.x = *(float*)(pFound + 0x14);
    pThis->mUnk224.y = *(float*)(pFound + 0x18);
    pThis->mUnk224.z = *(float*)(pFound + 0x1C);
    float f20 = *(float*)(pFound + 0x20);
    pThis->mUnk230.x = f20;
    pThis->mUnk230.y = *(float*)(pFound + 0x24);
    float f28 = *(float*)(pFound + 0x28);
    pThis->mUnk230.z = f28;
    pThis->mUnk23C = *(float*)(pFound + 0x2C);
    if (p274->mUnkF5 != 0 && pThis->mUnk208 == 0) {
        pThis->mUnk218.x = f10;
        pThis->mUnk218.z = f08;
        pThis->mUnk230.x = f28;
        pThis->mUnk230.z = f20;
    }
    if (pThis->mpUnk27C != NULL) {
        fn_8024F0E4(pThis->mpUnk27C);
        return;
    }
}

/**
 * @brief Unknown
 */
extern "C" void fn_80278958() {}

/**
 * @brief Unknown
 */
extern "C" void fn_8027895C(Unk8026F108* pThis) {
    return fn_801BFD20(&pThis->mNode);
}

/**
 * @brief Unknown
 */
extern "C" void* fn_80278964() {
    return NULL;
}

/**
 * @brief Updates the aim guide
 */
extern "C" s32 fn_8027896C(Unk8026F108* pThis) {
    pThis->Unk0C();
    if (fn_801C4900(pThis, &pThis->mState0) == 0) {
        RPGrpDrawPathDOF* pPath =
            RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF();
        if (pThis->mUnk20E != 0) {
            pPath->mpDOF->SetFocusDepth(lbl_804BE4F8);
            if (lbl_804BE4F0 <= 0.0f) {
                lbl_804BE4F0 = 0.1f;
            }
            pPath->mpDOF->SetFocusRange(lbl_804BE4F0);
            pPath->mpDOF->SetBlurRadius(lbl_804BE4F4);
        }
        if (lbl_804BE3B0 != 0) {
            fn_8026E440(pThis->mpUnk26C, pThis->mUnk214);
        }
    }
    return 0;
}

/**
 * @brief Tests whether the swing is active
 */
extern "C" int fn_80278AA0(Unk8026F108* pThis) {
    if (fn_801C4900(pThis, &pThis->mStates[10]) && pThis->mUnk2B0 > lbl_804BE4D0) {
        return 1;
    }
    return 0;
}

/**
 * @brief Sets the draw path for the current model state
 */
extern "C" void fn_80278AF4(Unk8026F108* pThis, u32 state) {
    pThis->mUnk20D = 0;
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF()->Off();
    pThis->mUnk20E = 0;
    pThis->mUnk204 = state;
    switch (state) {
    case 3:
        fn_801C48F4(pThis, &pThis->mStates[0]);
        return;
    case 1:
        fn_801C48F4(pThis, &pThis->mStates[9]);
        return;
    case 2:
        fn_801C48F4(pThis, &pThis->mStates[9]);
        return;
    case 4:
        fn_801C48F4(pThis, &pThis->mStates[0]);
        return;
    case 5:
        fn_801C48F4(pThis, &pThis->mStates[3]);
        return;
    case 6:
        fn_801C48F4(pThis, &pThis->mStates[1]);
        return;
    case 7:
        fn_801C48F4(pThis, &pThis->mStates[5]);
        return;
    case 8:
        fn_801C48F4(pThis, &pThis->mStates[0]);
        return;
    case 11:
        fn_801C48F4(pThis, &pThis->mStates[7]);
        return;
    case 9:
        fn_801C48F4(pThis, &pThis->mStates[4]);
        return;
    case 10:
        fn_801C48F4(pThis, &pThis->mStates[6]);
        return;
    case 12:
        fn_801C48F4(pThis, &pThis->mStates[10]);
        return;
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        fn_801C48F4(pThis, &pThis->mStates[11]);
        return;
    case 20:
        fn_801C48F4(pThis, &pThis->mStates[13]);
        return;
    case 14:
    case 21:
        fn_801C48F4(pThis, &pThis->mStates[12]);
        // fallthrough
    default:
        return;
    }
}

/**
 * @brief Starts the swing
 */
extern "C" void fn_80278C6C(Unk8026F108* pThis) {
    pThis->mUnk208 = 1;
    pThis->mUnk3AC = lbl_804BE500;
}

/**
 * @brief Stops the swing
 */
extern "C" void fn_80278C80(Unk8026F108* pThis) {
    pThis->mUnk20C = 0;
    pThis->mUnk208 = 0;
    pThis->mUnk3AC = lbl_804BE4FC;
}

/**
 * @brief Resets the ball state
 */
extern "C" void fn_80278C98(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
    pThis->mUnk210 = zero;
    pThis->mUnk3AC = zero;
    pThis->mUnk278 = 0;
    fn_801C4914(pThis);
}

/**
 * @brief Unknown
 */
extern "C" void fn_80278CB8() {}

/**
 * @brief Unknown
 */
extern "C" void fn_80278CBC() {}
