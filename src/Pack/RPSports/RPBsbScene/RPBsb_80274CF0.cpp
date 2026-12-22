#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80274CF0.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void fn_8027C9F8(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_8027CA88(void* pObj, u32 arg);
extern "C" s32 fn_8027CB6C(void* pObj, u32 arg);
extern "C" void fn_8027CB74(void* pObj, u32 arg);
extern "C" void fn_8027B970(s32 arg);
extern "C" void fn_8027B998(s32 arg);
extern "C" void fn_8027CB9C(void* pObj);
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
f32 lbl_804BE398 = 50.0f;
f32 lbl_804BE39C = 1.0f;
extern "C" s32 lbl_804BDC0C;

//! @brief Global object checked by fn_80275428
struct Unk804A4830 {
    u8 pad_00[0x14]; // at 0x0
    u8 m14;          // at 0x14
};
extern Unk804A4830 lbl_804A4830;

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

//! @brief Object with a word at 0x24
struct Unk8027529C {
    u8 pad_00[0x18]; // at 0x0
    u32 m18;         // at 0x18
    u8 pad_1C[0x8];  // at 0x1C
    u32 m24;         // at 0x24
};

/**
 * @brief Updates the sub-object state machine
 *
 * @param pObj Object
 * @return Always 0
 */
extern "C" s32 fn_802754AC(RPBsbLytTimer* pObj) {
    if (pObj->mpUnk14 != NULL) {
        switch (pObj->mUnk1C) {
        case 0:
            pObj->mUnk20 += lbl_804BE39C;
            if (pObj->mUnk20 > lbl_804BE398) {
                fn_8027B300(pObj->mpUnk14);
                pObj->mUnk1C++;
            }
            break;
        case 2:
            fn_8027B2D4(pObj->mpUnk14);
            pObj->mUnk1C++;
            break;
        case 3:
            if (fn_8027B6CC(pObj->mpUnk14)) {
                fn_801BFD20(pObj);
            }
            break;
        }

        pObj->mpUnk14->calc();
    } else if (pObj->mpUnk18 != NULL) {
        switch (pObj->mUnk1C) {
        case 0:
            pObj->mUnk20 += lbl_804BE39C;
            if (pObj->mUnk20 > lbl_804BE398) {
                fn_801C33F0(pObj->mpUnk18, 0);
                pObj->mUnk1C++;
            }
            break;
        case 2:
            fn_801C3374(pObj->mpUnk18);
            pObj->mUnk1C++;
            break;
        case 3:
            if (pObj->mpUnk18->mUnkAD != 0) {
                fn_801BFD20(pObj);
            }
            break;
        }

        pObj->mpUnk18->calc();
    }

    return 0;
}

extern "C" int fn_80275428(RPBsbLytTimer* pObj) {
    if (lbl_804A4830.m14 == lbl_804BF615 && lbl_804BDC0C == 5) {
        if (pObj->mpUnk14 != NULL) {
            pObj->mpUnk14->draw();
        } else if (pObj->mpUnk18 != NULL) {
            pObj->mpUnk18->draw();
        }
    }

    return 0;
}

extern "C" void fn_80275424(void* pObj) {
    fn_801BFD20(pObj);
}

extern "C" Unk80275384* fn_80275384(Unk80275384* pObj, void* arg1, f32* pVec, f32 value) {
    fn_801BFE4C(pObj);

    f32 x = pVec[0];
    f32 y = pVec[1];
    f32 z = pVec[2];

    pObj->mpVtbl = lbl_803C66A8;
    pObj->m14 = 0;
    pObj->m18 = 0;
    pObj->m1C = 0.0f;
    pObj->m20 = value;
    pObj->m24 = 0;
    pObj->mp28 = arg1;
    pObj->m2C = x;
    pObj->m30 = y;
    pObj->m34 = z;

    return pObj;
}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk8027532C : public Unk803C17F8 {
public:
    virtual ~Unk8027532C(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk8027532C::~Unk8027532C() {}

extern "C" void fn_80275328() {}

extern "C" void fn_80275324() {}

extern "C" void fn_8027530C(Unk80275384* pObj) {
    pObj->m18 = 0;
    pObj->m1C = 0.0f;
    pObj->m24 = 0;
}

extern "C" void fn_802752AC(RPBsbTimerGroup* pObj) {
    pObj->unk14();
    if (fn_801BFD0C(pObj) == 0) {
        fn_8027B998(pObj->mUnk14);
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

extern "C" void fn_8027529C(Unk8027529C* pObj, u32 arg) {
    pObj->m24 = arg;
    pObj->m18 = 1;
}

extern "C" void fn_8027524C(RPBsbTimerGroup* pObj) {
    if (fn_801BFD0C(pObj) != 0) {
        if (pObj->mUnk18 != 2) {
            fn_8027B970(pObj->mUnk14);
        }
        pObj->mUnk18 = 2;
    }
}

extern "C" int fn_80275108() {
    return 0;
}

extern "C" void fn_80275104(void* pObj) {
    fn_801BFD20(pObj);
}

extern "C" void* fn_8027508C(RPBsbTimerGroup* pObj, RPBsbTimerGroupMgr* pMgr) {
    fn_801BFE4C(pObj);

    pObj->mpMgr = pMgr;
    *(void**)pObj = (void*)lbl_803C6658;
    pObj->mUnk14 = 0;
    pObj->mUnk18 = 0;
    pObj->mUnk1C = 0;
    pObj->mUnk20 = 0;
    pObj->mUnk24 = 0.0f;
    pObj->mpUnk2C = NULL;
    pObj->mpObjs[0] = NULL;
    pObj->mpObjs[1] = NULL;
    pObj->mpObjs[2] = NULL;

    return pObj;
}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk80275034 : public Unk803C17F8 {
public:
    virtual ~Unk80275034(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk80275034::~Unk80275034() {}

extern "C" void fn_80274F84(RPBsbTimerGroup* pObj) {
    RPBsbTimerState* pSub;
    for (int i = 0; i < 3; i++) {
        pSub = (RPBsbTimerState*)::operator new(0x2C);
        if (pSub != NULL) {
            fn_801BFE4C(pSub);
            *(void**)pSub = (void*)lbl_803C6680;
            pSub->mState = 0;
            pSub->mMode = 0;
            pSub->mpIndex = (void*)-1;
            pSub->mTimer = 0.0f;
            pSub->mLimit = 0.0f;
            pSub->mpDispatch = NULL;
        }
        pObj->mpObjs[i] = pSub;
        pObj->mpObjs[i]->mLimit = lbl_804BE388;
        pObj->mpObjs[i]->mMode = i;
    }}

extern "C" void fn_80274F80() {}

extern "C" void fn_80274EFC(RPBsbTimerGroup* pObj) {
    pObj->mUnk14 = 0;
    pObj->mUnk18 = 0;
    pObj->mUnk1C = 0;
    pObj->mUnk20 = 0;
    pObj->mUnk24 = 0.0f;

    for (int i = 0; i < 3; i++) {
        pObj->mpObjs[i]->unk14();
        fn_801BFD48(pObj->mpObjs[i], 0x4000, 0);
    }
}

extern "C" void fn_80274EDC(RPBsbTimerGroup* pObj, void* pValue) {
    pObj->mpUnk2C = pValue;
    pObj->mpObjs[0]->mpDispatch = pValue;
    pObj->mpObjs[1]->mpDispatch = pValue;
    pObj->mpObjs[2]->mpDispatch = pValue;
}

extern "C" void fn_80274E98(RPBsbTimerGroup* pObj) {
    if (pObj->mUnk14 == 0) {
        fn_8027CBA8(pObj->mpUnk2C);
        pObj->mUnk14 = 1;
    }
}

extern "C" void fn_80274E54(RPBsbTimerGroup* pObj) {
    if (pObj->mUnk14 == 1) {
        fn_8027CB9C(pObj->mpUnk2C);
        pObj->mUnk14 = 0;
    }
}

extern "C" int fn_80274D18(RPBsbTimerGroup* pObj) {
    switch (pObj->mUnk18) {
    case 0:
        break;
    case 1:
        fn_8027CB74(pObj->mpUnk2C, pObj->mUnk1C);
        pObj->mUnk18++;
        break;
    case 2:
        if (fn_8027CB6C(pObj->mpUnk2C, pObj->mUnk1C) != 0) {
            fn_8027C9F8(pObj->mpUnk2C, pObj->mUnk1C, pObj->mUnk20);
            pObj->mUnk18 = 0;
        }
        break;
    }

    s32 id = pObj->mpMgr->mUnk08;
    RPBsbTimerState* pSub = pObj->mpObjs[0];
    if ((s32)pSub->mpIndex != id) {
        pSub->mState = 1;
        pSub->mTimer = 0.0f;
        pSub->mpIndex = (void*)id;
    }

    id = pObj->mpMgr->mUnk04;
    pSub = pObj->mpObjs[1];
    if ((s32)pSub->mpIndex != id) {
        pSub->mState = 1;
        pSub->mTimer = 0.0f;
        pSub->mpIndex = (void*)id;
    }

    id = pObj->mpMgr->mUnk0C;
    pSub = pObj->mpObjs[2];
    if ((s32)pSub->mpIndex != id) {
        pSub->mState = 1;
        pSub->mTimer = 0.0f;
        pSub->mpIndex = (void*)id;
    }

    pObj->mpObjs[0]->mLimit = lbl_804BE388;
    pObj->mpObjs[1]->mLimit = lbl_804BE388;
    pObj->mpObjs[2]->mLimit = lbl_804BE388;

    return 0;
}

extern "C" void fn_80274D04(RPBsbTimerGroup* pObj, u32 arg1, u32 arg2) {
    pObj->mUnk1C = arg1;
    pObj->mUnk18 = 1;
    pObj->mUnk20 = arg2;
}

extern "C" void fn_80274CF0(RPBsbTimerGroup* pObj) {
    fn_8027CA88(pObj->mpUnk2C, pObj->mpMgr->mUnk60);
}

extern f32 lbl_804C38E8;
extern f32 lbl_804C38EC;
extern f32 lbl_804BE390;
extern "C" void fn_80254AD0(Vec3* pOut, void* pArg);
extern "C" void fn_801BF1CC(Vec3* pOut, const Vec3* pA, const Vec3* pB);
extern "C" f32 fn_8020634C(f32 value);
extern "C" void fn_8027BB94(void* pObj, u32 arg);

/**
 * @brief Updates the timer group and returns 0
 *
 * @param pObj Timer group
 * @return Always 0
 */
// TODO(fork): 91.96% other: the count and scale are stored as integer bits through the float slot; the remaining diff is the register choice around the time update
extern "C" s32 fn_80275110(RPBsbTimerGroup* pObj) {
    Vec3 pos;
    f32 time;
    fn_80254AD0(&pos, (void*)pObj->mpMgr->mUnk08);

    switch (pObj->mUnk18) {
    case 0: {
        pos.y = lbl_804C38E8;
        Vec3 vec;
        Vec3 dir;
        fn_801BF1CC(&dir, &pos, (Vec3*)pObj->mpUnk2C);
        vec.x = dir.x;
        vec.y = dir.y;
        vec.z = dir.z;

        f32 mag = PSVECMag((Vec*)&vec);
        f32 value = *(f32*)&pObj->mUnk20 * mag;
        s32 count = (s32)value;
        *(s32*)&pObj->mUnk24 = count;

        f32 scaled = fn_8020634C((f32)count);
        time = *(f32*)&pObj->mUnk1C + lbl_804BE390;
        f32 limit = lbl_804C38EC;
        *(f32*)&pObj->mUnk1C = time;
        *(s32*)&pObj->mUnk24 = (s32)scaled;

        if (time > limit) {
            *(f32*)&pObj->mUnk1C = limit;
        }
        break;
    }
    case 2: {
        time = *(f32*)&pObj->mUnk1C - lbl_804BE390;
        *(f32*)&pObj->mUnk1C = time;
        if (time < lbl_804C38E8) {
            *(f32*)&pObj->mUnk1C = lbl_804C38E8;
            fn_801BFD20(pObj);
        }
        break;
    }
    }

    fn_8027BB94((void*)pObj->mUnk14, *(u32*)&pObj->mUnk24);
    return 0;
}
