#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

// Extern Functions
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_802752AC(void* pObj);
extern "C" void fn_8025E4CC(void* pObj, int arg1, f32 f1, f32 f2);
extern "C" void fn_802713E0(RPBsbAreaHit* pObj, RPBsbField* pArg, f32 value);
extern "C" void fn_80271294(RPBsbAreaHit* pObj, RPBsbField* pArg, f32 value);
extern "C" void fn_80257418(f32* pOut, void* pArg, int arg2);
extern "C" void fn_801BEB18(f32 (*pMtx)[4]);
extern "C" void fn_801BEB00(f32 (*pMtx)[4], f32 f1, f32 f2, f32 f3);

// Extern Data
extern f32 lbl_804BE340;
extern f32 lbl_804C3838;
extern f32 lbl_804C3868;
extern f32 lbl_804C386C;
extern f32 lbl_804C3864;
extern f32 lbl_804BE344;
extern f32 lbl_804BE348;
extern f32 lbl_804A7A24[3];

// Extern Functions
extern "C" void fn_80256850();
extern "C" void __register_global_object(void* pObj, void* pFn, void* pBase, int size);
extern "C" s32 fn_80256B7C(s32 value, RPBsbFieldData2* pStatic, RPBsbField* pArg);
extern "C" void fn_802531C8(RPBsbField* pArg, int arg);

// Extern Data
extern s32 lbl_804BE350;
extern s32 lbl_804BE34C;
extern s8 lbl_804BF811;
extern s8 lbl_804BF810;
extern RPBsbFieldData2 lbl_804A7A68;
extern RPBsbFieldData2 lbl_804A7A40;
extern u8 lbl_804A7A58[];
extern u8 lbl_804A7A30[];


// Extern Functions
extern "C" void fn_801BFD48(void* pObj, int arg1, int arg2);
extern "C" void fn_80278AF4(void* pObj, int arg1);
extern "C" void fn_80268954(void* pObj);
extern "C" void fn_80271908(f32* pDst, void* pSrc);
extern "C" void fn_80254AD0(f32* pOut, void* pArg);
extern "C" void fn_80253060(f32* pOut, void* pArg);
extern "C" void fn_80275810(void* pObj, void* pArg);
extern "C" void fn_80257418(f32* pOut, void* pArg, int arg2);
extern "C" void fn_80257444(f32* pOut, void* pArg, int arg2);
extern "C" void fn_801F8E04(void* pObj);
extern "C" u8* fn_801BEBC0();
extern "C" void fn_801F8E7C(void* pObj, void* pArg);
extern "C" RPBsbAreaHitTarget* fn_80269DF4(RPBsbAreaHitTarget* pObj);
extern "C" void fn_802591CC(RPBsbAreaHitTarget* pObj, int arg1, int arg2);
extern "C" void fn_802591F4(RPBsbAreaHitTarget* pObj);
extern "C" void fn_802589B8(RPBsbAreaHitTarget* pObj, void* pArg);
extern "C" void fn_8026DFB0(void* pObj, RPBsbAreaHitTarget* pArg);
extern "C" void fn_801BEB18(f32 (*pMtx)[4]);
extern "C" void fn_801BEB00(f32 (*pMtx)[4], f32 f1, f32 f2, f32 f3);

/**
 * @brief Object holding rendering state at offset 0xEC
 */
struct Unk71ADCEC {
    u8 pad_00[0x1C]; // at 0x0
    u32 mUnk1C;      // at 0x1C
    u8 pad_20[0xC];  // at 0x20
    u32 mUnk2C;      // at 0x2C
    u32 mUnk30;      // at 0x30
};

/**
 * @brief Object holding a pointer to an object with a flag at offset 0x5C
 */
struct Unk71ADC100 {
    u8* mp0; // at 0x0
};

/**
 * @brief Object holding a member at offset 0x274
 */
struct Unk71ADC108 {
    u8 pad_00[0x274]; // at 0x0
    u32 mUnk274;     // at 0x274
};

/**
 * @brief Object holding the state used by fn_80271ADC
 */
struct Unk71ADC {
    u8 pad_00[0xEC];         // at 0x0
    Unk71ADCEC* mpEC;        // at 0xEC
    u8 pad_F0[0x10];         // at 0xF0
    Unk71ADC100* mp100;      // at 0x100
    u32 mUnk104;             // at 0x104
    Unk71ADC108* mp108;      // at 0x108
    Unk71ADC108* mp10C;      // at 0x10C
    u8 pad_110[0x8];         // at 0x110
    void* mp118;             // at 0x118
    void* mp11C;             // at 0x11C
    void* mp120;             // at 0x120
};

// Extern Functions
extern "C" void fn_80268754(void* pObj);

/**
 * @brief Creates and wires the target at offset 0x11C
 *
 * @param pObj Object
 */
extern "C" void fn_80271B7C(RPBsbAreaHit* pObj) {
    void* p = lbl_804BF730->mpUnk90;

    fn_801F8E04(p);
    void* q = fn_801BEBC0();
    fn_801F8E7C(p, q);

    RPBsbAreaHitTarget* r = (RPBsbAreaHitTarget*)::operator new(0x498);

    if (r != NULL) {
        r = fn_80269DF4(r);
    }

    pObj->mpUnk11C = r;
    pObj->mpUnk11C->mUnk38 = (u32)q;
    pObj->mpUnk11C->mUnk34 = 1;
    fn_802591CC(pObj->mpUnk11C, 1, -1);
    pObj->mpUnk11C->mUnk114 = 1;
    fn_802591F4(pObj->mpUnk11C);
    pObj->mpUnk11C->unk24();
    fn_802589B8(pObj->mpUnk11C, pObj->mpUnk12C[1]);
    fn_8026DFB0(pObj->mpUnk12C[1], pObj->mpUnk11C);
    pObj->mpUnk12C[0]->mpUnk10 = pObj->mpUnk11C;
}

/**
 * @brief Initializes the rendering state of this object
 */
extern "C" void fn_80271ADC(Unk71ADC* pObj) {
    fn_801BFD48((u8*)pObj->mp108 + 0x2C, 0x4000, 0);

    pObj->mp108->mUnk274 = (u32)pObj->mp120;
    fn_80278AF4(pObj->mp108, 3);

    fn_801BFD48((u8*)pObj->mp10C + 0x2C, 0x4000, 0);
    fn_80268954(pObj->mp118);

    u8* pUnk = pObj->mp100->mp0;
    pUnk[0x5C] = 1;

    pObj->mpEC->mUnk1C = (u32)pObj->mp118;
    pObj->mpEC->mUnk30 = pObj->mUnk104;
    pObj->mpEC->mUnk2C = (u32)pUnk;
}

/**
 * @brief Calls the virtual function of every target and selects one
 *
 * @param pObj Object
 * @param index Target to select
 */
extern "C" void fn_80271A50(RPBsbAreaHit* pObj, int index) {
    for (int i = 0; i < 4; i++) {
        pObj->mpUnk124[i].unk2C();
    }

    pObj->mpUnk120 = &pObj->mpUnk124[index];
    pObj->mpUnk120->mpUnk2B4 = pObj->mpUnk11C;
}

/**
 * @brief Activates the object when it is inside the view bounds
 *
 * @param arg0 Argument object
 * @param pObj Object
 * @param pArg Argument object
 * @param pArg2 Argument
 */
extern "C" void fn_80271994(void* arg0, void* pObj, u8* pArg, void* pArg2) {
    if (pObj != NULL && fn_801BFD0C(pObj) == 0) {
        f32 v0[3];
        f32 v1[3];

        void (*pFn)(f32*, void*) = fn_80271908;
        pFn(v0, arg0);
        fn_80254AD0(v1, *(void**)(pArg + 8));

        if (v1[0] < v0[0] && v1[2] < v0[2]) {
            f32 v2[3];

            fn_80253060(v2, *(void**)(pArg + 8));
            f32 mag = PSVECMag((const Vec*)v2);
            fn_80275810(pObj, pArg2);
            (void)mag;
        }
    }
}

/**
 * @brief Activates the specified object when it is idle and moving fast enough
 *
 * @param arg0 Unused
 * @param pObj Object to activate
 * @param pArg Field the object advances
 */
extern "C" void fn_8027192C(void*, void* pObj, RPBsbField* pArg) {
    if (pObj != NULL && fn_801BFD0C(pObj) == 0 &&
        pArg->mpData->mUnkB8 > lbl_804C386C) {
        fn_802752AC(pObj);
    }
}

/**
 * @brief Copies a global vector to the specified destination
 */
extern "C" void fn_80271908(f32* pDst, void* pSrc) {
    (void)pSrc;
    pDst[0] = lbl_804A7A24[0];
    pDst[1] = lbl_804A7A24[1];
    pDst[2] = lbl_804A7A24[2];
}

/**
 * @brief Returns the constant used as the frame length limit
 */
extern "C" f32 fn_80271900() {
    return lbl_804C3868;
}

/**
 * @brief Clears the object's speed and the field data's speed
 *
 * @param pObj Object
 * @param pArg Field the object advances
 */
extern "C" void fn_802718EC(RPBsbAreaHit* pObj, RPBsbField* pArg) {
    f32 zero = lbl_804C3838;
    pObj->mUnkF4 = zero;
    pArg->mpData->mUnkB8 = zero;
}

/**
 * @brief Adds the value to the object's speed and clamps it to the limit
 *
 * @param pObj Object
 * @param value Frame value
 */
// TODO(fork): 98.33% registers: retail keeps the sum in f1 (f0/f2 swapped); the permuter is the next try.
extern "C" void fn_802718C8(RPBsbAreaHit* pObj, f32 value) {
    f32 limit = lbl_804BE340;
    f32 n = pObj->mUnkF4;
    f32 next = n + value;

    pObj->mUnkF4 = next;

    if (next > limit) {
        pObj->mUnkF4 = lbl_804C3838;
    }
}

/**
 * @brief Builds a matrix from the object's transform and stores it in the target
 *
 * @param pObj Object
 * @param pArg Target the matrix is stored in
 */
extern "C" void fn_802717CC(RPBsbAreaHit* pObj, RPBsbAreaHitTarget* pArg) {
    nw4r::math::MTX34 m;
    f32 v[3];

    fn_80257418(v, pObj->mpUnk100->mpBound, 1);
    fn_801BEB18(m.m);

    if (pArg->mUnkF5 != 0) {
        fn_801BEB00(m.m, lbl_804C3838, lbl_804C3864 + lbl_804BE344, lbl_804C3838);
    } else {
        fn_801BEB00(m.m, lbl_804C3838, lbl_804BE344, lbl_804C3838);
    }

    m.m[0][3] = v[0];
    m.m[1][3] = v[1];
    m.m[2][3] = v[2];

    f32* pOut = pArg->mUnk7C;
    pOut[0] = m.m[0][0];
    pOut[1] = m.m[0][1];
    pOut[2] = m.m[0][2];
    pOut[3] = m.m[0][3];
    pOut[4] = m.m[1][0];
    pOut[5] = m.m[1][1];
    pOut[6] = m.m[1][2];
    pOut[7] = m.m[1][3];
    pOut[8] = m.m[2][0];
    pOut[9] = m.m[2][1];
    pOut[10] = m.m[2][2];
    pOut[11] = m.m[2][3];
}

/**
 * @brief Builds a matrix from the object's transform and stores it
 *
 * @param pObj Object
 * @param pArg Target the matrix is stored in
 */
extern "C" void fn_8027169C(RPBsbAreaHit* pObj, RPBsbAreaHitTarget* pArg) {
    nw4r::math::MTX34 m;
    RPBsbAreaHitBound* p = pObj->mpUnk100->mpBound;

    fn_801BEB18(m.m);

    if (pArg->mUnkF5 != 0) {
        fn_801BEB00(m.m, lbl_804C3838, lbl_804C3864 + lbl_804BE348, lbl_804C3838);

        f32 v[3];
        fn_80257444(v, p, 1);
        m.m[0][3] = v[0];
        m.m[1][3] = v[1];
        m.m[2][3] = v[2];
    } else {
        fn_801BEB00(m.m, lbl_804C3838, lbl_804BE348, lbl_804C3838);

        f32 v[3];
        fn_80257444(v, p, 0);
        m.m[0][3] = v[0];
        m.m[1][3] = v[1];
        m.m[2][3] = v[2];
    }

    f32* pOut = pArg->mUnk7C;
    pOut[0] = m.m[0][0];
    pOut[1] = m.m[0][1];
    pOut[2] = m.m[0][2];
    pOut[3] = m.m[0][3];
    pOut[4] = m.m[1][0];
    pOut[5] = m.m[1][1];
    pOut[6] = m.m[1][2];
    pOut[7] = m.m[1][3];
    pOut[8] = m.m[2][0];
    pOut[9] = m.m[2][1];
    pOut[10] = m.m[2][2];
    pOut[11] = m.m[2][3];
}

/**
 * @brief Updates the two widgets at offset 0x12C
 *
 * @param pObj Object
 * @param value Frame value
 */
extern "C" void fn_8027162C(RPBsbAreaHit* pObj, f32 value) {
    for (int i = 0; i < 2; i++) {
        RPBsbAreaHitOwner* p = pObj->mpUnk12C[i];

        if (p != NULL) {
            p->unk10(value);
        }
    }
}

/**
 * @brief Updates the field, the target and the score object of this object
 *
 * @param pObj Object
 * @param value Frame value
 */
extern "C" void fn_80271580(RPBsbAreaHit* pObj, f32 value) {
    RPBsbField* p = pObj->mpField;

    if (p->mpData->mUnkAD == 0) {
        fn_802713E0(pObj, p, value);
    } else {
        fn_80271294(pObj, p, value);
        fn_8025E4CC(pObj->mpUnk120, 0, value, lbl_804C3838);
    }

    pObj->mpUnk11C->unk30(value);

    pObj->unk90(pObj->mpUnk118->mpUnkEC);

    fn_80268754(pObj->mpUnk118);
}

/**
 * @brief Forgets the target's field and advances the target
 *
 * @param pObj Object
 * @param value Frame value
 */
extern "C" void fn_80271564(RPBsbAreaHit* pObj, f32 value) {
    pObj->mpUnk120->mpField = NULL;
    fn_8025E4CC(pObj->mpUnk120, 0, value, 0.0f);
}

/**
 * @brief Steps the field's animation, resets it on the last frame
 *
 * @param pObj Object
 * @param pArg Field the object advances
 * @param value Frame value
 */
extern "C" void fn_802713E0(RPBsbAreaHit* pObj, RPBsbField* pArg, f32 value) {
    RPBsbFieldData* p = pArg->mpData;
    RPBsbAreaHitTarget* p120 = pObj->mpUnk120;
    s32 v = (s32)pObj->mpUnk100->mpBound;
    f32 step;
    f32 t;
    s32 count;

    if (lbl_804BF810 == 0) {
        lbl_804A7A40.mUnk10 = 0xD;
        lbl_804A7A40.mUnk14 = 1;
        lbl_804A7A40.mUnk15 = 0;
        __register_global_object(&lbl_804A7A40, (void*)fn_80256850, lbl_804A7A30, 0xD);
        lbl_804BF810 = 1;
    }

    count = lbl_804BE34C;
    t = 0.0f;
    p120->mpField = pArg;
    step = value / (f32)count;

    for (s32 i = 0; i < count; i++) {
        pArg->VF_18(step);
        fn_8025E4CC(p120, 0, step, t);
        if (p->mUnkAC != 0) {
            p->mUnkAB = 0;
            pObj->mUnkF4 = 0.0f;
            pArg->mpData->mUnkB8 = 0.0f;
            fn_802531C8(pArg, 1);
            break;
        }
        t += step;
    }

    if (fn_80256B7C(v, &lbl_804A7A40, pArg) != 0) {
        p->mUnkAA = 1;
        pArg->mpData2->mUnk0C = lbl_804A7A40.mUnk0C;
    }
}

/**
 * @brief Steps the field's animation and copies its state
 *
 * @param pObj Object
 * @param pArg Field the object advances
 * @param value Frame value
 */
extern "C" void fn_80271294(RPBsbAreaHit* pObj, RPBsbField* pArg, f32 value) {
    RPBsbFieldData* p = pArg->mpData;
    s32 v = (s32)pObj->mpUnk100->mpBound;
    f32 step;
    f32 t;
    s32 count;

    if (lbl_804BF811 == 0) {
        lbl_804A7A68.mUnk10 = 0xD;
        lbl_804A7A68.mUnk14 = 1;
        lbl_804A7A68.mUnk15 = 0;
        __register_global_object(&lbl_804A7A68, (void*)fn_80256850, lbl_804A7A58, 0xD);
        lbl_804BF811 = 1;
    }

    count = lbl_804BE350;
    t = 0.0f;
    step = value / (f32)count;
    s32 flag = 0;

    for (s32 i = 0; i < count; i++) {
        pArg->VF_18(step);
        if (pArg->mUnk0D != 0 && fn_80256B7C(v, &lbl_804A7A68, pArg) != 0) {
            flag = 1;
            pArg->mpData2->mUnk0C = lbl_804A7A68.mUnk0C;
        }
        t += step;
    }

    if (flag != 0) {
        p->mUnkAA = 1;
    }
}

/**
 * @brief Updates the object when it is ready
 *
 * @param pObj Object
 * @param pArg Field the object advances
 * @param value Frame value
 */
extern "C" void fn_80271228(RPBsbAreaHit* pObj, RPBsbField* pArg, f32 value) {
    if (pArg->mpData->mUnkAD == 0) {
        fn_802713E0(pObj, pArg, value);
    } else {
        fn_80271294(pObj, pArg, value);
        fn_8025E4CC(pObj->mpUnk120, 0, value, lbl_804C3838);
    }
}
