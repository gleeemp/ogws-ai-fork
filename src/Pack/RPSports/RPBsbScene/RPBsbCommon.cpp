#include <Pack/RPSports/RPBsbScene.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80274CF0.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPUtility/RPUtlObject.h>

/**
 * @brief Pose object the unit keeps at the scene object's 0x26C
 *
 * TODO(fork): placeholder name; the class is not identified yet.
 */
struct RPBsbCommonPose {
    char unk0[0x8];      // at 0x0
    f32 mUnk08;          // at 0x8
    f32 mUnk0C;          // at 0xC
    f32 mUnk10;          // at 0x10
    char unk14[0x20 - 0x14]; // at 0x14
    f32 mUnk20;          // at 0x20
    f32 mUnk24;          // at 0x24
    f32 mUnk28;          // at 0x28
};

/**
 * @brief Scene object the two functions below initialise
 *
 * TODO(fork): placeholder name; the other functions of the unit still use raw offsets.
 */
struct RPBsbCommonObj {
    char unk0[0x14];                    // at 0x0
    u32 mUnk14;                         // at 0x14 (handle)
    s32 mUnk18;                         // at 0x18
    s32 mUnk1C;                         // at 0x1C
    f32 mUnk20;                         // at 0x20
    s32 mUnk24;                         // at 0x24
    s32 mUnk28;                         // at 0x28
    u8 mUnk2C;                          // at 0x2C
    char unk2D[0x26C - 0x2D];           // at 0x2D
    RPBsbCommonPose* mpUnk26C;          // at 0x26C
    char unk270[0x2AC - 0x270];         // at 0x270
    s32 mUnk2AC;                        // at 0x2AC
    f32 mUnk2B0;                        // at 0x2B0
    char unk2B4[0x2CC - 0x2B4];         // at 0x2B4
    f32 mUnk2CC;                        // at 0x2CC
    f32 mUnk2D0;                        // at 0x2D0
    f32 mUnk2D4;                        // at 0x2D4
    f32 mUnk2D8;                        // at 0x2D8
    f32 mUnk2DC;                        // at 0x2DC
    f32 mUnk2E0;                        // at 0x2E0
    f32 mUnk2E4;                        // at 0x2E4
    f32 mUnk2E8;                        // at 0x2E8
};

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void fn_8027B9C0(void* pObj, s32 id, s32 arg);
extern "C" void fn_8027BA5C(void* pObj, s32 id, s32 arg);

// Extern Data
extern "C" float lbl_804C38F8;
extern "C" float lbl_804C391C;
extern "C" float lbl_804BE4E0;
extern "C" float lbl_804BE4E4;
extern "C" s32 lbl_804BE4E8;
extern "C" float lbl_804BE444;
extern "C" float lbl_804BE3A8;
extern "C" void fn_8027BC08(void* pObj);
extern "C" u32 sTVMode__Q23EGG6Screen;
extern "C" u8* spInstance__17RPSysProjectLocal;
extern "C" void fn_801BF32C(float* pOut, float* pIn, float angle);
extern "C" float lbl_804BE4C4;
extern "C" float lbl_804BE4CC;
extern "C" float lbl_804BE510;
extern "C" float lbl_804BE4EC;
float lbl_804A86CC[6];
float lbl_804A86E4[9];
float lbl_804BE3A0 = 1.6f;
u32 lbl_804BE3A4 = 120;
extern "C" void fn_80253060(float* pOut, u32 arg);
extern "C" float lbl_804BE46C;
extern "C" void fn_80254AD0(float* pOut, u32 arg);
extern "C" void fn_8024EE1C(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8025C0AC(float* pOut, float* pIn, float* pTarget, float t);
extern "C" float SinFIdx__Q24nw4r4mathFf(float f);
extern "C" void fn_801BEB18(float* pQuat);
extern "C" void fn_801BF1CC(float* pOut, float* pA, float* pB);
extern "C" void fn_801BEAF4(float* pOut, float* pIn, float angle);
extern "C" void fn_801BEC50(float* pOut, float* pA, float* pB);
extern "C" void fn_801BF308(float* pOut, float* pA, float* pB);
extern "C" float lbl_804BE468;
extern "C" void fn_80258978(float* pVec);
extern "C" float lbl_804BE470;
extern "C" float lbl_804BE474;
extern "C" float lbl_804BE478;
extern "C" float lbl_804BE4C8;
extern "C" float lbl_804BE504;
extern "C" float lbl_804BE47C;
extern "C" float lbl_804BE480;
extern "C" float lbl_804BE484;
extern "C" float lbl_804BE488;
extern "C" float lbl_804BE48C;
extern "C" float lbl_804C392C;
extern "C" u8 lbl_804A7EB0[];
extern "C" u8 lbl_804A7D00[];
extern "C" u32 lbl_8038D048[8];
extern "C" void fn_8027BAF8(void* pObj, u32 a, u32 b);
extern "C" void fn_801BFD48(void* pObj, s32 a, s32 b);
extern "C" void fn_8027BC30(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_801C48F4(void* pObj, void* pUnk);
extern "C" u32 lbl_803C66D0[];
extern "C" u32 lbl_803C66F8[];

/**
 * @brief Resets the ball state from the current object
 */
extern "C" void fn_80277CB8(RPBsbCommonObj* pThis) {
    pThis->mUnk2AC = 0;
    RPBsbCommonPose* pObj = pThis->mpUnk26C;
    pThis->mUnk2B0 = 0.0f;
    pThis->mUnk2E8 = lbl_804BE444;
    pThis->mUnk2E4 = 0.0f;
    pThis->mUnk2CC = pObj->mUnk08;
    pThis->mUnk2D0 = pObj->mUnk0C;
    pThis->mUnk2D4 = pObj->mUnk10;
    pThis->mUnk2D8 = pObj->mUnk20;
    pThis->mUnk2DC = pObj->mUnk24;
    pThis->mUnk2E0 = pObj->mUnk28;
}

/**
 * @brief Updates the camera position from the object
 */
extern "C" void fn_80277990(u8* pThis) {
    u8* pObj = *(u8**)(pThis + 0x26C);
    float pos[3];
    pos[0] = *(float*)(pObj + 0x08);
    pos[1] = *(float*)(pObj + 0x0C);
    pos[2] = *(float*)(pObj + 0x10);
    pObj = *(u8**)(pThis + 0x26C);
    s32 state = *(s32*)(pThis + 0x2AC);
    float rx = *(float*)(pObj + 0x20);
    float ry = *(float*)(pObj + 0x24);
    float rz = *(float *)(pObj + 0x28);
    if (state == 2) {
        return;
    }
    (void)pos; (void)rx; (void)ry; (void)rz;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027798C() {}

/**
 * @brief Copies the camera transform from the current entry
 */
// TODO(fork): 99.22% registers: pObj and pEntry swap the callee-saved registers retail uses
// (r4/r6); every instruction and the frame already align.
extern "C" void fn_8027788C(Unk8026F108* pThis) {
    float pos[3];
    float rot[3];
    u8* pEntry = lbl_804A7EB0;
    s32 i = 0;
    Unk8026E440* pObj = pThis->mpUnk26C;
    pos[0] = pObj->mUnk08.x;
    pos[1] = pObj->mUnk08.y;
    pos[2] = pObj->mUnk08.z;
    pObj = pThis->mpUnk26C;
    rot[0] = pObj->mUnk20.x;
    rot[1] = pObj->mUnk20.y;
    rot[2] = pObj->mUnk20.z;
    while (true) {
        if (*(s32*)(pEntry + 4) == 0x14) {
            pEntry = lbl_804A7EB0 + i * 0x38;
            break;
        }
        pEntry += 0x38;
        i++;
    }
    float out1[3];
    fn_8025C0AC(out1, pos, (float*)(pEntry + 0x08), lbl_804BE468);
    pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = out1[0];
    pObj->mUnk08.y = out1[1];
    pObj->mUnk08.z = out1[2];
    float out2[3];
    fn_8025C0AC(out2, rot, (float*)(pEntry + 0x20), lbl_804BE468);
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = out2[0];
    pObj->mUnk20.y = out2[1];
    pObj->mUnk20.z = out2[2];
}

/**
 * @brief Updates the camera from the current entry
 */
extern "C" void fn_8027764C(Unk8026F108* pThis) {
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = lbl_804C391C;
    pThis->mUnk268 = lbl_804BE46C;
    pThis->mUnk264 = pThis->mpUnk26C->mUnk2C;
    u8* e = lbl_804A7EB0;
    s32 i;
    for (i = 0;; i++) {
        if (*(s32*)(e + 4) == 0x13) {
            e = lbl_804A7EB0 + i * 0x38;
            break;
        }
        e += 0x38;
    }
    Unk8026F120* p274 = pThis->mpUnk274;
    pThis->mUnk240.x = pThis->mpUnk26C->mUnk08.x;
    pThis->mUnk240.y = pThis->mpUnk26C->mUnk08.y;
    pThis->mUnk240.z = pThis->mpUnk26C->mUnk08.z;
    pThis->mUnk2B4.x = *(float*)(e + 0x08);
    pThis->mUnk2B4.y = *(float*)(e + 0x0C);
    pThis->mUnk2B4.z = *(float*)(e + 0x10);
    if (p274->mUnkF5 != 0) {
        pThis->mUnk2B4.x = *(float*)(e + 0x10);
        pThis->mUnk2B4.z = *(float*)(e + 0x08);
    }
    f32 vec[6];
    vec[3] = lbl_804C392C * lbl_804BE474;
    vec[4] = lbl_804C391C * lbl_804BE474;
    vec[5] = lbl_804C392C * lbl_804BE474;
    fn_80258978(vec);
    vec[0] += vec[3];
    vec[1] = vec[1] + lbl_804BE470 + vec[4];
    vec[2] += vec[5];
    f32 out[3];
    fn_801BF1CC(out, vec, (float*)&pThis->mUnk2B4);
    f32 n[3];
    n[0] = out[0];
    n[1] = out[1];
    n[2] = out[2];
    PSVECNormalize((const Vec*)n, (Vec*)n);
    n[0] *= lbl_804BE478;
    n[1] *= lbl_804BE478;
    n[2] *= lbl_804BE478;
    f32 res[3];
    fn_801BF308(res, (float*)&pThis->mUnk2B4, n);
    pThis->mUnk2C0.x = res[0];
    pThis->mUnk2C0.y = res[1];
    pThis->mUnk2C0.z = res[2];
    Unk8026E440* pObj = pThis->mpUnk26C;
    fn_801BF1CC(out, (float*)&pObj->mUnk20, (float*)&pObj->mUnk08);
    n[0] = out[0];
    n[1] = out[1];
    n[2] = out[2];
    PSVECNormalize((const Vec*)n, (Vec*)n);
    n[0] *= lbl_804BE478;
    n[1] *= lbl_804BE478;
    n[2] *= lbl_804BE478;
    fn_801BF308(res, (float*)&pThis->mpUnk26C->mUnk08, n);
    pThis->mUnk258.x = res[0];
    pThis->mUnk258.y = res[1];
    pThis->mUnk258.z = res[2];
}

/**
 * @brief Updates the camera rotation and position
 */
// TODO(fork): 93.99% scheduling: offsets are now the class members; retail schedules the clamp and the vector copies slightly differently.
extern "C" void fn_80277408(Unk8026F108* pThis) {
    Unk8026E440* pObj = pThis->mpUnk26C;
    s32 state = pThis->mUnk2AC;
    nw4r::math::VEC3 pos;
    pos.x = pObj->mUnk08.x;
    pos.y = pObj->mUnk08.y;
    pos.z = pObj->mUnk08.z;
    nw4r::math::VEC3 rot;
    rot.x = pObj->mUnk20.x;
    rot.y = pObj->mUnk20.y;
    rot.z = pObj->mUnk20.z;
    float pitch = pObj->mUnk2C;
    switch (state) {
    case 0: {
        float a = pThis->mUnk2B0 / lbl_804BE47C;
        float b = (pThis->mUnk2B0 - lbl_804BE484) / lbl_804BE488;
        if (a > 1.0f) {
            a = 1.0f;
        } else if (a < 0.0f) {
            a = 0.0f;
        }
        if (b > 1.0f) {
            b = 1.0f;
        } else if (b < 0.0f) {
            b = 0.0f;
        }
        nw4r::math::VEC3 v;
        fn_8025C0AC((float*)&v, (float*)&pThis->mUnk258, (float*)&pThis->mUnk2C0, a);
        rot = v;
        nw4r::math::VEC3 w;
        fn_8025C0AC((float*)&w, (float*)&pThis->mUnk240, (float*)&pThis->mUnk2B4, a);
        pThis->mUnk2B0 += lbl_804BE504;
        pos = w;
        pitch = b * (pThis->mUnk268 - pThis->mUnk264) + pThis->mUnk264;
        if (pThis->mUnk2B0 > lbl_804BE480) {
            pThis->mpUnk274->mUnk124 = 1;
            pThis->mpUnk274->mUnk148 = pos;
        }
        if (pThis->mUnk2B0 > lbl_804BE484 + lbl_804BE488) {
            pThis->mUnk2B0 = 0.0f;
            pThis->mUnk2AC += 1;
        }
        break;
    }
    case 1:
        pThis->mUnk2B0 += lbl_804BE504;
        if (pThis->mUnk2B0 > lbl_804BE48C) {
            fn_801C48F4(pThis, (void*)&pThis->mStates[6]);
        }
        break;
    }
    pObj = pThis->mpUnk26C;
    pObj->mUnk08 = pos;
    pObj = pThis->mpUnk26C;
    pObj->mUnk20 = rot;
    pObj = pThis->mpUnk26C;
    pObj->mUnk2C = pitch;
    pThis->mUnk2B0 += lbl_804BE504;
}

/**
 * @brief Looks up the current camera entry and copies its transform
 */
// TODO(fork): 95.30% registers: the search loops are structurally right, but retail uses a different
// branch shape and register assignment around the two table scans.
extern "C" void fn_80277340(Unk8026F108* pThis) {
    s32 i;
    u8* pEntry;
    if (sTVMode__Q23EGG6Screen == 0) {
        pEntry = lbl_804A7EB0;
        for (i = 0;; i++) {
            if (*(s32*)(pEntry + 4) == 0xE) {
                pEntry = lbl_804A7EB0 + i * 0x38;
                break;
            }
            pEntry += 0x38;
        }
    } else {
        pEntry = lbl_804A7EB0;
        for (i = 0;; i++) {
            if (*(s32*)(pEntry + 4) == 0xC) {
                pEntry = lbl_804A7EB0 + i * 0x38;
                break;
            }
            pEntry += 0x38;
        }
    }
    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = *(float*)(pEntry + 0x08);
    pObj->mUnk08.y = *(float*)(pEntry + 0x0C);
    pObj->mUnk08.z = *(float*)(pEntry + 0x10);
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = *(float*)(pEntry + 0x20);
    pObj->mUnk20.y = *(float*)(pEntry + 0x24);
    pObj->mUnk20.z = *(float*)(pEntry + 0x28);
    pThis->mpUnk26C->mUnk2C = *(float*)(pEntry + 0x2C);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027733C() {}

/**
 * @brief Places the camera at the current pitch entry
 */
extern "C" void fn_8027721C(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2B0 = zero;
    pThis->mUnk2AC = 0;
    pThis->mUnk308 = zero;
    float pos[3];
    fn_80254AD0(pos, (u32)pThis->mpUnk270->mpUnk08);
    s32 i;
    u8* pEntry;
    if (pos[0] > pos[2]) {
        i = 0;
        pEntry = lbl_804A7EB0;
        while (true) {
            if (*(s32*)(pEntry + 4) == 0x15) {
                pEntry = lbl_804A7EB0 + i * 0x38;
                break;
            }
            pEntry += 0x38;
            i++;
        }
    } else {
        i = 0;
        pEntry = lbl_804A7EB0;
        while (true) {
            if (*(s32*)(pEntry + 4) == 0x16) {
                pEntry = lbl_804A7EB0 + i * 0x38;
                break;
            }
            pEntry += 0x38;
            i++;
        }
    }
    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = *(float*)(pEntry + 0x08);
    pObj->mUnk08.y = *(float*)(pEntry + 0x0C);
    pObj->mUnk08.z = *(float*)(pEntry + 0x10);
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = pos[0];
    pObj->mUnk20.y = pos[1];
    pObj->mUnk20.z = pos[2];
    if (pThis->mpUnk27C != NULL) {
        fn_8024EE1C((void*)pThis->mpUnk27C, 0, 1);
    }
}

/**
 * @brief Updates the camera from the current pitch data
 */
extern "C" void fn_80276E98(u8* pThis) {
    float v90[3];
    u8* p270 = *(u8**)(pThis + 0x270);
    fn_80254AD0(v90, *(u32*)(p270 + 8));
    float v84[3];
    fn_80253060(v84, *(u32*)(*(u8**)(pThis + 0x270) + 8));
}

/**
 * @brief Updates the camera matrix from the current pitch entry
 */
extern "C" void fn_80276BB0(Unk8026F108* pThis) {
    Unk8026F120* p274 = pThis->mpUnk274;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = 0.0f;
    s32 state = pThis->mUnk204;
#define COPY_CAMERA_ENTRY(id)                                                \
    do {                                                                     \
        s32 i;                                                               \
        u8* e = lbl_804A7EB0;                                                \
        for (i = 0;; i++) {                                                   \
            if (*(s32*)(e + 4) == (id)) {                                     \
                e = lbl_804A7EB0 + i * 0x38;                                  \
                break;                                                       \
            }                                                                \
            e += 0x38;                                                       \
        }                                                                    \
        pThis->mUnk218.x = *(float*)(e + 0x08);                       \
        pThis->mUnk218.y = *(float*)(e + 0x0C);                       \
        pThis->mUnk218.z = *(float*)(e + 0x10);                       \
        pThis->mUnk224.x = *(float*)(e + 0x14);                       \
        pThis->mUnk224.y = *(float*)(e + 0x18);                       \
        pThis->mUnk224.z = *(float*)(e + 0x1C);                       \
        pThis->mUnk230.x = *(float*)(e + 0x20);                       \
        pThis->mUnk230.y = *(float*)(e + 0x24);                       \
        pThis->mUnk230.z = *(float*)(e + 0x28);                       \
        pThis->mUnk23C = *(float*)(e + 0x2C);                       \
    } while (0)
    switch (state) {
    case 1:
        if (p274 != NULL && p274->mUnkF5 != 0) {
            COPY_CAMERA_ENTRY(0x10);
        } else {
            COPY_CAMERA_ENTRY(0x0F);
        }
        break;
    case 2:
        if (p274 != NULL && p274->mUnkF5 != 0) {
            COPY_CAMERA_ENTRY(0x12);
        } else {
            COPY_CAMERA_ENTRY(0x11);
        }
        break;
    }
#undef COPY_CAMERA_ENTRY
    pThis->mpUnk26C->mUnk08 = pThis->mUnk218;
    pThis->mpUnk26C->mUnk14 = pThis->mUnk224;
    pThis->mpUnk26C->mUnk20 = pThis->mUnk230;
    pThis->mpUnk26C->mUnk2C = pThis->mUnk23C;
}

/**
 * @brief Computes the camera pose from the current object transform
 */
// TODO(fork): 96.08% layout/types: the seven 3-float vectors are in the right slots now but the
// frame is still 0x90 against retail's 0x80, which shifts every r1 offset.
extern "C" void fn_80276A88(Unk8026F108* pThis) {
    float pos[3];
    float rot[3];
    Unk8026E440* pObj = pThis->mpUnk26C;
    pos[0] = pObj->mUnk08.x;
    pos[1] = pObj->mUnk08.y;
    pos[2] = pObj->mUnk08.z;
    pObj = pThis->mpUnk26C;
    rot[0] = pObj->mUnk20.x;
    rot[1] = pObj->mUnk20.y;
    rot[2] = pObj->mUnk20.z;
    float pitch = pThis->mpUnk26C->mUnk2C;
    float v44[3];
    fn_801BF1CC(v44, (float*)&pThis->mUnk218, pos);
    float v38[3];
    fn_801BF32C(v38, v44, lbl_804BE510);
    float v2C[3];
    fn_801BF308(v2C, pos, v38);
    pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = v2C[0];
    pObj->mUnk08.y = v2C[1];
    pObj->mUnk08.z = v2C[2];
    float v20[3];
    fn_801BF1CC(v20, (float*)&pThis->mUnk230, rot);
    float v14[3];
    fn_801BF32C(v14, v20, lbl_804BE510);
    float v8[3];
    fn_801BF308(v8, rot, v14);
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = v8[0];
    pObj->mUnk20.y = v8[1];
    pObj->mUnk20.z = v8[2];
    float f1 = pThis->mUnk23C;
    pObj = pThis->mpUnk26C;
    pObj->mUnk2C = lbl_804BE510 * (f1 - pitch) + pitch;
}

/**
 * @brief Builds the camera matrix from the static orientation vectors
 */
extern "C" void fn_80276964(u8* pThis) {
    float zero = lbl_804C391C;
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
    *(float*)(pThis + 0x30C) = lbl_804BE4CC;
    Unk8026E440 shot;
    shot.mUnk08.x = lbl_804A86CC[0];
    shot.mUnk08.y = lbl_804A86CC[1];
    shot.mUnk08.z = lbl_804A86CC[2];
    shot.mUnk14.x = zero;
    shot.mUnk14.y = lbl_804C392C;
    shot.mUnk14.z = zero;
    shot.mUnk20.x = lbl_804A86E4[0];
    shot.mUnk20.y = lbl_804A86E4[1];
    shot.mUnk20.z = lbl_804A86E4[2];
    shot.mUnk2C = lbl_804BE4C4;
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x08) = shot.mUnk08.x;
    *(float*)(pObj + 0x0C) = shot.mUnk08.y;
    *(float*)(pObj + 0x10) = shot.mUnk08.z;
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x14) = shot.mUnk14.x;
    *(float*)(pObj + 0x18) = shot.mUnk14.y;
    *(float*)(pObj + 0x1C) = shot.mUnk14.z;
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = shot.mUnk20.x;
    *(float*)(pObj + 0x24) = shot.mUnk20.y;
    *(float*)(pObj + 0x28) = shot.mUnk20.z;
    *(float*)(*(u8**)(pThis + 0x26C) + 0x2C) = shot.mUnk2C;
    if (*(u32*)(pThis + 0x27C) != 0) {
        fn_8024EE1C((void*)*(u32*)(pThis + 0x27C), 0, 1);
    }
}

/**
 * @brief Interpolates the camera pose from the ball object
 */
// TODO(fork): 99.91% frame-only: retail's frame is 0x90, ours 0x70; every instruction and local
// slot aligns, only the frame and the two saved-register offsets differ.
extern "C" void fn_8027685C(Unk8026F108* pThis) {
    float quat[4];
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 rot;
    Unk8026E440* pObj = pThis->mpUnk26C;
    pos.x = pObj->mUnk08.x;
    pos.y = pObj->mUnk08.y;
    pos.z = pObj->mUnk08.z;
    pObj = pThis->mpUnk26C;
    rot.x = pObj->mUnk20.x;
    rot.y = pObj->mUnk20.y;
    rot.z = pObj->mUnk20.z;
    nw4r::math::VEC3 mtx;
    fn_801BF1CC((float*)&mtx, (float*)&rot, (float*)&pos);
    nw4r::math::VEC3 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fn_801BEAF4(quat, (float*)&up, pThis->mUnk30C);
    nw4r::math::VEC3 mtx2;
    fn_801BEC50((float*)&mtx2, quat, (float*)&mtx);
    mtx = mtx2;
    pThis->mUnk30C *= lbl_804BE4C8;
    pThis->mUnk2B0 += lbl_804BE504;
    nw4r::math::VEC3 out;
    fn_801BF308((float*)&out, (float*)&pos, (float*)&mtx);
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = out.x;
    pObj->mUnk20.y = out.y;
    pObj->mUnk20.z = out.z;
}

/**
 * @brief Updates the swing camera matrix by state
 */
extern "C" void fn_8027632C(u8* pThis) {
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = 0.0f;
    Unk8026E440 shot;
    switch (*(s32*)(pThis + 0x204) - 13) {
    default:
        break;
    }
}

/**
 * @brief Advances the timer and updates the pitch angle
 */
extern "C" void fn_802762F0(Unk8026F108* pThis) {
    float zero = 0.0f;
    float angle = pThis->mUnk314 + pThis->mUnk318;
    Unk8026E440* pObj = pThis->mpUnk26C;
    float pitch = pObj->mUnk2C;
    pThis->mUnk314 = angle;
    if (angle < zero) {
        pThis->mUnk314 = zero;
    }
    pitch -= pThis->mUnk314;
    pThis->mpUnk26C->mUnk2C = pitch;
}

/**
 * @brief Updates the shot camera curve state
 */
extern "C" void fn_80275F38(Unk8026F108* pThis) {
    pThis->mUnk2B0 = lbl_804C391C;
    pThis->mUnk2AC = 0;
    pThis->mUnk394 = -1.5707964f;
    pThis->mUnk398 = 1.5707964f;
    pThis->mUnk39C = SinFIdx__Q24nw4r4mathFf(-64.0f);
    pThis->mUnk3A0 = SinFIdx__Q24nw4r4mathFf(64.0f);
    pThis->mUnk38C = lbl_804C391C;
    s32 state = pThis->mUnk204;
#define FIND_SHOT(kind, out)                                              \
    {                                                                     \
        u8* e_ = lbl_804A7EB0;                                            \
        s32 i_ = 0;                                                       \
        while (*(s32*)(e_ + 4) != (kind)) {                               \
            e_ += 0x38;                                                   \
            i_++;                                                         \
        }                                                                 \
        out = (Unk8026F108Shot*)(lbl_804A7EB0 + i_ * 0x38 + 4);           \
    }
#define COPY_SHOT(dst, src)                                               \
    {                                                                     \
        (dst).mKind = (src)->mKind;                                       \
        (dst).mPos.x = (src)->mPos.x;                                     \
        (dst).mPos.y = (src)->mPos.y;                                     \
        (dst).mPos.z = (src)->mPos.z;                                     \
        (dst).mUnk10.x = (src)->mUnk10.x;                                 \
        (dst).mUnk10.y = (src)->mUnk10.y;                                 \
        (dst).mUnk10.z = (src)->mUnk10.z;                                 \
        (dst).mRot.x = (src)->mRot.x;                                     \
        (dst).mRot.y = (src)->mRot.y;                                     \
        (dst).mRot.z = (src)->mRot.z;                                     \
        (dst).mUnk28 = (src)->mUnk28;                                     \
        (dst).mUnk2C = (src)->mUnk2C;                                     \
        (dst).mUnk30 = (src)->mUnk30;                                     \
    }
    switch (state) {
    case 0x15: {
        Unk8026F108Shot* srcA;
        Unk8026F108Shot* srcB;
        FIND_SHOT(0x21, srcA);
        COPY_SHOT(pThis->mShotA, srcA);
        FIND_SHOT(0x22, srcB);
        COPY_SHOT(pThis->mShotB, srcB);
        pThis->mUnk390 = lbl_804BE4E4;
        for (s32 n = 0; n < lbl_804BE4E8; n++) {
            f32 t = pThis->mUnk38C + pThis->mUnk390;
            pThis->mUnk38C = t;
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            pThis->mUnk38C = t;
        }
        break;
    }
    case 0xE: {
        Unk8026F108Shot* srcA;
        Unk8026F108Shot* srcB;
        FIND_SHOT(0x19, srcA);
        COPY_SHOT(pThis->mShotA, srcA);
        FIND_SHOT(0x1A, srcB);
        COPY_SHOT(pThis->mShotB, srcB);
        pThis->mUnk390 = lbl_804BE4E0;
        break;
    }
    default:
        break;
    }
#undef FIND_SHOT
#undef COPY_SHOT
    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk08 = pThis->mShotA.mPos;
    pObj->mUnk14 = pThis->mShotA.mUnk10;
    pObj->mUnk20 = pThis->mShotA.mRot;
    pObj->mUnk2C = pThis->mShotA.mUnk28;
}

/**
 * @brief Interpolates the camera pose along the shot curve
 */
// TODO(fork): 98.38% scheduling: retail rounds the clamped weight to a float before the multiply;
// ours keeps the single-precision value in its register.
extern "C" void fn_80275E34(Unk8026F108* pThis) {
    pThis->mUnk38C += pThis->mUnk390;
    float t = pThis->mUnk38C;
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    pThis->mUnk38C = t;
    float f = (pThis->mUnk398 - pThis->mUnk394) * t + pThis->mUnk394;
    f = SinFIdx__Q24nw4r4mathFf(f * 40.743664f);
    float ratio = (f - pThis->mUnk39C) / (pThis->mUnk3A0 - pThis->mUnk39C);
    float pos[3];
    fn_8025C0AC(pos, (float*)&pThis->mShotA.mPos, (float*)&pThis->mShotB.mPos, ratio);
    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = pos[0];
    pObj->mUnk08.y = pos[1];
    pObj->mUnk08.z = pos[2];
    float rot[3];
    fn_8025C0AC(rot, (float*)&pThis->mShotA.mRot, (float*)&pThis->mShotB.mRot, ratio);
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = rot[0];
    pObj->mUnk20.y = rot[1];
    pObj->mUnk20.z = rot[2];
}

/**
 * @brief Builds the camera matrix from the current pitch entry
 */
extern "C" void fn_80275C80(u8* pThis) {
    float zero = 0.0f;
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
    *(float*)(pThis + 0x3A4) = zero;
    *(float*)(pThis + 0x3A8) = zero;
    Unk8026E440 shot;
    if (*(s32*)(pThis + 0x204) == 0x14) {
        s32 i = 0;
        u8* pEntry = lbl_804A7EB0;
        while (true) {
            if (*(s32*)(pEntry + 4) == 0x20) {
                pEntry = lbl_804A7EB0 + i * 0x38;
                break;
            }
            pEntry += 0x38;
            i++;
        }
        shot = *(Unk8026E440*)pEntry;
    }
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x08) = shot.mUnk08.x;
    *(float*)(pObj + 0x0C) = shot.mUnk08.y;
    *(float*)(pObj + 0x10) = shot.mUnk08.z;
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x14) = shot.mUnk14.x;
    *(float*)(pObj + 0x18) = shot.mUnk14.y;
    *(float*)(pObj + 0x1C) = shot.mUnk14.z;
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = shot.mUnk20.x;
    *(float*)(pObj + 0x24) = shot.mUnk20.y;
    *(float*)(pObj + 0x28) = shot.mUnk20.z;
    *(float*)(*(u8**)(pThis + 0x26C) + 0x2C) = shot.mUnk2C;
    for (s32 k = 0; k < 12; k++) {
        *(float*)(pThis + 0x218 + k * 4) = *(float*)((u8*)&shot.mUnk08 + k * 4);
    }
}

/**
 * @brief Updates the camera orbit angle and applies it
 */
// TODO(fork): 98.73% frame-only: retail's frame is 0x70, ours 0x60, so the r1 offsets differ;
// every instruction and local slot aligns.
extern "C" void fn_80275BA4(Unk8026F108* pThis) {
    float vec[3];
    float quat[4];
    float axis[3];
    float rotated[3];
    float out[3];
    fn_801BF1CC(vec, (float*)&pThis->mUnk230, (float*)&pThis->mUnk218);
    float limit = 6.2831855f;
    float angle = pThis->mUnk3A4 + lbl_804BE4EC;
    pThis->mUnk3A4 = angle;
    if (angle > limit) {
        angle = angle - limit;
        pThis->mUnk3A4 = angle;
    }
    axis[0] = 0.0f;
    axis[1] = 1.0f;
    axis[2] = 0.0f;
    fn_801BEB18(quat);
    fn_801BEAF4(quat, axis, pThis->mUnk3A4);
    fn_801BEC50(rotated, quat, vec);
    vec[0] = rotated[0];
    vec[1] = rotated[1];
    vec[2] = rotated[2];
    fn_801BF308(out, (float*)&pThis->mUnk218, vec);
    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = out[0];
    pObj->mUnk20.y = out[1];
    pObj->mUnk20.z = out[2];
}

/**
 * @brief Tests whether the ball is inside the field bounds
 */
// TODO(fork): 85.03% scheduling: retail keeps the guard pointer in one register through the three
// stores and emits a separate branch for the last bounds test; ours loads the base and folds the last return.
extern "C" s32 fn_80275AB8(u8* pThis, float* pPos) {
    u8* pBase = lbl_804A7D00;
    static RPUtlVec3 sOffset(-5.0f, 0.0f, -5.0f);
    float v[3];
    fn_801BF308(v, (float*)(pThis + 0x290), (float*)&sOffset);
    float x = pPos[0];
    float z = pPos[2];
    float scale = -1.0f;
    float sum = x + z;
    float f2 = scale * v[0] + sum;
    float f1 = scale * v[2] + f2;
    if (f1 < 0.0f) {
        return 0;
    }
    float* pBounds = (float*)(pBase + 0x99C);
    if (x < pBounds[0]) {
        return 0;
    }
    if (z < pBounds[2]) {
        return 0;
    }
    return 1;
}

/**
 * @brief Sets the draw path of the scene object
 */
extern "C" void fn_80275A44(Unk8026F108* pThis, s32 path) {
    RPGrpDrawPathManager* pMgr =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    RPGrpDrawPathDOF* pObj = pMgr->GetDrawPathDOF();
    if (path != 0) {
        pObj->On();
    } else {
        pObj->Off();
    }
    pThis->mUnk20E = path;
}

/**
 * @brief Constructs the object
 */
extern "C" Unk803C66F8* fn_802759E4(Unk803C66F8* pThis) {
    fn_801BFE4C(pThis);
    float zero = 0.0f;
    // The constructor's implicit vtable store; C++ has no syntax for it.
    *(void**)pThis = lbl_803C66F8;
    pThis->mpUnk14 = NULL;
    pThis->mUnk18 = 0;
    pThis->mUnk1C = 0;
    pThis->mUnk20 = zero;
    pThis->mUnk24 = 0;
    pThis->mUnk28 = 0;
    pThis->mUnk2C = 0;
    return pThis;
}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk8027598C : public Unk803C17F8 {
public:
    virtual ~Unk8027598C(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk8027598C::~Unk8027598C() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_80275988() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_80275984() {}

/**
 * @brief Resets the object state and releases its handles
 */
extern "C" void fn_8027591C(RPBsbCommonObj* pThis) {
    f32 zero = 0.0f;
    pThis->mUnk18 = 0;
    pThis->mUnk1C = 0;
    pThis->mUnk20 = zero;
    pThis->mUnk24 = 0;
    pThis->mUnk28 = 0;
    pThis->mUnk2C = 0;
    fn_8027B9C0((void*)pThis->mUnk14, 0x5687, 0);
    fn_8027BA5C((void*)pThis->mUnk14, 0x5686, 0);
}

/**
 * @brief Sets up the draw object for the given camera index
 */
extern "C" void fn_80275810(u8* pThis, s32 index, float scale) {
    float f1 = (0.5f + 3.6f * (6.0f * scale)) * lbl_804BE3A0;
    if (*(s32*)(spInstance__17RPSysProjectLocal + 8) == 1) {
        f1 = 0.62137f * f1;
    }
    s32 i = (s32)f1;
    *(s32*)(pThis + 0x28) = index;
    *(s32*)(pThis + 0x18) = 0;
    *(s32*)(pThis + 0x24) = i;
    *(u32*)(pThis + 0x1C) = lbl_804BE3A4;
    *(float*)(pThis + 0x20) = 0.0f;
    u32 table[8];
    for (s32 k = 0; k < 8; k++) {
        table[k] = lbl_8038D048[k];
    }
    fn_8027BAF8((void*)*(u32*)(pThis + 0x14), table[index * 2], table[index * 2 + 1]);
    fn_801BFD48(pThis, 0x4000, 0);
}

/**
 * @brief Updates the object state machine
 */
extern "C" s32 fn_8027571C(RPBsbCommonObj* pThis) {
    switch (pThis->mUnk18) {
    case 0: {
        const float limit = 1.0f;
        float timer = pThis->mUnk20 + lbl_804BE3A8;
        pThis->mUnk20 = timer;
        if (timer > limit) {
            fn_8027BC30((void*)pThis->mUnk14, pThis->mUnk24, pThis->mUnk2C);
            pThis->mUnk18++;
            pThis->mUnk20 = 1.0f;
        }
        break;
    }
    case 1:
        if (pThis->mUnk1C >= 0) {
            if (--pThis->mUnk1C < 0) {
                fn_8027BC08((void*)pThis->mUnk14);
                pThis->mUnk18++;
            }
        }
        break;
    case 2: {
        const float limit = 0.0f;
        float timer = pThis->mUnk20 - lbl_804BE3A8;
        pThis->mUnk20 = timer;
        if (timer < limit) {
            pThis->mUnk20 = limit;
            pThis->mUnk18++;
            fn_801BFD20(pThis);
        }
        break;
    }
    }
    return 0;
}

/**
 * @brief Returns a null object
 */
extern "C" void* fn_80275714() {
    return NULL;
}

/**
 * @brief Tail-calls the base destructor
 */
extern "C" void fn_80275710(void* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Constructs the object
 */
extern "C" RPBsbLytTimer* fn_802756B0(RPBsbLytTimer* pThis) {
    fn_801BFE4C(pThis);
    float zero = lbl_804C38F8;
    // The constructor's implicit vtable store; C++ has no syntax for it.
    *(void**)pThis = lbl_803C66D0;
    pThis->mpUnk14 = NULL;
    pThis->mpUnk18 = NULL;
    pThis->mUnk1C = 0;
    pThis->mUnk20 = zero;
    pThis->mUnk24 = 0;
    pThis->mUnk28 = 0;
    pThis->mUnk2C = 0;
    return pThis;
}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk80275658 : public Unk803C17F8 {
public:
    virtual ~Unk80275658(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk80275658::~Unk80275658() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_80275654() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_80275650() {}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80275630(RPBsbLytTimer* pThis) {
    float zero = lbl_804C38F8;
    pThis->mUnk1C = 0;
    pThis->mUnk20 = zero;
    pThis->mUnk24 = 0;
    pThis->mUnk28 = 0;
    pThis->mUnk2C = 0;
}
