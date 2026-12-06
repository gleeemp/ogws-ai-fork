#include <types.h>

#include <egg/math/eggVector.h>

// Declarations of functions in this unit
extern "C" void fn_801E7F88(void* p);
extern "C" void* fn_801E7F5C(void* p, s32 index);
extern "C" void fn_801E9428(void* p, s32 value);
extern "C" s32 fn_801E95E8(void* p, s32 value);
extern "C" s32 fn_801E961C(void* p, s32 value);

// Declarations of functions in other units
extern "C" s32 fn_801D1948(void* p);
extern "C" void fn_801D19DC(void* p, s32 value);
extern "C" void* fn_801EA1C4(void* p, void* r4);
extern "C" void fn_801EA51C(void* p, s32 value);
extern "C" void fn_801E8320(void* p);
extern "C" void fn_801E80F8(void* p);
extern "C" s32 fn_801D71E0(void* p);
extern "C" void fn_801D7210(void* p, s32 value);
extern "C" void fn_801C9778(void* p, s32 value);
extern "C" void __dt__18IRPSysHostIOSocketFv(void* p, s32 flags);
extern "C" void* spInstance__14RPSysPlayerMgr;
extern "C" s32 getSpeakerFlag__14RPSysPlayerMgrCFl(void* self, s32 value);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* p);
extern "C" void bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(void* p, void* pAnmObj);
extern "C" void draw__11RPSysLayoutFv(void* p);
extern "C" s32 fn_801D1950(void* p, s32 value);
extern "C" void fn_801D1AA8(void* p);
extern "C" void fn_801EAC58(void* p, void* q, s32 flag);

// Data of this unit
static void* lbl_804BF710;

// 0x801E7F5C
extern "C" void* fn_801E7F5C(void* p, s32 index) {
    if (index < *(s32*)((u8*)lbl_804BF710 + 0x8)) {
        return *(void**)(*(u8**)((u8*)p + index * 4 + 0x5C) + 0x30);
    }
    return NULL;
}

// 0x801E7F88
extern "C" void fn_801E7F88(void* p) {
    if (fn_801E95E8(*(void**)((u8*)p + 0x8), 4) != 0) {
        return;
    }
    switch (fn_801E961C(*(void**)((u8*)p + 0x8), 5)) {
    case 0:
        fn_801E9428(*(void**)((u8*)p + 0x8), 4);
        break;
    }
}

// 0x801E85A0
extern "C" void fn_801E85A0(void* p) {
    u8* q = (u8*)p + *(s32*)((u8*)p + 0x18) * 4;
    if ((*(u8*)(*(u8**)(q + 0x34) + 0x5) & 1) == 0) {
        return;
    }
    fn_801E9428(*(void**)(q + 0xC), 5);
}

// 0x801E8890
extern "C" void fn_801E8890(void* p) {
    u8* q = (u8*)p + *(s32*)((u8*)p + 0x18) * 4;
    if ((*(u8*)(*(u8**)(q + 0x2C) + 0x5) & 1) == 0) {
        return;
    }
    fn_801E9428(*(void**)(q + 0xC), 2);
}

// 0x801E8984
extern "C" void fn_801E8984(void* p) {
    u8* q = (u8*)p + *(s32*)((u8*)p + 0x18) * 4;
    if ((*(u8*)(*(u8**)(q + 0x2C) + 0x5) & 1) == 0) {
        return;
    }
    fn_801E9428(*(void**)(q + 0xC), 0);
}

// 0x801E8A78
extern "C" void fn_801E8A78(void* p) {
    if ((*(u8*)(*(u8**)((u8*)p + 0x28) + 0x5) & 1) == 0) {
        return;
    }
    fn_801E9428(*(void**)((u8*)p + 0x8), 5);
}

// 0x801E8B24
extern "C" void fn_801E8B24(void* p) {
    u8* q = (u8*)p + *(s32*)((u8*)p + 0x1C) * 4;
    if (*(s32*)(*(u8**)(q + 0xC)) != 5) {
        return;
    }
    fn_801E9428(*(void**)((u8*)p + 0x8), 2);
}

// 0x801E8B5C
extern "C" void fn_801E8B5C(void* p) {
    if ((*(u8*)(*(u8**)((u8*)p + 0x24) + 0x5) & 1) == 0) {
        return;
    }
    fn_801E9428(*(void**)((u8*)p + 0x8), 2);
}

// 0x801E897C
extern "C" void fn_801E897C() {}

// 0x801E8980
extern "C" void fn_801E8980() {}

// 0x801E8A70
extern "C" void fn_801E8A70() {}

// 0x801E8A74
extern "C" void fn_801E8A74() {}

// 0x801E8B50
extern "C" void fn_801E8B50() {}

// 0x801E8B54
extern "C" void fn_801E8B54() {}

// 0x801E8B58
extern "C" void fn_801E8B58() {}

// 0x801E9804
extern "C" void fn_801E9804() {}

// 0x801E93C0
struct Vec3 {
    u32 x; // at 0x0
    u32 y; // at 0x4
    u32 z; // at 0x8
};

extern "C" void fn_801E93C0(void* p, const Vec3* pA, const Vec3* pB, s32 index) {
    Vec3* pDst = (Vec3*)((u8*)*(u8**)((u8*)p + 0x18) + index * 0xC);
    pDst->x = pA->x;
    pDst->y = pA->y;
    pDst->z = pA->z;
    Vec3* pDst2 = (Vec3*)((u8*)*(u8**)((u8*)p + 0x1C) + index * 0xC);
    pDst2->x = pB->x;
    pDst2->y = pB->y;
    pDst2->z = pB->z;
}

// 0x801E9404
extern "C" void fn_801E9404(void* p, s32 value) {
    *(s32*)((u8*)p + 0x4) = value;
    *(s32*)((u8*)p + 0x0) = value;
    *(s32*)((u8*)p + 0x8) = value;
    *(u8*)((u8*)p + 0x10) = 1;
    *(u8*)((u8*)p + 0x11) = 0;
    *(s32*)((u8*)p + 0xC) = 0;
}

// 0x801E9428
extern "C" void fn_801E9428(void* p, s32 value) {
    *(s32*)((u8*)p + 0x8) = value;
    *(u8*)((u8*)p + 0x10) = 1;
    *(u8*)((u8*)p + 0x11) = 1;
}

// 0x801E95E8
extern "C" s32 fn_801E95E8(void* p, s32 value) {
    s32 result = 0;
    if (value == *(s32*)((u8*)p + 0x0)) {
        if (value == *(s32*)((u8*)p + 0x8) || *(u8*)((u8*)p + 0x10) == 0) {
            result = 1;
        }
    }
    return result;
}

// 0x801E961C
extern "C" s32 fn_801E961C(void* p, s32 value) {
    s32 result = 0;
    if (value == *(s32*)((u8*)p + 0x0) ||
        (value == *(s32*)((u8*)p + 0x8) && *(u8*)((u8*)p + 0x10) != 0)) {
        result = 1;
    }
    return result;
}

// 0x801E9650
extern "C" void fn_801E9650(void* p, s32 index) {
    fn_801E7F5C(*(void**)((u8*)p + 0x60), index);
}

// 0x801E9854
extern "C" void fn_801E9854(void* p) {
    fn_801E7F88(*(void**)((u8*)p + 0x60));
}

class UnkVirtual2 {
public:
    virtual void fn0();
    virtual void fn1();
    virtual void fn2();
    virtual void fn3();
};

// 0x801E97C4
extern "C" void fn_801E97C4(void* p) {
    if (*(s32*)(*(u8**)((u8*)p + 0x34)) == 0) {
        return;
    }
    if (*(s32*)(*(u8**)((u8*)p + 0x34)) == 8 && *(s32*)((u8*)p + 0x38) != 0) {
        return;
    }
    ((UnkVirtual2*)*(void**)((u8*)p + 0x60))->fn3();
}

// 0x801E9784
extern "C" void fn_801E9784(void* p) {
    if (*(s32*)(*(u8**)((u8*)p + 0x34)) == 0) {
        return;
    }
    if (*(s32*)(*(u8**)((u8*)p + 0x34)) == 8 && *(s32*)((u8*)p + 0x38) != 0) {
        return;
    }
    ((UnkVirtual2*)*(void**)((u8*)p + 0x6C))->fn3();
}

// 0x801E98A0
extern "C" void fn_801E98A0(void* p) {
    *(s32*)(*(u8**)((u8*)p + 0x70) + 0x78) = *(s32*)((u8*)p + 0xC);
    *(s32*)(*(u8**)((u8*)p + 0x70) + 0xC4) = *(s32*)((u8*)p + 0x10);
    *(s32*)(*(u8**)((u8*)p + 0x70) + 0x110) = *(s32*)((u8*)p + 0x14);
    *(s32*)(*(u8**)((u8*)p + 0x70) + 0x15C) = *(s32*)((u8*)p + 0x18);
    fn_801D19DC(*(void**)((u8*)p + 0x70), -1);
}

// 0x801E985C
extern "C" void fn_801E985C(void* p) {
    if (fn_801D1948(*(void**)((u8*)p + 0x70)) != 0) {
        fn_801EA51C(*(void**)((u8*)p + 0x34), 8);
    }
}

// 0x801E9E7C
extern "C" void fn_801E9E7C(void* p) {
    *(s32*)((u8*)p + 0x4C) = -1;
}

// 0x801E9ED4
extern "C" void fn_801E9ED4(void* p) {
    fn_801E8320(*(void**)((u8*)p + 0x60));
    s32 value = *(s32*)((u8*)p + 0x3C);
    *(u8*)((u8*)p + 0x50) = 1;
    *(s32*)((u8*)p + 0x48) = value;
}

// 0x801EA378
class UnkVirtual1 {
public:
    virtual void fn0(s32 value);
};

extern "C" void fn_801EA378() {
    if (lbl_804BF710 != NULL) {
        ((UnkVirtual1*)lbl_804BF710)->fn0(1);
    }
    lbl_804BF710 = NULL;
}

// 0x801EA414
extern "C" void fn_801EA414(void* p) {
    void* pObj = ::operator new(0x78);
    if (pObj != NULL) {
        pObj = fn_801EA1C4(pObj, p);
    }
    lbl_804BF710 = pObj;
}

// 0x801E94C8
class UnkPtmfObj {};

struct UnkPtmf0 {
    s32 index;                          // at 0x0
    u8 pad_04[0x10];                     // at 0x4
    UnkPtmfObj* pObj;                   // at 0x14
    u8 pad_18[0x8];                      // at 0x18
    void (UnkPtmfObj::**pmf)();         // at 0x20
};

extern "C" void fn_801E94C8(UnkPtmf0* p) {
    if (p->pmf[p->index] != NULL) {
        (p->pObj->*p->pmf[p->index])();
    }
}

// 0x801E9528
struct UnkPtmf1 {
    s32 index;                          // at 0x0
    u8 pad_04[0x10];                     // at 0x4
    UnkPtmfObj* pObj;                   // at 0x14
    u8 pad_18[0x4];                      // at 0x18
    void (UnkPtmfObj::**pmf)();         // at 0x1C
};

extern "C" void fn_801E9528(UnkPtmf1* p) {
    if (p->pmf[p->index] != NULL) {
        (p->pObj->*p->pmf[p->index])();
    }
}

// 0x801E9588
struct UnkPtmf2 {
    s32 index;                          // at 0x0
    u8 pad_04[0x10];                     // at 0x4
    UnkPtmfObj* pObj;                   // at 0x14
    void (UnkPtmfObj::**pmf)();         // at 0x18
};

extern "C" void fn_801E9588(UnkPtmf2* p) {
    if (p->pmf[p->index] != NULL) {
        (p->pObj->*p->pmf[p->index])();
    }
}

// 0x801E9808
extern "C" void fn_801E9808(void* p) {
    if (fn_801E95E8(*(void**)(*(u8**)((u8*)p + 0x60) + 0x8), 5) != 0) {
        fn_801EA51C(*(void**)((u8*)p + 0x34), 8);
    }
}

// 0x801E9A1C
extern "C" void fn_801E9A1C(void* p) {
    fn_801E80F8(*(void**)((u8*)p + 0x60));
    if (fn_801D71E0(*(void**)((u8*)p + 0x68)) != 0) {
        fn_801EA51C(*(void**)((u8*)p + 0x34), 7);
    }
}

// 0x801E9A68
extern "C" void fn_801E9A68(void* p) {
    s32 speaker = getSpeakerFlag__14RPSysPlayerMgrCFl(spInstance__14RPSysPlayerMgr, -1);
    fn_801D7210(*(void**)((u8*)p + 0x68), speaker);
    fn_801C9778(*(void**)((u8*)p + 0x6C), 0);
    *(s32*)((u8*)p + 0x38) = 2;
}

// 0x801E9E88
extern "C" void fn_801E9E88(void* p) {
    if (fn_801E95E8(*(void**)(*(u8**)((u8*)p + 0x60) + 0x8), 2) != 0) {
        fn_801EA51C(*(void**)((u8*)p + 0x34), 2);
    }
}

// 0x801EA3BC
extern "C" void* fn_801EA3BC(void* p, s32 flag) {
    if (p != NULL) {
        __dt__18IRPSysHostIOSocketFv(p, 0);
        if (flag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}

// 0x801E851C
extern "C" void fn_801E851C(void* p) {
    if (*(s32*)(*(u8**)((u8*)p + 0x8)) != 0 && *(s32*)(*(u8**)((u8*)p + 0x8)) != 5) {
        draw__11RPSysLayoutFv(*(void**)((u8*)p + 0x20));
        for (s32 i = 0; i < *(s32*)((u8*)lbl_804BF710 + 0x8); i++) {
            ((UnkVirtual2*)*(void**)((u8*)p + i * 4 + 0x5C))->fn3();
        }
    }
}

// 0x801E8B7C
extern "C" void fn_801E8B7C(void* p) {
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)((u8*)p + 0x20));
    bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(*(void**)((u8*)p + 0x20), *(void**)((u8*)p + 0x24));
    void* q = *(void**)((u8*)p + 0x24);
    *(f32*)((u8*)q + 0x14) = (f32)*(s16*)((u8*)q + 0x8);
    *(u8*)((u8*)q + 0x5) = 0;
    *(u16*)((u8*)q + 0x6) = 1;
}

// 0x801E9710
extern "C" void fn_801E9710(void* p) {
    s32 value = *(s32*)(*(u8**)((u8*)p + 0x34));
    if (value != 0 && (value != 8 || *(s32*)((u8*)p + 0x38) == 0)) {
        ((UnkVirtual2*)*(void**)((u8*)p + 0x64))->fn3();
        if (*(void**)((u8*)p + 0x70) != NULL) {
            fn_801D1AA8(*(void**)((u8*)p + 0x70));
        }
    }
}

// 0x801E99A0
extern "C" void fn_801E99A0(void* p) {
    s32 flag = 0;
    if (*(u8*)((u8*)p + 0x30) != 0) {
        void* q = *(void**)((u8*)p + 0x70);
        if (q != NULL && fn_801D1950(q, -1) != 0) {
            flag = 1;
        }
    }
    fn_801EAC58(*(void**)((u8*)p + 0x64), *(void**)((u8*)p + 0x2C), flag);
    fn_801C9778(*(void**)((u8*)p + 0x6C), 0);
}

/**
 * @brief Selects and binds an entry of an object
 *
 * @param pObj Object
 * @param index Selected entry
 * @param value Value stored on selection
 * @return Whether an entry was selected
 */
extern "C" s32 fn_801E7FE8(u8* pObj, s32 index, s32 value) {
    if (fn_801E95E8(*(void**)(pObj + 8), 2) == 0) {
        return 0;
    }
    s32 i;
    u8* p = pObj;
    for (i = 0; i < 2; i++, p += 4) {
        if (i == index) {
            continue;
        }
        if (fn_801E95E8(*(void**)(pObj + 8), 2) == 0) {
            continue;
        }
        if (fn_801E961C(*(void**)(p + 0xC), 2) != 0) {
            continue;
        }
        if (fn_801E961C(*(void**)(p + 0xC), 3) != 0) {
            continue;
        }
        fn_801E9428(*(void**)(p + 0xC), 3);
    }
    if (fn_801E961C(*(void**)(pObj + 8), 3) != 0 ||
        fn_801E961C(*(void**)(pObj + 8), 5) != 0) {
        return 1;
    }
    *(s32*)(pObj + 0x1C) = index;
    *(s32*)(pObj + 0x6C) = value;
    fn_801E9428(*(void**)(pObj + 8), 3);
    fn_801E9428(*(void**)(pObj + index * 4 + 0xC), 4);
    return 1;
}

// --- T1874 retry functions ---

extern "C" void* castToBounding__11RPSysLayoutFPQ34nw4r3lyt4Pane(void* pPane);
extern "C" bool isInsideBounding__11RPSysLayoutFP16RPSysLytBoundingRCQ23EGG8Vector2f(
    void* pLayout, void* pBounding, const void* pVec);

// 0x801E80F8
extern "C" void fn_801E80F8(void* pObj) {
    u8* p = (u8*)pObj;
    s32 i;
    for (i = 0; i < 2; i++, p += 4) {
        if (fn_801E95E8(*(void**)((u8*)pObj + 8), 2) == 0) {
            continue;
        }
        if (fn_801E961C(*(void**)(p + 0xC), 2) != 0) {
            continue;
        }
        if (fn_801E961C(*(void**)(p + 0xC), 3) != 0) {
            continue;
        }
        fn_801E9428(*(void**)(p + 0xC), 3);
    }
}

// 0x801E8190
extern "C" s32 fn_801E8190(void* pObj, s32 index) {
    s32 i;
    u8* q;
    u8* p = (u8*)pObj;
    for (i = 0; i < 2; i++, p += 4) {
        if (i == index) {
            continue;
        }
        if (fn_801E95E8(*(void**)((u8*)pObj + 8), 2) == 0) {
            continue;
        }
        if (fn_801E961C(*(void**)(p + 0xC), 2) != 0) {
            continue;
        }
        if (fn_801E961C(*(void**)(p + 0xC), 3) != 0) {
            continue;
        }
        fn_801E9428(*(void**)(p + 0xC), 3);
    }
    if (fn_801E95E8(*(void**)((u8*)pObj + 8), 2) == 0) {
        return 0;
    }
    q = (u8*)pObj + index * 4;
    if (fn_801E961C(*(void**)(q + 0xC), 0) == 0) {
        if (fn_801E961C(*(void**)(q + 0xC), 1) == 0) {
            fn_801E9428(*(void**)(q + 0xC), 1);
        }
    }
    return 1;
}

// 0x801E8298
extern "C" s32 fn_801E8298(void* pObj, const void* pVec) {
    u8* p = (u8*)pObj;
    s32 i;
    for (i = 0; i < 2; i++, p += 4) {
        void* pBounding = castToBounding__11RPSysLayoutFPQ34nw4r3lyt4Pane(*(void**)(p + 0x44));
        if (isInsideBounding__11RPSysLayoutFP16RPSysLytBoundingRCQ23EGG8Vector2f(
                *(void**)((u8*)pObj + 0x20), pBounding, pVec)) {
            return i;
        }
    }
    return -1;
}

// 0x801E92E0
class UnkCallbackTarget {
public:
    void fn();
};

typedef void (UnkCallbackTarget::*Callback)(void);

struct UnkCallbackList {
    s32 m0;   // at 0x0
    s32 m4;   // at 0x4
    s32 m8;   // at 0x8
    s32 mC;   // at 0xC
    u8 m10;   // at 0x10
    u8 m11;   // at 0x11
    u8 mPad12[2];
    UnkCallbackTarget* m14; // at 0x14
    Callback* m18;         // at 0x18
    Callback* m1C;         // at 0x1C
    Callback* m20;         // at 0x20
    s32 m24;               // at 0x24
    u8 m28;                // at 0x28
};

extern "C" UnkCallbackList* fn_801E92E0(UnkCallbackList* pThis, UnkCallbackTarget* pTarget,
                                        u32 count) {
    pThis->m24 = count;
    pThis->m14 = pTarget;
    pThis->m18 = new Callback[pThis->m24];
    pThis->m1C = new Callback[pThis->m24];
    pThis->m20 = new Callback[pThis->m24];

    for (s32 i = 0; i < pThis->m24; i++) {
        pThis->m18[i] = NULL;
        pThis->m1C[i] = NULL;
        pThis->m20[i] = NULL;
    }

    return pThis;
}

// 0x801E943C
extern "C" void fn_801E943C(UnkCallbackList* pThis) DECOMP_DONT_INLINE {
    if (pThis->m10 != 0) {
        if (pThis->m11 != 0) {
            fn_801E94C8((UnkPtmf0*)pThis);
        }

        pThis->m4 = pThis->m0;
        pThis->m0 = pThis->m8;
        pThis->m10 = 0;
        pThis->mC = 0;
        fn_801E9588((UnkPtmf2*)pThis);
    }

    fn_801E9528((UnkPtmf1*)pThis);

    if (pThis->mC < 0x7FFFFFFF) {
        pThis->mC++;
    }
}

extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
    void* pAnm, void* pPane, int flag);
extern "C" void forceBindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
    void* pAnm, void* pPane, int flag);
extern "C" void play__14RPSysLytAnmObjFs(void* pAnm, s16 frame);
extern "C" char lbl_80387168[];
extern "C" f32 lbl_804C1F40;
extern "C" f32 lbl_804C1F44;

class UnkVirtual18 {
public:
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(s32 value);
};

// 0x801E88BC
extern "C" void fn_801E88BC(void* p) {
    ((UnkVirtual18*)*(void**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x3C))->v17(1);
    forceBindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(void**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x2C),
        *(void**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x3C), 1);
    play__14RPSysLytAnmObjFs(
        *(void**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x2C),
        (s16) * (f32*)(*(u8**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x2C) + 0x14));
    f32 value = lbl_804C1F40;
    *(u8*)(*(u8**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x2C) + 0x4) = 1;
    *(f32*)(*(u8**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x2C) + 0x10) = value;
}

// 0x801E89B0
extern "C" void fn_801E89B0(void* p) {
    ((UnkVirtual18*)*(void**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x3C))->v17(1);
    forceBindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(void**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x2C),
        *(void**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x3C), 1);
    play__14RPSysLytAnmObjFs(
        *(void**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x2C),
        (s16) * (f32*)(*(u8**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x2C) + 0x14));
    f32 value = lbl_804C1F44;
    *(u8*)(*(u8**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x2C) + 0x4) = 0;
    *(f32*)(*(u8**)((u8*)p + *(s32*)((u8*)p + 0x18) * 4 + 0x2C) + 0x10) = value;
}

// 0x801E8A98
extern "C" void fn_801E8A98(void* p) {
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)((u8*)p + 0x20));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(void**)((u8*)p + 0x28),
        findPane__11RPSysLayoutFPCc(*(void**)((u8*)p + 0x20), lbl_80387168 + 0x179), 0);
    void* q = *(void**)((u8*)p + 0x28);
    *(f32*)((u8*)q + 0x14) = (f32) * (s16*)((u8*)q + 0x8);
    *(u8*)((u8*)q + 0x5) = 0;
    *(u16*)((u8*)q + 0x6) = 1;
}

extern "C" void fn_801E74FC(void* p, s32 value);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
    void* pTextBox, void* pMessage, u32 id, s32 num, int flag, ...);
extern "C" char* lbl_80387128[];

struct UnkNameTable {
    char* names[16];
};

// 0x801E8320
extern "C" void fn_801E8320(void* p) {
    if (fn_801E95E8(*(void**)((u8*)p + 8), 0) == 0 &&
        fn_801E961C(*(void**)((u8*)p + 8), 5) == 0) {
        return;
    }

    char* names[16];
    for (s32 j = 0; j < 16; j++) {
        names[j] = lbl_80387128[j];
    }

    *(s32*)((u8*)p + 0x14) = *(s32*)((u8*)lbl_804BF710 + 8);

    for (s32 i = 0; i < 4; i++) {
        char* name = names[(*(s32*)((u8*)p + 0x14) - 1) * 4 + i];
        if (name != NULL) {
            *(void**)((u8*)p + 0x4C + i * 4) =
                findPane__11RPSysLayoutFPCc(*(void**)((u8*)p + 0x20), name);
        } else {
            *(void**)((u8*)p + 0x4C + i * 4) = NULL;
        }
    }

    fn_801E9428(*(void**)((u8*)p + 8), 1);

    for (s32 i = 0; i < 4; i++) {
        if (i < *(s32*)((u8*)p + 0x14)) {
            fn_801E74FC(*(void**)((u8*)p + 0x5C + i * 4), 1);
        } else {
            fn_801E74FC(*(void**)((u8*)p + 0x5C + i * 4), 0);
        }
    }

    *(s32*)((u8*)p + 0x1C) = -1;

    void* pMessage = *(void**)((u8*)lbl_804BF710 + 0x74);
    if (*(s32*)((u8*)p + 0x14) == 1) {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            findTextBox__11RPSysLayoutFPCc(*(void**)((u8*)p + 0x20), lbl_80387168 + 0xF8), pMessage,
            0x26C, 0, 0);
    } else {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            findTextBox__11RPSysLayoutFPCc(*(void**)((u8*)p + 0x20), lbl_80387168 + 0xF8), pMessage,
            0x26C, 1, 0);
    }
}

extern "C" void fn_801EA530(void* p, s32 value);
extern "C" void fn_801C970C(void* p, s32 value);
extern "C" void fn_801D21A8(void* p);
extern "C" void fn_801E9FF8(void* p, void* q) DECOMP_DONT_INLINE;

class UnkVirtual4 {
public:
    virtual void v0(void* p);
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

struct Unk9658Data {
    s32 words[10]; // at 0x0
};

// 0x801E9658
extern "C" void fn_801E9658(void* p, u8* src) {
    fn_801E9FF8(p, *(void**)((u8*)p + 0x68));
    s32 w0 = *(s32*)(src + 0x0);
    s32 w1 = *(s32*)(src + 0x4);
    s32 w2 = *(s32*)(src + 0x8);
    s32 w3 = *(s32*)(src + 0xC);
    s32 w4 = *(s32*)(src + 0x10);
    s32 w5 = *(s32*)(src + 0x14);
    s32 w6 = *(s32*)(src + 0x18);
    s32 w7 = *(s32*)(src + 0x1C);
    s32 w8 = *(s32*)(src + 0x20);
    s32 w9 = *(s32*)(src + 0x24);
    u8 b = *(u8*)(src + 0x28);
    *(s32*)((u8*)p + 0x2C) = w9;
    *(s32*)((u8*)p + 0x28) = w8;
    *(s32*)((u8*)p + 0x24) = w7;
    *(s32*)((u8*)p + 0x20) = w6;
    *(s32*)((u8*)p + 0x1C) = w5;
    *(s32*)((u8*)p + 0x18) = w4;
    *(s32*)((u8*)p + 0x14) = w3;
    *(s32*)((u8*)p + 0x10) = w2;
    *(s32*)((u8*)p + 0xC) = w1;
    *(s32*)((u8*)p + 0x8) = w0;
    *(u8*)((u8*)p + 0x30) = b;
    *(s32*)((u8*)p + 0x38) = -1;
    fn_801EA51C(*(void**)((u8*)p + 0x34), 1);
}

// 0x801E9FF8
extern "C" void fn_801E9FF8(void* p, void* q) {
    fn_801EA530(*(void**)((u8*)p + 0x34), 0);
    *(s32*)((u8*)p + 0x38) = -1;
    *(s32*)((u8*)p + 0x3C) = 1;
    *(s32*)((u8*)p + 0x40) = 1;
    *(f32*)((u8*)p + 0x54) = EGG::Vector2f::zero.x;
    *(f32*)((u8*)p + 0x58) = EGG::Vector2f::zero.y;
    *(s32*)((u8*)p + 0x48) = -1;
    *(s32*)((u8*)p + 0x4C) = -1;
    *(u8*)((u8*)p + 0x5C) = 0;
    *(void**)((u8*)p + 0x68) = q;
    ((UnkVirtual4*)*(void**)((u8*)p + 0x60))->v1();
    ((UnkVirtual4*)*(void**)((u8*)p + 0x64))->v1();
    ((UnkVirtual4*)*(void**)((u8*)p + 0x6C))->v1();
    fn_801C970C(*(void**)((u8*)p + 0x6C), 0);
    fn_801C9778(*(void**)((u8*)p + 0x6C), 0);
    if (*(void**)((u8*)p + 0x70) != NULL) {
        fn_801D21A8(*(void**)((u8*)p + 0x70));
    }
}

extern "C" void calc__11RPSysLayoutFv(void* p);

// TODO(fork): 93.46% registers: retail spills the two f32 locals (0x8/0xC of the
// frame) and reloads 0x5C for the call; we keep them in f1/f0 and reuse pDst.
// 0x801E8BF0
extern "C" void fn_801E8BF0(void* p) {
    fn_801E943C(*(UnkCallbackList**)((u8*)p + 8));
    u8* q = (u8*)p;
    for (s32 i = 0; i < 2; i++, q += 4) {
        *(s32*)((u8*)p + 0x18) = i;
        fn_801E943C(*(UnkCallbackList**)(q + 0xC));
    }
    if (*(s32*)(*(u8**)((u8*)p + 8)) != 0 && *(s32*)(*(u8**)((u8*)p + 8)) != 5) {
        calc__11RPSysLayoutFv(*(void**)((u8*)p + 0x20));
        s32 i = 0;
        u8* q2 = (u8*)p;
        while (i < *(s32*)((u8*)lbl_804BF710 + 8)) {
            f32 x = *(f32*)(*(u8**)(q2 + 0x4C) + 0x90);
            f32 y = *(f32*)(*(u8**)(q2 + 0x4C) + 0xA0);
            UnkVirtual4* pDst = (UnkVirtual4*)*(void**)(q2 + 0x5C);
            *(f32*)((u8*)pDst + 0xC) = x;
            *(f32*)((u8*)pDst + 0x10) = y;
            pDst->v2();
            q2 += 4;
            i++;
        }
    }
}
extern "C" s32 fn_801EA678(void* p, s32 value);
extern "C" void fn_801EABF4(void* p, s32 value);
extern "C" void* spActiveController__19RPSysCoreController;

// 0x801E98DC
extern "C" void fn_801E98DC(void* p) {
    if (fn_801EA678(*(void**)((u8*)*(void**)((u8*)p + 0x64) + 8), 3) != 0) {
        if ((*(u32*)((u8*)spActiveController__19RPSysCoreController + 0x18) & 0x800) != 0) {
            fn_801EABF4(*(void**)((u8*)p + 0x64),
                        getSpeakerFlag__14RPSysPlayerMgrCFl(spInstance__14RPSysPlayerMgr, -1));
        }
    }
    if (fn_801EA678(*(void**)((u8*)*(void**)((u8*)p + 0x64) + 8), 6) != 0) {
        if (*(u8*)((u8*)p + 0x30) != 0 && *(void**)((u8*)p + 0x70) != NULL &&
            fn_801D1950(*(void**)((u8*)p + 0x70), -1) != 0) {
            fn_801EA51C(*(void**)((u8*)p + 0x34), 6);
        } else {
            fn_801EA51C(*(void**)((u8*)p + 0x34), 8);
        }
    }
}

// 0x801E9ABC
// fabricated
struct Unk801E9ABCOwner {
    u8 _00[0x08];
    void* unk8;   // at 0x8
    u8 _0C[0x10];
    s32 unk1C;    // at 0x1C
};

// fabricated
struct Unk801E9ABC {
    u8 _00[0x2C];
    s32 unk2C;                     // at 0x2C
    u8 _30[0x04];
    void* unk34;                   // at 0x34
    u8 _38[0x04];
    s32 unk3C;                     // at 0x3C
    u8 _40[0x20];
    Unk801E9ABCOwner* pOwner;      // at 0x60
};

extern "C" void fn_801E9ABC(Unk801E9ABC* p) {
    if (p->unk3C != -1) {
        fn_801E8190(p->pOwner, p->unk3C);
    } else {
        fn_801E80F8(p->pOwner);
    }
    s32 flag = 0;
    if (p->pOwner->unk1C != -1 && fn_801E95E8(p->pOwner->unk8, 2) != 0) {
        flag = 1;
    }
    if (flag != 0) {
        if (p->unk3C == 1) {
            if (p->unk2C == -1) {
                fn_801EA51C(p->unk34, 8);
            } else {
                fn_801EA51C(p->unk34, 5);
            }
        } else {
            fn_801EA51C(p->unk34, 7);
        }
    }
}

// 0x801E9B84
extern "C" void fn_801E9B84(void* p) {
    s32 speaker = getSpeakerFlag__14RPSysPlayerMgrCFl(spInstance__14RPSysPlayerMgr, -1);
    fn_801E7FE8((u8*)*(void**)((u8*)p + 0x60), *(s32*)((u8*)p + 0x3C), speaker);
    *(u8*)((u8*)p + 0x50) = 0;
    fn_801C9778(*(void**)((u8*)p + 0x6C), 0);
    switch (*(s32*)((u8*)p + 0x3C)) {
    case 1:
        *(s32*)((u8*)p + 0x38) = 0;
        break;
    case 0:
        *(s32*)((u8*)p + 0x38) = 1;
        break;
    case -1:
        break;
    }
}

extern "C" void* spInstance__18RPSysCursorDrawMgr;
extern "C" EGG::Vector2f* getActiveCursorPos__18RPSysCursorDrawMgrCFv(void* p);
extern "C" void fn_801EA490(void* p);
extern "C" void fn_801D1AC0(void* p);

// 0x801E9F14
extern "C" void fn_801E9F14(void* p) {
    EGG::Vector2f* pPos =
        getActiveCursorPos__18RPSysCursorDrawMgrCFv(spInstance__18RPSysCursorDrawMgr);
    s32 value = *(s32*)((u8*)p + 0x48);
    *(f32*)((u8*)p + 0x54) = pPos->x;
    *(f32*)((u8*)p + 0x58) = pPos->y;
    *(s32*)((u8*)p + 0x4C) = value;
    *(s32*)((u8*)p + 0x48) = fn_801E8298(*(void**)((u8*)p + 0x60), (void*)((u8*)p + 0x54));
    fn_801EA490(*(void**)((u8*)p + 0x34));
    s32 state = *(s32*)(*(void**)((u8*)p + 0x34));
    if (state == 0 || (state == 8 && *(s32*)((u8*)p + 0x38) != 0)) {
        return;
    }
    if (*(s32*)((u8*)p + 0x3C) != -1) {
        *(s32*)((u8*)p + 0x40) = *(s32*)((u8*)p + 0x3C);
    }
    ((UnkVirtual4*)*(void**)((u8*)p + 0x60))->v2();
    ((UnkVirtual4*)*(void**)((u8*)p + 0x64))->v2();
    ((UnkVirtual4*)*(void**)((u8*)p + 0x6C))->v2();
    if (*(void**)((u8*)p + 0x70) != NULL) {
        fn_801D1AC0(*(void**)((u8*)p + 0x70));
    }
}

extern "C" void* spInstance__20RPSysResourceManager;
extern "C" void* LoadGameLocalArchive__20RPSysResourceManagerFlPQ23EGG4Heap(long id,
                                                                          void* pHeap);
extern "C" void* GetMessageResource__20RPSysResourceManagerFPCc(const char* pName);
extern "C" void __ct__12RPSysMessageFPCvPQ23EGG4Heap(void* p, const void* pData, void* pHeap);
extern "C" void fn_801D2204(void* p, void* q, void* r, s32 flag);
extern "C" char lbl_80387420[];

// 0x801EA0D8
extern "C" void fn_801EA0D8(void* p) {
    void* pArchive = LoadGameLocalArchive__20RPSysResourceManagerFlPQ23EGG4Heap(-1, NULL);
    void* pMsgRes = GetMessageResource__20RPSysResourceManagerFPCc(lbl_80387420);
    void* pMsg = ::operator new(0x20);
    if (pMsg != NULL) {
        __ct__12RPSysMessageFPCvPQ23EGG4Heap(pMsg, pMsgRes, NULL);
    }
    *(void**)((u8*)p + 0x74) = pMsg;
    ((UnkVirtual4*)*(void**)((u8*)p + 0x60))->v0(pArchive);
    ((UnkVirtual4*)*(void**)((u8*)p + 0x64))->v0(pArchive);
    ((UnkVirtual4*)*(void**)((u8*)p + 0x6C))
        ->v0(*(void**)((u8*)spInstance__20RPSysResourceManager + 0x30));
    if (*(void**)((u8*)p + 0x70) != NULL) {
        fn_801D2204(*(void**)((u8*)p + 0x70), *(void**)((u8*)spInstance__20RPSysResourceManager + 0x30),
                    *(void**)((u8*)p + 0x74), 0);
    }
}

extern "C" u16 sTVModeWidths__Q23EGG6Screen[2];
extern "C" u16 sTVModeHeights__Q23EGG6Screen[2];
extern "C" s32 sTVMode__Q23EGG6Screen;
extern "C" f32 lbl_804C1F28;
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void startPointCursorSe__13RPSndAudioMgrFPCcRCQ34nw4r4math4VEC2fUl(
    void* pMgr, const char* pName, const void* pVec, f32 value, u32 arg);

// 0x801E7EB4
extern "C" void fn_801E7EB4(u8* pObj, s32 index) {
    u8* pEntry = *(u8**)(pObj + index * 4 + 0x44);
    f32 vec[2];

    vec[0] = *(f32*)(pEntry + 0x90) /
             (f32)(u16)((u32)sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen]);
    vec[1] = *(f32*)(pEntry + 0xA0) /
             (f32)(u16)((u32)sTVModeHeights__Q23EGG6Screen[sTVMode__Q23EGG6Screen]);

    startPointCursorSe__13RPSndAudioMgrFPCcRCQ34nw4r4math4VEC2fUl(
        spInstance__13RPSndAudioMgr, (const char*)(lbl_80387168 + 0xDD), vec, lbl_804C1F28, 0);
}
