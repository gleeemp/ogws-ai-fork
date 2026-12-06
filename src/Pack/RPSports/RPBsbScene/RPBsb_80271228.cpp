#include <types.h>

//! Argument object of fn_80271294 and fn_802713E0
class Unk80271294Arg {
public:
    virtual void v0();          // at 0x8
    virtual void v1();          // at 0xC
    virtual void v2();          // at 0x10
    virtual void v3();          // at 0x14
    virtual void v4(f32 value); // at 0x18

    u8 pad_04[0x4];  // at 0x4
    u8* mp08;        // at 0x8
    u8 pad_0C[0x1];  // at 0xC
    u8 m0D;          // at 0xD
    u8 pad_0E[0x6E]; // at 0xE
    u8* mp7C;        // at 0x7C
};

//! Static object registered by fn_80271294 and fn_802713E0
struct Unk80271294Static {
    u8 pad_00[0xC]; // at 0x0
    s32 m0C;        // at 0xC
    s32 m10;        // at 0x10
    u8 m14;         // at 0x14
    u8 m15;         // at 0x15
};

// Extern Functions
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_802752AC(void* pObj);
extern "C" void fn_8025E4CC(void* pObj, int arg1, f32 f1, f32 f2);
extern "C" void fn_802713E0(u8* pObj, Unk80271294Arg* pArg, f32 value);
extern "C" void fn_80271294(u8* pObj, Unk80271294Arg* pArg, f32 value);

// Extern Data
extern f32 lbl_804BE340;
extern f32 lbl_804C3838;
extern f32 lbl_804C3868;
extern f32 lbl_804C386C;
extern f32 lbl_804C3864;
extern f32 lbl_804BE344;
extern f32 lbl_804BE348;
extern u8* lbl_804BF730;
extern f32 lbl_804A7A24[3];

/**
 * @brief Object with a floating point member
 */
struct Unk802718C8 {
    u8 pad_00[0xF4]; // at 0x0
    f32 mUnkF4;      // at 0xF4
};

/**
 * @brief Object with a floating point member at offset 0xB8
 */
struct Unk802718ECB {
    u8 pad_00[0xB8]; // at 0x0
    f32 mUnkB8;      // at 0xB8
};

/**
 * @brief Object with a nested object at offset 0x8
 */
struct Unk802718EC {
    u8 pad_00[0x8];    // at 0x0
    Unk802718ECB* mp; // at 0x8
};


/**
 * @brief Updates the object when it is ready
 *
 * @param pObj Object
 * @param pArg Argument object
 * @param value Frame value
 */
extern "C" void fn_80271228(u8* pObj, u8* pArg, f32 value) {
    if (*(u8*)(*(u8**)(pArg + 8) + 0xAD) == 0) {
        fn_802713E0(pObj, (Unk80271294Arg*)pArg, value);
    } else {
        fn_80271294(pObj, (Unk80271294Arg*)pArg, value);
        fn_8025E4CC(*(u8**)(pObj + 0x120), 0, value, lbl_804C3838);
    }
}

/**
 * @brief Resets the members at offset 0xF4 and 0xB8
 */
extern "C" void fn_802718EC(Unk802718C8* pObj, Unk802718EC* pArg) {
    f32 zero = lbl_804C3838;
    pObj->mUnkF4 = zero;
    pArg->mp->mUnkB8 = zero;
}

/**
 * @brief Returns the constant used as the frame length limit
 */
extern "C" f32 fn_80271900() {
    return lbl_804C3868;
}


/**
 * @brief Activates the specified object when it is idle and moving fast enough
 */
extern "C" void fn_8027192C(void*, void* pObj, Unk802718EC* pArg) {
    if (pObj != NULL && fn_801BFD0C(pObj) == 0 &&
        pArg->mp->mUnkB8 > lbl_804C386C) {
        fn_802752AC(pObj);
    }
}

/**
 * @brief Object holding a pointer at offset 0x120
 */
struct Unk80271564 {
    u8 pad_00[0x120]; // at 0x0
    u8* mp120;       // at 0x120
};

/**
 * @brief Clears the sub object's counter and advances it
 *
 * @param pObj Object
 * @param value Frame value
 */
extern "C" void fn_80271564(Unk80271564* pObj, f32 value) {
    u8* p = pObj->mp120;
    *(u32*)(p + 0x54) = 0;
    fn_8025E4CC(pObj->mp120, 0, value, 0.0f);
}

// Extern Functions
extern "C" void fn_80256850();
extern "C" void __register_global_object(void* pObj, void* pFn, void* pBase, int size);
extern "C" s32 fn_80256B7C(s32 value, Unk80271294Static* pStatic, Unk80271294Arg* pArg);
extern "C" void fn_802531C8(Unk80271294Arg* pArg, int arg);

// Extern Data
extern s32 lbl_804BE350;
extern s32 lbl_804BE34C;
extern s8 lbl_804BF811;
extern s8 lbl_804BF810;
extern Unk80271294Static lbl_804A7A68;
extern Unk80271294Static lbl_804A7A40;
extern u8 lbl_804A7A58[];
extern u8 lbl_804A7A30[];

/**
 * @brief Steps the sub object's animation and copies its state
 *
 * @param pObj Object
 * @param pArg Argument object
 * @param value Frame value
 */
extern "C" void fn_80271294(u8* pObj, Unk80271294Arg* pArg, f32 value) {
    u8* p = pArg->mp08;
    s32 v = *(s32*)*(u32**)(pObj + 0x100);
    f32 step;
    f32 t;
    s32 count;

    if (lbl_804BF811 == 0) {
        lbl_804A7A68.m10 = 0xD;
        lbl_804A7A68.m14 = 1;
        lbl_804A7A68.m15 = 0;
        __register_global_object(&lbl_804A7A68, (void*)fn_80256850, lbl_804A7A58, 0xD);
        lbl_804BF811 = 1;
    }

    count = lbl_804BE350;
    t = 0.0f;
    step = value / (f32)count;
    s32 flag = 0;

    for (s32 i = 0; i < count; i++) {
        pArg->v4(step);
        if (pArg->m0D != 0 && fn_80256B7C(v, &lbl_804A7A68, pArg) != 0) {
            flag = 1;
            *(s32*)(pArg->mp7C + 0xC) = lbl_804A7A68.m0C;
        }
        t += step;
    }

    if (flag != 0) {
        p[0xAA] = 1;
    }
}

/**
 * @brief Steps the sub object's animation, resets it on the last frame
 *
 * @param pObj Object
 * @param pArg Argument object
 * @param value Frame value
 */
extern "C" void fn_802713E0(u8* pObj, Unk80271294Arg* pArg, f32 value) {
    u8* p = pArg->mp08;
    u8* p120 = *(u8**)(pObj + 0x120);
    s32 v = *(s32*)*(u32**)(pObj + 0x100);
    f32 step;
    f32 t;
    s32 count;

    if (lbl_804BF810 == 0) {
        lbl_804A7A40.m10 = 0xD;
        lbl_804A7A40.m14 = 1;
        lbl_804A7A40.m15 = 0;
        __register_global_object(&lbl_804A7A40, (void*)fn_80256850, lbl_804A7A30, 0xD);
        lbl_804BF810 = 1;
    }

    count = lbl_804BE34C;
    t = 0.0f;
    *(Unk80271294Arg**)(p120 + 0x54) = pArg;
    step = value / (f32)count;

    for (s32 i = 0; i < count; i++) {
        pArg->v4(step);
        fn_8025E4CC(p120, 0, step, t);
        if (p[0xAC] != 0) {
            p[0xAB] = 0;
            *(f32*)(pObj + 0xF4) = 0.0f;
            *(f32*)(pArg->mp08 + 0xB8) = 0.0f;
            fn_802531C8(pArg, 1);
            break;
        }
        t += step;
    }

    if (fn_80256B7C(v, &lbl_804A7A40, pArg) != 0) {
        p[0xAA] = 1;
        *(s32*)(pArg->mp7C + 0xC) = lbl_804A7A40.m0C;
    }
}


// Extern Functions
extern "C" void fn_801BFD48(void* pObj, int arg1, int arg2);
extern "C" void fn_80278AF4(void* pObj, int arg1);
extern "C" void fn_80268954(void* pObj);
extern "C" void fn_80271908(f32* pDst, void* pSrc);
extern "C" void fn_80254AD0(f32* pOut, void* pArg);
extern "C" void fn_80253060(f32* pOut, void* pArg);
extern "C" f32 PSVECMag(f32* pVec);
extern "C" void fn_80275810(void* pObj, void* pArg);
extern "C" void fn_80257418(f32* pOut, void* pArg, int arg2);
extern "C" void fn_80257444(f32* pOut, void* pArg, int arg2);
extern "C" void fn_801F8E04(void* pObj);
extern "C" u8* fn_801BEBC0();
extern "C" void fn_801F8E7C(void* pObj, void* pArg);
extern "C" u8* fn_80269DF4(u8* pObj);
extern "C" void fn_802591CC(u8* pObj, int arg1, int arg2);
extern "C" void fn_802591F4(u8* pObj);
extern "C" void fn_802589B8(u8* pObj, void* pArg);
extern "C" void fn_8026DFB0(void* pObj, u8* pArg);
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
 * @brief Object with a virtual function table at offset 0x28
 */
class Unk71A50Virtual {
public:
    virtual void vfn_0();
    virtual void vfn_1();
    virtual void vfn_2();
    virtual void vfn_3();
    virtual void vfn_4();
    virtual void vfn_5();
    virtual void vfn_6();
    virtual void vfn_7();
    virtual void vfn_8();
    virtual void vfn_9();
};

/**
 * @brief Non virtual part of the objects that hold a virtual table at offset 0x28
 */
struct Unk71A50Base {
    char pad_00[0x28]; // at 0x0
};

/**
 * @brief One of the four sub objects at offset 0x124
 */
struct Unk71A50Sub : Unk71A50Base {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(f32 value);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34(u32 arg);
    char pad_2C[0x4F0 - 0x2C]; // at 0x2C
};

/**
 * @brief Object holding the array of sub objects
 */
struct Unk71A50 {
    u8 pad_00[0x11C];       // at 0x0
    u32 mUnk11C;            // at 0x11C
    u8* mp120;              // at 0x120
    Unk71A50Sub* mp124;     // at 0x124
};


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
            f32 mag = PSVECMag(v2);
            fn_80275810(pObj, pArg2);
            (void)mag;
        }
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

struct Mtx34 {
    f32 m[3][4];
};

/**
 * @brief Object with virtual functions taking a frame value
 */
class Unk7162CVirtual {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(f32 value);
};

struct Unk7162CObj {
    u8 pad_00[0x12C];        // at 0x0
    Unk7162CVirtual* mp[2]; // at 0x12C
};

/**
 * @brief Updates the two sub objects at offset 0x12C
 *
 * @param pObj Object
 * @param value Frame value
 */
extern "C" void fn_8027162C(Unk7162CObj* pObj, f32 value) {
    for (int i = 0; i < 2; i++) {
        Unk7162CVirtual* p = pObj->mp[i];

        if (p != NULL) {
            p->v2(value);
        }
    }
}

/**
 * @brief Builds a matrix from the object's transform and stores it
 *
 * @param pObj Object
 * @param pArg Argument object
 */
extern "C" void fn_8027169C(u8* pObj, u8* pArg) {
    Mtx34 m;
    u8* p = *(u8**)(*(u8**)(pObj + 0x100));

    fn_801BEB18(m.m);

    if (*(u8*)(pArg + 0xF5) != 0) {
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

    f32* pOut = (f32*)(pArg + 0x7C);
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

// Extern Functions
extern "C" void fn_80268754(u8* pObj);

/**
 * @brief Object holding the sub objects at offset 0x11C
 */
struct Unk71580 {
    u8 pad_00[0x11C];   // at 0x0
    Unk71A50Sub* mp11C; // at 0x11C
    u8* mp120;          // at 0x120
    u8 pad_124[0x4];    // at 0x124
    u8* mp128;          // at 0x128
};

/**
 * @brief Updates the sub objects of this object
 *
 * @param pObj Object
 * @param value Frame value
 */
extern "C" void fn_80271580(Unk71580* pObj, f32 value) {
    u8* p = pObj->mp128;

    if (*(u8*)(*(u8**)(p + 8) + 0xAD) == 0) {
        fn_802713E0((u8*)pObj, (Unk80271294Arg*)p, value);
    } else {
        fn_80271294((u8*)pObj, (Unk80271294Arg*)p, value);
        fn_8025E4CC(pObj->mp120, 0, value, lbl_804C3838);
    }

    pObj->mp11C->v10(value);

    u32 arg = *(u32*)(*(u8**)((u8*)pObj + 0x118) + 0xEC);
    ((Unk71A50Sub*)pObj)->v34(arg);

    fn_80268754(*(u8**)((u8*)pObj + 0x118));
}



/**
 * @brief Calls the virtual function of every sub object and selects one
 */
extern "C" void fn_80271A50(Unk71A50* pObj, int index) {
    for (int i = 0; i < 4; i++) {
        pObj->mp124[i].v9();
    }

    pObj->mp120 = (u8*)&pObj->mp124[index];
    *(u32*)(pObj->mp120 + 0x2B4) = pObj->mUnk11C;
}

/**
 * @brief Creates and wires the object at offset 0x11C
 *
 * @param pObj Object
 */
extern "C" void fn_80271B7C(u8* pObj) {
    u8* p = *(u8**)(lbl_804BF730 + 0x90);

    fn_801F8E04(p);
    u8* q = fn_801BEBC0();
    fn_801F8E7C(p, q);

    u8* r = (u8*)::operator new(0x498);

    if (r != NULL) {
        r = fn_80269DF4(r);
    }

    *(u8**)(pObj + 0x11C) = r;
    *(u32*)(*(u8**)(pObj + 0x11C) + 0x38) = (u32)q;
    *(u32*)(*(u8**)(pObj + 0x11C) + 0x34) = 1;
    fn_802591CC(*(u8**)(pObj + 0x11C), 1, -1);
    *(u32*)(*(u8**)(pObj + 0x11C) + 0x114) = 1;
    fn_802591F4(*(u8**)(pObj + 0x11C));
    ((Unk71A50Sub*)*(u8**)(pObj + 0x11C))->v7();
    fn_802589B8(*(u8**)(pObj + 0x11C), *(void**)(pObj + 0x130));
    fn_8026DFB0(*(void**)(pObj + 0x130), *(u8**)(pObj + 0x11C));
    *(u32*)(*(u8**)(pObj + 0x12C) + 0x10) = *(u32*)(pObj + 0x11C);
}


