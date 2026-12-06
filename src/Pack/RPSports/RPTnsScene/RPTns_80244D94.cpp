#include <Pack/types_pack.h>
#include <egg/core/eggController.h>

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, s32 flag);
extern "C" void fn_802400A4(void* pObj);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pObj);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(void* pObj, void* pAnm, bool flag);
extern "C" f32 getFrameMax__14RPSysLytAnmObjFv(void* pObj);
extern "C" void play__14RPSysLytAnmObjFs(void* pObj, s16 frame);
extern "C" void startDynAnmOut__11RPSysLayoutFs(void* pObj, s16 arg);
extern "C" void draw__11RPSysLayoutFv(void* pObj);
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr, s32 index);
extern "C" void getDpdPos__Q23EGG10CoreStatusCFv(void* pOut, void* pStatus);

// Extern Data
extern "C" u32 lbl_803C4D98[];
extern "C" void* sInstance__Q23EGG17CoreControllerMgr;
extern "C" f32 lbl_804C2EC0;
extern "C" f32 lbl_804C2F10;
extern "C" f32 lbl_804C2F20;
extern "C" f32 lbl_804C2ED8;
extern "C" f32 lbl_804BF670[2];

extern "C" void* fn_80246DD8(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_80246E34(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_80246E90(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_80246EEC(u8* pObj, s32 arg) {
    if (*(s32*)(pObj + 0x30) != arg) {
        unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0x8));
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(void**)(pObj + 0xC), *(void**)(pObj + 0x10), true);
        u8* pAnm = *(u8**)(pObj + 0xC);
        *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
        *(u8*)(pAnm + 0x5) = 0;
        *(u16*)(pAnm + 0x6) = 1;
    }
    *(s32*)(pObj + 0x30) = arg;
}

extern "C" void fn_80246F80(u8* pObj) {
    *(u32*)(pObj + 0x2C) &= ~1;
}

extern "C" void fn_80246F90(u8* pObj) {
    *(u32*)(pObj + 0x2C) |= 1;
}

extern "C" void fn_80246FA0(u8* pObj) {
    s32 result = 0;
    s32 flags = *(s32*)(pObj + 0x2C);
    if (!(flags & 2)) {
        if (flags & 4) {
            result = 1;
        }
    }
    if (result != 0) {
        return;
    }
    draw__11RPSysLayoutFv(*(void**)(pObj + 0x8));
}

extern "C" void fn_80247170(u8* pObj) {
    *(u32*)(pObj + 0x2C) = 4;
    startDynAnmOut__11RPSysLayoutFs(*(void**)(pObj + 0x8), 0);
    *(s32*)(pObj + 0x30) = -1;
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0x8));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(void**)(pObj + 0xC), *(void**)(pObj + 0x10), true);
    u8* pAnm = *(u8**)(pObj + 0xC);
    *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
    *(u8*)(pAnm + 0x5) = 0;
    *(u16*)(pAnm + 0x6) = 1;
    *(s32*)(pObj + 0x30) = 0;
}

extern "C" void* fn_802473B0(u8* pObj) {
    fn_802400A4(pObj);
    *(u32*)(pObj + 0x2C) = 0;
    *(u32*)(pObj + 0x0) = (u32)lbl_803C4D98;
    return pObj;
}

extern "C" void* fn_802473F4(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_80247450(u8* pObj, s32 arg) {
    if (*(s32*)(pObj + 0x34) != arg) {
        unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0x8));
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(void**)(pObj + 0x10), *(void**)(pObj + 0x18), true);
        u8* pAnm = *(u8**)(pObj + 0x10);
        *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
        *(u8*)(pAnm + 0x5) = 0;
        *(u16*)(pAnm + 0x6) = 1;
    }
    *(s32*)(pObj + 0x34) = arg;
}

extern "C" void fn_802474E4(u8* pObj) {
    *(u32*)(pObj + 0x30) &= ~1;
}

extern "C" void fn_802474F4(u8* pObj) {
    *(u32*)(pObj + 0x30) |= 1;
}

extern "C" void fn_80247504(u8* pObj) {
    s32 result = 0;
    s32 flags = *(s32*)(pObj + 0x30);
    if (!(flags & 2)) {
        if (flags & 4) {
            result = 1;
        }
    }
    if (result != 0) {
        return;
    }
    draw__11RPSysLayoutFv(*(void**)(pObj + 0x8));
}

extern "C" void fn_80245C90(u8* pObj) {
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0xC));
    *(f32*)(pObj + 0x20) = lbl_804BF670[0];
    *(f32*)(pObj + 0x24) = lbl_804BF670[1];
    *(s32*)(pObj + 0x28) = 0;
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0xC));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(void**)(pObj + 0x14), *(void**)(pObj + 0x1C), true);
    void* pAnm = *(void**)(pObj + 0x14);
    s16 frame = (s16)(getFrameMax__14RPSysLytAnmObjFv(pAnm) - lbl_804C2EC0);
    play__14RPSysLytAnmObjFs(pAnm, frame);
}

extern "C" void fn_80245290(u8* pObj, s32 arg) {
    if (arg == 0) {
        u8* pEntry = pObj + 0x7C + (*(s32*)(pObj + 0x14C) - 1) * 0x34;
        s32 i = *(s32*)(pObj + 0x14C) - 1;
        f32 zero = lbl_804C2EC0;
        do {
            void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
            if ((s8)*(u8*)((u8*)pCtrl + 0x72) > 0) {
                *(u32*)(pEntry + 0x0) = 1;
                pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
                    sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
                EGG::Vector2f pos;
                getDpdPos__Q23EGG10CoreStatusCFv(&pos, (u8*)pCtrl + 0x14);
                f32 y, x;
                x = pos.x;
                *(f32*)(pEntry + 0x14) = x;
                y = pos.y;
                *(f32*)(pEntry + 0x18) = y;
                *(f32*)(pEntry + 0xC) = x;
                *(f32*)(pEntry + 0x10) = y;
                *(f32*)(pEntry + 0x24) = zero;
            }
            i--;
            pEntry -= 0x34;
        } while (i >= 0);
    }
}

struct Vec3 {
    f32 x, y, z;
};

extern "C" void fn_8023191C(void* pMgr, const Vec3* pSrc, Vec3* pDst);
extern "C" void calc__11RPSysLayoutFv(void* pObj);
extern "C" void* lbl_804BF768;

extern "C" void fn_80245D20(u8* pObj) {
    *(u32*)(pObj + 0x5C) = 0;
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0xC));
    u8* pAnm = *(u8**)(pObj + 0x10);
    *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
    *(u8*)(pAnm + 0x5) = 0;
    *(u16*)(pAnm + 0x6) = 1;
    pAnm = *(u8**)(pObj + 0x14);
    *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
    *(u8*)(pAnm + 0x5) = 0;
    *(u16*)(pAnm + 0x6) = 1;
    *(f32*)(*(u8**)(pObj + 0x18) + 0x10) = 0.0f;
    pAnm = *(u8**)(pObj + 0x18);
    *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
    *(u8*)(pAnm + 0x5) = 0;
    *(u16*)(pAnm + 0x6) = 1;
    pAnm = *(u8**)(pObj + 0x1C);
    *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
    *(u8*)(pAnm + 0x5) = 0;
    *(u16*)(pAnm + 0x6) = 1;
    pAnm = *(u8**)(pObj + 0x20);
    *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
    *(u8*)(pAnm + 0x5) = 0;
    *(u16*)(pAnm + 0x6) = 1;
    *(f32*)(pObj + 0x50) = lbl_804BF670[0];
    *(f32*)(pObj + 0x54) = lbl_804BF670[1];
}

extern "C" void fn_80245358(u8* pObj) {
    u8* pCtrl = *(u8**)((u8*)lbl_804BF768 + 0x18) + *(s32*)(pObj + 0x8) * 4;
    u8* pData = *(u8**)(pCtrl + 0x4);
    s32 flag = (*(u32*)(pData + 0x2C) == 0);
    s32 cur = *(s32*)(pObj + 0x28);
    if (cur == 0 && flag != 0) {
        unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0xC));
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(void**)(pObj + 0x10), *(void**)(pObj + 0x1C), true);
        u8* pAnm = *(u8**)(pObj + 0x10);
        *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
        *(u8*)(pAnm + 0x5) = 0;
        *(u16*)(pAnm + 0x6) = 1;
    } else if (cur != 0 && flag == 0) {
        unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0xC));
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(void**)(pObj + 0x14), *(void**)(pObj + 0x1C), true);
        u8* pAnm = *(u8**)(pObj + 0x14);
        *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
        *(u8*)(pAnm + 0x5) = 0;
        *(u16*)(pAnm + 0x6) = 1;
    }
    *(s32*)(pObj + 0x28) = flag;
    Vec3 vec;
    vec.x = *(f32*)(pObj + 0x20);
    vec.y = *(f32*)(pObj + 0x24);
    vec.z = lbl_804C2ED8;
    fn_8023191C(*(void**)((u8*)lbl_804BF768 + 0x14), &vec, &vec);
    u8* pDst = *(u8**)(pObj + 0x18);
    *(f32*)(pDst + 0x2C) = vec.x;
    *(f32*)(pDst + 0x30) = vec.y;
    *(f32*)(pDst + 0x34) = vec.z;
    calc__11RPSysLayoutFv(*(void**)(pObj + 0xC));
}

extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(void* pMgr, const char* pName, u32* pSize);
extern "C" void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor, void* pFile, const char* pName);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(void* pHeap, void* pAccessor, const char* pName);
extern "C" void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void fn_80240074(void* pObj);
extern "C" void* spInstance__20RPUtlGameResourceMgr;
extern "C" u8 lbl_8038C000[];
extern "C" char* lbl_804C2EA8;
extern "C" char* lbl_804C2EAC;
extern "C" char* lbl_804C2EB0;
extern "C" char* lbl_804C2EB4;
extern "C" void* lbl_804BF770;
extern "C" u8 lbl_804A6000[];

// TODO(fork): 99.75% registers: the pane find loop counter takes r28 where retail has r29
extern "C" void fn_80245FC0(u8* pObj) {
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        *(void**)((u8*)spInstance__20RPUtlGameResourceMgr + 0x8), (const char*)(lbl_8038C000 + 0x323), NULL);
    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);
    *(void**)(pObj + 0xC) = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, (const char*)(lbl_8038C000 + 0x32E));
    const char* names1[2] = { lbl_804C2EA8, lbl_804C2EAC };
    for (s32 i = 1; i >= 0; i--) {
        *(void**)(pObj + i * 4 + 0x10) = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            *(void**)(pObj + 0xC), NULL, pAccessor, names1[i]);
    }
    const char* names2[2] = { lbl_804C2EB0, lbl_804C2EB4 };
    for (s32 i = 1; i >= 0; i--) {
        *(void**)(pObj + i * 4 + 0x18) = findPane__11RPSysLayoutFPCc(*(void**)(pObj + 0xC), names2[i]);
    }
}

// TODO(fork): 99.26% registers: the loop-invariant float and the constant pair take f1/f0 swapped
extern "C" void fn_80245E48(u8* pObj) {
    *(u32*)(pObj + 0x58) = 4;
    startDynAnmOut__11RPSysLayoutFs(*(void**)(pObj + 0x8), 0);
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0x8));

    u8* p6 = pObj + 0x9C;
    u8* p5 = pObj + 0x150 + (*(s32*)(lbl_804A6000 + 0x10) + 4) * 0x2C;
    s32 n1 = 3;
    const f32 zero = lbl_804C2EC0;
    do {
        *(u32*)(p6 + 0x7C) = 1;
        *(u32*)(p6 + 0x80) = (u32)p5;
        *(u32*)(p6 + 0x84) = n1;
        *(f32*)(p6 + 0x88) = lbl_804BF670[0];
        *(f32*)(p6 + 0x8C) = lbl_804BF670[1];
        *(f32*)(p6 + 0x90) = lbl_804BF670[0];
        *(f32*)(p6 + 0x94) = lbl_804BF670[1];
        *(f32*)(p6 + 0x98) = lbl_804BF670[0];
        *(f32*)(p6 + 0x9C) = lbl_804BF670[1];
        *(f32*)(p6 + 0xA0) = zero;
        *(u32*)(p6 + 0xA4) = 0;
        *(u32*)(p6 + 0xA8) = 0;
        *(u32*)(p6 + 0xAC) = 0;
        p6 -= 0x34;
    } while (--n1 >= 0);

    *(s32*)(pObj + 0x14C) = *(s32*)((u8*)lbl_804BF770 + 0x24);

    u8* p5b = pObj + 0x134;
    s32 n2 = 7;
    do {
        *(f32*)(p5b + 0x160) = lbl_804BF670[0];
        *(f32*)(p5b + 0x164) = lbl_804BF670[1];
        *(u32*)(p5b + 0x168) = 0;
        *(u32*)(p5b + 0x178) = 0;
        p5b -= 0x2C;
    } while (--n2 >= 0);

    u8* p4 = pObj + 0x18;
    s32 n3 = 3;
    do {
        *(f32*)(p4 + 0x2B0) = lbl_804BF670[0];
        *(f32*)(p4 + 0x2B4) = lbl_804BF670[1];
        p4 -= 0x8;
    } while (--n3 >= 0);

    *(u32*)(pObj + 0x2D4) = (u32)-1;
    *(u32*)(pObj + 0x2D0) = (u32)-1;

    u8* p30 = pObj + 0xC;
    s32 n4 = 3;
    do {
        fn_80240074(*(void**)(p30 + 0x5C));
        fn_80240074(*(void**)(p30 + 0x6C));
        p30 -= 4;
    } while (--n4 >= 0);
}

// Not reached before the batch's hard stop: signature stubs only.
extern "C" void fn_80245B00(u8* pObj) { (void)pObj; }

extern "C" void fn_802460B4(u8* pObj) { (void)pObj; }

extern "C" void fn_80246FD0(u8* pObj) { (void)pObj; }

extern "C" void fn_8024720C(u8* pObj) { (void)pObj; }

extern "C" void fn_802454C8(u8* pObj) { (void)pObj; }

extern "C" void fn_8024572C(u8* pObj) { (void)pObj; }

extern "C" void fn_80246254(u8* pObj) { (void)pObj; }

extern "C" void fn_80244D94(u8* pObj) { (void)pObj; }

extern "C" void fn_8024668C(u8* pObj) { (void)pObj; }
