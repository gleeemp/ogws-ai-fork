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
extern "C" void fn_80254AD0(Vec* pOut, const Unk8026F128Inner* pIn);
extern "C" void fn_80253060(Vec* pOut, const Unk8026F128Inner* pIn);
extern "C" s32 fn_80275AB8(Unk8026F108* pThis, const Vec* pPos);
extern "C" void fn_8025C0AC(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB, f32 t);
extern "C" void fn_8024F0E4(Unk803C6148* pObj);
extern "C" void fn_8026E440(Unk8026E440* pObj, f32 f);
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);

// Extern Data
extern "C" u8 lbl_804A7EB0[];
extern "C" char lbl_803C4B9C[];
extern "C" char lbl_803C4BA8[];
extern "C" char lbl_803C4BBC[];
extern "C" char lbl_803C4BCC[];
extern "C" float lbl_804C3918;
extern "C" float lbl_804C391C;
u8 lbl_804BE3B0 = 1;
float lbl_804BE3B4 = 20.0f;
float lbl_804BE404 = 0.2f;
float lbl_804BE408 = 6.0f;
float lbl_804BE4D0 = 200.0f;
float lbl_804BE4F0 = 21.0f;
float lbl_804BE4F4 = 1.8f;
float lbl_804BE4F8 = 16.0f;
float lbl_804BE4FC = 200.0f;
float lbl_804BE500 = 200.0f;
float lbl_804BE504 = 1.0f;
extern "C" const float lbl_804BE508;

/**
 * @brief Resets the shot state
 */
extern "C" void fn_802780D0(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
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
        u8* pPath;
        u8* pObj = *(u8**)((u8*)RPGrpModelManager::GetCurrent()
                               ->GetDrawPathManager(0) +
                           0x30);
        if (pThis->mUnk20E != 0) {
            f64 scale = lbl_804BE4F0;
            pPath = *(u8**)(pObj + 0x0C);
            *(float*)(pPath + 0x84) = lbl_804BE4F8;
            if (scale <= lbl_804C391C) {
                scale = lbl_804C3918;
                lbl_804BE4F0 = scale;
            }
            float value = (f32)scale;
            pPath = *(u8**)(pObj + 0x0C);
            if (!(value > lbl_804C391C)) {
                system_halt(lbl_803C4BA8, 0x77, lbl_803C4B9C);
            }
            *(float*)(pPath + 0x88) = value;
            float tilt = lbl_804BE4F4;
            pPath = *(u8**)(pObj + 0x0C);
            if (!(tilt > lbl_804C391C)) {
                system_halt(lbl_803C4BCC, 0x8F, lbl_803C4BBC);
            }
            *(float*)(pPath + 0x90) = tilt;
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
