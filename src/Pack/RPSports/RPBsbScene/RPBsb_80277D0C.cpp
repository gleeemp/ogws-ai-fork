#include <Pack/RPSports/RPBsbScene.h>


struct UnkPlain {
    u8 pad[0x8];
};

class UnkPoly : public UnkPlain {
public:
    virtual void b0();
    virtual void b1();
    virtual void b2();
};

// Extern Functions
extern "C" int fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void* GetDrawPathManager__17RPGrpModelManagerCFUc(s32, int);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" s32 spCurrent__17RPGrpModelManager;
extern "C" void fn_80254AD0(float* pOut, u32 arg);
extern "C" void fn_80253060(float* pOut, u32 arg);
extern "C" s32 fn_80275AB8(u8* pThis, float* pPos);
extern "C" void fn_8025C0AC(float* pOut, float* pIn, float* pTarget, f32 t);
extern "C" void fn_8024F0E4(void* pObj);
extern "C" void fn_8026E440(void* pObj, f32 f);
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" f32 PSVECMag(const Vec* pVec);
extern "C" void PSVECNormalize(const Vec* pIn, Vec* pOut);

// Extern Data
extern "C" u8 lbl_804A7EB0[];
extern "C" char lbl_803C4B9C[];
extern "C" char lbl_803C4BA8[];
extern "C" char lbl_803C4BBC[];
extern "C" char lbl_803C4BCC[];
extern "C" float lbl_804C3918;
extern "C" float lbl_804C391C;
extern "C" u8 lbl_804BE3B0;
extern "C" float lbl_804BE3B4;
extern "C" float lbl_804BE4F0;
extern "C" float lbl_804BE4F4;
extern "C" float lbl_804BE4F8;
extern "C" float lbl_804BE404;
extern "C" float lbl_804BE408;
extern "C" float lbl_804BE4D0;
extern "C" const float lbl_804BE508;
extern "C" float lbl_804BE4FC;
extern "C" float lbl_804BE500;
extern "C" float lbl_804BE504;

/**
 * @brief Resets the shot state
 */
extern "C" void fn_802780D0(u8* pThis) {
    float zero = lbl_804C391C;
    *(int*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
}

/**
 * @brief Resets the shot state and the aim angles
 */
extern "C" void fn_80278508(u8* pThis) {
    float zero = lbl_804C391C;
    *(int*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x28C) = zero;
    *(float*)(pThis + 0x288) = zero;
    *(float*)(pThis + 0x284) = zero;
    *(float*)(pThis + 0x2B0) = zero;
}

/**
 * @brief Updates the shot aim from the controller
 */
extern "C" void fn_80278528(u8* pThis) {
    float pos[3];
    float dir[3];
    fn_80254AD0(pos, *(u32*)(*(u8**)(pThis + 0x270) + 8));
    fn_80253060(dir, *(u32*)(*(u8**)(pThis + 0x270) + 8));
    float mag = PSVECMag((Vec*)dir);
    float zero = lbl_804C391C;
    if (zero != dir[0] || zero != dir[1] || zero != dir[2]) {
        PSVECNormalize((Vec*)dir, (Vec*)dir);
    }
    if (*(s32*)(pThis + 0x208) == 0) {
        if (dir[1] > lbl_804BE404 && mag > lbl_804BE408) {
            fn_801C48F4(pThis, pThis + 0xA0);
        } else if (*(f32*)(pThis + 0x2B0) > lbl_804BE3B4) {
            fn_801C48F4(pThis, pThis + 0x140);
        } else if (fn_80275AB8(pThis, pos) == 0) {
            fn_801C48F4(pThis, pThis + 0x40);
        }
    } else if (*(f32*)(pThis + 0x2B0) > lbl_804BE3B4) {
        fn_801C48F4(pThis, pThis + 0x140);
    }
    *(f32*)(pThis + 0x2B0) += lbl_804BE504;
}

/**
 * @brief Resets the shot state
 */
extern "C" void fn_80278668(u8* pThis) {
    float zero = lbl_804C391C;
    *(int*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
}

/**
 * @brief Interpolates the shot aim angles
 */
extern "C" void fn_8027867C(u8* pThis) {
    switch (*(s32*)(pThis + 0x2AC)) {
    case 0:
        (*(s32*)(pThis + 0x2AC))++;
        break;
    case 1: {
        u8* pObj = *(u8**)(pThis + 0x26C);
        *(float*)(pObj + 0x08) = *(float*)(pThis + 0x218);
        *(float*)(pObj + 0x0C) = *(float*)(pThis + 0x21C);
        *(float*)(pObj + 0x10) = *(float*)(pThis + 0x220);
        pObj = *(u8**)(pThis + 0x26C);
        *(float*)(pObj + 0x14) = *(float*)(pThis + 0x224);
        *(float*)(pObj + 0x18) = *(float*)(pThis + 0x228);
        *(float*)(pObj + 0x1C) = *(float*)(pThis + 0x22C);
        pObj = *(u8**)(pThis + 0x26C);
        *(float*)(pObj + 0x20) = *(float*)(pThis + 0x230);
        *(float*)(pObj + 0x24) = *(float*)(pThis + 0x234);
        *(float*)(pObj + 0x28) = *(float*)(pThis + 0x238);
        *(float*)(*(u8**)(pThis + 0x26C) + 0x2C) = *(float*)(pThis + 0x23C);
        float out1[3];
        fn_8025C0AC(out1, (float*)(*(u8**)(pThis + 0x26C) + 0x08), (float*)(pThis + 0x218),
                    lbl_804BE508);
        pObj = *(u8**)(pThis + 0x26C);
        *(float*)(pObj + 0x08) = out1[0];
        *(float*)(pObj + 0x0C) = out1[1];
        *(float*)(pObj + 0x10) = out1[2];
        float out2[3];
        fn_8025C0AC(out2, (float*)(*(u8**)(pThis + 0x26C) + 0x20), (float*)(pThis + 0x230),
                    lbl_804BE508);
        pObj = *(u8**)(pThis + 0x26C);
        *(float*)(pObj + 0x20) = out2[0];
        *(float*)(pObj + 0x24) = out2[1];
        *(float*)(pObj + 0x28) = out2[2];
        pObj = *(u8**)(pThis + 0x26C);
        float pitch = *(float*)(pObj + 0x2C);
        float rate = lbl_804BE508;
        float target = *(float*)(pThis + 0x23C);
        *(float*)(pObj + 0x2C) = (target - pitch) * rate + pitch;
        break;
    }
    }
}

/**
 * @brief Applies the current shot parameters
 */
extern "C" void fn_802787B0(u8* pThis) {
    float zero = lbl_804C391C;
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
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
    switch (*(s32*)(pThis + 0x208)) {
    case 0:
        *(float*)(pThis + 0x3AC) = lbl_804BE4FC;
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
        *(float*)(pThis + 0x3AC) = lbl_804BE500;
        if (*(u8*)(pThis + 0x20F) != 0) {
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
    u8* p274 = *(u8**)(pThis + 0x274);
    *(float*)(pThis + 0x218) = f08;
    *(float*)(pThis + 0x21C) = *(float*)(pFound + 0x0C);
    float f10 = *(float*)(pFound + 0x10);
    *(float*)(pThis + 0x220) = f10;
    *(float*)(pThis + 0x224) = *(float*)(pFound + 0x14);
    *(float*)(pThis + 0x228) = *(float*)(pFound + 0x18);
    *(float*)(pThis + 0x22C) = *(float*)(pFound + 0x1C);
    float f20 = *(float*)(pFound + 0x20);
    *(float*)(pThis + 0x230) = f20;
    *(float*)(pThis + 0x234) = *(float*)(pFound + 0x24);
    float f28 = *(float*)(pFound + 0x28);
    *(float*)(pThis + 0x238) = f28;
    *(float*)(pThis + 0x23C) = *(float*)(pFound + 0x2C);
    if (*(u8*)(p274 + 0xF5) != 0 && *(s32*)(pThis + 0x208) == 0) {
        *(float*)(pThis + 0x218) = f10;
        *(float*)(pThis + 0x220) = f08;
        *(float*)(pThis + 0x230) = f28;
        *(float*)(pThis + 0x238) = f20;
    }
    if (*(u32*)(pThis + 0x27C) != 0) {
        fn_8024F0E4(*(void**)(pThis + 0x27C));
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
extern "C" void fn_8027895C(u8* pThis) {
    return fn_801BFD20(pThis + 0x2C);
}

/**
 * @brief Unknown
 */
extern "C" void* fn_80278964() {
    return NULL;
}

class UnkVt {
    u8 pad[0x28];

public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

/**
 * @brief Updates the aim guide
 */
extern "C" s32 fn_8027896C(u8* pThis) {
    ((UnkVt*)pThis)->v1();
    if (fn_801C4900(pThis, pThis + 8) == 0) {
        u8* pPath;
        u8* pObj = *(u8**)((u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(
                               spCurrent__17RPGrpModelManager, 0) +
                           0x30);
        if (*(u8*)(pThis + 0x20E) != 0) {
            f64 scale = lbl_804BE4F0;
            pPath = *(u8**)(pObj + 0xC);
            *(float*)(pPath + 0x84) = lbl_804BE4F8;
            if (scale <= lbl_804C391C) {
                scale = lbl_804C3918;
                lbl_804BE4F0 = scale;
            }
            float value = (f32)scale;
            pPath = *(u8**)(pObj + 0xC);
            if (!(value > lbl_804C391C)) {
                system_halt(lbl_803C4BA8, 0x77, lbl_803C4B9C);
            }
            *(float*)(pPath + 0x88) = value;
            float tilt = lbl_804BE4F4;
            pPath = *(u8**)(pObj + 0xC);
            if (!(tilt > lbl_804C391C)) {
                system_halt(lbl_803C4BCC, 0x8F, lbl_803C4BBC);
            }
            *(float*)(pPath + 0x90) = tilt;
        }
        if (lbl_804BE3B0 != 0) {
            fn_8026E440(*(void**)(pThis + 0x26C), *(float*)(pThis + 0x214));
        }
    }
    return 0;
}

/**
 * @brief Tests whether the swing is active
 */
extern "C" int fn_80278AA0(u8* pThis) {
    if (fn_801C4900(pThis, pThis + 0x180) && *(float*)(pThis + 0x2B0) > lbl_804BE4D0) {
        return 1;
    }
    return 0;
}

/**
 * @brief Sets the draw path for the current model state
 */
extern "C" void fn_80278AF4(u8* pThis, u32 state) {
    void* pTemp;

    *(s8*)(pThis + 0x20D) = 0;
    pTemp = *(void**)((u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(
                         spCurrent__17RPGrpModelManager, 0) +
                     0x30);
    ((UnkPoly*)pTemp)->b2();
    *(s8*)(pThis + 0x20E) = 0;
    *(u32*)(pThis + 0x204) = state;
    switch (state) {
    case 3:
        fn_801C48F4(pThis, pThis + 0x40);
        return;
    case 1:
        fn_801C48F4(pThis, pThis + 0x160);
        return;
    case 2:
        fn_801C48F4(pThis, pThis + 0x160);
        return;
    case 4:
        fn_801C48F4(pThis, pThis + 0x40);
        return;
    case 5:
        fn_801C48F4(pThis, pThis + 0xA0);
        return;
    case 6:
        fn_801C48F4(pThis, pThis + 0x60);
        return;
    case 7:
        fn_801C48F4(pThis, pThis + 0xE0);
        return;
    case 8:
        fn_801C48F4(pThis, pThis + 0x40);
        return;
    case 11:
        fn_801C48F4(pThis, pThis + 0x120);
        return;
    case 9:
        fn_801C48F4(pThis, pThis + 0xC0);
        return;
    case 10:
        fn_801C48F4(pThis, pThis + 0x100);
        return;
    case 12:
        fn_801C48F4(pThis, pThis + 0x180);
        return;
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        fn_801C48F4(pThis, pThis + 0x1A0);
        return;
    case 20:
        fn_801C48F4(pThis, pThis + 0x1E0);
        return;
    case 14:
    case 21:
        fn_801C48F4(pThis, pThis + 0x1C0);
        // fallthrough
    default:
        return;
    }
}

/**
 * @brief Starts the swing
 */
extern "C" void fn_80278C6C(u8* pThis) {
    *(int*)(pThis + 0x208) = 1;
    *(float*)(pThis + 0x3AC) = lbl_804BE500;
}

/**
 * @brief Stops the swing
 */
extern "C" void fn_80278C80(u8* pThis) {
    *(u8*)(pThis + 0x20C) = 0;
    *(int*)(pThis + 0x208) = 0;
    *(float*)(pThis + 0x3AC) = lbl_804BE4FC;
}

/**
 * @brief Resets the ball state
 */
extern "C" void fn_80278C98(u8* pThis) {
    float zero = lbl_804C391C;
    *(int*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
    *(float*)(pThis + 0x210) = zero;
    *(float*)(pThis + 0x3AC) = zero;
    *(int*)(pThis + 0x278) = 0;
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
