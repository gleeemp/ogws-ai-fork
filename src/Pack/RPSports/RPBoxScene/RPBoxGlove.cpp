#include <types.h>

#include <nw4r/math.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPGraphics/RPGrpView.h>

#include <Pack/RPUtility/RPUtlRandom.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

// Extern Functions
extern "C" void fn_802E2928(u32 arg0, u32 arg1);

// Extern Data
extern u32 lbl_804BF620;
extern f32 lbl_804C50D0;

//! Virtual interface of the sound handles below
struct UnkSoundHandle {
    virtual void vFn08();
    virtual void vFn0C();
    virtual void vFn10();
    virtual void vFn14();
    virtual void vFn18();
};

//! Overlay for the sound manager's members past the base class
struct RSndAudioMgrEx {
    u8 pad_00[0x924]; // at 0x0
    void* mp924;     // at 0x924
    u8 pad_928[0x4];  // at 0x928
    void* mp92C;     // at 0x92C
};


/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802E58E0(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802E79E0(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802E7B48(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802E87B4(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802E9650(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802EB658(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802EB698(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802EC894(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E58DC() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E5AA8() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E79DC() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E7B88() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E7B8C() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E7B90() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E8098() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802EBEC8() {}

/**
 * @brief Tests whether the value at 0x3148 is zero
 */
extern "C" bool fn_802E5AAC(void* pObj) {
    return *(u32*)((u8*)pObj + 0x3148) == 0;
}

/**
 * @brief Returns the global at lbl_804BF620
 */
extern "C" u32 fn_802E996C() {
    return lbl_804BF620;
}

/**
 * @brief Stores a value at offset 0x8
 */
extern "C" void fn_802EBEC0(void* pObj, s32 value) {
    *(s32*)((u8*)pObj + 0x8) = value;
}

/**
 * @brief Initialises the object's fields
 */
extern "C" void fn_802E9474(void* pObj, u16 arg1, u32 arg2) {
    u8* p = (u8*)pObj;
    f32 value = lbl_804C50D0;

    *(u32*)(p + 0x17C) = arg2;
    *(f32*)(p + 0x20C) = value;
    *(u16*)(p + 0x210) = arg1;
    *(f32*)(p + 0x208) = value;
    *(u32*)(p + 0x178) = 1;
}

/**
 * @brief Changes the sound scene
 */
extern "C" void fn_802EC8D4() {
    RPSndAudioMgr::instance()->changeScene();
}

/**
 * @brief Calls fn_802E2928 on the object at 0x6C
 */
extern "C" void fn_802EC8DC(void* pObj) {
    fn_802E2928(*(u32*)((u8*)pObj + 0x6C), 0x8C);
}

/**
 * @brief Updates the sound handle at 0x92C
 */
extern "C" void fn_802EC8E8() {
    void* pSound = ((RSndAudioMgrEx*)RPSndAudioMgr::instance())->mp92C;

    if (pSound == NULL) {
        return;
    }
    if (pSound == NULL) {
        return;
    }

    ((UnkSoundHandle*)pSound)->vFn18();
}

/**
 * @brief Updates the sound handle at 0x924
 */
extern "C" void fn_802EC910() {
    void* pSound = ((RSndAudioMgrEx*)RPSndAudioMgr::instance())->mp924;

    if (pSound == NULL) {
        return;
    }
    if (pSound == NULL) {
        return;
    }

    ((UnkSoundHandle*)pSound)->vFn18();
}

//! Seven-word block copied by fn_802E92F0/fn_802E9388
struct UnkBlock1C {
    u32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    u32 unk0C; // at 0xC
    u32 unk10; // at 0x10
    u32 unk14; // at 0x14
    f32 unk18; // at 0x18
};

/**
 * @brief Copies a block into the object and marks it initialised
 */
extern "C" void fn_802E92F0(void* pObj, const UnkBlock1C* pSrc) {
    u8* p = (u8*)pObj;

    *(UnkBlock1C*)(p + 0x1EC) = *pSrc;
    *(u32*)(p + 0x1C4) = 1;
}

/**
 * @brief Copies a block into the object and marks it initialised
 */
extern "C" void fn_802E9388(void* pObj, const UnkBlock1C* pSrc) {
    u8* p = (u8*)pObj;

    *(UnkBlock1C*)(p + 0x1A8) = *pSrc;
    *(u32*)(p + 0x180) = 1;
}

// Extern Functions
extern "C" void* __ct__11RPGrpCameraFv(void* pObj);
extern "C" void fn_802EBC20(void* pObj, s32 index);
extern "C" f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);

// Extern Data
extern u8 lbl_803C9360[];
extern void* lbl_804BF958;
extern f32 lbl_804C50C0;
extern f32 lbl_804C50C4;
extern f32 lbl_804C50C8;
extern f32 lbl_804C50EC;

//! Nine-word block copied by fn_802E9334
struct UnkBlock24 {
    u32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    u32 unk0C; // at 0xC
    u32 unk10; // at 0x10
    u32 unk14; // at 0x14
    u32 unk18; // at 0x18
    u32 unk1C; // at 0x1C
    u32 unk20; // at 0x20
};

/**
 * @brief Constructor
 */
extern "C" void fn_802E9604(void* pObj) {
    u8* p = (u8*)pObj;

    __ct__11RPGrpCameraFv(pObj);
    *(void**)(p + 0x174) = lbl_803C9360;
    *(u32*)(p + 0x214) = 0;
    *(f32*)(p + 0x21C) = lbl_804C50EC;
}

/**
 * @brief Resets both sub-objects
 */
extern "C" void fn_802EBECC(void* pObj) {
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_802EBC20(pObj, i);
    }
}

/**
 * @brief Returns an angle derived from the indexed object
 */
extern "C" f32 fn_802E8C80(void* pUnused, u32 index) {
    (void)pUnused;
    u8* p = *(u8**)&lbl_804BF958;

    u8* pEntry = *(u8**)(p + 0x9C) + ((u8)index) * 4;
    u8* pObj = *(u8**)(pEntry + 0x414);
    f32 x = *(f32*)(pObj + 0x144);
    f32 y = *(f32*)(pObj + 0x124);
    f32 angle = Atan2FIdx__Q24nw4r4mathFff(y, x);

    return lbl_804C50C0 * angle / lbl_804C50C4 * lbl_804C50C8;
}

/**
 * @brief Copies a block into the object and clears its flag
 */
extern "C" void fn_802E9334(void* pObj, const UnkBlock24* pSrc) {
    u8* p = (u8*)pObj;

    *(UnkBlock24*)(p + 0x1C8) = *pSrc;
    *(u32*)(p + 0x1C4) = 0;
}

/**
 * @brief Copies a block into the object and clears its flag
 */
extern "C" void fn_802E93CC(void* pObj, const UnkBlock24* pSrc) {
    u8* p = (u8*)pObj;

    *(UnkBlock24*)(p + 0x184) = *pSrc;
    *(u32*)(p + 0x180) = 0;
}

/**
 * @brief Copies nine floats into the object and clears its flag
 */
extern "C" void fn_802E9420(void* pObj) {
    u8* p = (u8*)pObj;

    *(f32*)(p + 0x184) = *(f32*)(p + 0xCC);
    *(f32*)(p + 0x188) = *(f32*)(p + 0xD0);
    *(f32*)(p + 0x18C) = *(f32*)(p + 0xD4);
    *(f32*)(p + 0x190) = *(f32*)(p + 0xC0);
    *(f32*)(p + 0x194) = *(f32*)(p + 0xC4);
    *(f32*)(p + 0x198) = *(f32*)(p + 0xC8);
    *(f32*)(p + 0x19C) = *(f32*)(p + 0xF4);
    *(f32*)(p + 0x1A0) = *(f32*)(p + 0xF8);
    *(f32*)(p + 0x1A4) = *(f32*)(p + 0xFC);
    *(u32*)(p + 0x180) = 0;
}

// Extern Functions
extern "C" void Identity__11RPGrpCameraFv(void* pObj);
extern "C" void fn_802E7CCC(void* pObj);
extern "C" f32 fn_80302A2C(void* pObj);
extern "C" void fn_802E2A84(u32 arg0, void* pMtx, void* pSrc, u32 arg3);
extern "C" void MTX34Normalize__12RPUtlDohMathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34Q212RPUtlDohMath9AxisOrder(
    void* pMtx, const void* pSrc, int order);

// Extern Data
extern u8 lbl_804A97A8[];
extern f32 lbl_804C507C;
extern f32 lbl_804C50E8;
extern s32 sTVMode__Q23EGG6Screen;
extern s32 lbl_804BF970;
extern u8 lbl_80390128[];
extern f32 lbl_804C4FD8;
extern f32 AXIS_ZP__12RPUtlDohMath[3];

//! Sub-object with the pose interface (mwcc puts its vtable pointer after the data)
struct UnkGloveSub {
    u8 pad_00[0x44]; // at 0x0

    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(u16 arg);
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void* v40(u16 arg);
    virtual void* v44(u16 arg);
};

//! Three-by-four matrix
struct UnkMtx34 {
    f32 m[3][4]; // at 0x0
};

//! Three-component vector
struct UnkVec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

// Extern Functions
extern "C" s32 fn_802D9830(void* pObj);
extern "C" s32 fn_802D9818(void* pObj);
extern "C" s32 fn_802D97B8(void* pObj);
extern "C" s32 fn_802D97CC(void* pObj, s32 index);
extern "C" void fn_802E9774(void* pObj, u8* pOut);
extern "C" u8* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pObj,
                                                          u8 index);

// Extern Data
extern void* spCurrent__17RPGrpModelManager;

// TODO(fork): 92.53% scheduling: retail reloads the entry pointer before the flag22 branch and re-tests
// `i > 1` once more before fn_802D97CC; this body commons the reload, so 81 instructions against retail's 83.
/**
 * @brief Refreshes the visibility of the four glove entries
 */
extern "C" void fn_802E43EC(void* pObj) {
    bool flag22;
    bool flag23;
    bool flag24;
    s32 a;
    s32 b;
    s32 c;
    u8 tmp;
    u8* p = (u8*)pObj;
    s32 i;
    u8* pEntry;

    a = fn_802D9830(*(void**)(p + 4));
    b = fn_802D9818(*(void**)(p + 4));
    c = fn_802D97B8(*(void**)(p + 4));

    fn_802E9774(*(void**)((u8*)*(void**)(p + 4) + 0xC0), &tmp);

    *(u8*)(*(u8**)(*(u8**)(GetDrawPathManager__17RPGrpModelManagerCFUc(
        spCurrent__17RPGrpModelManager, 0) +
                        0x20) +
                0xC) +
           0x7D) = tmp;

    pEntry = p;
    for (i = 0; i <= 3; i++) {
        flag23 = false;
        flag22 = true;

        if (a != 0) {
            if (c == 0 && (u32)i <= 1 && *(s32*)((u8*)lbl_804BF958 + 0xFC) != 0) {
                flag22 = false;
            }

            flag24 = true;
            if (i > 1) {
                bool flag28 = false;
                if (fn_802D97CC(*(void**)(p + 4), i - 2) != 0) {
                    flag28 = true;
                }
                if (!flag28) {
                    flag24 = false;
                }
            }

            if (b != 0 && tmp < 0xFF && flag24) {
                flag23 = true;
            }
        }

        u8* pE = *(u8**)(pEntry + 8);

        pE[2] = flag23;
        if (flag22) {
            *(u16*)(pE + 8) |= 1;
        } else {
            *(u16*)(pE + 8) &= ~1;
        }

        pEntry += 4;
    }
}

/**
 * @brief Rebuilds the tracked matrix of one glove from its two pose vectors
 */
extern "C" void fn_802E4018(void* pObj, f32* pMtx) __attribute__((never_inline));
extern "C" void fn_802E4018(void* pObj, f32* pMtx) {
    u8* p = (u8*)pObj;
    void* pRet;
    f32* pM;
    nw4r::math::VEC3 axis0;
    nw4r::math::VEC3 axis2;

    pRet = ((UnkGloveSub*)*(void**)(p + 0xC))->v40(*(u16*)(lbl_804A97A8 + 4));
    PSMTXCopy((const f32 (*)[4])pRet, (f32 (*)[4])pMtx);

    pRet = ((UnkGloveSub*)*(void**)(p + 0xC))->v40(*(u16*)lbl_804A97A8);
    pM = (f32*)pRet;

    axis0.x = pM[0];
    axis0.y = pM[4];
    axis0.z = pM[8];
    axis2.x = pM[2];
    axis2.y = pM[6];
    axis2.z = pM[10];

    nw4r::math::VEC3Scale(&axis2, &axis2, lbl_804C4FD8);

    pMtx[1] = axis2.x;
    pMtx[5] = axis2.y;
    pMtx[9] = axis2.z;
    pMtx[2] = axis0.x;
    pMtx[6] = axis0.y;
    pMtx[10] = axis0.z;

    MTX34Normalize__12RPUtlDohMathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34Q212RPUtlDohMath9AxisOrder(
        pMtx, pMtx, 0);
}

/**
 * @brief Positions the tracked matrix of one hand
 */
extern "C" void fn_802E4140(void* pObj, s32 index, f32* pMtx) __attribute__((never_inline));
extern "C" void fn_802E4140(void* pObj, s32 index, f32* pMtx) {
    u8* p = (u8*)pObj;
    u8* pEntry;
    u8* pSub;
    void* pRet;
    u16 id;
    s32 arg;
    UnkVec3 pos;

    if (*(s32*)(p + 0x44) == 0) {
        pEntry = p + (index + 2) * 4;
        if (index != 0) {
            arg = 7;
        } else {
            arg = 6;
        }
        fn_802E2A84(arg, pMtx,
                    *(u8**)(*(u8**)(*(u8**)(pEntry + 8) + 0x40) + 8) + 0xC, 1);

        pSub = *(u8**)(pEntry + 8);
        id = *(u16*)(lbl_804A97A8 + (index != 0 ? 0x13 : 0x11) * 2);
        pRet = ((UnkGloveSub*)pSub)->v40(id);

        pos.x = *(f32*)((u8*)pRet + 0xC);
        pos.y = *(f32*)((u8*)pRet + 0x1C);
        pos.z = *(f32*)((u8*)pRet + 0x2C);
        pMtx[3] = pos.x;
        pMtx[7] = pos.y;
        pMtx[11] = pos.z;
    } else if (*(s32*)(p + 0x44) == 1) {
        pSub = *(u8**)(p + (index + 2) * 4 + 8);
        id = *(u16*)(lbl_804A97A8 + (index != 0 ? 0x17 : 0x15) * 2);
        pRet = ((UnkGloveSub*)pSub)->v40(id);

        PSMTXCopy((const f32 (*)[4])pRet, (f32 (*)[4])pMtx);
    }
}

// Extern Functions
extern "C" void fn_802E37D8(void* pObj);
extern "C" f32 fn_802D0C78(void* pObj);

// Extern Data
extern f32 lbl_804C4FEC;
extern f32 lbl_804C4FE8;

/**
 * @brief Re-poses one tracked hand for the current mode
 */
extern "C" void fn_802E3AE0(void* pObj, void* pArg1) {
    u8* p = (u8*)pObj;
    u8* p0;
    u8* pRet;
    u8* pBase;
    u8* pData;
    f32* pM;
    bool first;
    u16 idx;
    f32 angle;
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3 scale;
    nw4r::math::MTX34 rot;

    if (lbl_804BF970 == 0) {
        return;
    }

    if (pArg1 == *(void**)(p + 0xC)) {
        fn_802E37D8(pObj);
        return;
    }

    p0 = *(u8**)(p + 0x10);
    if (pArg1 != p0 && pArg1 != *(u8**)(p + 0x14)) {
        return;
    }

    first = pArg1 == p0;

    switch (*(s32*)(p + 0x44)) {
    case 0:
        idx = first ? 0x13 : 0x11;
        pRet = (u8*)((UnkGloveSub*)pArg1)->v44(*(u16*)(lbl_804A97A8 + idx * 2));

        vec.x = *(f32*)(pRet + 4);
        vec.y = *(f32*)(pRet + 0x14);
        vec.z = *(f32*)(pRet + 0x24);

        idx = first ? 0x14 : 0x12;
        pM = (f32*)((UnkGloveSub*)pArg1)->v44(*(u16*)(lbl_804A97A8 + idx * 2));

        pBase = *(u8**)(p + 4) + (first ? 0 : 4);
        pData = *(u8**)(pBase + 0xE8);
        scale = *(nw4r::math::VEC3*)(pData + 0x498);
        nw4r::math::VEC3Scale(&scale, &scale, lbl_804C4FD8);

        pM[0] = scale.x;
        pM[4] = scale.y;
        pM[8] = scale.z;
        pM[1] = vec.x;
        pM[5] = vec.y;
        pM[9] = vec.z;

        MTX34Normalize__12RPUtlDohMathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34Q212RPUtlDohMath9AxisOrder(
            pM, pM, 0);
        break;
    case 1:
        pBase = *(u8**)(p + 4) + (first ? 0 : 4);
        pData = *(u8**)(pBase + 0xE8);
        angle = lbl_804C4FEC * fn_802D0C78(pData);
        angle *= lbl_804C4FE8;
        PSMTXRotRad((f32 (*)[4])&rot, 0x7A, angle);

        idx = first ? 0x18 : 0x16;
        pRet = (u8*)((UnkGloveSub*)pArg1)->v44(*(u16*)(lbl_804A97A8 + idx * 2));
        PSMTXConcat((const f32 (*)[4])pRet, (const f32 (*)[4])&rot,
                    (f32 (*)[4])pRet);
        break;
    }
}

/**
 * @brief Copies a pose matrix or re-poses a sub-object for one entry of the current mode
 */
extern "C" void fn_802E3CF8(void* pObj, void* pArg1, u32 arg2, f32* pMtx) {
    u8* p = (u8*)pObj;
    u8* q = (u8*)pArg1;

    if (pArg1 != *(void**)(p + 0xC)) {
        return;
    }

    switch (lbl_804BF970) {
    case 0:
        if (arg2 == *(u16*)lbl_804A97A8) {
            if (*(u16*)(p + 0x38) & 1) {
                PSMTXCopy((const f32 (*)[4])(*(u8**)(*(u8**)(p + 4) + 0xC4) + 0x34),
                          (f32 (*)[4])pMtx);
            }
            ((UnkGloveSub*)q)->v24(*(u16*)(lbl_804A97A8 + 2));
        }
        break;
    case 1:
        if (arg2 == *(u16*)lbl_804A97A8) {
            if (*(u16*)(p + 0x38) & 2) {
                fn_802E2A84(0, pMtx, *(u8**)(*(u8**)(p + 4) + 0xC4) + 0x34, 0);
            }
            ((UnkGloveSub*)q)->v24(*(u16*)(lbl_804A97A8 + 0x12));
        } else if (arg2 == *(u16*)(lbl_804A97A8 + 0x12)) {
            fn_802E2A84(*(u32*)(lbl_80390128 + 4), pMtx,
                        *(u8**)(*(u8**)(p + 4) + 0xE0) + 0x108, 0);
        }
        break;
    }
}

/**
 * @brief Updates the glove (?) pose for one entry of the current mode
 */
extern "C" void fn_802E3E2C(void* pObj, void* pArg1, u32 arg2, f32* pMtx) {
    u8* p = (u8*)pObj;

    if (pArg1 != *(void**)(p + 0xC)) {
        return;
    }

    switch (lbl_804BF970) {
    case 0:
        if (arg2 == *(u16*)lbl_804A97A8) {
            if (*(u16*)(p + 0x38) & 2) {
                PSMTXConcat((const f32 (*)[4])(*(u8**)(*(u8**)(p + 4) + 0xC4) + 0x94),
                            (f32 (*)[4])pMtx, (f32 (*)[4])pMtx);
            }
            PSMTXCopy((const f32 (*)[4])pMtx, (f32 (*)[4])(p + 0x50));
            *(f32*)(p + 0x6C) -= fn_80302A2C(*(u8**)(*(u8**)(p + 4) + 0xC4));
        } else if (arg2 == *(u16*)(lbl_804A97A8 + 2)) {
            if (*(u16*)(p + 0x38) & 1) {
                UnkMtx34 m = *(UnkMtx34*)(*(u8**)(*(u8**)(p + 4) + 0xE4) + 0x148);

                m.m[0][2] = AXIS_ZP__12RPUtlDohMath[0];
                m.m[1][2] = AXIS_ZP__12RPUtlDohMath[1];
                m.m[2][2] = AXIS_ZP__12RPUtlDohMath[2];

                MTX34Normalize__12RPUtlDohMathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34Q212RPUtlDohMath9AxisOrder(
                    &m, &m, 2);
                fn_802E2A84(*(u32*)(lbl_80390128 + 4), &m, &m, 0);
                PSMTXConcat((const f32 (*)[4])&m, (f32 (*)[4])pMtx,
                            (f32 (*)[4])pMtx);
                *(UnkMtx34*)pMtx = m;
            }
        }
        break;
    }
}

/**
 * @brief Copies the matrix of the indexed sub-object
 */
extern "C" void fn_802E4270(void* pObj, void* pMtx) __attribute__((never_inline));
extern "C" void fn_802E4270(void* pObj, void* pMtx) {
    u8* p = *(u8**)((u8*)pObj + 0xC);
    u16 index = *(u16*)(lbl_804A97A8 + 0x12) + 1;

    PSMTXCopy(
        (const f32 (*)[4])((void* (*)(void*, u16))(
            *(void***)(p + 0x44))[0x10])(p, index),
        (f32 (*)[4])pMtx);
}

//! Sub-object updated by fn_802E5ABC
struct Unk802E5ABCSub {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
};

/**
 * @brief Updates two sub-objects unless the state is 2
 */
extern "C" void fn_802E5ABC(void* pObj) {
    u8* p;
    s32 i;

    if (*(s32*)(*(u8**)pObj + 0x14) == 2) {
        return;
    }

    p = (u8*)pObj;
    for (i = 0; i < 2; i++) {
        (*(Unk802E5ABCSub**)(p + 0x3120))->v09();
        p += 4;
    }
}

/**
 * @brief Advances and clamps three values
 */
extern "C" void fn_802E809C(void* pObj) {
    u8* p = (u8*)pObj;

    f32 max = lbl_804C507C;

    *(f32*)(p + 0x1B4) += *(f32*)(p + 0xA4);
    if (*(f32*)(p + 0x1B4) >= max) {
        *(f32*)(p + 0x1B4) = max;
    }

    *(f32*)(p + 0x1B8) += *(f32*)(p + 0xA8);
    if (*(f32*)(p + 0x1B8) >= max) {
        *(f32*)(p + 0x1B8) = max;
    }

    *(f32*)(p + 0x1BC) += *(f32*)(p + 0xAC);
    if (*(f32*)(p + 0x1BC) >= max) {
        *(f32*)(p + 0x1BC) = max;
    }

    fn_802E7CCC(pObj);
}

/**
 * @brief Resets the object
 */
extern "C" void fn_802E958C(void* pObj) {
    u8* p = (u8*)pObj;
    f32 value;

    Identity__11RPGrpCameraFv(pObj);
    value = lbl_804C50D0;

    *(u32*)(p + 0x1C4) = 2;
    *(u32*)(p + 0x180) = 2;
    *(u32*)(p + 0x17C) = 0;
    *(f32*)(p + 0x20C) = value;
    *(u16*)(p + 0x210) = 0;
    *(f32*)(p + 0x208) = value;
    *(u32*)(p + 0x178) = 1;
    *(u8*)(p + 0x218) = 0;

    value = (sTVMode__Q23EGG6Screen == 0) ? lbl_804C50E8 : lbl_804C50EC;
    *(f32*)(p + 0x21C) = value;
}

//! Seven-word block used by fn_802E7F98/fn_802E8018
struct UnkBlock1C_2 {
    u32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    f32 unk0C; // at 0xC
    f32 unk10; // at 0x10
    u32 unk14; // at 0x14
    u32 unk18; // at 0x18
};

// Extern Data
extern f32 lbl_804C5078;

/**
 * @brief Refreshes the object's transform when the game is paused
 */
extern "C" void fn_802E7F98(void* pObj) {
    u8* p = (u8*)pObj;

    if ((s32)*(f32*)(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC) + 0x8) != 0) {
        return;
    }

    u32 flags = *(u32*)(p + 0x1C4);
    f32 zero = lbl_804C5078;

    *(u32*)(p + 0x188) = *(u32*)(p + 0xE8);
    *(u32*)(p + 0x18C) = *(u32*)(p + 0xEC);
    *(u32*)(p + 0x190) = *(u32*)(p + 0xF0);
    *(f32*)(p + 0x194) = *(f32*)(p + 0xF4);
    *(f32*)(p + 0x198) = *(f32*)(p + 0xF8);
    *(u32*)(p + 0x19C) = *(u32*)(p + 0xFC);
    *(u32*)(p + 0x1A0) = *(u32*)(p + 0x100);
    *(f32*)(p + 0x1B4) = zero;
    *(f32*)(p + 0x1B8) = zero;
    *(f32*)(p + 0x1BC) = zero;
    *(u32*)(p + 0x1C4) = flags | 8;
}

/**
 * @brief Refreshes the object's transform when the game is paused
 */
extern "C" void fn_802E8018(void* pObj) {
    u8* p = (u8*)pObj;

    if ((s32)*(f32*)(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC) + 0x8) != 0) {
        return;
    }

    u32 flags = *(u32*)(p + 0x1C4);
    f32 zero = lbl_804C5078;

    *(UnkBlock1C_2*)(p + 0x188) = *(UnkBlock1C_2*)(p + 0xCC);
    *(f32*)(p + 0x1B4) = zero;
    *(f32*)(p + 0x1B8) = zero;
    *(f32*)(p + 0x1BC) = zero;
    *(u32*)(p + 0x1C4) = flags | 8;
}

/**
 * @brief Refreshes the object's transform when the game is paused
 */
extern "C" void fn_802E82A4(void* pObj) {
    u8* p = (u8*)pObj;

    if ((s32)*(f32*)(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC) + 0x8) != 0) {
        return;
    }

    u32 flags = *(u32*)(p + 0x1C4);
    f32 zero = lbl_804C5078;

    *(UnkBlock1C_2*)(p + 0x188) = *(UnkBlock1C_2*)(p + 0xCC);
    *(f32*)(p + 0x1B4) = zero;
    *(f32*)(p + 0x1B8) = zero;
    *(f32*)(p + 0x1BC) = zero;
    *(u32*)(p + 0x1C4) = flags | 8;
}

// Extern Functions
extern "C" f32 fn_802D97B0(void* pObj);
extern "C" void
DrawQuad__Q23EGG13ShadowTextureCFRCQ34nw4r4math5MTX34RC8_GXColor(void* pThis,
                                                               const void* pMtx,
                                                               const void* pColor);

// Extern Data
extern f32 lbl_804C4FF4;
extern f32 lbl_804C4FF8;
extern f32 lbl_804C4FFC;

/**
 * @brief Draws the object's shadow
 */
extern "C" void fn_802E436C(void* pObj) {
    u8* p = (u8*)pObj;
    Mtx mtx;
    u8* p2 = *(u8**)(*(u8**)(p + 0x4) + 0xC4);
    f32 scale = lbl_804C4FF4;
    f32 y;

    PSMTXScale(mtx, scale, lbl_804C4FF8, scale);
    y = fn_802D97B0(*(u8**)(p + 0x4)) + lbl_804C4FFC;
    PSMTXTransApply(mtx, mtx, *(f32*)(p2 + 0x40), y, *(f32*)(p2 + 0x60));
    DrawQuad__Q23EGG13ShadowTextureCFRCQ34nw4r4math5MTX34RC8_GXColor(
        *(void**)(p + 0x20), mtx, p + 0x4C);
}

//! Three-component vector
struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

// Extern Functions
extern "C" void
GetWorldToScreen__11RPGrpCameraCFPQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3PC11RPGrpScreen(
    void* pThis, Vec3* pDst, const Vec3* pSrc, void* pScreen);
extern "C" void
GetScreenToWorld__11RPGrpCameraCFPQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3PC11RPGrpScreen(
    void* pThis, Vec3* pDst, const Vec3* pSrc, void* pScreen);

/**
 * @brief Converts a world position to screen space, offsets it and converts it back
 */
extern "C" void fn_802E8C00(void* pObj, Vec3* pDst, const Vec3* pSrc,
                            const Vec3* pOffset) {
    Vec3 v;
    void* pScreen = *(void**)((u8*)pObj + 0x214);

    GetWorldToScreen__11RPGrpCameraCFPQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3PC11RPGrpScreen(
        pObj, &v, pSrc, pScreen);
    v.x += pOffset->x;
    v.y += pOffset->y;
    GetScreenToWorld__11RPGrpCameraCFPQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3PC11RPGrpScreen(
        pObj, pDst, &v, *(void**)((u8*)pObj + 0x214));
}

// Extern Functions
extern "C" void fn_803128EC(void* pObj, bool flag);

//! Layout of the object that fn_802E5B24 updates
struct Unk802E5B24 {
    u8* mp00;        // at 0x0
    u8 pad_04[0x311C];
    void* mpObj[2];  // at 0x3120
    u8 mFlag[2];     // at 0x3128
    u8 pad_312A[0x16];
    u8 m3140;        // at 0x3140
};

/**
 * @brief Updates two sub-objects with the player state
 */
extern "C" void fn_802E5B24(Unk802E5B24* pObj, u8 player) {
    s32 i;

    if (*(s32*)(pObj->mp00 + 0x14) == 2) {
        return;
    }
    if (pObj->m3140 == 0) {
        return;
    }

    for (i = 0; i < 2; i++) {
        fn_803128EC(pObj->mpObj[i], pObj->mFlag[i] == player);
    }
}

/**
 * @brief Refreshes the object's transform when the game is paused
 */
extern "C" void fn_802E7F04(void* pObj, s8 index) {
    u8* p = (u8*)pObj;

    if ((s32)*(f32*)(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC) + 0x8) != 0) {
        return;
    }

    f32 zero = lbl_804C5078;

    *(f32*)(p + 0x1B4) = zero;
    *(f32*)(p + 0x1B8) = zero;
    *(f32*)(p + 0x1BC) = zero;
    *(u32*)(p + 0x1C4) |= 8;

    if (index != -1) {
        *(u8*)(p + index * 0x48 + 0x44) = 1;
        *(u8*)(p + (1 - index) * 0x48 + 0x44) = 0;
    } else {
        *(u8*)(p + 0x8C) = 0;
        *(u8*)(p + 0x44) = 0;
    }

    *(u32*)(p + 0x1C4) |= 8;
}

// Extern Functions
extern "C" void
ChangeExpression__19RPSysKokeshiManagerFP10RPGrpModel13RFLExpression(
    void* pModel, u8 expression);

/**
 * @brief Sets the expression value on the active models
 */
extern "C" void fn_802E45E0(void* pObj, f32 value) {
    u8* p = (u8*)pObj;
    u8* q;
    u8* r;

    q = *(u8**)(p + 0xC);
    r = *(u8**)(q + 0x38);
    *(u16*)r |= 2;
    *(f32*)(r + 0x4) = value;

    switch (*(s32*)(p + 0x44)) {
    case 0:
    case 1:
        q = *(u8**)(p + 0x10);
        r = *(u8**)(q + 0x38);
        *(u16*)r |= 2;
        *(f32*)(r + 0x4) = value;

        q = *(u8**)(p + 0x14);
        r = *(u8**)(q + 0x38);
        *(u16*)r |= 2;
        *(f32*)(r + 0x4) = value;
        break;
    case 2:
        break;
    }

    ChangeExpression__19RPSysKokeshiManagerFP10RPGrpModel13RFLExpression(
        *(void**)(p + 0x8), *(u8*)(*(u32*)(p + 0x2C) + (s32)value));
}

// Extern Functions
extern "C" u8
GetExpression__19RPSysKokeshiManagerFP10RPGrpModel(void* pModel);

/**
 * @brief Sets the expression index on the active models
 */
extern "C" void fn_802E4538(void* pObj, u16 value) {
    u8* p = (u8*)pObj;
    u8* q;
    u8* r;

    q = *(u8**)(p + 0xC);
    r = *(u8**)(q + 0x38);
    *(u16*)r |= 1;
    *(u16*)(r + 0x40) = value;

    switch (*(s32*)(p + 0x44)) {
    case 0:
    case 1:
        q = *(u8**)(p + 0x10);
        r = *(u8**)(q + 0x38);
        *(u16*)r |= 1;
        *(u16*)(r + 0x40) = value;

        q = *(u8**)(p + 0x14);
        r = *(u8**)(q + 0x38);
        *(u16*)r |= 1;
        *(u16*)(r + 0x40) = value;
        break;
    case 2:
        break;
    }

    *(u8*)(*(u32*)(p + 0x2C) + value) =
        GetExpression__19RPSysKokeshiManagerFP10RPGrpModel(*(void**)(p + 0x8));
}

/**
 * @brief Resets the object and its two sub-objects
 */
extern "C" void fn_802E8698(void* pObj) {
    u8* p = (u8*)pObj;
    u8* q = p;
    s32 i;

    *(u32*)(p + 0x1C8) = 0;
    *(u32*)(p + 0x1C4) = 0;

    for (i = 0; i < 2; i++, q += 0x48) {
        u8* pEntry = *(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + i * 4;

        *(u32*)(q + 0x30) = *(u32*)(pEntry + 0x414);
        PSMTXIdentity((f32 (*)[4])(q + 0x0));
        *(u32*)(q + 0x34) = *(u32*)(p + 0x124);
        *(u32*)(q + 0x38) = *(u32*)(p + 0x128);
        *(u32*)(q + 0x3C) = *(u32*)(p + 0x12C);
        *(f32*)(q + 0x40) = *(f32*)(p + 0x130);
        *(u8*)(q + 0x44) = 0;
    }

    f32 zero = lbl_804C5078;
    f32 one = lbl_804C507C;

    *(f32*)(p + 0x1B0) = zero;
    *(f32*)(p + 0x1A4) = AXIS_ZP__12RPUtlDohMath[0];
    *(f32*)(p + 0x1A8) = AXIS_ZP__12RPUtlDohMath[1];
    *(f32*)(p + 0x1AC) = AXIS_ZP__12RPUtlDohMath[2];
    *(f32*)(p + 0x1B4) = zero;
    *(f32*)(p + 0x1B8) = zero;
    *(f32*)(p + 0x1BC) = zero;
    *(f32*)(p + 0x1C0) = one;
    *(UnkBlock1C_2*)(p + 0x188) = *(UnkBlock1C_2*)(p + 0xB0);
}

// Extern Functions
extern "C" void fn_802E2A84(u32 arg0, void* pMtx, void* pSrc, u32 arg3);

// Extern Data
extern f32 lbl_804C4FF0;

/**
 * @brief Scales the matrix rows by the camera offset
 */
extern "C" void fn_802E42C8(void* pObj, f32* pMtx) __attribute__((never_inline));
extern "C" void fn_802E42C8(void* pObj, f32* pMtx) {
    Vec3 v;
    RPGrpModel* pModel = *(RPGrpModel**)((u8*)pObj + 0xC);
    u16 index = *(u16*)(lbl_804A97A8 + 0x12) + 1;
    const nw4r::math::MTX34* pWorldMtx = pModel->GetWorldMtx(index);
    f32 scale = lbl_804C4FF0;

    fn_802E2A84(1, pMtx, (void*)pWorldMtx, 1);
    v.x = pMtx[1];
    v.y = pMtx[5];
    v.z = pMtx[9];
    pMtx[3] = v.x * scale + pMtx[3];
    pMtx[7] = v.y * scale + pMtx[7];
    pMtx[11] = v.z * scale + pMtx[11];
}

// Extern Data
extern f32 lbl_804C51A8;
extern u8 lbl_803C93D8[];
extern u8 lbl_803C1900[];

/**
 * @brief Constructor
 */
extern "C" void* fn_802EC78C(void* pObj) {
    u8* p = (u8*)pObj;
    f32 value = lbl_804C51A8;
    s32 i;
    s32 offset;

    *(u32*)(p + 0x0) = 1;
    *(void**)(p + 0x20) = lbl_803C93D8;
    *(u32*)(p + 0x8) = -1;
    *(u32*)(p + 0x10) = -1;
    *(u32*)(p + 0xC) = -1;
    *(u32*)(p + 0x4) = -1;
    *(f32*)(p + 0x18) = value;
    *(f32*)(p + 0x14) = value;
    *(u32*)(p + 0x1C) = 0;
    *(void**)(p + 0x34) = lbl_803C1900;
    *(u8*)(p + 0x25) = 0xFF;
    *(u8*)(p + 0x27) = 0xFF;
    *(u8*)(p + 0x26) = 0xFF;
    *(u8*)(p + 0x24) = 0xFF;
    *(f32*)(p + 0x2C) = value;
    *(f32*)(p + 0x28) = value;
    *(u32*)(p + 0x30) = 0;
    *(u32*)(p + 0x64) = 0;

    for (i = 0, offset = 0; i < 2; i++, offset += 0x14) {
        u8* pCam = (u8*)::operator new(0x178);

        if (pCam != NULL) {
            pCam = (u8*)__ct__11RPGrpCameraFv(pCam);
        }

        *(void**)(p + offset + 0x40) = pCam;
        *(u32*)(pCam + 0x10C) = 0;
        *(f32*)(p + offset + 0x3C) = value;
        *(u32*)(p + offset + 0x48) = 0;
        *(u32*)(p + offset + 0x4C) = 0;
        *(u32*)(p + offset + 0x44) = 0;
    }

    return pObj;
}

// Extern Functions
extern "C" void fn_802EA170(void* pObj);
extern "C" void fn_802E9974(void* pObj);
extern "C" void fn_802E9494(void* pObj);

// Extern Data
extern f32 lbl_804C50F0;
extern f32 lbl_804C5114;
extern f32 lbl_804C5174;
extern f32 lbl_804C5128;
extern f32 lbl_804C5170;

/**
 * @brief Per-frame update of the glove
 */
extern "C" void fn_802EAF00(void* pObj) {
    u8* p = (u8*)pObj;
    f32 value = lbl_804C50F0;

    *(u32*)(p + 0x10C) = 2;
    *(f32*)(p + 0x40C) = value;
    *(f32*)(p + 0x414) = value;

    switch (*(s32*)(p + 0x224)) {
    case 0:
    case 1:
        fn_802EA170(pObj);
        fn_802E9974(pObj);
        break;
    case 2:
        break;
    }

    *(f32*)(p + 0x408) =
        *(f32*)(p + 0x408) * lbl_804C5128 + *(f32*)(p + 0x40C) * lbl_804C5114;
    *(f32*)(p + 0x410) =
        *(f32*)(p + 0x410) * lbl_804C5170 + *(f32*)(p + 0x414) * lbl_804C5174;

    fn_802E9494(pObj);
}

// Extern Functions
extern "C" void fn_802EB834(void* pObj, s32 state);

// Extern Data
extern f32 lbl_804C51AC;

/**
 * @brief Updates the state of the glove
 */
extern "C" void fn_802EBB34(void* pObj) {
    u8* p = (u8*)pObj;
    u8* pMgr = *(u8**)(*(u8**)&lbl_804BF958 + 0x9C);
    u8* pData = *(u8**)(*(u8**)(pMgr + 0x428) + 0x10);

    if (*(f32*)(p + 0x38) == lbl_804C51A8) {
        fn_802EB834(pObj, 3);
        *(u32*)(*(u8**)&lbl_804BF958 + 0xFC) = 0;
        *(u32*)(p + 0x4C) = (u32)pData;
        *(f32*)(p + 0x3C) = lbl_804C51AC;

        u8* q = *(u8**)(*(u8**)&lbl_804BF958 + 0xAC);
        s32 state = *(s32*)(q + 0x38);

        if (state == 3) {
            *(u16*)(pData + 0x226) = 7;
            *(u16*)(pData + 0x23C) = 0;
        } else if (state == 1 || (*(s32*)q == 1 && state == 2)) {
            *(u16*)(pData + 0x226) = 3;
            *(u16*)(pData + 0x23C) = 0;
        } else {
            *(u16*)(pData + 0x226) = 4;
            *(u16*)(pData + 0x23C) = 0;
        }
    } else if (*(u16*)(pData + 0x224) == 0) {
        *(u32*)(p + 0x8) = 0;
    }
}

//! Four-word block copied by fn_802E7B94
struct UnkBlock10 {
    u32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    f32 unk0C; // at 0xC
};

/**
 * @brief Copies the active camera state into the glove
 */
extern "C" void fn_802E7B94(void* pObj) {
    u8* p = (u8*)pObj;
    u8* pState = *(u8**)(*(u8**)&lbl_804BF958 + 0xAC);

    if ((s32)*(f32*)(pState + 0x8) != 0) {
        return;
    }

    switch (*(s32*)pState) {
    case 2:
        *(UnkBlock10*)(p + 0x34) = *(UnkBlock10*)(p + 0x124);
        *(UnkBlock10*)(p + 0x7C) = *(UnkBlock10*)(p + 0x154);
        break;
    case 3:
        *(UnkBlock10*)(p + 0x34) = *(UnkBlock10*)(p + 0x134);
        *(UnkBlock10*)(p + 0x7C) = *(UnkBlock10*)(p + 0x164);
        break;
    case 4:
        *(UnkBlock10*)(p + 0x34) = *(UnkBlock10*)(p + 0x144);
        *(UnkBlock10*)(p + 0x7C) = *(UnkBlock10*)(p + 0x174);
        break;
    }

    f32 zero = lbl_804C5078;
    u32 flags = *(u32*)(p + 0x1C4);

    *(f32*)(p + 0x1B4) = zero;
    *(f32*)(p + 0x1B8) = zero;
    *(f32*)(p + 0x1BC) = zero;
    *(u32*)(p + 0x1C4) = flags | 8;
}

// Extern Functions
extern "C" const char* fn_802CA950(const char* pName);
extern "C" u32 CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
    void* pMgr, s32 type, void* pName, u32 arg3);
extern "C" u8* Construct__10RPGrpModelFUsPCcUcUlUl(u16 handle, const char* pName,
                                                  u8 arg2, u32 arg3,
                                                  u32 arg4);
extern "C" void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(
    u8* pAnm, s32 arg1, u16 arg2);
extern "C" void CreateBoundingInfo__10RPGrpModelFUl(u8* pModel, u32 arg1);
extern "C" void CreateRecord__10RPGrpModelFUs(u8* pModel, u16 arg1);

// Extern Data
extern u8* spCurrent__20RPGrpModelResManager;
extern u8 lbl_803901D0[];
extern u8 lbl_804BE910[];
extern u8 lbl_804BE918[];
extern u32 lbl_803C9178[];
extern u16 lbl_804C53D0;

/**
 * @brief Creates the two glove models and their animations
 */
extern "C" void fn_802E5728(u8* pThis) {
    u8* pMgr = spCurrent__20RPGrpModelResManager;
    u8* pArg = *(u8**)(pThis + 4);

    if (*(s32*)(pArg + 0x14) != 2) {
        const char* pName = fn_802CA950((const char*)lbl_803901D0 + 0x111);
        u32 handle = CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
            pMgr, 0xC, (void*)pName, 0);
        u8* pModelName = lbl_804BE910;
        u8* pDst = pThis + 8;

        for (int i = 2; i <= 3; i++) {
            u8* pModel = Construct__10RPGrpModelFUsPCcUcUlUl(
                (u16)handle, *(const char**)(pModelName), 3, 0, 0x108);
            *(u8**)(pDst + 8) = pModel;
            CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(
                *(u8**)(pModel + 0x2C), 1, 4);
            for (int j = 0; j < 4; j++) {
                u8* pAnm = *(u8**)(pModel + 0x2C);
                ((void (*)(u8*, s32, u8, u16, u32, s32))(
                    *(void***)(pAnm + 0x68))[4])(pAnm, 1, (u8)j, (u16)handle,
                                                lbl_803C9178[j], 0);
            }
            pModelName += 4;
            pDst += 4;
        }
    } else {
        const char* pName = fn_802CA950((const char*)lbl_803901D0 + 0x125);
        u32 handle = CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
            pMgr, 0xC, (void*)pName, 0);
        u8* pModelName = lbl_804BE918;
        u8* pDst = pThis + 8;

        for (int i = 2; i <= 3; i++) {
            u8* pModel = Construct__10RPGrpModelFUsPCcUcUlUl(
                (u16)handle, *(const char**)(pModelName), 3, 0, 0);
            *(u8**)(pDst + 8) = pModel;
            pModelName += 4;
            pDst += 4;
        }
    }

    u16 size = lbl_804C53D0;
    u8* pDst = pThis + 8;

    for (int i = 2; i <= 3; i++) {
        RPGrpModel* pModel = *(RPGrpModel**)(pDst + 8);
        pModel->SetCallback((IRPGrpModelCallback*)pThis);
        CreateBoundingInfo__10RPGrpModelFUl(*(u8**)(pDst + 8), 1);
        CreateRecord__10RPGrpModelFUs(*(u8**)(pDst + 8), size);
        pDst += 4;
    }
}

// Extern Functions
extern "C" s32 fn_802CE2D0(void* pObj);
extern "C" void fn_801FFE88(void* pObj, s32 arg1);
extern "C" s32 fn_802D98BC(void* pObj, s32 id);
extern "C" s32 fn_802F5A7C(void* pObj);
extern "C" s32 fn_80304914(void* pObj, u8 arg1);
extern "C" void
SetTexture__26RPGrpDrawPathShadowTextureFP18RPGrpShadowTexture(void* pDst,
                                                              void* pTex);
extern "C" void fn_802ED6C0(void* pObj, u16 arg1, s32 arg2);
extern "C" void* __ct__11RPSysEffectFPCcUlUl(void* pObj, const char* pName,
                                             u32 arg2, u32 arg3);

// Extern Data
extern f32 lbl_804C5000;
extern f32 lbl_804BDC30;
extern f32 lbl_804C5030;
extern f32 lbl_804C5068;
extern f32 lbl_804C5090;
extern const f32 VEC3_ZERO__12RPUtlDohMath[3];
extern u32 lbl_803C9260[];
extern u32 lbl_803C9288[];
extern u8 lbl_80390374[];
extern u8 lbl_803C9318[];
extern u8 lbl_803C9324[];
extern u32 lbl_80390328[];
extern u32 lbl_80390338[];

extern u8* lbl_804BF6B8;
extern "C" void AddModel__18RPGrpShadowTextureFP10RPGrpModelf(void* pThis, void* pModel, f32 value);
extern "C" void fn_801FFD00(void* pObj);
extern "C" void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(void* pScnObj, s32 type, const void* pMtx);
extern "C" void Calc__10RPGrpModelFv(void* pModel);
extern "C" s32 fn_802CAD00(void* pObj, u8 arg);

//! Appends a model to the global model list
static void AppendModel(u8* pModel) {
    u8* pList = *(u8**)&lbl_804BF6B8;
    u16 count = *(u16*)(pList + 4);
    *(u8**)(pList + 8 + count * 4) = pModel;
    *(u16*)(pList + 4) = count + 1;
}

/**
 * @brief Advances the glove's combat mode
 */
extern "C" void fn_802E467C(u8* pThis) {
    if (fn_802CE2D0(*(u8**)((u8*)lbl_804BF958 + 0xAC)) == 0) {
        if (*(f32*)(pThis + 0x80) > lbl_804C5000) {
            *(f32*)(pThis + 0x80) -= lbl_804BDC30;
            if (*(f32*)(pThis + 0x80) <= lbl_804C5000) {
                fn_801FFE88(*(void**)(pThis + 0x24), 0);
                *(f32*)(pThis + 0x80) = lbl_804C5000;
            }
        }

        s32 mode = 0;
        s32 timer = 0;

        if (fn_802D98BC(*(u8**)(pThis + 4), 8) != 0 ||
            fn_802D98BC(*(u8**)(pThis + 4), 0x1D) != 0) {
            mode = 5;
            timer = 1;
        } else if (fn_802D98BC(*(u8**)(pThis + 4), 0xD) != 0 ||
                   fn_802D98BC(*(u8**)(pThis + 4), 0x25) != 0) {
            mode = 5;
            f32 r = RPUtlRandom::getF32() * 8.0f;
            timer = (s32)(r + 20.0f);
        }

        if ((u16)timer != 0) {
            fn_801FFE88(*(void**)(pThis + 0x24), mode);
            *(f32*)(pThis + 0x80) = (f32)(u16)timer;
        }
        fn_801FFD00(*(void**)(pThis + 0x24));
    }

    lbl_804BF970 = 1;

    {
        RPGrpShadowTexture* pShadow = *(RPGrpShadowTexture**)(pThis + 0x20);
        pShadow->ResetList();
    }

    {
        u8* pEntry = pThis;
        for (s32 i = 0; i <= 1; i++) {
            AddModel__18RPGrpShadowTextureFP10RPGrpModelf(
                *(void**)(pThis + 0x20), *(u8**)(pEntry + 8), lbl_804C4FF8);
            pEntry += 4;
        }
    }

    {
        ((RPGrpModel*)*(void**)(pThis + 0xC))
            ->SetCallback((IRPGrpModelCallback*)pThis);

        u8* pMtx = *(u8**)(*(u8**)(*(u8**)(pThis + 0xC) + 0x40) + 8);
        if (pMtx != NULL) {
            SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
                pMtx, 0, *(u8**)(pThis + 4) + 0x11C);
        }

        ((RPGrpModel*)*(void**)(pThis + 0xC))
            ->SetCallbackJointIndex(*(u16*)lbl_804A97A8);
        Calc__10RPGrpModelFv(*(void**)(pThis + 0xC));
        AppendModel(*(u8**)(pThis + 0xC));

        u16 index = *(u16*)(lbl_804A97A8 + 0x12) + 1;
        const nw4r::math::MTX34* pWorldMtx =
            ((RPGrpModel*)*(void**)(pThis + 0xC))->GetWorldMtx(index);
        u8* pMtx2 = *(u8**)(*(u8**)(*(u8**)(pThis + 8) + 0x40) + 8);
        if (pMtx2 != NULL) {
            SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
                pMtx2, 0, pWorldMtx);
        }
        Calc__10RPGrpModelFv(*(void**)(pThis + 8));
        AppendModel(*(u8**)(pThis + 8));
    }

    {
        f32 one = lbl_804C4FF8;
        u8* pEntry = pThis + 8;

        switch (*(s32*)(pThis + 0x44)) {
        case 0:
            for (s32 i = 2; i <= 3; i++) {
                u8* p0C = *(u8**)(pThis + 0xC);
                u16 id = *(u16*)(lbl_804A97A8 + (i == 2 ? 5 : 8) * 2);
                const nw4r::math::MTX34* pWorldMtx =
                    ((RPGrpModel*)p0C)->GetWorldMtx(id);
                nw4r::math::MTX34 mtx = *pWorldMtx;
                u8* pMtx = *(u8**)(*(u8**)(*(u8**)(pEntry + 8) + 0x40) + 8);
                if (pMtx != NULL) {
                    SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
                        pMtx, 0, &mtx);
                }
                u8* pModel = *(u8**)(pEntry + 8);
                *(f32*)(pModel + 0x28) = one;
                *(f32*)(pModel + 0x24) = one;
                *(f32*)(pModel + 0x20) = one;
                Calc__10RPGrpModelFv(*(u8**)(pEntry + 8));
                AddModel__18RPGrpShadowTextureFP10RPGrpModelf(
                    *(void**)(pThis + 0x20), *(u8**)(pEntry + 8), lbl_804C4FF8);
                AppendModel(*(u8**)(pEntry + 8));
                pEntry += 4;
            }
            break;
        case 2:
            pEntry = pThis + 0x10;
            for (s32 i = 4; i <= 5; i++) {
                u8* p0C = *(u8**)(pThis + 0xC);
                u16 id = *(u16*)(lbl_804A97A8 + (i == 4 ? 5 : 8) * 2);
                const nw4r::math::MTX34* pWorldMtx =
                    ((RPGrpModel*)p0C)->GetWorldMtx(id);
                nw4r::math::MTX34 mtx = *pWorldMtx;
                u8* pMtx = *(u8**)(*(u8**)(*(u8**)(pEntry + 8) + 0x40) + 8);
                if (pMtx != NULL) {
                    SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
                        pMtx, 0, &mtx);
                }
                Calc__10RPGrpModelFv(*(u8**)(pEntry + 8));
                AddModel__18RPGrpShadowTextureFP10RPGrpModelf(
                    *(void**)(pThis + 0x20), *(u8**)(pEntry + 8), lbl_804C4FF8);
                AppendModel(*(u8**)(pEntry + 8));
                pEntry += 4;
            }
            break;
        }
    }

    if (fn_802CAD00(*(u8**)&lbl_804BF958, *(u8*)(*(u8**)(pThis + 4) + 0x18)) != 0) {
        *(u16*)(*(u8**)(pThis + 0x20) + 0x70) |= 0x10;
    } else {
        *(u16*)(*(u8**)(pThis + 0x20) + 0x70) &= ~0x10;
    }
}

/**
 * @brief Decides whether the glove is visible this frame
 */
extern "C" void fn_802E32DC(u8* pThis);
extern f32 lbl_804C500C;

extern "C" void fn_802E4BDC(u8* pThis) {
    u8* pSub;
    u8* p0C;
    u8* p4;
    s32 r;

    *(u32*)(pThis + 0x48) = 0;

    switch (*(s32*)(pThis + 0x44)) {
    case 0:
        pSub = *(u8**)(pThis + 4);
        *(u32*)(pThis + 0x48) = *(u8*)(pSub + 0x18) != 0;
        if (*(u16*)(pSub + 0x1E) & 0x20) {
            *(u32*)(pThis + 0x48) = fn_802F5A7C(*(u8**)(pSub + 0xB4));
        } else {
            r = fn_80304914(
                *(u8**)((u8*)*(u8**)((u8*)lbl_804BF958 + 0x9C) + 0x438),
                *(u8*)(pThis + 0x28));
            if (r != 0 || (*(u16*)(pSub + 0x1E) & 0x400)) {
                *(u32*)(pThis + 0x48) = 4;
            }
        }
        break;
    }

    lbl_804BF970 = 0;
    p0C = *(u8**)(pThis + 0xC);

    if (p0C != NULL) {
        p4 = *(u8**)(*(u8**)(pThis + 4) + 0xF8);

        if (*(s32*)(p4 + 0x24) == 1 && *(f32*)(p4 + 0x34) == lbl_804C5000) {
            s32 flags = 0;
            s32 id = -1;
            s32 timer = 0xC;

            switch (*(s32*)(p4 + 4)) {
            case 1:
            case 2:
                flags |= 2;
                id = 2;
                break;
            case 3:
                id = 1;
                break;
            case 11:
                id = 3;
                break;
            case 5:
                id = 0;
                break;
            case 6:
                id = *(s32*)(lbl_80390128 + 0x48 +
                             *(u32*)(*(u8**)(pThis + 0x104) + 0x33C) * 4);
                timer = 0x14;
                break;
            case 7:
                id = *(s32*)(lbl_80390128 + 0x68 +
                             *(u32*)(*(u8**)(pThis + 0x100) + 0x58) * 4);
                timer = 0x14;
                break;
            case 8: {
                u32 n = *(u32*)(pThis + 0x3D4);
                u16 f = *(u16*)(pThis + 0x1E);

                flags |= 1;
                timer = 8;
                id = *(s16*)((u8*)lbl_80390128 + 0x78 +
                             (*(u32*)(*(u8**)(pThis + 0xE8 + n * 4) + 0x2F4) << 3) +
                             (((f >> 6) & 1) ^ 1) * 4 + n * 2);
                break;
            }
            case 9:
                id = 3;
                if (*(s32*)(pThis + 0x14) == 2) {
                    id = 6;
                }
                timer = 0x14;
                break;
            case 10:
                id = 4;
                break;
            case 12:
            case 13:
                id = -1;
                break;
            }

            if (id != -1) {
                s32 prev = *(s16*)(pThis + 0x30);

                *(u16*)(pThis + 0x38) = (u16)flags;
                *(u16*)(pThis + 0x32) = (u16)prev;
                *(s16*)(pThis + 0x30) = (s16)id;

                ((void (*)(void*, s32, s32, s32))(
                    *(void***)(*(u8**)(p0C + 0x2C) + 0x68))[7])(
                    *(void**)(p0C + 0x2C), 0, 1, 0);
                ((void (*)(void*, s32, s32, s32))(
                    *(void***)(*(u8**)(p0C + 0x2C) + 0x68))[6])(
                    *(void**)(p0C + 0x2C), 0, 0, *(u16*)(pThis + 0x30));

                s32 prev2 = *(s16*)(pThis + 0x32);
                if (*(s16*)(pThis + 0x30) == prev2 || prev2 == -1) {
                    *(u16*)(pThis + 0x32) = -1;
                    *(f32*)(pThis + 0x3C) = lbl_804C4FD8;
                } else {
                    ((void (*)(void*, s32, s32, s32))(
                        *(void***)(*(u8**)(p0C + 0x2C) + 0x68))[6])(
                        *(void**)(p0C + 0x2C), 0, 1, prev2);
                    f32 f = ((f32 (*)(void*, s32))(
                        *(void***)(*(u8**)(p0C + 0x2C) + 0x68))[0x16])(
                        *(void**)(p0C + 0x2C), 0);
                    *(f32*)(pThis + 0x34) = f;
                    *(f32*)(pThis + 0x3C) = lbl_804C5000;
                    *(u16*)(pThis + 0x40) = (u16)timer;
                }

                {
                    s32 v = ((s32 (*)(void*, s32, u16))(
                        *(void***)(*(u8**)(p0C + 0x2C) + 0x68))[0x13])(
                        *(void**)(p0C + 0x2C), 0, *(u16*)(pThis + 0x30));
                    *(u16*)(*(u8**)(*(u8**)(pThis + 4) + 0xF8) + 0x4C) =
                        (u16)v;
                }
            }
        } else if (*(s32*)(p4 + 0x24) == 2) {
            *(u16*)(pThis + 0x32) = -1;
            *(u16*)(pThis + 0x30) = -1;
        }

        {
            f32 f3 = lbl_804C4FD8;
            f32 f0 = *(f32*)(pThis + 0x3C);
            f32 f31 = lbl_804C4FF8;

            if (f3 != f0) {
                f32 f2 = f0 + f31;

                *(f32*)(pThis + 0x3C) = f2;

                f32 limit = (f32) * (u16*)(pThis + 0x40);
                if (f2 >= limit) {
                    *(f32*)(pThis + 0x3C) = f3;
                    *(u16*)(pThis + 0x40) = 0;
                } else {
                    f31 = f2 / limit;
                }
            }

            if (*(s16*)(pThis + 0x30) != -1) {
                ((void (*)(void*, s32, u16, f32))(
                    *(void***)(*(u8**)(p0C + 0x2C) + 0x68))[0x15])(
                    *(void**)(p0C + 0x2C), 0, *(u16*)(pThis + 0x30),
                    *(f32*)(*(u8**)(*(u8**)(pThis + 4) + 0xF8) + 0x50));
            }
            if (*(s16*)(pThis + 0x32) != -1) {
                ((void (*)(void*, s32, u16, f32))(
                    *(void***)(*(u8**)(p0C + 0x2C) + 0x68))[0x15])(
                    *(void**)(p0C + 0x2C), 0, *(u16*)(pThis + 0x32),
                    *(f32*)(pThis + 0x34) + *(f32*)(pThis + 0x3C));
            }

            ((void (*)(void*, s32, s32, s32, f32))(
                *(void***)(*(u8**)(p0C + 0x2C) + 0x68))[8])(
                *(void**)(p0C + 0x2C), 0, 0, 0, f31);
            ((void (*)(void*, s32, s32, s32, f32))(
                *(void***)(*(u8**)(p0C + 0x2C) + 0x68))[8])(
                *(void**)(p0C + 0x2C), 0, 1, 0, lbl_804C4FF8 - f31);

            ((RPGrpModel*)p0C)->SetCallbackJointIndex(*(u16*)lbl_804A97A8);
            ((RPGrpModel*)p0C)->SetCallback((IRPGrpModelCallback*)pThis);

            {
                u8* pMtx = *(u8**)(*(u8**)(p0C + 0x40) + 8);
                if (pMtx != NULL) {
                    SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
                        pMtx, 0, *(u8**)(pThis + 4) + 0x11C);
                }
            }
            Calc__10RPGrpModelFv(p0C);
            fn_802E32DC(pThis);
        }
    }

    switch (*(s32*)(pThis + 0x44)) {
    case 0: {
        u8* pSub2 = *(u8**)(pThis + 4);
        u8* pD4 = *(u8**)(pSub2 + 0xD4);
        f32 f4 = *(f32*)(pD4 + 0x10);
        f32 f2 = lbl_804C500C;
        f32 f3 = -f4;
        f32 f2b = f4 - f2;
        f32 f3b = f3 * f2b;
        f32 f31 = 1.0f - f3b;
        bool flag = (((*(u16*)(pSub2 + 0x1E) >> 5) & 1) != 0);
        u8 r29;

        if (flag) {
            r29 = 3;
        } else {
            r29 = (*(u8*)(pSub2 + 0x18) != 0);
        }

        if (*(s32*)(pThis + 0x48) == 0) {
            if (flag) {
                s32 v = fn_802F5A7C(*(u8**)(pSub2 + 0xB4));
                f31 = (f32)(u32)v;   // unsigned conversion
            }
        } else if (*(s32*)(pThis + 0x48) == 4) {
            r29 = 2;
        }

        u8* pEntry = pThis + 8;
        for (s32 i = 2; i <= 3; i++) {
            if (*(u8**)(pEntry + 8) != NULL) {
                for (s32 j = 0; j < 4; j++) {
                    ((void (*)(void*, s32, s32))(
                        *(void***)(*(u8**)(*(u8**)(pEntry + 8) + 0x2C) + 0x68))[15])(
                        *(void**)(*(u8**)(pEntry + 8) + 0x2C), 1, j);
                }
                ((void (*)(void*, s32, s32, f32))(
                    *(void***)(*(u8**)(*(u8**)(pEntry + 8) + 0x2C) + 0x68))[16])(
                    *(void**)(*(u8**)(pEntry + 8) + 0x2C), 1, r29, lbl_804C5000);
                ((void (*)(void*, s32, s32, f32))(
                    *(void***)(*(u8**)(*(u8**)(pEntry + 8) + 0x2C) + 0x68))[0x15])(
                    *(void**)(*(u8**)(pEntry + 8) + 0x2C), 1, r29, f31);
            }
            pEntry += 4;
        }
        break;
    }
    }
}

//! Four-byte color
struct Color4 {
    u8 r; // at 0x0
    u8 g; // at 0x1
    u8 b; // at 0x2
    u8 a; // at 0x3
};

extern "C" void fn_80304A5C(void* pObj, u32 arg1, void* pArg2);
extern "C" s32 fn_80304930(void* pObj, u32 arg1);
extern "C" void fn_801FFE90(void* pObj, void* pArg1);
extern "C" void Clear__16RPGrpModelRecordFv(void* pRecord);
extern u8 lbl_804C4FD0;
extern u8 lbl_804C4FD1;
extern u8 lbl_804C4FD2;
extern u8 lbl_804C4FD3;
extern u8 lbl_804C4FD4;
extern u8 lbl_804C4FD5;
extern u8 lbl_804C4FD6;
extern u8 lbl_804C4FD7;
extern u8 lbl_803C9188[];

//! View of the draw object whose vtable pointer sits at 0x44
class UnkGloveDrawObj {
public:
    u8 pad_00[0x44]; // at 0x0

    virtual void v08();
    virtual void v09();
    virtual void v0A();
    virtual void v0B();
    virtual void v0C();
    virtual void v0D();
    virtual void v0E();
    virtual void v0F();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1A();
    virtual void v1B();
    virtual u16 v1C(void* pArg);
};

//! View of the pose object whose vtable pointer sits at 0x68
class UnkGlovePose {
public:
    u8 pad_00[0x68]; // at 0x0

    virtual void v08();
    virtual void v09();
    virtual void v0A();
    virtual void v0B();
    virtual void v0C();
    virtual void v0D();
    virtual void v0E();
    virtual void v0F();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v13b();
    virtual void v14(s32 arg0, u16 arg1);
};

// TODO(fork): 90.94% scheduling: retail hoists both sdata2 float constants above the -1 stores and keeps the
// dead byte stores of the 4-byte colour array at the end; ours interleaves the loads and drops the array.
/**
 * @brief Wires the glove's shadow texture into the draw path
 */
extern "C" void fn_802E51F8(u8* pThis) {
    u8 tmp[8];
    u8* pPath = GetDrawPathManager__17RPGrpModelManagerCFUc(
        spCurrent__17RPGrpModelManager, 0);

    SetTexture__26RPGrpDrawPathShadowTextureFP18RPGrpShadowTexture(
        *(u8**)(pPath + 0x1C), *(u8**)(pThis + 0x20));

    *(s16*)(pThis + 0x32) = -1;
    *(s16*)(pThis + 0x30) = -1;
    *(f32*)(pThis + 0x3C) = lbl_804C4FD8;
    *(u16*)(pThis + 0x40) = 0;
    *(f32*)(pThis + 0x34) = lbl_804C5000;
    *(u16*)(pThis + 0x38) = 0;

    u8* pSub = *(u8**)(pThis + 4);
    s32 flag = *(s32*)(pSub + 0x14) != 2;
    if (!flag) {
        *(u8*)(pThis + 0x28) = 5;
    } else if (*(u8*)(pSub + 0x1C) != 0) {
        *(u8*)(pThis + 0x28) = fn_802F5A7C(*(u8**)(pSub + 0xB4));
    } else {
        *(u8*)(pThis + 0x28) = 4;
    }

    fn_80304A5C(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + 0x438),
                *(u8*)(pThis + 0x28), pThis + 8);
    if (fn_80304930(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + 0x438),
                    *(u8*)(pThis + 0x28)) != 0) {
        u8* p5 = *(u8**)(pThis + 4);
        *(u16*)(tmp + 0) = *(u16*)(p5 + 0x1A);
        *(u16*)(tmp + 2) = *(u16*)(p5 + 0x1C);
        *(u16*)(tmp + 4) = *(u16*)(p5 + 0x1E) | 0x40;
        *(u8*)(p5 + 0x1A) = tmp[0];
        *(u8*)(p5 + 0x1B) = tmp[1];
        *(u8*)(p5 + 0x1C) = tmp[2];
        *(u16*)(p5 + 0x1E) = *(u16*)(tmp + 4);
    }

    fn_801FFE90(*(u8**)(pThis + 0x24), *(u8**)(pThis + 8));

    u8* pKey = lbl_803C9188;
    u16* pId = (u16*)lbl_804A97A8;
    for (s32 i = 0; i < 25; i++, pId++, pKey += 4) {
        u8* pObj;
        switch (i) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13: case 14:
        case 15: case 16:
            pObj = *(u8**)(pThis + 0xC);
            *pId = ((UnkGloveDrawObj*)pObj)->v1C(*(void**)pKey);
            break;
        case 17: case 18:
            if (flag == 0) continue;
            pObj = *(u8**)(pThis + 0x10);
            *pId = ((UnkGloveDrawObj*)pObj)->v1C(*(void**)pKey);
            break;
        case 19: case 20:
            if (flag == 0) continue;
            pObj = *(u8**)(pThis + 0x14);
            *pId = ((UnkGloveDrawObj*)pObj)->v1C(*(void**)pKey);
            break;
        case 21: case 22:
            if (flag != 0) continue;
            pObj = *(u8**)(pThis + 0x10);
            *pId = ((UnkGloveDrawObj*)pObj)->v1C(*(void**)pKey);
            break;
        case 23: case 24:
            if (flag != 0) continue;
            pObj = *(u8**)(pThis + 0x14);
            *pId = ((UnkGloveDrawObj*)pObj)->v1C(*(void**)pKey);
            break;
        default:
            continue;
        }
    }

    *(u8*)(*(u8**)(pThis + 8) + 1) = 0;
    *(u8*)(*(u8**)(pThis + 0xC) + 1) = 0;
    *(u8*)(*(u8**)(pThis + 0x10) + 1) = 0;
    *(u8*)(*(u8**)(pThis + 0x14) + 1) = 0;
    *(u8*)(*(u8**)(pThis + 0x18) + 1) = 0;
    *(u8*)(*(u8**)(pThis + 0x1C) + 1) = 0;

    if (flag) {
        *(u32*)(pThis + 0x44) = 0;
    } else if (*(s32*)(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC)) == 2) {
        *(u32*)(pThis + 0x44) = 1;
    } else {
        *(u32*)(pThis + 0x44) = 2;
    }

    if (*(u8**)(pThis + 8) != NULL) {
        *(u8*)(*(u8**)(pThis + 8) + 3) = 13;
        *(u8*)(*(u8**)(pThis + 8) + 4) = 12;
    }
    if (*(u8**)(pThis + 0xC) != NULL) {
        *(u8*)(*(u8**)(pThis + 0xC) + 3) = 13;
        *(u8*)(*(u8**)(pThis + 0xC) + 4) = 12;
    }
    u8** pEntry = (u8**)(pThis + 8);
    for (s32 i = 2; i < 6; i++) {
        if (pEntry[i] != NULL) {
            pEntry[i][3] = 13;
            pEntry[i][4] = 12;
        }
    }

    for (s32 i = 0; i < 30; i++) {
        UnkGlovePose* pPose = (UnkGlovePose*)*(u8**)(*(u8**)(pThis + 0xC) + 0x2C);
        pPose->v14(0, i);
    }

    Clear__16RPGrpModelRecordFv(*(u8**)(*(u8**)(pThis + 0xC) + 0x38));
    u8** pRec = (u8**)(pThis + 8);
    for (s32 i = 2; i <= 3; i++) {
        Clear__16RPGrpModelRecordFv(*(u8**)(pRec[i] + 0x38));
    }

    PSMTXIdentity((f32(*)[4])(pThis + 0x50));
    *(f32*)(pThis + 0x80) = lbl_804C5000;
    fn_801FFE88(*(u8**)(pThis + 0x24), 0);

    u16 count = lbl_804C53D0;
    for (s32 i = 0; i < count; i++) {
        u8* pBuf = *(u8**)(pThis + 0x2C);
        pBuf[i] = 0;
    }

    u8* p4 = *(u8**)(pThis + 4);
    if ((*(u16*)(p4 + 0x1E) & 0x20) == 0) {
        u8 color[4];
        color[0] = lbl_804C4FD0;
        color[1] = lbl_804C4FD1;
        color[2] = lbl_804C4FD2;
        color[3] = lbl_804C4FD3;
        *(u8*)(pThis + 0x4C) = color[0];
        *(u8*)(pThis + 0x4D) = color[1];
        *(u8*)(pThis + 0x4E) = color[2];
        *(u8*)(pThis + 0x4F) = color[3];
    } else {
        u8 color[4];
        color[0] = lbl_804C4FD4;
        color[1] = lbl_804C4FD5;
        color[2] = lbl_804C4FD6;
        color[3] = lbl_804C4FD7;
        *(u8*)(pThis + 0x4C) = color[0];
        *(u8*)(pThis + 0x4D) = color[1];
        *(u8*)(pThis + 0x4E) = color[2];
        *(u8*)(pThis + 0x4F) = color[3];
    }
}

/**
 * @brief Positions the glove's trail effects
 */
extern "C" void fn_802E5BB8(u8* pThis) {
    u8* pMain = *(u8**)(pThis + 0);

    if (*(s32*)(pMain + 0x14) == 2) {
        return;
    }

    u8* pD8 = *(u8**)(pMain + 0xD8);
    f32 f0 = *(f32*)(pD8 + 0x2C);
    f32 f30 = *(f32*)(pD8 + 0x8) * f0;
    f32 f31 = *(f32*)(pD8 + 0xC) * f0;

    bool flag = false;
    if (*(s32*)(*(u8**)(pThis + 0x3120) + 0x4C) != 0 ||
        *(s32*)(*(u8**)(pThis + 0x3124) + 0x4C) != 0) {
        flag = true;
    }

    (void)f30;
    (void)f31;
    (void)flag;
}

/**
 * @brief Places the glove's effect at the punch matrix
 */
extern f32 lbl_804C5034;
extern f32 lbl_804C5038;
extern f32 lbl_804C504C;
extern f32 lbl_804C5050;
extern f32 lbl_804C5054;
extern f32 lbl_804C5058;
extern f32 lbl_804C505C;
extern f32 lbl_804C5060;
extern f32 lbl_804C5064;


extern "C" void fn_802E6178(u8* pThis, u32* pArg) {
    u8* pB8 = *(u8**)(*(u8**)(pThis + 0) + 0xB8);
    nw4r::math::MTX34 mtx;

    fn_802E42C8(pB8, (f32*)&mtx);

    if (*pArg & 0x4000) {
        (*(RPSysEffect**)(pThis + 0x5C))->create();
        (*(RPSysEffect**)(pThis + 0x5C))->setMtx(mtx);

        f32 mag = PSVECMag((const Vec*)((u8*)pArg + 0x68));
        (*(RPSysEffect**)(pThis + 0x5C))->setPowerSpecDir(mag);

        if (mag > lbl_804C5030) {
            nw4r::math::VEC3 vec;
            nw4r::math::VEC3Scale(&vec, (const nw4r::math::VEC3*)((u8*)pArg + 0x68),
                                 lbl_804C5034 / mag);
            (*(RPSysEffect**)(pThis + 0x5C))->setSpecDir(vec);
        }

        f32 t = *(f32*)((u8*)pArg + 0x74);
        (*(RPSysEffect**)(pThis + 0x5C))
            ->setEmitRatio(lbl_804C5050 * t + lbl_804C504C * (lbl_804C5034 - t));
        (*(RPSysEffect**)(pThis + 0x5C))->update();
    }

    if (*pArg & 1) {
        f32 t = *(f32*)((u8*)pArg + 0x78);
        f32 a = lbl_804C5054 * (lbl_804C5034 - t) + lbl_804C5058 * t;
        f32 b = lbl_804C505C * (lbl_804C5034 - t) + lbl_804C5060 * t;
        f32 c = lbl_804C5038 * (lbl_804C5034 - t) + lbl_804C505C * t;

        RPSysEffect effect((const char*)(lbl_80390374 + 0x26A), 0, 0);

        effect.create();
        effect.setMtx(mtx);
        effect.setEmitRatio(a);
        effect.setPowerRadiationDir(b);
        effect.setPowerSpecDir(c);
        effect.update();
    }

    if (*pArg & 2) {
        (*(RPSysEffect**)(pThis + 0x54))->create();
    }
    if (*pArg & 0x400) {
        (*(RPSysEffect**)(pThis + 0x58))->create();
    }

    {
        nw4r::math::MTX34 mtx2;

        fn_802E4018(pB8, (f32*)&mtx2);
        (*(RPSysEffect**)(pThis + 0x54))->setMtx(mtx2);
        (*(RPSysEffect**)(pThis + 0x58))->setMtx(mtx2);
        (*(RPSysEffect**)(pThis + 0x54))->update();
        (*(RPSysEffect**)(pThis + 0x58))->update();
    }

    if (*pArg & 0x800) {
        nw4r::math::MTX34 mtx3;

        fn_802E4270(pB8, &mtx3);
        (*(RPSysEffect**)(pThis + 0x60))->create();
        (*(RPSysEffect**)(pThis + 0x60))->setMtx(mtx3);

        nw4r::math::VEC2 scale;
        scale.x = lbl_804C5064;
        scale.y = lbl_804C5064;
        (*(RPSysEffect**)(pThis + 0x60))->setParticleScale(scale);
        (*(RPSysEffect**)(pThis + 0x60))->update();
    } else if (*pArg & 0x1000) {
        (*(RPSysEffect**)(pThis + 0x60))->forceKill();
    } else {
        (*(RPSysEffect**)(pThis + 0x60))->fade();
    }

    {
        u32* pMask = lbl_80390328;
        u32* pMask2 = lbl_80390338;
        u8* pMtxSrc = (u8*)pArg + 8;

        for (s32 i = 0; i < 2; i++) {
            u32* pM = pMask;
            u32* pM2 = pMask2;

            for (s32 j = 0; j < 2; j++) {
                u32 index = i + (*(u32*)(pB8 + 0x48) << 1);

                if (*pArg & *pM) {
                    (*(RPSysEffect**)(pThis + (index << 3) + j * 4 + 4))
                        ->create();
                }

                if ((*pArg & *pM2) || (*pArg & *pM)) {
                    nw4r::math::MTX34 m;

                    fn_802E4140(pB8, i, (f32*)&m);
                    (*(RPSysEffect**)(pThis + (index << 3) + j * 4 + 4))
                        ->create();
                    (*(RPSysEffect**)(pThis + (index << 3) + j * 4 + 4))
                        ->setMtx(m);
                    (*(RPSysEffect**)(pThis + (index << 3) + j * 4 + 4))
                        ->update();
                } else {
                    (*(RPSysEffect**)(pThis + (index << 3) + j * 4 + 4))
                        ->fade();
                }

                pM++;
                pM2++;
            }

            if (*(s8*)((u8*)pArg + 4 + i) != -1) {
                s32 type;

                if (*(s32*)(*(u8**)(pThis + 0) + 0x14) == 2) {
                    type = 2;
                } else {
                    u8* p = *(u8**)(*(u8**)(pThis + 0) + 0xFC);

                    if (p == NULL) {
                        type = 0;
                    } else if (*(s32*)(p + 0x14) == 2) {
                        type = 2;
                    } else {
                        type = *(u8*)(p + 0x18);
                    }
                }

                {
                    s32 index = *(s8*)((u8*)pArg + 4 + i);
                    const char* pName = *(const char**)(
                        (u8*)lbl_803C9260 + (type << 5) + (index << 2) + 0x38);
                    RPSysEffect effect(pName, 0, 0);

                    effect.create();
                    effect.setMtx(*(nw4r::math::MTX34*)pMtxSrc);
                    effect.update();

                    if (index == 2) {
                        const char* pName2 = *(const char**)(
                            (u8*)lbl_803C9260 + 0x98 + (index << 2));
                        RPSysEffect effect2(pName2, 0, 0);

                        effect2.create();
                        effect2.setMtx(*(nw4r::math::MTX34*)pMtxSrc);
                        effect2.update();
                    }
                }
            }

            pMask += 2;
            pMask2 += 2;
            pMtxSrc += 0x30;
        }
    }

    if (*pArg & 0x2000) {
        s8 index = *(s8*)(*(u8**)(pThis + 0) + 0x1B);

        if (index != -1) {
            u8* pEntry =
                *(u8**)((u8*)lbl_804BF958 + (u32)(u8)index * 4 + 0xB8);
            s32 n = *(s32*)*(u8**)((u8*)lbl_804BF958 + 0xA0);
            s32 tv = sTVMode__Q23EGG6Screen;
            s32 diff = (3 - n) | (n - 3);
            u32 off = (diff << 4) & 0x10;
            const char* pName = *(const char**)(
                (u8*)lbl_803C9260 + 0xA8 + off + (tv << 2));
            RPSysEffect effect(pName, *(u8*)(pEntry + 1), 0);

            effect.create();
            effect.update();
        }
    }
}

/**
 * @brief Copies one entry of the glove's ring buffer
 */
extern "C" void fn_802E6790(u8* pThis, s32 index) {
    s32 offset = index * 0x7C;
    u8* pSrc = pThis + 0x64;

    for (s32 i = 0; i < *(u16*)(pThis + 0x30D8) + 1; i++) {
        u8* pArray = *(u8**)(pThis + 0x30D4);
        u8* pDst = pArray + offset;

        *(u32*)pDst = 0;
        *(u8*)(pDst + 5) = -1;
        *(u8*)(pDst + 4) = -1;

        u32 flags = *(u32*)pSrc;
        if (flags & 1) {
            *(u32*)pDst |= 1;
            *(f32*)(pDst + 0x78) = *(f32*)(pSrc + 0x78);
        }
        if (flags & 0x4000) {
            *(u32*)pDst |= 0x4000;
            *(f32*)(pDst + 0x68) = *(f32*)(pSrc + 0x68);
            *(f32*)(pDst + 0x6C) = *(f32*)(pSrc + 0x6C);
            *(f32*)(pDst + 0x70) = *(f32*)(pSrc + 0x70);
            *(f32*)(pDst + 0x74) = *(f32*)(pSrc + 0x74);
        }

        for (s32 j = 0; j < 2; j++) {
            u32 mask = lbl_80390328[j * 2];
            if (flags & mask) {
                *(u32*)pDst |= mask;
            }
            mask = lbl_80390338[j * 2];
            if (flags & mask) {
                *(u32*)pDst |= mask;
            }
            if (*(s8*)(pSrc + 4) != -1) {
                *(u8*)(pDst + 4) = *(u8*)(pSrc + 4);
                PSMTXCopy((const f32 (*)[4])(pSrc + 8),
                          (f32 (*)[4])(pDst + 8));
            }
        }

        pSrc += 0x7C;
        offset += 0x7C;
    }

    *(u16*)(pThis + 0x311C) = index;

    u16 count = lbl_804C53D0;
    s32 value = index + 1;
    for (s32 k = 0; k < 3; k++) {
        for (s32 j = 0; j < 5; j++) {
            u8* pDst = *(u8**)(pThis + 0x30D4) + (value % count) * 0x7C;
            *(u32*)pDst = 0;
            *(u8*)(pDst + 5) = -1;
            *(u8*)(pDst + 4) = -1;
            value++;
        }
    }
}

/**
 * @brief Runs the glove's hit timer
 */
extern "C" void fn_802E6A00(u8* pThis) {
    u16 timer = *(u16*)(pThis + 0x311A);
    if (timer != 0) {
        timer--;
        *(u16*)(pThis + 0x311A) = timer;
        if ((u16)timer == 0) {
            fn_802ED6C0(*(u8**)((u8*)lbl_804BF958 + 0xA4),
                        *(u16*)(pThis + 0x3118), -1);
        }
    }

    *(u32*)(pThis + 0x148) = 0;
    (void)lbl_804C5068;
}

/**
 * @brief Resets the glove's per-round state
 */
extern "C" void fn_802E7550(u8* pThis) {
    *(u16*)(pThis + 0x311A) = 0;
    *(u16*)(pThis + 0x3118) = 0;

    u8* p5C = *(u8**)(pThis + 0x5C);
    ((UnkSoundHandle*)p5C)->vFn18();

    u8* pMain = *(u8**)(pThis + 0x0);
    if (*(s32*)(pMain + 0x14) != 2) {
        f32 zero = lbl_804C5030;
        u8* pA = pThis;
        u8* pB = pThis;

        for (int i = 0; i < 2; i++) {
            Unk802E5ABCSub* pSub = *(Unk802E5ABCSub**)(pA + 0x3120);
            pSub->v07();
            *(u8*)(pThis + i + 0x3128) = 0;
            *(f32*)(pB + 0x3130) = zero;
            *(f32*)(pB + 0x312C) = zero;
            pA += 4;
            pB += 8;
        }
    }

    f32 zero2 = lbl_804C5030;
    *(u16*)(pThis + 0x313C) = 0;
    *(u8*)(pThis + 0x3140) = 0;
    *(u16*)(pThis + 0x313E) = 0;
    *(f32*)(pThis + 0x3144) = zero2;
    *(u32*)(pThis + 0x3154) = -1;
    *(u32*)(pThis + 0x3150) = -1;
    *(f32*)(pThis + 0x315C) = zero2;
    *(f32*)(pThis + 0x3158) = zero2;
    *(u32*)(pThis + 0x3160) = 0;
    *(u32*)(pThis + 0x314C) = 0;
    *(u32*)(pThis + 0x3148) = 0;

    PSMTXIdentity((f32 (*)[4])(pThis + 0x30DC));

    *(f32*)(pThis + 0x310C) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(pThis + 0x3110) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(pThis + 0x3114) = VEC3_ZERO__12RPUtlDohMath[2];

    *(u16*)(pThis + 0x30D8) = 0;

    s32 count = lbl_804C53D0;
    for (s32 i = 0; i < count; i++) {
        u8* p = *(u8**)(pThis + 0x30D4) + i * 0x7C;
        *(u32*)p = 0;
        *(s8*)(p + 5) = -1;
        *(s8*)(p + 4) = -1;
    }
    *(u16*)(pThis + 0x311C) = count;
}

/**
 * @brief Creates the glove's trail effects
 */
extern "C" void fn_802E77B4(u8* pThis) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 2; j++) {
            const char* pName = (const char*)lbl_803C9260[i * 2 + j];
            u8* pDst = pThis + i * 0x10 + j * 4;
            void* p;

            p = ::operator new(0x80);
            if (p != NULL) {
                p = __ct__11RPSysEffectFPCcUlUl(p, pName, 0, 0);
            }
            *(void**)(pDst + 4) = p;

            p = ::operator new(0x80);
            if (p != NULL) {
                p = __ct__11RPSysEffectFPCcUlUl(p, pName, 0, 0);
            }
            *(void**)(pDst + 0xC) = p;
        }
    }

    u8* pMain = *(u8**)(pThis + 0x0);
    s32 type = *(s32*)(pMain + 0x14);

    void* p = ::operator new(0x80);
    if (p != NULL) {
        p = __ct__11RPSysEffectFPCcUlUl(
            p, (const char*)lbl_803C9288[type], 0, 0);
    }
    *(void**)(pThis + 0x54) = p;

    p = ::operator new(0x80);
    if (p != NULL) {
        p = __ct__11RPSysEffectFPCcUlUl(p, (const char*)(lbl_80390374 + 0x27C),
                                       0, 0);
    }
    *(void**)(pThis + 0x58) = p;

    p = ::operator new(0x80);
    if (p != NULL) {
        p = __ct__11RPSysEffectFPCcUlUl(p, (const char*)(lbl_80390374 + 0x28D),
                                       0, 0);
    }
    *(void**)(pThis + 0x5C) = p;

    p = ::operator new(0x80);
    if (p != NULL) {
        p = __ct__11RPSysEffectFPCcUlUl(p, (const char*)(lbl_80390374 + 0x29E),
                                       0, 0);
    }
    *(void**)(pThis + 0x60) = p;
}

/**
 * @brief Initialises the glove's fields
 */
extern "C" void fn_802E7A20(u8* pThis, u8* pArg) {
    *(u8**)(pThis + 0x0) = pArg;
    *(void**)(pThis + 0x3168) = lbl_803C9318;

    *(u32*)(pThis + 0x30D4) = 0;
    *(void**)(pThis + 0x3164) = lbl_803C9324;
    *(u32*)(pThis + 0x314C) = -1;
    *(u32*)(pThis + 0x3154) = -1;
    *(u32*)(pThis + 0x3150) = -1;
    *(u32*)(pThis + 0x3148) = -1;
    *(f32*)(pThis + 0x315C) = lbl_804C5030;
    *(f32*)(pThis + 0x3158) = lbl_804C5030;
    *(u32*)(pThis + 0x3160) = 0;

    for (int i = 4; i <= 0x28; i += 4) {
        *(u32*)(pThis + i) = 0;
    }

    *(u32*)(pThis + 0x54) = 0;
    *(u32*)(pThis + 0x5C) = 0;
    *(u32*)(pThis + 0x3120) = 0;
    *(u32*)(pThis + 0x3124) = 0;
    *(u16*)(pThis + 0x313C) = 0;
    *(u8*)(pThis + 0x3140) = 0;
    *(f32*)(pThis + 0x3144) = lbl_804C5030;
    *(u16*)(pThis + 0x313E) = 0;
}

/**
 * @brief Interpolates the glove's blend value from the game state
 */
extern "C" void fn_802E810C(void* pObj) {
    u8* p = (u8*)pObj;
    u16 start = *(u16*)(p + 0x184);
    u8* pState = *(u8**)(*(u8**)&lbl_804BF958 + 0xAC);
    s32 state = (s32)*(f32*)(pState + 0x8);

    if (state < start) {
        if ((f32)state > lbl_804C5078 && (f32)state < (f32)start) {
        }
    } else {
        u16 end = start + *(u16*)(p + 0x186);

        if (state > end) {
            *(u32*)(p + 0x1C4) |= 1;
        } else {
            f32 value;

            if ((f32)state <= (f32)start) {
                value = lbl_804C5078;
            } else if ((f32)state >= (f32)end) {
                value = lbl_804C507C;
            } else {
                value = ((f32)state - (f32)start) /
                        ((f32)end - (f32)start);
            }

            if (state == start) {
                *(u32*)(p + 0x1C4) |= 4;
            }
            if (value >= lbl_804C5090) {
                *(u32*)(p + 0x1C4) |= 2;
            }

            *(f32*)(p + 0x1B4) = value * value;
            *(f32*)(p + 0x194) =
                *(f32*)(p + 0xD8) * (lbl_804C507C - value) +
                *(f32*)(p + 0xBC) * value;
        }
    }

    fn_802E7CCC(pObj);
}

// Extern Functions
extern "C" void fn_802E8F4C(void* pMtx, u32 arg1, u8* pArg2, u8* pArg3,
                           f32 value);
extern "C" void CalcMatrix__11RPGrpCameraFv(void* pObj);

// Extern Data
extern f32 lbl_804C50DC;

/**
 * @brief Advances the glove's shadow blend timer
 */
extern "C" void fn_802E9494(void* pObj) {
    u8* p = (u8*)pObj;

    switch (*(s32*)(p + 0x178)) {
    case 0:
        break;
    case 1:
        if (*(u8*)(p + 0x218) == 0) {
            *(u32*)(p + 0x10C) = 0;

            *(f32*)(p + 0x20C) = *(f32*)(p + 0x20C) + lbl_804BDC30;

            if (*(f32*)(p + 0x20C) >= (f32) * (u16*)(p + 0x210)) {
                *(u32*)(p + 0x178) = 0;
                *(f32*)(p + 0x208) = lbl_804C50DC;
                *(f32*)(p + 0x20C) = (f32) * (u16*)(p + 0x210);
            } else {
                *(f32*)(p + 0x208) =
                    *(f32*)(p + 0x20C) / (f32) * (u16*)(p + 0x210);
            }

            f32 mtx[12];
            fn_802E8F4C(mtx, *(u32*)(p + 0x17C), p + 0x180, p + 0x1C4,
                        *(f32*)(p + 0x208));
            PSMTXCopy((const f32 (*)[4])mtx, (f32 (*)[4])(p + 0x60));
        }
        break;
    }

    *(u8*)(p + 0x218) = 0;
    CalcMatrix__11RPGrpCameraFv(p);
}

// Extern Functions
extern "C" u8* __ct__Q23EGG13ShadowTextureFUsUsUs(u8* pObj, u16 arg1, u16 arg2,
                                                  u16 arg3);
extern "C" void fn_801FFE98(u8* pObj);

// Extern Data
extern u8 lbl_803C9244[];
extern u8 lbl_803C4018[];
extern u8 lbl_804C5018[];
extern f32 lbl_804C500C;
extern f32 lbl_804C501C;
extern f32 lbl_804C5020;

/**
 * @brief Creates the glove's shadow texture
 */
extern "C" void fn_802E5920(u8* pThis, u8* pArg) {
    *(u8**)(pThis + 4) = pArg;
    *(void**)pThis = lbl_803C9244;
    *(u32*)(pThis + 0x24) = 0;
    *(u8*)(pThis + 0x28) = 0;
    *(u32*)(pThis + 0x2C) = 0;

    *(u8*)(pThis + 0x4C) = lbl_804C5018[0];
    *(u8*)(pThis + 0x4D) = lbl_804C5018[1];
    *(u8*)(pThis + 0x4E) = lbl_804C5018[2];
    *(u8*)(pThis + 0x4F) = lbl_804C5018[3];

    *(u32*)(pThis + 8) = 0;
    *(u32*)(pThis + 0xC) = 0;
    *(u32*)(pThis + 0x10) = 0;
    *(u32*)(pThis + 0x14) = 0;
    *(u32*)(pThis + 0x18) = 0;
    *(u32*)(pThis + 0x1C) = 0;

    u8* pTex = (u8*)::operator new(0x200);
    if (pTex != NULL) {
        pTex = __ct__Q23EGG13ShadowTextureFUsUsUs(pTex, 0xC8, 1, 6);
        *(void**)(pTex + 0x14) = lbl_803C4018;
    }
    *(u8**)(pThis + 0x20) = pTex;

    ((RPGrpShadowTexture*)pTex)->InitList();

    f32 f4 = lbl_804C5000;
    f32 f3 = lbl_804C4FD8;
    f32 f2 = lbl_804C501C;
    f32 f1 = lbl_804C5020;
    f32 f0 = lbl_804C500C;

    *(f32*)(pTex + 0x78) = f4;
    *(f32*)(pTex + 0x7C) = f3;
    *(f32*)(pTex + 0x80) = f4;
    *(f32*)(pTex + 0x74) = f2;
    *(u16*)(pTex + 0x70) |= 2;

    *(f32*)(pTex + 0xEC) = f1;
    *(f32*)(pTex + 0xF4) = f0;
    *(u8*)(pTex + 0xF0) = *(u8*)&f4;
    *(u8*)(pTex + 0xF8) = *(u8*)&f1;

    u8* pObj = (u8*)::operator new(0x14);
    if (pObj != NULL) {
        fn_801FFE98(pObj);
    }
    *(u8**)(pThis + 0x24) = pObj;
    *(u8**)(pThis + 0x2C) = (u8*)::operator new[](lbl_804C53D0);
}

// Extern Functions
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
extern "C" void fn_802DE5E4();

// Extern Data
extern u8 lbl_803C90AC[];
extern u8 lbl_804A9858[];
extern f32 lbl_804C50F4;
extern f32 lbl_804C511C;
extern f32 lbl_804C5188;
extern f32 lbl_804C5198;
extern f32 lbl_804C519C;

//! First 0x18 bytes of every static target below (the vptr follows it)
struct UnkTargetBase {
    f32 unk00; // at 0x00
    f32 unk04; // at 0x04
    f32 unk08; // at 0x08
    f32 unk0C; // at 0x0C
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
};

/**
 * @brief Constructs the five static targets registered by this unit
 */
extern "C" void fn_802EB6D8() {
    u8* pNode;
    UnkTargetBase* p;

    pNode = lbl_804A9858;
    p = (UnkTargetBase*)(pNode + 0xC);
    p->unk00 = lbl_804C50F0;
    *(u32*)((u8*)p + 0x18) = (u32)lbl_803C90AC;
    p->unk04 = lbl_804C50F0;
    p->unk08 = lbl_804C5198;
    p->unk0C = lbl_804C50F4;
    p->unk10 = lbl_804C50F4;
    p->unk14 = lbl_804C50F0;
    __register_global_object(p, (void*)fn_802DE5E4, pNode);

    p = (UnkTargetBase*)(pNode + 0x34);
    *(u32*)((u8*)p + 0x18) = (u32)lbl_803C90AC;
    p->unk00 = lbl_804C50F0;
    p->unk04 = lbl_804C50F0;
    p->unk08 = lbl_804C5188;
    p->unk0C = lbl_804C50F4;
    p->unk10 = lbl_804C50F0;
    p->unk14 = lbl_804C50F0;
    __register_global_object(p, (void*)fn_802DE5E4, pNode + 0x28);

    p = (UnkTargetBase*)(pNode + 0x5C);
    *(u32*)((u8*)p + 0x18) = (u32)lbl_803C90AC;
    p->unk00 = lbl_804C50F0;
    p->unk04 = lbl_804C50F0;
    p->unk08 = lbl_804C511C;
    p->unk0C = lbl_804C50F4;
    p->unk10 = lbl_804C50F4;
    p->unk14 = lbl_804C50F0;
    __register_global_object(p, (void*)fn_802DE5E4, pNode + 0x50);

    p = (UnkTargetBase*)(pNode + 0x84);
    *(u32*)((u8*)p + 0x18) = (u32)lbl_803C90AC;
    p->unk00 = lbl_804C50F0;
    p->unk04 = lbl_804C50F0;
    p->unk08 = lbl_804C50F0;
    p->unk0C = lbl_804C50F4;
    p->unk10 = lbl_804C50F0;
    p->unk14 = lbl_804C50F0;
    __register_global_object(p, (void*)fn_802DE5E4, pNode + 0x78);

    p = (UnkTargetBase*)(pNode + 0xAC);
    *(u32*)((u8*)p + 0x18) = (u32)lbl_803C90AC;
    p->unk00 = lbl_804C50F0;
    p->unk04 = lbl_804C50F0;
    p->unk08 = lbl_804C519C;
    p->unk0C = lbl_804C50F4;
    p->unk10 = lbl_804C50F4;
    p->unk14 = lbl_804C50F0;
    __register_global_object(p, (void*)fn_802DE5E4, pNode + 0xA0);
}

// Extern Data
extern void* spCurrent__13RPGrpRenderer;
extern u8 lbl_804C51A0;
extern u8 lbl_804C51A1;
extern u8 lbl_804C51A2;
extern u8 lbl_804C51A3;

//! Colour block stored at 0x68 of the object below
struct UnkGloveColor {
    u8 r; // at 0x0
    u8 g; // at 0x1
    u8 b; // at 0x2
    u8 a; // at 0x3
};

/**
 * @brief Resets the glove and its two sub-objects to their initial state
 */
extern "C" void fn_802EC618(u8* pThis) {
    u8* pMgr = *(u8**)(*(u8**)&lbl_804BF958 + 0x9C);
    f32 reset = lbl_804C51A8;
    s32 state;
    UnkGloveColor color;

    *(f32*)(pThis + 0x3C) = reset;

    *(u32*)(pThis + 0x48) = *(u32*)(*(u8**)(pMgr + 0x414) + 0xC0);
    *(u32*)(pThis + 0x4C) = 0;
    *(u32*)(pThis + 0x44) = 0;
    *(f32*)(pThis + 0x50) = reset;

    *(u32*)(pThis + 0x5C) = *(u32*)(*(u8**)(pMgr + 0x418) + 0xC0);
    *(u32*)(pThis + 0x60) = 0;
    *(u32*)(pThis + 0x58) = 0;

    state = *(s32*)(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC));

    switch (state) {
    case 5:
        fn_802EB834(pThis, 0);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
        fn_802EB834(pThis, 1);
        break;
    }

    pMgr = *(u8**)(*(u8**)&lbl_804BF958 + 0x9C);
    f32 value = lbl_804C51A8;

    RPGrpView* pView = *(RPGrpView**)((u8*)spCurrent__13RPGrpRenderer + 0x18);
    RPGrpCamera* pCamera =
        (RPGrpCamera*)(*(u32*)(*(u8**)(pMgr + 0x428) + 0x18));

    pView->AttachCamera(pCamera);

    *(u32*)(pThis + 0x10) = -1;
    *(u32*)(pThis + 0xC) = -1;
    *(f32*)(pThis + 0x18) = value;
    *(f32*)(pThis + 0x14) = value;
    *(u32*)(pThis + 0x1C) = 0;
    *(u32*)(pThis + 0x8) = 0;
    *(u32*)(pThis + 0x4) = 0;
    *(u8*)(pThis + 0x27) = 0xFF;
    *(u8*)(pThis + 0x26) = 0xFF;
    *(f32*)(pThis + 0x2C) = value;
    *(f32*)(pThis + 0x28) = value;
    *(u32*)(pThis + 0x30) = 0;
    *(u8*)(pThis + 0x25) = 0;
    *(u8*)(pThis + 0x24) = 0;
    *(f32*)(pThis + 0x38) = value;

    color.r = lbl_804C51A0;
    color.g = lbl_804C51A1;
    color.b = lbl_804C51A2;
    color.a = lbl_804C51A3;

    *(UnkGloveColor*)(pThis + 0x68) = color;
    *(u8*)(pThis + 0x6C) = 0;
    *(u16*)(pThis + 0x6E) = 0;
}

/**
 * @brief Selects the glove's state and enables the render objects it needs
 */
extern "C" void fn_802EB834(void* pObject, s32 state) {
    u8* pThis = (u8*)pObject;
    RPGrpRenderer* pRenderer;
    u8* pObj;
    u8* pEntry;
    u8* pData;
    u32 i;

    if (*(s32*)pThis == state) {
        return;
    }

    *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x14) + 0x4) &= 0xFFFE;
    *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x18) + 0x4) &= 0xFFFE;
    *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x1C) + 0x4) &= 0xFFFE;
    *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x20) + 0x4) &= 0xFFFE;
    *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x24) + 0x4) &= 0xFFFE;
    *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x28) + 0x4) &= 0xFFFE;
    *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x2C) + 0x4) &= 0xFFFE;
    *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x30) + 0x4) &= 0xFFFE;

    *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x30) + 0x4) |= 1;

    switch (state) {
    case 0:
        *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x14) + 0x4) |= 1;
        break;
    case 2:
        pRenderer = RPGrpRenderer::GetCurrent();

        for (i = 0; i < 2; i++) {
            pData = *(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + 0x428);
            pEntry = *(u8**)(pData + 0x1C + (u8)i * 4);

            pRenderer->GetView((u8)(i + 3))->AttachCamera((RPGrpCamera*)pEntry);

            // the call above may replace the camera list, so read it again
            pData = *(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + 0x428);
            pEntry = *(u8**)(pData + 0x1C + (u8)i * 4);
            *(u32*)(pEntry + 0x214) =
                *(u32*)((u8*)pRenderer->GetView((u8)(i + 3)) + 0x10);
        }
        break;
    case 3:
        *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x18) + 0x4) |= 1;
        *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x1C) + 0x4) |= 1;

        pObj = *(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x1C);
        ((RPGrpView*)pObj)->AttachCamera(*(RPGrpCamera**)(pThis + 0x40));

        *(u32*)(pThis + 0x44) = *(u32*)(*(u8**)&lbl_804BF958 + 0xE0);
        *(u32*)(*(u8**)(pThis + 0x48) + 0x214) = *(u32*)(pThis + 0x44);
        break;
    case 4:
        *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x20) + 0x4) |= 1;
        *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x24) + 0x4) |= 1;
        *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x28) + 0x4) |= 1;
        *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x2C) + 0x4) |= 1;

        pObj = *(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x20);
        ((RPGrpView*)pObj)->AttachCamera(*(RPGrpCamera**)(pThis + 0x40));

        *(u32*)(pThis + 0x44) = *(u32*)(*(u8**)&lbl_804BF958 + 0xE4);
        *(u32*)(*(u8**)(pThis + 0x48) + 0x214) = *(u32*)(pThis + 0x44);

        pObj = *(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x24);
        ((RPGrpView*)pObj)->AttachCamera(*(RPGrpCamera**)(pThis + 0x54));

        *(u32*)(pThis + 0x58) = *(u32*)(*(u8**)&lbl_804BF958 + 0xE8);
        *(u32*)(*(u8**)(pThis + 0x5C) + 0x214) = *(u32*)(pThis + 0x58);
        break;
    case 5:
        *(u16*)(*(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x1C) + 0x4) |= 1;

        pObj = *(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x1C);
        ((RPGrpView*)pObj)->AttachCamera(*(RPGrpCamera**)(pThis + 0x40));

        *(u32*)(pThis + 0x44) = *(u32*)(*(u8**)&lbl_804BF958 + 0xE0);
        *(u32*)(*(u8**)(pThis + 0x48) + 0x214) = *(u32*)(pThis + 0x44);
        break;
    }

    *(s32*)pThis = state;
}

// Extern Functions
extern "C" char lbl_803980A8[];
extern "C" char lbl_8039808C[];
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);

// Extern Data
extern f32 lbl_804C51B0;
extern f32 lbl_804C51B4;
extern f32 lbl_804C51B8;
extern f32 lbl_804C51BC;

/**
 * @brief Blends the sub-object's matrix towards its target and updates the
 * camera
 */
extern "C" void fn_802EBC20(void* pObj, s32 index) {
    u8* p = (u8*)pObj + index * 0x14;

    if (*(u32*)(p + 0x44) == 0) {
        return;
    }

    nw4r::math::MTX34 mtx;
    nw4r::math::QUAT q1;
    nw4r::math::QUAT q0;
    nw4r::math::QUAT q2;
    nw4r::math::VEC3 vec;
    f32 cosA, sinA;
    f32 cosB, sinB;
    u8* pSrc;
    u8* pDst;
    u8* pCam;
    f32 angle;
    f32 t;
    f32 s;

    pSrc = *(u8**)(p + 0x48);
    pDst = *(u8**)(p + 0x4C);

    if (pDst != NULL && *(f32*)(p + 0x3C) > lbl_804C51A8) {
        t = *(f32*)(p + 0x3C);

        f32 d = t - lbl_804C51A8;
        f32 u = d / lbl_804C51AC;
        f32 u2 = u * u;
        f32 a = u2 - u;
        f32 b = lbl_804C51A8 * a + lbl_804C51A8;
        f32 c = (u + u) * a - u2;
        f32 e = c * lbl_804C51B0 + lbl_804C51A8;

        s = e - d * (u * lbl_804C51A8 - (lbl_804C51A8 * a + b));

        if (s == lbl_804C51A8) {
            PSMTXCopy((const f32 (*)[4])((void*)pSrc),
                      (f32 (*)[4])((void*)&mtx));
        } else if (s == lbl_804C51AC) {
            PSMTXCopy((const f32 (*)[4])((void*)pDst),
                      (f32 (*)[4])((void*)&mtx));
        } else {
            vec.z = (lbl_804C51AC - s) * *(f32*)(pSrc + 0x2C) +
                    s * *(f32*)(pDst + 0x2C);
            vec.y = (lbl_804C51AC - s) * *(f32*)(pSrc + 0x1C) +
                    s * *(f32*)(pDst + 0x1C);
            vec.x = (lbl_804C51AC - s) * *(f32*)(pSrc + 0x0C) +
                    s * *(f32*)(pDst + 0x0C);

            C_QUATMtx((Quaternion*)&q0, (const f32 (*)[4])((void*)pSrc));
            C_QUATMtx((Quaternion*)&q1, (const f32 (*)[4])((void*)pDst));
            C_QUATSlerp((const Quaternion*)&q0, (const Quaternion*)&q1,
                        (Quaternion*)&q2, s);
            PSMTXQuat((f32 (*)[4])((void*)&mtx), (const Quaternion*)&q2);

            mtx[0][3] = vec.x;
            mtx[1][3] = vec.y;
            mtx[2][3] = vec.z;
        }

        angle = *(f32*)(pSrc + 0x21C) * (lbl_804C51AC - t) +
                *(f32*)(pDst + 0x21C) * t;

        pCam = *(u8**)(p + 0x44);

        if (*(f32*)(pCam + 0x10) != angle) {
            if (!(lbl_804C51A8 < angle && angle < lbl_804C51B4)) {
                system_halt((char*)lbl_803980A8, 0x187, (char*)lbl_8039808C);
            }

            *(f32*)(pCam + 0x10) = angle;

            nw4r::math::SinCosFIdx(&sinA, &cosA,
                                   angle * lbl_804C51B8 * lbl_804C51BC);
            *(f32*)(pCam + 0x14) = sinA / cosA;
        }
    } else {
        PSMTXCopy((const f32 (*)[4])((void*)pSrc), (f32 (*)[4])((void*)&mtx));

        angle = *(f32*)(pSrc + 0x21C);

        pCam = *(u8**)(p + 0x44);

        if (*(f32*)(pCam + 0x10) != angle) {
            if (!(lbl_804C51A8 < angle && angle < lbl_804C51B4)) {
                system_halt((char*)lbl_803980A8, 0x187, (char*)lbl_8039808C);
            }

            *(f32*)(pCam + 0x10) = angle;

            nw4r::math::SinCosFIdx(&sinB, &cosB,
                                   angle * lbl_804C51B8 * lbl_804C51BC);
            *(f32*)(pCam + 0x14) = sinB / cosB;
        }
    }

    PSMTXCopy((const f32 (*)[4])((void*)&mtx),
              (f32 (*)[4])((void*)(*(u8**)(p + 0x40) + 0x60)));
    CalcMatrix__11RPGrpCameraFv(*(u8**)(p + 0x40));
}

// Extern Functions
extern "C" s32 fn_802CE34C(void* pObj);
extern "C" u32 __cvt_fp2unsigned(f32 value);

// Extern Data
extern u8 lbl_804C51A4[];
extern f32 lbl_804C51C0;
extern f32 lbl_804C51C4;

/**
 * @brief Per-frame state machine of the glove
 */
extern "C" void fn_802EBF18(u8* pThis) {
    u8* pSub;
    s32 pending;
    f32 t;
    f32 v;
    f32 count;
    f32 ratio;

    pending = *(s32*)(pThis + 0x8);
    *(f32*)(pThis + 0x18) = *(f32*)(pThis + 0x14);

    if (pending != -1) {
        if (pending != *(s32*)(pThis + 0x4)) {
            *(s32*)(pThis + 0xC) = *(s32*)(pThis + 0x4);
            *(s32*)(pThis + 0x4) = pending;
        }
        *(s32*)(pThis + 0x8) = -1;
    }

    if (*(s32*)(pThis + 0x4) != *(s32*)(pThis + 0xC)) {
        *(s32*)(pThis + 0x10) = *(s32*)(pThis + 0xC);
        *(f32*)(pThis + 0x18) = lbl_804C51A8;
        *(f32*)(pThis + 0x14) = lbl_804C51A8;
        *(s32*)(pThis + 0x1C) = 0;
    } else {
        *(f32*)(pThis + 0x14) = *(f32*)(pThis + 0x14) + lbl_804C51AC;
    }

    t = *(f32*)(pThis + 0x14);
    *(s32*)(pThis + 0xC) = *(s32*)(pThis + 0x4);

    v = (f32)(s32)t * lbl_804BDC30;
    *(f32*)(pThis + 0x38) = v;

    if (v == lbl_804C51A8) {
        *(u8*)(pThis + 0x27) = 0xFF;
        *(u8*)(pThis + 0x26) = 0xFF;
        *(f32*)(pThis + 0x2C) = lbl_804C51A8;
        *(f32*)(pThis + 0x28) = lbl_804C51A8;
        *(u32*)(pThis + 0x30) = 0;
        *(u8*)(pThis + 0x25) = 0;
        *(u8*)(pThis + 0x24) = 0;
    }

    if (*(f32*)(pThis + 0x38) == lbl_804C51A8 &&
        *(s32*)(pThis + 0x4) != 0) {
        *(u8*)(pThis + 0x6C) = 0;
    } else {
        s32 flag = 0;

        if (*(s32*)(pThis + 0x8) == 0 || *(s32*)(pThis + 0x4) == 0) {
            flag = 1;
        }

        *(u8*)(pThis + 0x6C) = (*(u8*)(pThis + 0x6C) | flag) != 0;
    }

    u8 cur = *(u8*)(pThis + 0x25);

    *(f32*)(pThis + 0x2C) = *(f32*)(pThis + 0x28);

    if (cur != 0xFF) {
        if (cur != *(u8*)(pThis + 0x24)) {
            *(u8*)(pThis + 0x26) = *(u8*)(pThis + 0x24);
            *(u8*)(pThis + 0x24) = cur;
        }
        *(u8*)(pThis + 0x25) = 0xFF;
    }

    if (*(u8*)(pThis + 0x24) != *(u8*)(pThis + 0x26)) {
        *(u8*)(pThis + 0x27) = *(u8*)(pThis + 0x26);
        *(f32*)(pThis + 0x2C) = lbl_804C51A8;
        *(f32*)(pThis + 0x28) = lbl_804C51A8;
        *(u32*)(pThis + 0x30) = 0;
    } else {
        *(f32*)(pThis + 0x28) = *(f32*)(pThis + 0x28) + lbl_804C51AC;
    }

    *(u8*)(pThis + 0x26) = *(u8*)(pThis + 0x24);

    switch (*(s32*)(pThis + 0x4)) {
    case 1:
        if (*(f32*)(pThis + 0x38) == lbl_804C51A8) {
            *(f32*)(pThis + 0x3C) = lbl_804C51AC;
            fn_802EB834(pThis, 2);
            *(u32*)(*(u8**)&lbl_804BF958 + 0xFC) = 0;

            pSub = *(u8**)(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) +
                                   0x428) +
                           0x1C);
            *(u16*)(pSub + 0x226) = 1;
            *(u16*)(pSub + 0x23C) = 0;

            pSub = *(u8**)(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) +
                                   0x428) +
                           0x20);
            *(u16*)(pSub + 0x226) = 1;
            *(u16*)(pSub + 0x23C) = 0;
        }
        break;
    case 2:
    case 3:
        pSub = *(u8**)(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + 0x428) +
                       0x10);

        if (*(f32*)(pThis + 0x38) == lbl_804C51A8) {
            *(u8**)(pThis + 0x4C) = pSub;
            *(f32*)(pThis + 0x3C) = lbl_804C51AC;
            *(u16*)(pSub + 0x226) = 1;
            *(u16*)(pSub + 0x23C) = 0;

            fn_802EB834(pThis, 3);
            *(u32*)(*(u8**)&lbl_804BF958 + 0xFC) = 0;
        } else if (*(u16*)(pSub + 0x22A) == 1 &&
                   *(u16*)(pSub + 0x23C) == 0) {
            *(s32*)(pThis + 0x8) = 0;
        }
        break;
    case 4:
        if (*(f32*)(pThis + 0x38) == lbl_804C51A8) {
            if (*(s32*)(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC)) == 1) {
                fn_802EB834(pThis, 4);
            } else {
                fn_802EB834(pThis, 3);
            }

            *(u32*)(*(u8**)&lbl_804BF958 + 0xFC) = 1;
            *(f32*)(pThis + 0x3C) = lbl_804C51A8;
            *(f32*)(pThis + 0x50) = lbl_804C51A8;
        }

        *(s32*)(pThis + 0x8) = 0;
        break;
    case 7:
        pSub = *(u8**)(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + 0x428) +
                       0x10);

        if (*(f32*)(pThis + 0x38) == lbl_804C51A8) {
            fn_802EB834(pThis, 3);
            *(u32*)(*(u8**)&lbl_804BF958 + 0xFC) = 0;

            *(u16*)(pSub + 0x226) = 2;
            *(u16*)(pSub + 0x23C) = 0;
            *(u8**)(pThis + 0x4C) = pSub;
            *(f32*)(pThis + 0x3C) = lbl_804C51AC;
        }

        if (*(u16*)(pSub + 0x22A) == 2 && *(u16*)(pSub + 0x23C) == 0) {
            *(s32*)(pThis + 0x8) = 0;
        }
        break;
    case 8:
        fn_802EBB34(pThis);
        break;
    case 9:
        pSub = *(u8**)(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + 0x428) +
                       0x10);

        if (*(f32*)(pThis + 0x38) == lbl_804C51A8) {
            fn_802EB834(pThis, 3);
            *(u32*)(*(u8**)&lbl_804BF958 + 0xFC) = 0;

            *(u8**)(pThis + 0x4C) = pSub;
            *(f32*)(pThis + 0x3C) = lbl_804C51AC;
            *(u16*)(pSub + 0x226) = 5;
            *(u16*)(pSub + 0x23C) = 0;
        } else if (*(u16*)(pSub + 0x224) == 0) {
            *(s32*)(pThis + 0x8) = 0;
        }
        break;
    case 10:
        pSub = *(u8**)(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + 0x428) +
                       0x10);

        if (*(f32*)(pThis + 0x38) == lbl_804C51A8) {
            fn_802EB834(pThis, 3);

            *(u16*)(pSub + 0x226) = 8;
            *(u16*)(pSub + 0x23C) = 0;
            *(u32*)(*(u8**)&lbl_804BF958 + 0xFC) = 0;
            *(u8**)(pThis + 0x4C) = pSub;
            *(f32*)(pThis + 0x3C) = lbl_804C51AC;
        }
        break;
    case 11:
        pSub = *(u8**)(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + 0x428) +
                       0x14);

        if (*(f32*)(pThis + 0x38) == lbl_804C51A8) {
            fn_802EB834(pThis, 3);

            *(u16*)(pSub + 0x226) =
                lbl_804C51A4[*(u8*)(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC) +
                                    0xD5)];
            *(u16*)(pSub + 0x23C) = 0;
            *(u32*)(*(u8**)&lbl_804BF958 + 0xFC) = 0;
            *(u8**)(pThis + 0x4C) = pSub;
            *(f32*)(pThis + 0x3C) = lbl_804C51AC;
        } else {
            *(s32*)(pThis + 0x8) = 0;
        }
        break;
    case 12:
        pSub = *(u8**)(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0x9C) + 0x428) +
                       0x10);

        if (*(f32*)(pThis + 0x38) == lbl_804C51A8) {
            fn_802EB834(pThis, 5);

            *(u16*)(pSub + 0x226) = 9;
            *(u16*)(pSub + 0x23C) = 0;
            *(u32*)(*(u8**)&lbl_804BF958 + 0xFC) = 0;
            *(u8**)(pThis + 0x4C) = pSub;
            *(f32*)(pThis + 0x3C) = lbl_804C51AC;
        } else if (*(u16*)(pSub + 0x22A) == 9 && *(u16*)(pSub + 0x23C) == 0) {
            *(s32*)(pThis + 0x8) = 0;
        }
        break;
    case 13:
        if (*(f32*)(pThis + 0x38) == lbl_804C51A8) {
            fn_802EB834(pThis, 3);
            *(u32*)(*(u8**)&lbl_804BF958 + 0xFC) = 1;
            *(f32*)(pThis + 0x3C) = lbl_804C51A8;
        }

        *(s32*)(pThis + 0x8) = 0;
        break;
    }

    if (fn_802CE34C(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC)) != 0) {
        if (__cvt_fp2unsigned(
                *(f32*)(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC) + 0x8)) != 0) {
            u32 n = *(u16*)(pThis + 0x6E) + 1;

            *(u16*)(pThis + 0x6E) = n;

            if ((u16)n >= 0x3C) {
                *(u16*)(pThis + 0x6E) = 0x3C;
            }
        } else {
            *(u16*)(pThis + 0x6E) = 0;
        }
    } else if (*(s16*)(pThis + 0x6E) != 0) {
        *(u16*)(pThis + 0x6E) = *(u16*)(pThis + 0x6E) - 1;
    }

    count = (f32) * (u16*)(pThis + 0x6E);
    ratio = lbl_804C51A8;

    if (count != lbl_804C51A8) {
        if (count >= lbl_804C51C0) {
            ratio = lbl_804C51AC;
        } else {
            ratio = (count - lbl_804C51A8) / lbl_804C51C0;
        }
    }

    *(f32*)(*(u8**)(*(u8**)(*(u8**)&lbl_804BF958 + 0xC0) + 0x10) + 0x20) =
        lbl_804C51C4 * ratio;

    if (*(u8**)(pThis + 0x48) != NULL) {
        *(u32*)(*(u8**)(pThis + 0x48) + 0x214) = *(u32*)(pThis + 0x44);
    }
    if (*(u8**)(pThis + 0x4C) != NULL) {
        *(u32*)(*(u8**)(pThis + 0x4C) + 0x214) = *(u32*)(pThis + 0x44);
    }
    if (*(u8**)(pThis + 0x5C) != NULL) {
        *(u32*)(*(u8**)(pThis + 0x5C) + 0x214) = *(u32*)(pThis + 0x58);
    }
    if (*(u8**)(pThis + 0x60) != NULL) {
        *(u32*)(*(u8**)(pThis + 0x60) + 0x214) = *(u32*)(pThis + 0x58);
    }
}

// Extern Functions
extern "C" void fn_801C739C(void* pObj);

// Extern Data
extern f32 lbl_804C5178;
extern f32 lbl_804C517C;
extern f32 lbl_804C5180;
extern f32 lbl_804C5184;
extern f32 AXIS_YP__12RPUtlDohMath[3];

//! Three-component vector (temporary)
struct UnkVec3T {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Initialises the glove's transform and axis vectors
 */
extern "C" void fn_802EAFA4(void* pObj) {
    u8* p = (u8*)pObj;
    s32 state;

    ((void (*)(u8*))fn_802E958C)((u8*)pObj);

    UnkVec3T tgt;
    UnkVec3T rot;

    tgt.x = lbl_804C50F0;
    tgt.y = lbl_804C5178;
    tgt.z = lbl_804C50F0;
    rot.x = lbl_804C517C;
    rot.y = lbl_804C50F0;
    rot.z = lbl_804C50F0;
    *(u32*)(p + 0x10C) = 3;
    *(UnkVec3T*)(p + 0xCC) = tgt;
    *(UnkVec3T*)(p + 0xD8) = rot;
    *(f32*)(p + 0xE4) = lbl_804C5180;
    CalcMatrix__11RPGrpCameraFv(pObj);

    *(u32*)(p + 0x10C) = 2;
    fn_801C739C(p + 0x4A8);
    fn_801C739C(p + 0x4B4);
    fn_801C739C(p + 0x4C0);

    *(f32*)(p + 0x280) = lbl_804C50F0;
    *(f32*)(p + 0x284) = lbl_804C50F0;
    *(f32*)(p + 0x234) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(p + 0x238) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(p + 0x23C) = VEC3_ZERO__12RPUtlDohMath[2];
    *(f32*)(p + 0x270) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(p + 0x274) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(p + 0x278) = VEC3_ZERO__12RPUtlDohMath[2];
    *(f32*)(p + 0x400) = lbl_804C50F4;
    *(f32*)(p + 0x3FC) = lbl_804C50F4;
    *(f32*)(p + 0x230) = lbl_804C50F0;
    *(f32*)(p + 0x22C) = lbl_804C50F0;
    *(f32*)(p + 0x228) = lbl_804C50F0;

    state = *(s32*)(*(u8**)(*(u8**)&lbl_804BF958 + 0xAC));
    switch (state) {
    case 2:
        *(u8**)(p + 0x3F8) = p + 0x300;
        break;
    case 3:
        *(u8**)(p + 0x3F8) = p + 0x350;
        break;
    case 4:
        *(u8**)(p + 0x3F8) = p + 0x3A0;
        break;
    default:
        *(u8**)(p + 0x3F8) = p + 0x2B0;
        break;
    }

    PSMTXIdentity((f32(*)[4])(p + 0x240));
    *(f32*)(p + 0x27C) = lbl_804C50F0;
    *(f32*)(p + 0x404) = lbl_804C50F0;
    *(f32*)(p + 0x448) = lbl_804C50F0;
    *(f32*)(p + 0x21C) =
        (sTVMode__Q23EGG6Screen == 0) ? lbl_804C5184 : lbl_804C5188;

    *(f32*)(p + 0x454) = AXIS_YP__12RPUtlDohMath[0];
    *(f32*)(p + 0x458) = AXIS_YP__12RPUtlDohMath[1];
    *(f32*)(p + 0x45C) = AXIS_YP__12RPUtlDohMath[2];
    *(f32*)(p + 0x49C) = AXIS_ZP__12RPUtlDohMath[0];
    *(f32*)(p + 0x4A0) = AXIS_ZP__12RPUtlDohMath[1];
    *(f32*)(p + 0x4A4) = AXIS_ZP__12RPUtlDohMath[2];
    *(f32*)(p + 0x478) = AXIS_ZP__12RPUtlDohMath[0];
    *(f32*)(p + 0x47C) = AXIS_ZP__12RPUtlDohMath[1];
    *(f32*)(p + 0x480) = AXIS_ZP__12RPUtlDohMath[2];
    *(f32*)(p + 0x484) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(p + 0x488) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(p + 0x48C) = VEC3_ZERO__12RPUtlDohMath[2];
    *(f32*)(p + 0x460) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(p + 0x464) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(p + 0x468) = VEC3_ZERO__12RPUtlDohMath[2];
    *(f32*)(p + 0x490) = AXIS_YP__12RPUtlDohMath[0];
    *(f32*)(p + 0x494) = AXIS_YP__12RPUtlDohMath[1];
    *(f32*)(p + 0x498) = AXIS_YP__12RPUtlDohMath[2];
    *(f32*)(p + 0x46C) = AXIS_YP__12RPUtlDohMath[0];
    *(f32*)(p + 0x470) = AXIS_YP__12RPUtlDohMath[1];
    *(f32*)(p + 0x474) = AXIS_YP__12RPUtlDohMath[2];
    *(f32*)(p + 0x43C) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(p + 0x440) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(p + 0x444) = VEC3_ZERO__12RPUtlDohMath[2];
    *(f32*)(p + 0x424) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(p + 0x428) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(p + 0x42C) = VEC3_ZERO__12RPUtlDohMath[2];
    *(f32*)(p + 0x430) = AXIS_YP__12RPUtlDohMath[0];
    *(f32*)(p + 0x434) = AXIS_YP__12RPUtlDohMath[1];
    *(f32*)(p + 0x438) = AXIS_YP__12RPUtlDohMath[2];
    *(f32*)(p + 0x40C) = lbl_804C50F0;
    *(f32*)(p + 0x408) = lbl_804C50F0;
    *(f32*)(p + 0x414) = lbl_804C50F0;
    *(f32*)(p + 0x410) = lbl_804C50F0;
    *(f32*)(p + 0x44C) = lbl_804C50F0;
    *(f32*)(p + 0x418) = lbl_804C50F0;
    *(f32*)(p + 0x41C) = lbl_804C50F0;
    *(f32*)(p + 0x420) = lbl_804C50F0;
}

// Extern Data
extern f32 lbl_804C50F8;
extern f32 lbl_804C50FC;
extern f32 lbl_804C5100;
extern f32 lbl_804C5104;
extern f32 lbl_804A9904[7];

// TODO(fork): 91.73% registers: retail keeps the lerp constant and the 0/1 clamp bounds live in f31
// (frame 0x50 against our 0x40) and multiplies by the 1.0f symbol; our allocation runs out of them.
/**
 * @brief Computes the glove's blend factor and stores it as a byte
 */
extern "C" void fn_802E9774(void* pObj, u8* pOut) {
    u8* p = (u8*)pObj;
    u8* base;
    f32 vec[3];
    nw4r::math::VEC3 dotVec;
    f32 z;
    f32 lo;
    f32 hi;
    f32 t;
    f32 u;
    f32 u2;
    f32 h;
    f32 s;
    f32 angle;
    f32 dot;
    f32 r;
    f32 blend;
    f32 m;

    base = (u8*)((u32 (*)())fn_802E996C)();
    PSMTXMultVec(
        (const f32(*)[4])base,
        (const Vec*)(*(u8**)(*(u8**)(*(u8**)(p + 0x220) + 0xE0) + 0x140) + 0x68),
        (Vec*)vec);

    z = -vec[2];
    lo = *(f32*)(p + 0x3F0);
    hi = *(f32*)(p + 0x3F4);
    if (z <= lo) {
        t = lbl_804C50F0;
    } else if (z >= hi) {
        t = lbl_804C50F4;
    } else {
        t = (z - lo) / (hi - lo);
    }

    u = (*(f32*)(p + 0x418) - lbl_804A9904[0]) /
        (lbl_804A9904[3] - lbl_804A9904[0]);
    u2 = u * u;
    {
        f32 a;
        f32 b;
        f32 c;
        f32 d;
        f32 e;
        f32 f;

        h = u2 - u;
        a = lbl_804A9904[2] * h + lbl_804A9904[2];
        b = (u + u) * h - u2;
        c = lbl_804A9904[5] * h + a;
        d = b * (lbl_804A9904[1] - lbl_804A9904[4]) + lbl_804A9904[1];
        e = u * lbl_804A9904[2] - c;
        f = d - *(f32*)(p + 0x418) * e;
        m = lbl_804C50F4 - f;
        s = *(f32*)(p + 0x404) * m + lbl_804C50F4 * f;
    }

    if (s < lbl_804C50F0) {
        s = lbl_804C50F0;
    } else if (s > lbl_804C50F4) {
        s = lbl_804C50F4;
    }

    dotVec.x = *(f32*)(*(u8**)(p + 0x220) + 0x124);
    dotVec.y = *(f32*)(*(u8**)(p + 0x220) + 0x134);
    dotVec.z = *(f32*)(*(u8**)(p + 0x220) + 0x144);
    dot = nw4r::math::VEC3Dot(&dotVec, (const nw4r::math::VEC3*)(base + 0x100));

    angle = *(f32*)(p + 0x408);
    blend = s * (1 - angle) + lbl_804C50F0 * angle;

    if (dot <= lbl_804C50F8) {
        r = lbl_804C50F0;
    } else if (dot >= lbl_804C5100) {
        r = lbl_804C50F4;
    } else {
        r = (dot - lbl_804C50F8) / lbl_804C50FC;
    }

    m = (lbl_804C50F4 - r) * blend + lbl_804C50F4 * r;
    m = m * (lbl_804C50F4 - t) + lbl_804C50F4 * t;
    *pOut = (u8)(s32)(lbl_804C5104 * m);
}

