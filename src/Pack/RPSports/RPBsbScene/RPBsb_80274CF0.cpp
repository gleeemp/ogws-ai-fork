#include <Pack/types_pack.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_801BFD20(void* pObj);
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_801BFE0C(void* pObj, int arg);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void fn_8027C9F8(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_8027CA88(void* pObj, u32 arg);
extern "C" s32 fn_8027CB6C(void* pObj, u32 arg);
extern "C" void fn_8027CB74(void* pObj, u32 arg);
extern "C" void fn_8027B970(s32 arg);
extern "C" void fn_8027B998(s32 arg);
extern "C" void fn_8027CB9C(void* pObj);
extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_8027CBA8(void* pObj);
extern "C" void fn_8027B300(void* pObj);
extern "C" void fn_8027B2D4(void* pObj);
extern "C" s32 fn_8027B6CC(void* pObj);
extern "C" void fn_801C33F0(void* pObj, s32 arg);
extern "C" void fn_801C3374(void* pObj);

// Extern Data
extern "C" u32 lbl_803C6658[];
extern "C" u32 lbl_803C66A8[];
extern "C" u32 lbl_803C6680[];
extern "C" u8 lbl_804BF615;
extern f32 lbl_804BE388;
extern f32 lbl_804BE398;
extern f32 lbl_804BE39C;
extern "C" s32 lbl_804BDC0C;

//! @brief Global object checked by fn_80275428
struct Unk804A4830 {
    u8 pad_00[0x14]; // at 0x0
    u8 m14;          // at 0x14
};
extern Unk804A4830 lbl_804A4830;

//! @brief Object holding the manager pointer used by fn_80274CF0
struct Unk80274CF0Mgr {
    u8 pad_00[0x4]; // at 0x0
    u32 m4;         // at 0x4
    u32 m8;         // at 0x8
    u32 mC;         // at 0xC
    u8 pad_10[0x50]; // at 0x10
    u32 mUnk60;     // at 0x60
};

//! @brief Object with virtual functions (calls use the r12 call sequence)
class UnkVirtuals {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
};

//! @brief Dispatch table of the objects stored at 0x30
struct Unk80274CF0Vtbl {
    u8 pad_00[0x14];         // at 0x0
    void (*mpFn14)(void*);   // at 0x14
};

//! @brief Object stored at 0x30 of the main object
struct Unk80274CF0Sub {
    Unk80274CF0Vtbl* mpVtbl; // at 0x0
    u8 pad_04[0x10];         // at 0x4
    u32 m14;                // at 0x14
    u32 m18;                // at 0x18
    s32 m1C;                // at 0x1C
    f32 m20;                // at 0x20
    f32 m24;                // at 0x24
    u32 m28;                // at 0x28
};

//! @brief Main object of this unit
struct Unk80274CF0 {
    Unk80274CF0Vtbl* mpVtbl;   // at 0x0
    u8 pad_04[0x10];           // at 0x4
    s32 m14;                   // at 0x14
    s32 m18;                   // at 0x18
    u32 m1C;                   // at 0x1C
    u32 m20;                   // at 0x20
    f32 m24;                   // at 0x24
    Unk80274CF0Mgr* mp28;      // at 0x28
    void* mp2C;                // at 0x2C
    Unk80274CF0Sub* mpObjs[3]; // at 0x30
};

//! @brief Three-component vector
struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

//! @brief Object constructed by fn_80275384
struct Unk80275384 {
    void* mpVtbl;  // at 0x0
    u8 pad_04[0x10]; // at 0x4
    u32 m14;       // at 0x14
    u32 m18;       // at 0x18
    f32 m1C;       // at 0x1C
    f32 m20;       // at 0x20
    u32 m24;       // at 0x24
    void* mp28;    // at 0x28
    f32 m2C;       // at 0x2C
    f32 m30;       // at 0x30
    f32 m34;       // at 0x34
};

extern "C" void fn_80274CF0(Unk80274CF0* pObj) {
    fn_8027CA88(pObj->mp2C, pObj->mp28->mUnk60);
}

extern "C" void fn_80274D04(Unk80274CF0* pObj, u32 arg1, u32 arg2) {
    pObj->m1C = arg1;
    pObj->m18 = 1;
    pObj->m20 = arg2;
}

extern "C" void fn_80274E54(Unk80274CF0* pObj) {
    if (pObj->m14 == 1) {
        fn_8027CB9C(pObj->mp2C);
        pObj->m14 = 0;
    }
}

extern "C" void fn_80274E98(Unk80274CF0* pObj) {
    if (pObj->m14 == 0) {
        fn_8027CBA8(pObj->mp2C);
        pObj->m14 = 1;
    }
}

extern "C" void fn_80274EDC(Unk80274CF0* pObj, void* pValue) {
    pObj->mp2C = pValue;
    pObj->mpObjs[0]->m28 = (u32)pValue;
    pObj->mpObjs[1]->m28 = (u32)pValue;
    pObj->mpObjs[2]->m28 = (u32)pValue;
}

extern "C" void fn_80274F80() {}

extern "C" void* fn_80275034(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

extern "C" void* fn_8027508C(Unk80274CF0* pObj, Unk80274CF0Mgr* pMgr) {
    fn_801BFE4C(pObj);

    pObj->mp28 = pMgr;
    pObj->mpVtbl = (Unk80274CF0Vtbl*)lbl_803C6658;
    pObj->m14 = 0;
    pObj->m18 = 0;
    pObj->m1C = 0;
    pObj->m20 = 0;
    pObj->m24 = 0.0f;
    pObj->mp2C = NULL;
    pObj->mpObjs[0] = NULL;
    pObj->mpObjs[1] = NULL;
    pObj->mpObjs[2] = NULL;

    return pObj;
}

extern "C" void fn_80275104(void* pObj) {
    fn_801BFD20(pObj);
}

extern "C" int fn_80275108() {
    return 0;
}

//! @brief Object with a word at 0x24
struct Unk8027529C {
    u8 pad_00[0x18]; // at 0x0
    u32 m18;         // at 0x18
    u8 pad_1C[0x8];  // at 0x1C
    u32 m24;         // at 0x24
};

extern "C" void fn_8027529C(Unk8027529C* pObj, u32 arg) {
    pObj->m24 = arg;
    pObj->m18 = 1;
}

extern "C" void fn_8027530C(Unk80275384* pObj) {
    pObj->m18 = 0;
    pObj->m1C = 0.0f;
    pObj->m24 = 0;
}

extern "C" void fn_80275324() {}

extern "C" void fn_80275328() {}

extern "C" void* fn_8027532C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

extern "C" const f32 lbl_804C38E8;
extern "C" Unk80275384* fn_80275384(Unk80275384* pObj, void* arg1, f32* pVec, f32 value) {
    fn_801BFE4C(pObj);

    f32 x = pVec[0];
    f32 y = pVec[1];
    f32 z = pVec[2];

    pObj->mpVtbl = lbl_803C66A8;
    pObj->m14 = 0;
    pObj->m18 = 0;
    pObj->m1C = lbl_804C38E8;
    pObj->m20 = value;
    pObj->m24 = 0;
    pObj->mp28 = arg1;
    pObj->m2C = x;
    pObj->m30 = y;
    pObj->m34 = z;

    return pObj;
}

extern "C" void fn_80275424(void* pObj) {
    fn_801BFD20(pObj);
}

extern "C" int fn_80274D18(Unk80274CF0* pObj) {
    switch (pObj->m18) {
    case 0:
        break;
    case 1:
        fn_8027CB74(pObj->mp2C, pObj->m1C);
        pObj->m18++;
        break;
    case 2:
        if (fn_8027CB6C(pObj->mp2C, pObj->m1C) != 0) {
            fn_8027C9F8(pObj->mp2C, pObj->m1C, pObj->m20);
            pObj->m18 = 0;
        }
        break;
    }

    s32 id = pObj->mp28->m8;
    Unk80274CF0Sub* pSub = pObj->mpObjs[0];
    if (pSub->m1C != id) {
        pSub->m14 = 1;
        pSub->m20 = 0.0f;
        pSub->m1C = id;
    }

    id = pObj->mp28->m4;
    pSub = pObj->mpObjs[1];
    if (pSub->m1C != id) {
        pSub->m14 = 1;
        pSub->m20 = 0.0f;
        pSub->m1C = id;
    }

    id = pObj->mp28->mC;
    pSub = pObj->mpObjs[2];
    if (pSub->m1C != id) {
        pSub->m14 = 1;
        pSub->m20 = 0.0f;
        pSub->m1C = id;
    }

    pObj->mpObjs[0]->m24 = lbl_804BE388;
    pObj->mpObjs[1]->m24 = lbl_804BE388;
    pObj->mpObjs[2]->m24 = lbl_804BE388;

    return 0;
}

extern "C" void fn_80274EFC(Unk80274CF0* pObj) {
    pObj->m14 = 0;
    pObj->m18 = 0;
    pObj->m1C = 0;
    pObj->m20 = 0;
    pObj->m24 = 0.0f;

    for (int i = 0; i < 3; i++) {
        ((UnkVirtuals*)pObj->mpObjs[i])->v14();
        fn_801BFD48(pObj->mpObjs[i], 0x4000, 0);
    }
}

extern "C" void fn_80274F84(Unk80274CF0* pObj) {
    Unk80274CF0Sub* pSub;
    for (int i = 0; i < 3; i++) {
        pSub = (Unk80274CF0Sub*)__nw__FUl(0x2C);
        if (pSub != NULL) {
            fn_801BFE4C(pSub);
            pSub->mpVtbl = (Unk80274CF0Vtbl*)lbl_803C6680;
            pSub->m14 = 0;
            pSub->m18 = 0;
            pSub->m1C = -1;
            pSub->m20 = 0.0f;
            pSub->m24 = 0.0f;
            pSub->m28 = 0;
        }
        pObj->mpObjs[i] = pSub;
        pObj->mpObjs[i]->m24 = lbl_804BE388;
        pObj->mpObjs[i]->m18 = i;
    }}

extern "C" void fn_8027524C(Unk80274CF0* pObj) {
    if (fn_801BFD0C(pObj) != 0) {
        if (pObj->m18 != 2) {
            fn_8027B970(pObj->m14);
        }
        pObj->m18 = 2;
    }
}

extern "C" void fn_802752AC(Unk80274CF0* pObj) {
    ((UnkVirtuals*)pObj)->v14();
    if (fn_801BFD0C(pObj) == 0) {
        fn_8027B998(pObj->m14);
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

//! @brief Object whose sub-objects fn_80275428 dispatches to
struct Unk80275428 {
    u8 pad_00[0x14];          // at 0x0
    UnkVirtuals* mp14;        // at 0x14
    UnkVirtuals* mp18;        // at 0x18
};

extern "C" int fn_80275428(Unk80275428* pObj) {
    if (lbl_804A4830.m14 == lbl_804BF615 && lbl_804BDC0C == 5) {
        if (pObj->mp14 != NULL) {
            pObj->mp14->v14();
        } else if (pObj->mp18 != NULL) {
            pObj->mp18->v14();
        }
    }

    return 0;
}

/**
 * @brief Updates the sub-object state machine
 *
 * @param pObj Object
 * @return Always 0
 */
extern "C" s32 fn_802754AC(Unk80274CF0Sub* pObj) {
    if (pObj->m14 != 0) {
        switch (pObj->m1C) {
        case 0:
            pObj->m20 += lbl_804BE39C;
            if (pObj->m20 > lbl_804BE398) {
                fn_8027B300((void*)pObj->m14);
                pObj->m1C++;
            }
            break;
        case 2:
            fn_8027B2D4((void*)pObj->m14);
            pObj->m1C++;
            break;
        case 3:
            if (fn_8027B6CC((void*)pObj->m14)) {
                fn_801BFD20(pObj);
            }
            break;
        }

        ((UnkVirtuals*)pObj->m14)->v10();
    } else if (pObj->m18 != 0) {
        switch (pObj->m1C) {
        case 0:
            pObj->m20 += lbl_804BE39C;
            if (pObj->m20 > lbl_804BE398) {
                fn_801C33F0((void*)pObj->m18, 0);
                pObj->m1C++;
            }
            break;
        case 2:
            fn_801C3374((void*)pObj->m18);
            pObj->m1C++;
            break;
        case 3:
            if (*(u8*)((u8*)pObj->m18 + 0xAD) != 0) {
                fn_801BFD20(pObj);
            }
            break;
        }

        ((UnkVirtuals*)pObj->m18)->v10();
    }

    return 0;
}

