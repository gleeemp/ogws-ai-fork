#include <Pack/RPSports/RPBsbScene.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80274CF0.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>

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
extern "C" const float lbl_804C391C;
extern "C" float lbl_804BE4D4;
extern "C" float lbl_804BE4D8;
extern "C" float lbl_804BE4DC;
extern "C" float lbl_804BE4E0;
extern "C" float lbl_804BE4E4;
extern "C" s32 lbl_804BE4E8;
extern "C" float lbl_804BE444;
extern "C" float lbl_804BE490;
extern "C" float lbl_804BE494;
extern "C" float lbl_804BE498;
extern "C" float lbl_804BE49C;
extern "C" float lbl_804BE4A0;
extern "C" float lbl_804BE4A4;
extern "C" float lbl_804BE4A8;
extern "C" float lbl_804BE4AC;
extern "C" float lbl_804BE4B0;
extern "C" float lbl_804BE4B4;
extern "C" float lbl_804BE4B8;
extern "C" float lbl_804BE4BC;
extern "C" float lbl_804BE4C0;
extern "C" float lbl_804BF820;
extern "C" float lbl_804BE448;
extern "C" float lbl_804BE44C;
extern "C" float lbl_804BE450;
extern "C" float lbl_804BE454;
extern "C" float lbl_804BE458;
extern "C" float lbl_804BE45C;
extern "C" float lbl_804BE460;
extern "C" float lbl_804BE464;
extern "C" float lbl_804BE50C;
extern "C" float lbl_804BE3A8;
extern "C" void fn_8027BC08(void* pObj);
extern "C" u32 sTVMode__Q23EGG6Screen;
extern "C" u8* spInstance__17RPSysProjectLocal;
extern "C" void fn_801BF32C(float* pOut, float* pIn, float angle);
extern "C" float lbl_804BE4C4;
extern "C" float lbl_804BE4CC;
extern "C" float lbl_804BE510;
extern "C" float lbl_804BE4EC;
extern "C" Unk8026E440 lbl_804A7EB0[];
extern "C" float lbl_804A86B4[];
extern "C" float lbl_804A86CC[6];
extern "C" float lbl_804A86E4[9];
// .bss data of this unit; its address is the anchor every other .bss symbol of the
// unit is an interior label of (the retail symbol table names them at their offsets).
struct RPBsbCommonData {
    char unk0[0x99C];           // at 0x0
    f32 mFieldBounds[3];        // at 0x99C
    char unk9A8[0x9F0 - 0x9A8];  // at 0x9A8
};
RPBsbCommonData lbl_804A7D00;

/**
 * @brief Finds a camera shot by its id (fabricated: inlined everywhere)
 *
 * @param id Shot id
 */
static inline const Unk8026E440* FindShot(s32 id) {
    for (s32 i = 0;; i++) {
        if (lbl_804A7EB0[i].mUnk04 == id) {
            return &lbl_804A7EB0[i];
        }
    }
}

float lbl_804BE3A0 = 1.6f;
u32 lbl_804BE3A4 = 120;
extern "C" void fn_80253060(float* pOut, Unk8026F128Inner* pIn);
extern "C" float lbl_804BE46C;
extern "C" void fn_80254AD0(float* pOut, Unk8026F128Inner* pIn);
extern "C" void fn_8024EE1C(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8024F080(void* pObj);
extern "C" void fn_8025C0AC(float* pOut, float* pIn, float* pTarget, float t);
extern "C" float SinFIdx__Q24nw4r4mathFf(float f);
extern "C" void fn_801BEB18(float* pQuat);
extern "C" void fn_801BF1CC(float* pOut, float* pA, float* pB);
extern "C" void fn_801BEAF4(float* pOut, float* pIn, float angle);
extern "C" void fn_801BEC50(float* pOut, float* pA, float* pB);
extern "C" void fn_801BF308(float* pOut, float* pA, float* pB);
extern "C" float lbl_804BE468;
extern "C" void fn_80258978(float* pOut, void* pObj);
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
extern "C" const float lbl_804C391C;
extern "C" u32 lbl_8038D048[8];
extern "C" void fn_8027BAF8(void* pObj, u32 a, u32 b);
extern "C" void fn_801BFD48(void* pObj, s32 a, s32 b);
extern "C" void fn_8027BC30(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_801C48F4(void* pObj, void* pUnk);
extern "C" u32 lbl_803C66D0[];
extern "C" u32 lbl_803C66F8[];
extern "C" int fn_80265074(Unk80265870Models* pObj, s32* pOut);
extern "C" Unk80265870Model* fn_802640B0(Unk80265870Models* pObj, s32 value);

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
 * @brief Updates the camera position from the current shot state
 */
extern "C" void fn_80277990(Unk8026F108* pThis) {
    float v80[3];
    float v74[3];
    float v68[3];
    float v5C[3];
    float v50[3];
    float v44[3];
    float v38[3];
    float v2C[3];
    float v20[3];
    float v14[3];
    float v08[3];

    Unk8026E440* pObj = pThis->mpUnk26C;
    v80[0] = pObj->mUnk08.x;
    v80[1] = pObj->mUnk08.y;
    v80[2] = pObj->mUnk08.z;
    pObj = pThis->mpUnk26C;
    v74[0] = pObj->mUnk20.x;
    v74[1] = pObj->mUnk20.y;
    v74[2] = pObj->mUnk20.z;
    float pitch = pObj->mUnk2C;

    switch (pThis->mUnk2AC) {
    case 0:
        if (pThis->mUnk2B0 > lbl_804BE460) {
            pThis->mUnk2AC += 1;
            pThis->mUnk2EC = 0.0f;
            pThis->mUnk2B0 = 0.0f;
        }
        break;
    case 1:
        lbl_804A86B4[0] = pThis->mUnk230.x;
        lbl_804A86B4[2] = pThis->mUnk230.z;
        pThis->mUnk2E8 -= lbl_804BE44C;
        if (pThis->mUnk2E8 < lbl_804BE448) {
            pThis->mUnk2E8 = lbl_804BE448;
        }
        fn_801BF1CC(v68, lbl_804A86B4, (float*)&pThis->mUnk2D8);
        fn_801BF32C(v5C, v68, pThis->mUnk2EC);
        fn_801BF308(v50, (float*)&pThis->mUnk2D8, v5C);
        v74[0] = v50[0];
        v74[1] = v50[1];
        v74[2] = v50[2];
        fn_801BF1CC(v44, (float*)&pThis->mUnk218, (float*)&pThis->mUnk2CC);
        fn_801BF32C(v38, v44, pThis->mUnk2EC);
        fn_801BF308(v2C, (float*)&pThis->mUnk2CC, v38);
        v80[0] = v2C[0];
        v80[1] = v2C[1];
        v80[2] = v2C[2];
        pitch = lbl_804BE454 * (lbl_804BE45C - pitch) + pitch;
        {
            float t = pThis->mUnk2EC + pThis->mUnk2E8;
            pThis->mUnk2EC = t;
            if (t > 1.0f) {
                pThis->mUnk2B0 = 0.0f;
                pThis->mUnk2AC += 1;
            }
        }
        break;
    case 2:
        if (pThis->mUnk2B0 > lbl_804BF820) {
            pThis->mUnk2AC += 1;
            pThis->mUnk2E4 = 0.0f;
            pThis->mUnk2B0 = 0.0f;
        }
        break;
    case 3:
        pThis->mUnk2E4 += lbl_804BE450;
        v74[1] = v74[1] - pThis->mUnk2E4;
        if (v74[1] < pThis->mUnk230.y) {
            v74[1] = pThis->mUnk230.y;
        }
        v74[0] = lbl_804BE50C * (pThis->mUnk230.x - v74[0]) + v74[0];
        v74[2] = lbl_804BE50C * (pThis->mUnk230.z - v74[2]) + v74[2];
        fn_801BF1CC(v20, (float*)&pThis->mUnk218, v80);
        fn_801BF32C(v14, v20, lbl_804BE50C);
        fn_801BF308(v08, v80, v14);
        v80[0] = v08[0];
        v80[1] = v08[1];
        v80[2] = v08[2];
        pitch = pitch - pThis->mUnk2E4 * lbl_804BE458;
        if (pitch < pThis->mUnk23C) {
            pitch = pThis->mUnk23C;
        }
        if (pThis->mUnk2B0 > lbl_804BE464) {
            pThis->mUnk2AC += 1;
        }
        break;
    case 4:
        break;
    }

    pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = v80[0];
    pObj->mUnk08.y = v80[1];
    pObj->mUnk08.z = v80[2];
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = v74[0];
    pObj->mUnk20.y = v74[1];
    pObj->mUnk20.z = v74[2];
    pObj = pThis->mpUnk26C;
    pObj->mUnk2C = pitch;
    pThis->mUnk2B0 += lbl_804BE504;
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
    Unk8026E440* pObj = pThis->mpUnk26C;
    pos[0] = pObj->mUnk08.x;
    pos[1] = pObj->mUnk08.y;
    pos[2] = pObj->mUnk08.z;
    pObj = pThis->mpUnk26C;
    rot[0] = pObj->mUnk20.x;
    rot[1] = pObj->mUnk20.y;
    rot[2] = pObj->mUnk20.z;
    const Unk8026E440* pEntry = FindShot(0x14);
    float out1[3];
    fn_8025C0AC(out1, pos, (float*)&pEntry->mUnk08, lbl_804BE468);
    pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = out1[0];
    pObj->mUnk08.y = out1[1];
    pObj->mUnk08.z = out1[2];
    float out2[3];
    fn_8025C0AC(out2, rot, (float*)&pEntry->mUnk20, lbl_804BE468);
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = out2[0];
    pObj->mUnk20.y = out2[1];
    pObj->mUnk20.z = out2[2];
}

/**
 * @brief Updates the camera from the current entry
 */
// TODO(fork): 93.91% layout/types: retail's frame is 0x70 against our 0x50, and it copies each
// vector to the stack around the calls, so the original passed or held more by value than we do.
extern "C" void fn_8027764C(Unk8026F108* pThis) {
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = lbl_804C391C;
    pThis->mUnk268 = lbl_804BE46C;
    pThis->mUnk264 = pThis->mpUnk26C->mUnk2C;
    const Unk8026E440* e = FindShot(0x13);
    Unk8026F120* p274 = pThis->mpUnk274;
    pThis->mUnk240.x = pThis->mpUnk26C->mUnk08.x;
    pThis->mUnk240.y = pThis->mpUnk26C->mUnk08.y;
    pThis->mUnk240.z = pThis->mpUnk26C->mUnk08.z;
    pThis->mUnk2B4.x = e->mUnk08.x;
    pThis->mUnk2B4.y = e->mUnk08.y;
    pThis->mUnk2B4.z = e->mUnk08.z;
    if (p274->mUnkF5 != 0) {
        pThis->mUnk2B4.x = e->mUnk08.z;
        pThis->mUnk2B4.z = e->mUnk08.x;
    }
    f32 vec[6];
    vec[3] = lbl_804C392C * lbl_804BE474;
    vec[4] = lbl_804C391C * lbl_804BE474;
    vec[5] = lbl_804C392C * lbl_804BE474;
    fn_80258978(vec, p274);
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
// TODO(fork): 94.12% registers: the case 0 float temporaries are coloured differently from retail's.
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
        if (a > lbl_804C392C) {
            a = lbl_804C392C;
        } else if (a < lbl_804C391C) {
            a = lbl_804C391C;
        }
        if (b > lbl_804C392C) {
            b = lbl_804C392C;
        } else if (b < lbl_804C391C) {
            b = lbl_804C391C;
        }
        nw4r::math::VEC3 v;
        fn_8025C0AC((float*)&v, (float*)&pThis->mUnk258, (float*)&pThis->mUnk2C0, a);
        rot = v;
        nw4r::math::VEC3 w;
        fn_8025C0AC((float*)&w, (float*)&pThis->mUnk240, (float*)&pThis->mUnk2B4, a);
        pitch = b * (pThis->mUnk268 - pThis->mUnk264) + pThis->mUnk264;
        pThis->mUnk2B0 += lbl_804BE504;
        pos = w;
        if (pThis->mUnk2B0 > lbl_804BE480) {
            pThis->mpUnk274->mUnk124 = 1;
            pThis->mpUnk274->mUnk148 = pos;
        }
        if (pThis->mUnk2B0 > lbl_804BE484 + lbl_804BE488) {
            pThis->mUnk2B0 = lbl_804C391C;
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
extern "C" void fn_80277340(Unk8026F108* pThis) {
    const Unk8026E440* pEntry;
    if (sTVMode__Q23EGG6Screen == 0) {
        pEntry = FindShot(0xE);
    } else {
        pEntry = FindShot(0xC);
    }
    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = pEntry->mUnk08.x;
    pObj->mUnk08.y = pEntry->mUnk08.y;
    pObj->mUnk08.z = pEntry->mUnk08.z;
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = pEntry->mUnk20.x;
    pObj->mUnk20.y = pEntry->mUnk20.y;
    pObj->mUnk20.z = pEntry->mUnk20.z;
    pThis->mpUnk26C->mUnk2C = pEntry->mUnk2C;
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
    fn_80254AD0(pos, pThis->mpUnk270->mpUnk08);
    const Unk8026E440* pEntry;
    if (pos[0] > pos[2]) {
        pEntry = FindShot(0x15);
    } else {
        pEntry = FindShot(0x16);
    }
    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = pEntry->mUnk08.x;
    pObj->mUnk08.y = pEntry->mUnk08.y;
    pObj->mUnk08.z = pEntry->mUnk08.z;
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
extern "C" void fn_80276E98(Unk8026F108* pThis) {
    float v90[3];
    float v84[3];
    float v78[3];
    float v6C[3];
    float v60[3];
    float v54[3];
    float v48[3];
    float v3C[3];
    float v30[3];
    float v24[3];
    float v18[3];
    float v0C[3];
    s32 v8;

    Unk8026F128* p270 = pThis->mpUnk270;
    fn_80254AD0(v90, p270->mpUnk08);
    fn_80253060(v84, pThis->mpUnk270->mpUnk08);

    v78[0] = v90[0];
    v78[2] = v90[2];
    v78[1] = lbl_804BE498;

    Unk80265870Models* p280 = pThis->mpUnk280;
    Unk8026E440* pObj = pThis->mpUnk26C;
    v60[0] = pObj->mUnk20.x;
    v60[1] = pObj->mUnk20.y;
    v60[2] = pObj->mUnk20.z;

    if (v84[1] > 0.0f && 0.0f == pThis->mUnk308) {
        v6C[0] = v90[0];
        v6C[1] = v90[1];
        v6C[2] = v90[2];
    } else {
        fn_801BF1CC(v54, v78, v90);
        fn_801BF32C(v48, v54, pThis->mUnk308);
        fn_801BF308(v3C, v90, v48);
        v6C[0] = v3C[0];
        v6C[1] = v3C[1];
        v6C[2] = v3C[2];
        float t = pThis->mUnk308 + lbl_804BE494;
        pThis->mUnk308 = t;
        if (t > 1.0f) {
            pThis->mUnk308 = 1.0f;
        }
    }

    v78[1] = 0.0f;
    float t2 = (PSVECMag((const Vec*)v78) - lbl_804BE4AC) /
               (lbl_804BE4B0 - lbl_804BE4AC);
    if (t2 > 1.0f) {
        t2 = 1.0f;
    } else if (t2 < 0.0f) {
        t2 = 0.0f;
    }

    u8 b20D = pThis->mUnk20D;
    float f31;
    if (b20D != 0) {
        f31 = pThis->mpUnk26C->mUnk2C;
        f31 += lbl_804BE4A4;
        if (f31 > lbl_804BE4A8) {
            f31 = lbl_804BE4A8;
        }
    } else {
        f31 = t2 * (lbl_804BE4A0 - lbl_804BE49C) + lbl_804BE49C;
    }

    switch (pThis->mUnk2AC) {
    case 0:
        if (b20D == 0) {
            Unk8026F128Inner* pEntry = pThis->mpUnk270->mpUnk08;
            if (pEntry->mUnkA9 != 0) {
                pThis->mUnk2B0 = 0.0f;
                pThis->mUnk2F8 = 0.0f;
                pThis->mUnk2FC = 1.5707964f;
                pThis->mUnk300 = nw4r::math::SinFIdx(0.0f);
                pThis->mUnk304 = nw4r::math::SinFIdx(64.0f);
                pThis->mUnk2F0 = 0.0f;
                pThis->mUnk2AC += 1;
            }
        }
        break;
    case 1: {
        float pitch = pThis->mpUnk26C->mUnk2C;
        float factor = lbl_804BE4BC;
        float product = f31 * lbl_804BE4B4;
        f31 = factor * (product - pitch) + pitch;

        if (p280 != NULL) {
            if (fn_80265074(p280, &v8) != 0) {
                pThis->mUnk278 = fn_802640B0(p280, v8);
                pThis->mUnk2AC += 1;
            }
        }
        break;
    }
    case 2: {
        Unk80265870Model* p278 = pThis->mUnk278;
        if (p278->mUnk408 != 0) {
            float pitch = pThis->mpUnk26C->mUnk2C;
            float factor = lbl_804BE4BC;
            float product = f31 * lbl_804BE4B8;
            f31 = factor * (product - pitch) + pitch;

            fn_80258978(v30, p278);
            v6C[0] = v30[0];
            v6C[2] = v30[2];
            v6C[1] = v30[1] + lbl_804BE4C0;
        } else {
            float pitch = pThis->mpUnk26C->mUnk2C;
            float factor = lbl_804BE4BC;
            float product = f31 * lbl_804BE4B4;
            f31 = factor * (product - pitch) + pitch;
        }
        break;
    }
    default:
        break;
    }

    fn_801BF1CC(v24, v6C, v60);
    fn_801BF32C(v18, v24, lbl_804BE490);
    fn_801BF308(v0C, v60, v18);
    v60[0] = v0C[0];
    v60[1] = v0C[1];
    v60[2] = v0C[2];
    pThis->mUnk2B0 += lbl_804BE504;
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = v60[0];
    pObj->mUnk20.y = v60[1];
    pObj->mUnk20.z = v60[2];
    pObj = pThis->mpUnk26C;
    pObj->mUnk2C = f31;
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
        const Unk8026E440* e = FindShot(id);                                                                    \
        pThis->mUnk218.x = e->mUnk08.x;                       \
        pThis->mUnk218.y = e->mUnk08.y;                       \
        pThis->mUnk218.z = e->mUnk08.z;                       \
        pThis->mUnk224.x = e->mUnk14.x;                       \
        pThis->mUnk224.y = e->mUnk14.y;                       \
        pThis->mUnk224.z = e->mUnk14.z;                       \
        pThis->mUnk230.x = e->mUnk20.x;                       \
        pThis->mUnk230.y = e->mUnk20.y;                       \
        pThis->mUnk230.z = e->mUnk20.z;                       \
        pThis->mUnk23C = e->mUnk2C;                       \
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
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = lbl_804C391C;
    *(float*)(pThis + 0x30C) = lbl_804BE4CC;
    Unk8026E440 shot;
    shot.mUnk08.x = lbl_804A86CC[0];
    shot.mUnk08.y = lbl_804A86CC[1];
    shot.mUnk08.z = lbl_804A86CC[2];
    shot.mUnk14.x = lbl_804C391C;
    shot.mUnk14.y = lbl_804C392C;
    shot.mUnk14.z = lbl_804C391C;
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
extern "C" void fn_8027685C(Unk8026F108* pThis) {
    nw4r::math::MTX34 rotation;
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
    fn_801BEAF4((float*)&rotation, (float*)&up, pThis->mUnk30C);
    nw4r::math::VEC3 mtx2;
    fn_801BEC50((float*)&mtx2, (float*)&rotation, (float*)&mtx);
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
extern "C" void fn_8027632C(Unk8026F108* pThis) {
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = 0.0f;
    s32 flag = 1;
    Unk8026E440 shot;
#define COPY_ENTRY(id)                                                        \
    do {                                                                      \
        const Unk8026E440* pShot = FindShot(id);                               \
        shot.mUnk04 = pShot->mUnk04;                                           \
        shot.mUnk08 = pShot->mUnk08;                                           \
        shot.mUnk14 = pShot->mUnk14;                                           \
        shot.mUnk20 = pShot->mUnk20;                                           \
        shot.mUnk2C = pShot->mUnk2C;                                           \
        shot.mpUnk30 = pShot->mpUnk30;                                         \
        shot.mpUnk34 = pShot->mpUnk34;                                         \
    } while (0)

    switch (pThis->mUnk204 - 13) {
    case 0:
        COPY_ENTRY(0x18);
        break;
    case 1:
        break;
    case 2:
        COPY_ENTRY(0x1B);
        break;
    case 3:
        COPY_ENTRY(0x1C);
        break;
    case 4:
        COPY_ENTRY(0x1D);
        break;
    case 5:
        COPY_ENTRY(0x1E);
        break;
    case 6:
        COPY_ENTRY(0x1F);
        flag = 0;
        break;
    }
#undef COPY_ENTRY

    if (flag != 0) {
        shot.mUnk2C *= lbl_804BE4D4;
        pThis->mUnk314 = lbl_804BE4D8;
        pThis->mUnk318 = lbl_804BE4DC;
    } else {
        pThis->mUnk314 = 0.0f;
        pThis->mUnk318 = 0.0f;
    }

    if (pThis->mpUnk274->mUnkF5 != 0) {
        float t0 = shot.mUnk08.x;
        float t1 = shot.mUnk20.x;
        shot.mUnk08.x = shot.mUnk08.z;
        shot.mUnk08.z = t0;
        shot.mUnk20.x = shot.mUnk20.z;
        shot.mUnk20.z = t1;
    }

    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk08 = shot.mUnk08;
    pObj = pThis->mpUnk26C;
    pObj->mUnk14 = shot.mUnk14;
    pObj = pThis->mpUnk26C;
    pObj->mUnk20 = shot.mUnk20;
    pObj = pThis->mpUnk26C;
    pObj->mUnk2C = shot.mUnk2C;

    if (pThis->mpUnk27C != NULL) {
        fn_8024F080((void*)pThis->mpUnk27C);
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
#define COPY_ENTRY(id, dst)                                                   \
    do {                                                                      \
        const Unk8026E440* pShot = FindShot(id);                               \
        (dst).mKind = pShot->mUnk04;                                           \
        (dst).mPos = pShot->mUnk08;                                            \
        (dst).mUnk10 = pShot->mUnk14;                                          \
        (dst).mRot = pShot->mUnk20;                                            \
        (dst).mUnk28 = pShot->mUnk2C;                                          \
        (dst).mpUnk2C = pShot->mpUnk30;                                        \
        (dst).mpUnk30 = pShot->mpUnk34;                                        \
    } while (0)

    pThis->mUnk2B0 = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk394 = -1.5707964f;
    pThis->mUnk398 = 1.5707964f;
    pThis->mUnk39C = nw4r::math::SinFIdx(-64.0f);
    pThis->mUnk3A0 = nw4r::math::SinFIdx(64.0f);
    pThis->mUnk38C = 0.0f;

    switch (pThis->mUnk204) {
    case 0xE:
        COPY_ENTRY(0x19, pThis->mShotA);
        COPY_ENTRY(0x1A, pThis->mShotB);
        pThis->mUnk390 = lbl_804BE4E0;
        break;
    case 0x15:
        COPY_ENTRY(0x21, pThis->mShotA);
        COPY_ENTRY(0x22, pThis->mShotB);
        pThis->mUnk390 = lbl_804BE4E4;
        for (s32 i = 0; i < lbl_804BE4E8; i++) {
            float t = pThis->mUnk38C + pThis->mUnk390;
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
#undef COPY_ENTRY

    pThis->mpUnk26C->mUnk08 = pThis->mShotA.mPos;
    pThis->mpUnk26C->mUnk14 = pThis->mShotA.mUnk10;
    pThis->mpUnk26C->mUnk20 = pThis->mShotA.mRot;
    pThis->mpUnk26C->mUnk2C = pThis->mShotA.mUnk28;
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
extern "C" void fn_80275C80(Unk8026F108* pThis) {
    f32 zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
    pThis->mUnk3A4 = zero;
    pThis->mUnk3A8 = zero;
    Unk8026E440 shot;
    switch (pThis->mUnk204) {
    case 0x14: {
        const Unk8026E440* pShot = FindShot(0x20);
        shot.mUnk04 = pShot->mUnk04;
        shot.mUnk08 = pShot->mUnk08;
        shot.mUnk14 = pShot->mUnk14;
        shot.mUnk20 = pShot->mUnk20;
        shot.mUnk2C = pShot->mUnk2C;
        shot.mpUnk30 = pShot->mpUnk30;
        shot.mpUnk34 = pShot->mpUnk34;
        break;
    }
    }
    pThis->mpUnk26C->mUnk08 = shot.mUnk08;
    pThis->mpUnk26C->mUnk14 = shot.mUnk14;
    pThis->mpUnk26C->mUnk20 = shot.mUnk20;
    pThis->mpUnk26C->mUnk2C = shot.mUnk2C;
    pThis->mUnk218 = shot.mUnk08;
    pThis->mUnk224 = shot.mUnk14;
    pThis->mUnk230 = shot.mUnk20;
    pThis->mUnk23C = shot.mUnk2C;
}

/**
 * @brief Updates the camera orbit angle and applies it
 */
extern "C" void fn_80275BA4(Unk8026F108* pThis) {
    nw4r::math::VEC3 dir;
    fn_801BF1CC((float*)&dir, (float*)&pThis->mUnk230, (float*)&pThis->mUnk218);
    pThis->mUnk3A4 += lbl_804BE4EC;
    if (pThis->mUnk3A4 > 6.2831855f) {
        pThis->mUnk3A4 -= 6.2831855f;
    }
    nw4r::math::MTX34 mtx;
    nw4r::math::VEC3 up(0.0f, 1.0f, 0.0f);
    fn_801BEB18((float*)&mtx);
    fn_801BEAF4((float*)&mtx, (float*)&up, pThis->mUnk3A4);
    nw4r::math::VEC3 rotated;
    fn_801BEC50((float*)&rotated, (float*)&mtx, (float*)&dir);
    dir = rotated;
    nw4r::math::VEC3 at;
    fn_801BF308((float*)&at, (float*)&pThis->mUnk218, (float*)&dir);
    pThis->mpUnk26C->mUnk20 = at;
}

/**
 * @brief Tests whether the ball is inside the field bounds
 */
// TODO(fork): 96.08% registers: x and the sum land in each other's FPRs (f4/f6), and retail
// materialises the bounds base for the second compare where we fold both into the anchor.
extern "C" s32 fn_80275AB8(u8* pThis, float* pPos) {
    static RPUtlVec3 sOffset(-5.0f, 0.0f, -5.0f);
    float v[3];
    fn_801BF308(v, (float*)(pThis + 0x290), (float*)&sOffset);
    float scale = -1.0f;
    float x = pPos[0];
    float z = pPos[2];
    float sum = x + z;
    float f2 = scale * v[0] + sum;
    float f1 = scale * v[2] + f2;
    if (f1 < 0.0f) {
        return 0;
    }
    if (x < lbl_804A7D00.mFieldBounds[0] || z < lbl_804A7D00.mFieldBounds[2]) {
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
// TODO(fork): 86.94% registers: the table base and index * 8 swap the callee-saved r29/r30.
extern "C" void fn_80275810(RPBsbLytTimer* pThis, s32 index, float scale) {
    float t = 6.0f * scale;
    t = 3.6f * t;
    float f1 = (0.5f + t) * lbl_804BE3A0;
    if (*(s32*)(spInstance__17RPSysProjectLocal + 8) == 1) {
        f1 = 0.62137f * f1;
    }
    s32 i = (s32)f1;
    pThis->mUnk28 = index;
    pThis->mpUnk18 = NULL;
    pThis->mUnk24 = i;
    pThis->mUnk1C = lbl_804BE3A4;
    pThis->mUnk20 = 0.0f;
    u32 table[8];
    u32* pTable = lbl_8038D048;
    for (s32 k = 0; k < 8; k++) {
        table[k] = *pTable++;
    }
    fn_8027BAF8((void*)pThis->mpUnk14, table[index * 2], table[index * 2 + 1]);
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
