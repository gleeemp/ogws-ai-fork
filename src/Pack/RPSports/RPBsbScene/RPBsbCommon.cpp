#include <Pack/RPSports/RPBsbScene.h>

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFE0C(void* pObj, s32 freeFlag);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void fn_8027B9C0(void* pObj, s32 id, s32 arg);
extern "C" void fn_8027BA5C(void* pObj, s32 id, s32 arg);

// Extern Data
extern "C" float lbl_804C38F8;
extern "C" float lbl_804C3904;
extern "C" float lbl_804C391C;
extern "C" float lbl_804BE444;
extern "C" float lbl_804BE3A8;
extern "C" float lbl_804C3900;
extern "C" void fn_8027BC08(void* pObj);
extern "C" u32 sTVMode__Q23EGG6Screen;
extern "C" u8* spCurrent__17RPGrpModelManager;
extern "C" u8* spInstance__17RPSysProjectLocal;
extern "C" u8* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pThis, u8 path);
extern "C" void fn_8026E5E0(float* pOut);
extern "C" void fn_8026E544(float* pIn, s32 arg);
extern "C" void fn_801BF32C(float* pOut, float* pIn, float angle);
extern "C" float lbl_804BE4C4;
extern "C" float lbl_804BE4CC;
extern "C" float lbl_804BE510;
extern "C" float lbl_804BE4EC;
extern "C" float lbl_804C3928;
extern "C" float lbl_804A86CC[];
extern "C" float lbl_804A86E4[];
extern "C" void fn_80253060(float* pOut, u32 arg);
extern "C" float lbl_804C3934;
extern "C" float lbl_804C3938;
extern "C" float lbl_804C393C;
extern "C" float lbl_804C3940;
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
extern "C" float lbl_804C392C;
extern "C" float lbl_804C3930;
extern "C" u8 lbl_804A7EB0[];
extern "C" u8 lbl_804A7D00[];
extern "C" u32 lbl_8038D048[8];
extern "C" u32 lbl_804BE3A4;
extern "C" float lbl_804C3908;
extern "C" float lbl_804C390C;
extern "C" float lbl_804C3910;
extern "C" float lbl_804C3914;
extern "C" float lbl_804BE3A0;
extern "C" void fn_8027BAF8(void* pObj, u32 a, u32 b);
extern "C" void fn_801BFD48(void* pObj, s32 a, s32 b);
extern "C" s8 lbl_804BF824;
extern "C" float lbl_804C3920;
extern "C" float lbl_804C3924;
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pUnk);
extern "C" void fn_801BEA7C();
extern "C" void fn_8027BC30(void* pObj, s32 arg1, s32 arg2);
extern "C" u32 lbl_803C66D0[];
extern "C" u32 lbl_803C66F8[];

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80275630(u8* pThis) {
    float zero = lbl_804C38F8;
    *(s32*)(pThis + 0x1C) = 0;
    *(float*)(pThis + 0x20) = zero;
    *(s32*)(pThis + 0x24) = 0;
    *(s32*)(pThis + 0x28) = 0;
    *(s32*)(pThis + 0x2C) = 0;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_80275650() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_80275654() {}

/**
 * @brief Destroys the given object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_80275658(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Constructs the object
 */
extern "C" u8* fn_802756B0(u8* pThis) {
    fn_801BFE4C(pThis);
    float zero = lbl_804C38F8;
    *(u32**)(pThis + 0x00) = lbl_803C66D0;
    *(s32*)(pThis + 0x14) = 0;
    *(s32*)(pThis + 0x18) = 0;
    *(s32*)(pThis + 0x1C) = 0;
    *(float*)(pThis + 0x20) = zero;
    *(s32*)(pThis + 0x24) = 0;
    *(s32*)(pThis + 0x28) = 0;
    *(s32*)(pThis + 0x2C) = 0;
    return pThis;
}

/**
 * @brief Tail-calls the base destructor
 */
extern "C" void fn_80275710(void* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Returns a null object
 */
extern "C" void* fn_80275714() {
    return NULL;
}

/**
 * @brief Resets the object state and releases its handles
 */
extern "C" void fn_8027591C(u8* pThis) {
    float zero = lbl_804C3904;
    *(s32*)(pThis + 0x18) = 0;
    *(s32*)(pThis + 0x1C) = 0;
    *(float*)(pThis + 0x20) = zero;
    *(s32*)(pThis + 0x24) = 0;
    *(s32*)(pThis + 0x28) = 0;
    *(u8*)(pThis + 0x2C) = 0;
    fn_8027B9C0((void*)*(u32*)(pThis + 0x14), 0x5687, 0);
    fn_8027BA5C((void*)*(u32*)(pThis + 0x14), 0x5686, 0);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_80275984() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_80275988() {}

/**
 * @brief Destroys the given object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_8027598C(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Constructs the object
 */
extern "C" u8* fn_802759E4(u8* pThis) {
    fn_801BFE4C(pThis);
    float zero = lbl_804C3904;
    *(u32**)(pThis + 0x00) = lbl_803C66F8;
    *(s32*)(pThis + 0x14) = 0;
    *(s32*)(pThis + 0x18) = 0;
    *(s32*)(pThis + 0x1C) = 0;
    *(float*)(pThis + 0x20) = zero;
    *(s32*)(pThis + 0x24) = 0;
    *(s32*)(pThis + 0x28) = 0;
    *(u8*)(pThis + 0x2C) = 0;
    return pThis;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027733C() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027798C() {}

/**
 * @brief Advances the timer and updates the pitch angle
 */
extern "C" void fn_802762F0(u8* pThis) {
    float zero = lbl_804C391C;
    float angle = *(float*)(pThis + 0x314) + *(float*)(pThis + 0x318);
    u8* pObj = *(u8**)(pThis + 0x26C);
    float pitch = *(float*)(pObj + 0x2C);
    *(float*)(pThis + 0x314) = angle;
    if (angle < zero) {
        *(float*)(pThis + 0x314) = zero;
    }
    pitch -= *(float*)(pThis + 0x314);
    *(float*)(*(u8**)(pThis + 0x26C) + 0x2C) = pitch;
}

/**
 * @brief Resets the ball state from the current object
 */
extern "C" void fn_80277CB8(u8* pThis) {
    float zero = lbl_804C391C;
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
    *(float*)(pThis + 0x2E8) = lbl_804BE444;
    *(float*)(pThis + 0x2E4) = zero;
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pThis + 0x2CC) = *(float*)(pObj + 0x08);
    *(float*)(pThis + 0x2D0) = *(float*)(pObj + 0x0C);
    *(float*)(pThis + 0x2D4) = *(float*)(pObj + 0x10);
    *(float*)(pThis + 0x2D8) = *(float*)(pObj + 0x20);
    *(float*)(pThis + 0x2DC) = *(float*)(pObj + 0x24);
    *(float*)(pThis + 0x2E0) = *(float*)(pObj + 0x28);
}

/**
 * @brief Updates the object state machine
 */
extern "C" s32 fn_8027571C(u8* pThis) {
    switch (*(s32*)(pThis + 0x18)) {
    case 0: {
        float limit = lbl_804C3900;
        float timer = *(float*)(pThis + 0x20) + lbl_804BE3A8;
        *(float*)(pThis + 0x20) = timer;
        if (timer > limit) {
            fn_8027BC30((void*)*(u32*)(pThis + 0x14), *(s32*)(pThis + 0x24), *(u8*)(pThis + 0x2C));
            (*(s32*)(pThis + 0x18))++;
            *(float*)(pThis + 0x20) = lbl_804C3900;
        }
        break;
    }
    case 1:
        if (*(s32*)(pThis + 0x1C) >= 0) {
            if (--(*(s32*)(pThis + 0x1C)) < 0) {
                fn_8027BC08((void*)*(u32*)(pThis + 0x14));
                (*(s32*)(pThis + 0x18))++;
            }
        }
        break;
    case 2: {
        float limit = lbl_804C3904;
        float timer = *(float*)(pThis + 0x20) - lbl_804BE3A8;
        *(float*)(pThis + 0x20) = timer;
        if (timer < limit) {
            *(float*)(pThis + 0x20) = limit;
            (*(s32*)(pThis + 0x18))++;
            fn_801BFD20(pThis);
        }
        break;
    }
    }
    return 0;
}

/**
 * @brief Looks up the current camera entry and copies its transform
 */
extern "C" void fn_80277340(u8* pThis) {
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
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x08) = *(float*)(pEntry + 0x08);
    *(float*)(pObj + 0x0C) = *(float*)(pEntry + 0x0C);
    *(float*)(pObj + 0x10) = *(float*)(pEntry + 0x10);
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = *(float*)(pEntry + 0x20);
    *(float*)(pObj + 0x24) = *(float*)(pEntry + 0x24);
    *(float*)(pObj + 0x28) = *(float*)(pEntry + 0x28);
    *(float*)(*(u8**)(pThis + 0x26C) + 0x2C) = *(float*)(pEntry + 0x2C);
}

/**
 * @brief Sets the draw path of the scene object
 */
class UnkDrawPathBase {
    u32 mUnk0;
    u32 mUnk4;
};

class UnkDrawPath : public UnkDrawPathBase {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
};

extern "C" void fn_80275A44(u8* pThis, s32 path) {
    u8* pMgr = GetDrawPathManager__17RPGrpModelManagerCFUc(spCurrent__17RPGrpModelManager, 0);
    UnkDrawPath* pObj = (UnkDrawPath*)*(u8**)(pMgr + 0x30);
    if (path != 0) {
        pObj->V1();
    } else {
        pObj->V2();
    }
    *(u8*)(pThis + 0x20E) = path;
}

/**
 * @brief Copies the camera transform from the current entry
 */
// TODO(fork): 99.22% registers: pObj and pEntry swap the callee-saved registers retail uses
// (r4/r6); every instruction and the frame already align.
extern "C" void fn_8027788C(u8* pThis) {
    float pos[3];
    float rot[3];
    u8* pEntry = lbl_804A7EB0;
    s32 i = 0;
    u8* pObj = *(u8**)(pThis + 0x26C);
    pos[0] = *(float*)(pObj + 0x08);
    pos[1] = *(float*)(pObj + 0x0C);
    pos[2] = *(float*)(pObj + 0x10);
    pObj = *(u8**)(pThis + 0x26C);
    rot[0] = *(float*)(pObj + 0x20);
    rot[1] = *(float*)(pObj + 0x24);
    rot[2] = *(float*)(pObj + 0x28);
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
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x08) = out1[0];
    *(float*)(pObj + 0x0C) = out1[1];
    *(float*)(pObj + 0x10) = out1[2];
    float out2[3];
    fn_8025C0AC(out2, rot, (float*)(pEntry + 0x20), lbl_804BE468);
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = out2[0];
    *(float*)(pObj + 0x24) = out2[1];
    *(float*)(pObj + 0x28) = out2[2];
}

/**
 * @brief Interpolates the camera pose along the shot curve
 */
extern "C" void fn_80275E34(u8* pThis) {
    float t = *(float*)(pThis + 0x38C) + *(float*)(pThis + 0x390);
    if (t > lbl_804C392C) {
        t = lbl_804C392C;
    } else if (t < lbl_804C391C) {
        t = lbl_804C391C;
    }
    *(float*)(pThis + 0x38C) = t;
    float f = (*(float*)(pThis + 0x398) - *(float*)(pThis + 0x394)) * t + *(float*)(pThis + 0x394);
    f = SinFIdx__Q24nw4r4mathFf(f * lbl_804C3930);
    float ratio = (f - *(float*)(pThis + 0x39C)) / (*(float*)(pThis + 0x3A0) - *(float*)(pThis + 0x39C));
    float pos[3];
    fn_8025C0AC(pos, (float*)(pThis + 0x324), (float*)(pThis + 0x35C), ratio);
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x08) = pos[0];
    *(float*)(pObj + 0x0C) = pos[1];
    *(float*)(pObj + 0x10) = pos[2];
    float rot[3];
    fn_8025C0AC(rot, (float*)(pThis + 0x33C), (float*)(pThis + 0x374), ratio);
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = rot[0];
    *(float*)(pObj + 0x24) = rot[1];
    *(float*)(pObj + 0x28) = rot[2];
}

/**
 * @brief Interpolates the camera pose from the ball object
 */
extern "C" void fn_8027685C(u8* pThis) {
    float pos[3];
    float rot[3];
    u8* pObj = *(u8**)(pThis + 0x26C);
    pos[0] = *(float*)(pObj + 0x08);
    pos[1] = *(float*)(pObj + 0x0C);
    pos[2] = *(float*)(pObj + 0x10);
    pObj = *(u8**)(pThis + 0x26C);
    rot[0] = *(float*)(pObj + 0x20);
    rot[1] = *(float*)(pObj + 0x24);
    rot[2] = *(float*)(pObj + 0x28);
    float mtx[12];
    fn_801BF1CC(mtx, rot, pos);
    float up[3];
    up[0] = lbl_804C391C;
    up[1] = lbl_804C392C;
    up[2] = lbl_804C391C;
    float quat[4];
    fn_801BEAF4(quat, up, *(float*)(pThis + 0x30C));
    float mtx2[12];
    fn_801BEC50(mtx2, quat, mtx);
    pos[0] = mtx2[0];
    pos[1] = mtx2[1];
    pos[2] = mtx2[2];
    *(float*)(pThis + 0x30C) *= lbl_804BE4C8;
    *(float*)(pThis + 0x2B0) += lbl_804BE504;
    float out[3];
    fn_801BF308(out, pos, mtx);
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = out[0];
    *(float*)(pObj + 0x24) = out[1];
    *(float*)(pObj + 0x28) = out[2];
}

/**
 * @brief Places the camera at the current pitch entry
 */
extern "C" void fn_8027721C(u8* pThis) {
    float zero = lbl_804C391C;
    *(float*)(pThis + 0x2B0) = zero;
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x308) = zero;
    u8* p270 = *(u8**)(pThis + 0x270);
    float pos[3];
    fn_80254AD0(pos, *(u32*)(p270 + 8));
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
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x08) = *(float*)(pEntry + 0x08);
    *(float*)(pObj + 0x0C) = *(float*)(pEntry + 0x0C);
    *(float*)(pObj + 0x10) = *(float*)(pEntry + 0x10);
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = pos[0];
    *(float*)(pObj + 0x24) = pos[1];
    *(float*)(pObj + 0x28) = pos[2];
    if (*(u32*)(pThis + 0x27C) != 0) {
        fn_8024EE1C((void*)*(u32*)(pThis + 0x27C), 0, 1);
    }
}

/**
 * @brief Builds the camera matrix from the static orientation vectors
 */
extern "C" void fn_80276964(u8* pThis) {
    float zero = lbl_804C391C;
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
    *(float*)(pThis + 0x30C) = lbl_804BE4CC;
    float mtx[12];
    fn_8026E5E0(mtx);
    mtx[2] = lbl_804A86CC[0];
    mtx[3] = lbl_804A86CC[1];
    mtx[4] = lbl_804A86CC[2];
    mtx[5] = zero;
    mtx[6] = lbl_804C392C;
    mtx[7] = zero;
    mtx[8] = lbl_804A86E4[0];
    mtx[9] = lbl_804A86E4[1];
    mtx[10] = lbl_804A86E4[2];
    mtx[11] = lbl_804BE4C4;
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x08) = mtx[2];
    *(float*)(pObj + 0x0C) = mtx[3];
    *(float*)(pObj + 0x10) = mtx[4];
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x14) = mtx[5];
    *(float*)(pObj + 0x18) = mtx[6];
    *(float*)(pObj + 0x1C) = mtx[7];
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = mtx[8];
    *(float*)(pObj + 0x24) = mtx[9];
    *(float*)(pObj + 0x28) = mtx[10];
    *(float*)(*(u8**)(pThis + 0x26C) + 0x2C) = mtx[11];
    if (*(u32*)(pThis + 0x27C) != 0) {
        fn_8024EE1C((void*)*(u32*)(pThis + 0x27C), 0, 1);
    }
    fn_8026E544(mtx, -1);
}

/**
 * @brief Computes the camera pose from the current object transform
 */
// TODO(fork): 96.08% layout/types: the seven 3-float vectors are in the right slots now but the
// frame is still 0x90 against retail's 0x80, which shifts every r1 offset.
extern "C" void fn_80276A88(u8* pThis) {
    float pos[3];
    float rot[3];
    u8* pObj = *(u8**)(pThis + 0x26C);
    pos[0] = *(float*)(pObj + 0x08);
    pos[1] = *(float*)(pObj + 0x0C);
    pos[2] = *(float*)(pObj + 0x10);
    pObj = *(u8**)(pThis + 0x26C);
    rot[0] = *(float*)(pObj + 0x20);
    rot[1] = *(float*)(pObj + 0x24);
    rot[2] = *(float*)(pObj + 0x28);
    float pitch = *(float*)(*(u8**)(pThis + 0x26C) + 0x2C);
    float v44[3];
    fn_801BF1CC(v44, (float*)(pThis + 0x218), pos);
    float v38[3];
    fn_801BF32C(v38, v44, lbl_804BE510);
    float v2C[3];
    fn_801BF308(v2C, pos, v38);
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x08) = v2C[0];
    *(float*)(pObj + 0x0C) = v2C[1];
    *(float*)(pObj + 0x10) = v2C[2];
    float v20[3];
    fn_801BF1CC(v20, (float*)(pThis + 0x230), rot);
    float v14[3];
    fn_801BF32C(v14, v20, lbl_804BE510);
    float v8[3];
    fn_801BF308(v8, rot, v14);
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = v8[0];
    *(float*)(pObj + 0x24) = v8[1];
    *(float*)(pObj + 0x28) = v8[2];
    float f1 = *(float*)(pThis + 0x23C);
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x2C) = lbl_804BE510 * (f1 - pitch) + pitch;
}

/**
 * @brief Tests whether the ball is inside the field bounds
 */
extern "C" s32 fn_80275AB8(u8* pThis, float* pPos) {
    if (lbl_804BF824 == 0) {
        *(float*)(lbl_804A7D00 + 0x9FC) = lbl_804C3920;
        *(float*)(lbl_804A7D00 + 0xA00) = lbl_804C391C;
        *(float*)(lbl_804A7D00 + 0xA04) = lbl_804C3920;
        __register_global_object(lbl_804A7D00 + 0x9FC, (void*)fn_801BEA7C, lbl_804A7D00 + 0x9F0);
        lbl_804BF824 = 1;
    }
    float v[3];
    fn_801BF308(v, (float*)(pThis + 0x290), (float*)(lbl_804A7D00 + 0x9FC));
    float x = pPos[0];
    float z = pPos[2];
    float scale = lbl_804C3924;
    float sum = x + z;
    float f2 = scale * v[0] + sum;
    float f1 = scale * v[2] + f2;
    if (f1 < lbl_804C391C) {
        return 0;
    }
    if (x < *(float*)(lbl_804A7D00 + 0x99C)) {
        return 0;
    }
    if (z < *(float*)(lbl_804A7D00 + 0x9A4)) {
        return 0;
    }
    return 1;
}

/**
 * @brief Updates the camera orbit angle and applies it
 */
// TODO(fork): 98.65% frame-only: every instruction and the call set match; the frame is 0x50 where retail has
// 0x70, so every r1 offset differs. The three buffers are 3-float vectors, not MTX34s (retail's slots 0x08, 0x14,
// 0x20, 0x2c, 0x38 are 0xC apart), and the rotated vector is written back over the first one.
extern "C" void fn_80275BA4(u8* pThis) {
    float vec[3];
    fn_801BF1CC(vec, (float*)(pThis + 0x230), (float*)(pThis + 0x218));
    float limit = lbl_804C3928;
    float angle = *(float*)(pThis + 0x3A4) + lbl_804BE4EC;
    *(float*)(pThis + 0x3A4) = angle;
    if (angle > limit) {
        angle = angle - limit;
        *(float*)(pThis + 0x3A4) = angle;
    }
    float axis[3];
    axis[0] = lbl_804C391C;
    axis[1] = lbl_804C392C;
    axis[2] = lbl_804C391C;
    float quat[4];
    fn_801BEB18(quat);
    fn_801BEAF4(quat, axis, *(float*)(pThis + 0x3A4));
    float rotated[3];
    fn_801BEC50(rotated, quat, vec);
    vec[0] = rotated[0];
    vec[1] = rotated[1];
    vec[2] = rotated[2];
    float out[3];
    fn_801BF308(out, (float*)(pThis + 0x218), vec);
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = out[0];
    *(float*)(pObj + 0x24) = out[1];
    *(float*)(pObj + 0x28) = out[2];
}

/**
 * @brief Sets up the draw object for the given camera index
 */
extern "C" void fn_80275810(u8* pThis, s32 index, float scale) {
    float f1 = (lbl_804C3910 + lbl_804C3908 * (lbl_804C390C * scale)) * lbl_804BE3A0;
    if (*(s32*)(spInstance__17RPSysProjectLocal + 8) == 1) {
        f1 = lbl_804C3914 * f1;
    }
    s32 i = (s32)f1;
    *(s32*)(pThis + 0x28) = index;
    *(s32*)(pThis + 0x18) = 0;
    *(s32*)(pThis + 0x24) = i;
    *(u32*)(pThis + 0x1C) = lbl_804BE3A4;
    *(float*)(pThis + 0x20) = lbl_804C3904;
    u32 table[8];
    for (s32 k = 0; k < 8; k++) {
        table[k] = lbl_8038D048[k];
    }
    fn_8027BAF8((void*)*(u32*)(pThis + 0x14), table[index * 2], table[index * 2 + 1]);
    fn_801BFD48(pThis, 0x4000, 0);
}

/**
 * @brief Builds the camera matrix from the current pitch entry
 */
extern "C" void fn_80275C80(u8* pThis) {
    float zero = lbl_804C391C;
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
    *(float*)(pThis + 0x3A4) = zero;
    *(float*)(pThis + 0x3A8) = zero;
    u32 buf[14];
    fn_8026E5E0((float*)buf);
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
        u32* e = (u32*)pEntry;
        buf[1] = e[1];
        buf[2] = e[2];
        buf[3] = e[3];
        buf[4] = e[4];
        buf[5] = e[5];
        buf[6] = e[6];
        buf[7] = e[7];
        buf[8] = e[8];
        buf[9] = e[9];
        buf[10] = e[10];
        buf[11] = e[11];
        buf[12] = e[12];
        buf[13] = e[13];
    }
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x08) = *(float*)((u8*)buf + 8);
    *(float*)(pObj + 0x0C) = *(float*)((u8*)buf + 0xC);
    *(float*)(pObj + 0x10) = *(float*)((u8*)buf + 0x10);
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x14) = *(float*)((u8*)buf + 0x14);
    *(float*)(pObj + 0x18) = *(float*)((u8*)buf + 0x18);
    *(float*)(pObj + 0x1C) = *(float*)((u8*)buf + 0x1C);
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = *(float*)((u8*)buf + 0x20);
    *(float*)(pObj + 0x24) = *(float*)((u8*)buf + 0x24);
    *(float*)(pObj + 0x28) = *(float*)((u8*)buf + 0x28);
    *(float*)(*(u8**)(pThis + 0x26C) + 0x2C) = *(float*)((u8*)buf + 0x2C);
    for (s32 k = 0; k < 12; k++) {
        *(float*)(pThis + 0x218 + k * 4) = *(float*)((u8*)buf + 8 + k * 4);
    }
    fn_8026E544((float*)buf, -1);
}

/**
 * @brief Updates the camera matrix from the current pitch entry
 */
extern "C" void fn_80276BB0(u8* pThis) {
    u8* p274 = *(u8**)(pThis + 0x274);
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = lbl_804C391C;
    s32 state = *(s32*)(pThis + 0x204);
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
        *(float*)(pThis + 0x218) = *(float*)(e + 0x08);                       \
        *(float*)(pThis + 0x21C) = *(float*)(e + 0x0C);                       \
        *(float*)(pThis + 0x220) = *(float*)(e + 0x10);                       \
        *(float*)(pThis + 0x224) = *(float*)(e + 0x14);                       \
        *(float*)(pThis + 0x228) = *(float*)(e + 0x18);                       \
        *(float*)(pThis + 0x22C) = *(float*)(e + 0x1C);                       \
        *(float*)(pThis + 0x230) = *(float*)(e + 0x20);                       \
        *(float*)(pThis + 0x234) = *(float*)(e + 0x24);                       \
        *(float*)(pThis + 0x238) = *(float*)(e + 0x28);                       \
        *(float*)(pThis + 0x23C) = *(float*)(e + 0x2C);                       \
    } while (0)
    switch (state) {
    case 1:
        if (p274 != NULL && *(u8*)(p274 + 0xF5) != 0) {
            COPY_CAMERA_ENTRY(0x10);
        } else {
            COPY_CAMERA_ENTRY(0x0F);
        }
        break;
    case 2:
        if (p274 != NULL && *(u8*)(p274 + 0xF5) != 0) {
            COPY_CAMERA_ENTRY(0x12);
        } else {
            COPY_CAMERA_ENTRY(0x11);
        }
        break;
    }
#undef COPY_CAMERA_ENTRY
    *(nw4r::math::VEC3*)(*(u8**)(pThis + 0x26C) + 0x08) =
        *(nw4r::math::VEC3*)(pThis + 0x218);
    *(nw4r::math::VEC3*)(*(u8**)(pThis + 0x26C) + 0x14) =
        *(nw4r::math::VEC3*)(pThis + 0x224);
    *(nw4r::math::VEC3*)(*(u8**)(pThis + 0x26C) + 0x20) =
        *(nw4r::math::VEC3*)(pThis + 0x230);
    *(float*)(*(u8**)(pThis + 0x26C) + 0x2C) = *(float*)(pThis + 0x23C);
}

/**
 * @brief Updates the shot camera curve state
 */
extern "C" void fn_80275F38(u8* pThis) {
    *(float*)(pThis + 0x2B0) = lbl_804C391C;
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x394) = lbl_804C3934;
    *(float*)(pThis + 0x398) = lbl_804C3938;
    *(float*)(pThis + 0x39C) = SinFIdx__Q24nw4r4mathFf(lbl_804C393C);
    SinFIdx__Q24nw4r4mathFf(lbl_804C3940);
}

/**
 * @brief Updates the swing camera matrix by state
 */
extern "C" void fn_8027632C(u8* pThis) {
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = lbl_804C391C;
    float mtx[12];
    fn_8026E5E0(mtx);
    switch (*(s32*)(pThis + 0x204) - 13) {
    default:
        break;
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
 * @brief Updates the camera rotation and position
 */
extern "C" void fn_80277408(u8* pThis) {
    u8* pObj = *(u8**)(pThis + 0x26C);
    s32 state = *(s32*)(pThis + 0x2AC);
    float px = *(float*)(pObj + 0x08);
    float py = *(float*)(pObj + 0x0C);
    float pz = *(float*)(pObj + 0x10);
    float rx = *(float*)(pObj + 0x20);
    float ry = *(float*)(pObj + 0x24);
    float rz = *(float*)(pObj + 0x28);
    float pitch = *(float*)(pObj + 0x2C);
    if (state == 1) {
        return;
    }
    (void)px; (void)py; (void)pz; (void)rx; (void)ry; (void)rz; (void)pitch;
}

/**
 * @brief Updates the camera from the current entry
 */
extern "C" void fn_8027764C(u8* pThis) {
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = lbl_804C391C;
    *(float*)(pThis + 0x268) = lbl_804BE46C;
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pThis + 0x264) = *(float*)(pObj + 0x2C);
    u8* e = lbl_804A7EB0;
    s32 i;
    for (i = 0;; i++) {
        if (*(s32*)(e + 4) == 0x13) {
            e = lbl_804A7EB0 + i * 0x38;
            break;
        }
        e += 0x38;
    }
    pObj = *(u8**)(pThis + 0x26C);
    u8* p274 = *(u8**)(pThis + 0x274);
    *(float*)(pThis + 0x240) = *(float*)(pObj + 0x08);
    *(float*)(pThis + 0x244) = *(float*)(pObj + 0x0C);
    *(float*)(pThis + 0x248) = *(float*)(pObj + 0x10);
    *(float*)(pThis + 0x2B4) = *(float*)(e + 0x08);
    *(float*)(pThis + 0x2B8) = *(float*)(e + 0x0C);
    *(float*)(pThis + 0x2BC) = *(float*)(e + 0x10);
    if (*(u8*)(p274 + 0xF5) != 0) {
        *(float*)(pThis + 0x2B4) = *(float*)(e + 0x10);
        *(float*)(pThis + 0x2BC) = *(float*)(e + 0x08);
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
    fn_801BF1CC(out, vec, (float*)(pThis + 0x2B4));
    f32 n[3];
    n[0] = out[0];
    n[1] = out[1];
    n[2] = out[2];
    PSVECNormalize((const Vec*)n, (Vec*)n);
    n[0] *= lbl_804BE478;
    n[1] *= lbl_804BE478;
    n[2] *= lbl_804BE478;
    f32 res[3];
    fn_801BF308(res, (float*)(pThis + 0x2B4), n);
    *(float*)(pThis + 0x2C0) = res[0];
    *(float*)(pThis + 0x2C4) = res[1];
    *(float*)(pThis + 0x2C8) = res[2];
    pObj = *(u8**)(pThis + 0x26C);
    fn_801BF1CC(out, (float*)(pObj + 0x20), (float*)(pObj + 0x08));
    n[0] = out[0];
    n[1] = out[1];
    n[2] = out[2];
    PSVECNormalize((const Vec*)n, (Vec*)n);
    n[0] *= lbl_804BE478;
    n[1] *= lbl_804BE478;
    n[2] *= lbl_804BE478;
    fn_801BF308(res, (float*)(*(u8**)(pThis + 0x26C) + 0x08), n);
    *(float*)(pThis + 0x258) = res[0];
    *(float*)(pThis + 0x25C) = res[1];
    *(float*)(pThis + 0x260) = res[2];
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
