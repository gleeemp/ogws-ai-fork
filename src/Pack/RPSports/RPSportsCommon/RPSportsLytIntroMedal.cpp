#include <types.h>

// Declarations of functions defined in other units
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);

// Declarations of data defined in other units
extern "C" u32 lbl_803C2FD0[3];
extern "C" u32 lbl_803C2FDC[3];
extern "C" f32 lbl_804C2104;
extern "C" f32 lbl_804C2110;

class UnkIntroMedalVtbl;

/**
 * @brief Layout-owning object seen by this unit
 */
struct UnkIntroMedal {
    u32 field_00;      // offset 0x0
    u32 field_04;      // offset 0x4
    u32 field_08;      // offset 0x8
    u32 field_0C;      // offset 0xC
    u32 field_10;      // offset 0x10
    u32 field_14;      // offset 0x14
    u32 field_18;      // offset 0x18
    u32 field_1C;      // offset 0x1C
    u32 field_20;      // offset 0x20
    u32 field_24;      // offset 0x24
    u32 field_28;      // offset 0x28
    u32 field_2C;      // offset 0x2C
    u32 field_30;      // offset 0x30
    u32 field_34;      // offset 0x34
    u32 field_38;      // offset 0x38
    u32 field_3C;      // offset 0x3C
    u32 field_40;      // offset 0x40
    u32 field_44;      // offset 0x44
    u32 field_48;      // offset 0x48
    u32 field_4C;      // offset 0x4C
    UnkIntroMedalVtbl* ptrs[3]; // offset 0x50..0x58
    s32 field_5C;      // offset 0x5C
    f32 field_60;      // offset 0x60
    u32 field_64;      // offset 0x64
    u32 field_68;      // offset 0x68
    f32 field_6C;      // offset 0x6C
    f32 field_70;      // offset 0x70
    u8 byte_74;        // offset 0x74
    u8 pad_75[0x17];    // offset 0x75
    u32 field_8C;      // offset 0x8C
    u8 pad_90[0x70];    // offset 0x90
    u32 field_100;     // offset 0x100
    u32 field_104;     // offset 0x104
    u32 field_108;     // offset 0x108
    u32 field_10C;     // offset 0x10C
    u32 field_110;     // offset 0x110
};

struct Point3 {
    u32 x, y, z;
};

extern "C" void fn_801FB8D4(void) {}

extern "C" void fn_801FD31C(void) {}

extern "C" void fn_801FCD88(UnkIntroMedal* pObj, u32 value) {
    pObj->field_68 = value;
}

extern "C" void fn_801FD320(UnkIntroMedal* pObj) {
    draw__11RPSysLayoutFv((void*)pObj->field_8C);
}

extern "C" int fn_801FBE84(UnkIntroMedal* pObj) {
    return pObj->field_5C == 5;
}

extern "C" bool fn_801FBE98(UnkIntroMedal* pObj) {
    return pObj->field_5C >= 4;
}

extern "C" void fn_801FBEB4(UnkIntroMedal* pObj) {
    if (pObj->field_5C == 0) {
        pObj->field_5C = 1;
    }
}

extern "C" void fn_801FBECC(UnkIntroMedal* pObj) {
    if (((u8*)pObj)[0x64] != 0) {
        draw__11RPSysLayoutFv((void*)pObj->field_04);
    }
}

extern "C" int fn_801FCD90(UnkIntroMedal* pObj) {
    return pObj->field_64 == 3;
}

extern "C" void fn_801FCDA4(UnkIntroMedal* pObj) {
    if (pObj->field_64 == 0) {
        pObj->field_64 = 1;
    }
}

extern "C" void fn_801FCDBC(UnkIntroMedal* pObj) {
    if (pObj->byte_74 != 0) {
        draw__11RPSysLayoutFv((void*)pObj->field_04);
    }
}

extern "C" void fn_801FAC10(UnkIntroMedal* pObj) {
    if (pObj->field_0C == 0) {
        Point3 pt = *(Point3*)lbl_803C2FD0;
        pObj->field_0C = 2;
        *(Point3*)&pObj->field_00 = pt;
        pObj->field_104 = 1;
    }
}

extern "C" void fn_801FAC60(UnkIntroMedal* pObj) {
    if (pObj->field_0C == 0) {
        Point3 pt = *(Point3*)lbl_803C2FDC;
        pObj->field_0C = 1;
        *(Point3*)&pObj->field_00 = pt;
        pObj->field_104 = 1;
    }
}

extern "C" void fn_801FD088(UnkIntroMedal* pObj) {
    UnkIntroMedal* p = pObj;
    unbindAllAnmObj__11RPSysLayoutFv((void*)p->field_04);
    f32 value = lbl_804C2110;
    p->field_64 = 0;
    p->field_6C = value;
    p->byte_74 = 0;
    p->field_70 = value;
}

extern "C" void fn_801FD2B4(UnkIntroMedal* pObj) {
    f32 value = lbl_804C2110;
    pObj->field_00 = 0;
    pObj->field_04 = 0;
    pObj->field_64 = 0;
    pObj->field_68 = -1;
    pObj->field_70 = value;
    pObj->byte_74 = 0;
    pObj->field_1C = 0;
    pObj->field_20 = 0;
    pObj->field_24 = 0;
    pObj->field_28 = 0;
    pObj->field_2C = 0;
    pObj->field_30 = 0;
    pObj->field_34 = 0;
    pObj->field_38 = 0;
    pObj->field_3C = 0;
    pObj->field_40 = 0;
    pObj->field_44 = 0;
    pObj->field_48 = 0;
    pObj->field_4C = 0;
    pObj->ptrs[0] = NULL;
    pObj->ptrs[1] = NULL;
    pObj->ptrs[2] = NULL;
}

// Declarations of data defined in other units
extern "C" void* lbl_804BF730;
extern "C" void* lbl_804BF740;
extern "C" void* lbl_804BF748;
extern "C" u8 lbl_803C2F80[];

// Declarations of functions defined in other units
extern "C" void fn_801C9C8C(void* pObj);
extern "C" void fn_801CB3B8(void* pObj);
extern "C" void fn_801CE024(void* pObj);
extern "C" void* fn_801F9410(void* pObj);

/**
 * @brief Virtual object type used by the singleton at lbl_804BF748
 */
class UnkIntroMedal0 {
public:
    virtual void Reset(int arg);
};

/**
 * @brief Manager object seen through lbl_804BF730
 */
struct UnkManager {
    u8 pad_00[0x44]; // offset 0x0
    s32 field_44;    // offset 0x44
    u8 pad_48[0x4];  // offset 0x48
    u32 field_4C;    // offset 0x4C
};

/**
 * @brief Object seen as a pane array at offset 0x1C
 */
struct UnkIntroMedalPanes {
    u32 field_00; // offset 0x0
    u32 field_04; // offset 0x4
    u32 field_08; // offset 0x8
    u32 field_0C; // offset 0xC
    u32 field_10; // offset 0x10
    u32 field_14; // offset 0x14
    u32 field_18; // offset 0x18
    void* panes[16]; // offset 0x1C..0x58
};

struct Entry8 {
    s32 key;   // offset 0x0
    s32 value; // offset 0x4
};

extern "C" void fn_801FAB6C(void) {
    if (lbl_804BF748 != NULL) {
        ((UnkIntroMedal0*)lbl_804BF748)->Reset(1);
    }
    lbl_804BF748 = NULL;
}

extern "C" void fn_801FABB0(void) {
    u8* pObj = (u8*)::operator new(0x5CC);
    if (pObj != NULL) {
        *(void**)pObj = lbl_803C2F80;
        fn_801C9C8C(pObj + 0xF8);
        fn_801CB3B8(pObj + 0x350);
        fn_801CE024(pObj + 0x5B4);
    }
    lbl_804BF748 = pObj;
}



/**
 * @brief Virtual object type iterated by fn_801FC378
 */
class UnkIntroMedalVtbl {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

// TODO(fork): 96% scheduling: with the counter initialised before the stores MWCC reuses r31 for the zero
// constant, so one `li` is missing; declared between or after the stores it emits both but schedules the
// counter's `li r31, 0` one slot off retail (93.33). Retail: li r0, stw 0x5C, li r31, stfs 0x60, stb x2.
extern "C" void fn_801FC378(UnkIntroMedal* pObj) {
    unbindAllAnmObj__11RPSysLayoutFv((void*)pObj->field_04);
    f32 value = lbl_804C2104;
    int i = 0;
    pObj->field_5C = 0;
    pObj->field_60 = value;
    ((u8*)pObj)[0x64] = 0;
    ((u8*)pObj)[0x65] = 0;
    while (i < 3) {
        pObj->ptrs[i]->v4();
        i++;
    }
}


extern "C" void fn_801F90D0(void* pObj);


extern "C" u32 lbl_804A48A0[];

extern "C" void fn_801FC648(void) {
    lbl_804A48A0[0] = 1;
    lbl_804A48A0[1] = 0;
    lbl_804A48A0[2] = 1;
    lbl_804A48A0[3] = 29610;
    lbl_804A48A0[4] = 0;
    lbl_804A48A0[5] = 1;
    lbl_804A48A0[6] = 1;
    lbl_804A48A0[7] = 1;
    lbl_804A48A0[8] = 29611;
    lbl_804A48A0[9] = 0;
    lbl_804A48A0[10] = 1;
    lbl_804A48A0[11] = 2;
    lbl_804A48A0[12] = 1;
    lbl_804A48A0[13] = 29612;
    lbl_804A48A0[14] = 0;
    lbl_804A48A0[15] = 0;
    lbl_804A48A0[16] = 0;
    lbl_804A48A0[17] = 2;
    lbl_804A48A0[18] = 29620;
    lbl_804A48A0[19] = 0;
    lbl_804A48A0[20] = 0;
    lbl_804A48A0[21] = 1;
    lbl_804A48A0[22] = 1;
    lbl_804A48A0[23] = 29621;
    lbl_804A48A0[24] = 0;
    lbl_804A48A0[25] = 0;
    lbl_804A48A0[26] = 2;
    lbl_804A48A0[27] = 1;
    lbl_804A48A0[28] = 29622;
    lbl_804A48A0[29] = 0;
    lbl_804A48A0[30] = 2;
    lbl_804A48A0[31] = 0;
    lbl_804A48A0[32] = 1;
    lbl_804A48A0[33] = 29630;
    lbl_804A48A0[34] = 0;
    lbl_804A48A0[35] = 2;
    lbl_804A48A0[36] = 1;
    lbl_804A48A0[37] = 1;
    lbl_804A48A0[38] = 29631;
    lbl_804A48A0[39] = 0;
    lbl_804A48A0[40] = 2;
    lbl_804A48A0[41] = 2;
    lbl_804A48A0[42] = 1;
    lbl_804A48A0[43] = 29632;
    lbl_804A48A0[44] = 0;
    lbl_804A48A0[45] = 4;
    lbl_804A48A0[46] = 0;
    lbl_804A48A0[47] = 1;
    lbl_804A48A0[48] = 29650;
    lbl_804A48A0[49] = 0;
    lbl_804A48A0[50] = 4;
    lbl_804A48A0[51] = 1;
    lbl_804A48A0[52] = 1;
    lbl_804A48A0[53] = 29652;
    lbl_804A48A0[54] = 0;
    lbl_804A48A0[55] = 4;
    lbl_804A48A0[56] = 2;
    lbl_804A48A0[57] = 1;
    lbl_804A48A0[58] = 29651;
    lbl_804A48A0[59] = 0;
    lbl_804A48A0[60] = 3;
    lbl_804A48A0[61] = 0;
    lbl_804A48A0[62] = 1;
    lbl_804A48A0[63] = 29642;
    lbl_804A48A0[64] = 0;
    lbl_804A48A0[65] = 3;
    lbl_804A48A0[66] = 1;
    lbl_804A48A0[67] = 1;
    lbl_804A48A0[68] = 29641;
    lbl_804A48A0[69] = 0;
    lbl_804A48A0[70] = 3;
    lbl_804A48A0[71] = 2;
    lbl_804A48A0[72] = 1;
    lbl_804A48A0[73] = 29640;
    lbl_804A48A0[74] = 0;
    lbl_804A48A0[75] = 5;
    lbl_804A48A0[76] = 3;
    lbl_804A48A0[77] = 0;
    lbl_804A48A0[78] = 0;
    lbl_804A48A0[79] = 0;
}

extern "C" s32 lbl_804BF750;
extern "C" const char* lbl_803C3018[];
extern "C" void* __ct__11RPSysEffectFPCcUlUl(void* pMem, const char* pName, u32 arg1, u32 arg2);


extern "C" void unbindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
    void* pAnmObj, void* pPane, bool flag);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
    void* pAnmObj, void* pPane, bool flag);
extern "C" s32 fn_801F93C4(void* pObj, s32 arg);
extern "C" void* sInstance__Q23EGG17CoreControllerMgr;
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* self, s32 index);



extern "C" s32 fn_801F93FC(void* pObj);


extern "C" s32 fn_801F9390(void* pObj, s32 arg);
extern "C" s32 fn_801F7FE4(s32 arg);

/**
 * @brief Pane object seen by this unit
 */
struct UnkPane {
    u8 pad_00[0xB7]; // offset 0x0
    u8 field_B7;     // offset 0xB7
};


extern "C" u8 lbl_803889A0[];
extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    void* pArchive, const char* pName, u32* pSize);
extern "C" void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor, void* pFile,
                                                           const char* pName);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);

extern "C" void fn_801FC3F0(UnkIntroMedal* pObj, void* pArchive, void* arg5) {
    u8* pBase = lbl_803889A0;
    pObj->field_00 = (u32)arg5;
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        pArchive, (const char*)(pBase + 0x73), NULL);
    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);
    pObj->field_04 = (u32)create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, (const char*)(pBase + 0x8A));
    pObj->field_08 = (u32)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        (void*)pObj->field_04, NULL, pAccessor, (const char*)(pBase + 0xA6));
    pObj->field_0C = (u32)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        (void*)pObj->field_04, NULL, pAccessor, (const char*)(pBase + 0xC8));
    pObj->field_14 = (u32)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        (void*)pObj->field_04, NULL, pAccessor, (const char*)(pBase + 0xEB));
    pObj->field_18 = (u32)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        (void*)pObj->field_04, NULL, pAccessor, (const char*)(pBase + 0x110));
    pObj->field_20 = (u32)findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(pBase + 0x136));
    pObj->field_24 = (u32)findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(pBase + 0x141));
    pObj->field_28 = (u32)findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(pBase + 0x14C));
    pObj->field_2C = (u32)findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(pBase + 0x157));
    pObj->field_30 = (u32)findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(pBase + 0x162));
    pObj->field_34 = (u32)findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(pBase + 0x16D));
    pObj->field_38 = (u32)findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(pBase + 0x179));
    pObj->field_3C = (u32)findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(pBase + 0x185));
    pObj->field_40 = (u32)findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(pBase + 0x191));
    pObj->field_44 = (u32)findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(pBase + 0x19D));
}


extern "C" u8 lbl_80388B48[];

extern "C" void fn_801FD0D0(UnkIntroMedalPanes* p, void* pArchive, void* arg5) {
    u8* pBase = lbl_80388B48;
    p->field_00 = (u32)arg5;
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        pArchive, (const char*)(pBase + 0x71), NULL);
    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);
    p->field_04 = (u32)create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, (const char*)(pBase + 0x80));
    p->field_08 = (u32)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        (void*)p->field_04, NULL, pAccessor, (const char*)(pBase + 0x94));
    p->field_0C = (u32)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        (void*)p->field_04, NULL, pAccessor, (const char*)(pBase + 0xAE));
    p->field_10 = (u32)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        (void*)p->field_04, NULL, pAccessor, (const char*)(pBase + 0xC8));
    p->field_14 = (u32)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        (void*)p->field_04, NULL, pAccessor, (const char*)(pBase + 0xE3));
    p->field_18 = (u32)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        (void*)p->field_04, NULL, pAccessor, (const char*)(pBase + 0xFD));
    p->panes[2] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x118));
    p->panes[3] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x123));
    p->panes[4] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x12E));
    p->panes[5] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x139));
    p->panes[6] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x144));
    p->panes[7] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x14F));
    p->panes[8] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x15A));
    p->panes[9] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x165));
    p->panes[10] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x170));
    p->panes[11] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x17B));
    p->panes[12] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x186));
    p->panes[13] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x191));
    p->panes[14] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x19C));
    p->panes[15] = (void*)findPane__11RPSysLayoutFPCc((void*)p->field_04, (const char*)(pBase + 0x18));
}

class PmfHolder {
public:
    void (PmfHolder::*pmf)(); // 0x0
    u8 pad_0C[0xF4];
    u32 field_100; // 0x100
    u32 field_104; // 0x104
};

extern "C" void fn_801FB8D8(PmfHolder* pObj) {
    if (pObj->field_104 != 0) {
        pObj->field_104 = 0;
        pObj->field_100 = (u32)((u8*)pObj + 0x10);
    }
    (pObj->*pObj->pmf)();
}

/**
 * @brief Updates the intro medal state from the manager state
 *
 * @param pObj Object
 */
extern "C" UnkIntroMedal* fn_801FBA3C(UnkIntroMedal* pObj) {
    switch (((UnkManager*)lbl_804BF730)->field_44) {
    case 0:
        pObj->field_108 = (u32)fn_801F9410(lbl_804BF740);
        pObj->field_10C = 0;
        pObj->field_110 = 0;
        break;
    case 1:
    case 2:
    default:
        break;
    }

    return pObj;
}

/**
 * @brief Rebinds the medal panes to the controller's animation objects
 *
 * @param pObj Object
 */
extern "C" void fn_801FBBD4(UnkIntroMedal* pObj) {
    UnkIntroMedalPanes* p = (UnkIntroMedalPanes*)pObj;
    void* pMgr = lbl_804BF740;
    s32 controller = fn_801F93C4(pMgr, fn_801F93FC(pMgr));
    controller = *(s32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                             sInstance__Q23EGG17CoreControllerMgr, controller) +
                         0x4);
    s32 j;

    for (int i = 1; i <= 4; i++) {
        unbindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            (void*)p->field_14, p->panes[i], true);
        unbindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            (void*)p->field_18, p->panes[i], true);
    }

    j = 0;
    for (int i = 1; i <= 4; i++) {
        if (j == controller) {
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)p->field_14, p->panes[i], true);
        } else {
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)p->field_18, p->panes[i], true);
        }

        j++;
    }
}

/**
 * @brief Animation object seen at offset 0x8
 */
struct UnkLytAnmObj {
    u8 pad_00[0x4]; // offset 0x0
    u8 field_04;    // offset 0x4
    u8 field_05;    // offset 0x5
    s16 field_06;   // offset 0x6
    s16 field_08;   // offset 0x8
    u8 pad_0A[0xA]; // offset 0xA
    f32 field_14;   // offset 0x14
};

struct UnkIntroMedalMgr {
    u8 pad_00[0x7C]; // offset 0x0
    u32 field_7C;    // offset 0x7C
};

extern "C" void bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(void* pLayout, void* pAnmObj);
extern "C" void calc__11RPSysLayoutFv(void* pLayout);
extern "C" void fn_801FCC78(UnkIntroMedal* pObj, s32 arg1, s32 arg2, s32 arg3);
extern "C" void fn_801FF988(void* pObj);
extern "C" void fn_801FF958(void* pObj, s32 index);
extern "C" void fn_801FF9D0(void* pObj, void* pPane, u32 arg2, f32 arg3, f32 arg4);
extern "C" s32 fn_801FF9B0(void* pObj);
extern "C" void fn_801FC7F8(UnkIntroMedal* pObj);
extern "C" void fn_801FC9BC(UnkIntroMedal* pObj);
extern "C" f32 lbl_804C2114;

/**
 * @brief Advances the intro medal state machine
 *
 * @param pObj Object
 */
extern "C" void fn_801FCDD4(UnkIntroMedal* pObj) {
    switch (pObj->field_64) {
    case 0:
        pObj->byte_74 = 0;
        break;
    case 1: {
        unbindAllAnmObj__11RPSysLayoutFv((void*)pObj->field_04);
        bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj((void*)pObj->field_04, (void*)pObj->field_08);

        UnkLytAnmObj* pAnm = (UnkLytAnmObj*)pObj->field_08;
        pAnm->field_14 = (f32)pAnm->field_08;
        pAnm->field_05 = 0;
        pAnm->field_06 = 1;

        if ((s32)fn_801F9410(lbl_804BF740) == 1) {
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)pObj->field_18, (void*)pObj->field_4C, true);
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)pObj->field_18, (void*)pObj->ptrs[0], true);
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)pObj->field_18, (void*)pObj->ptrs[1], true);
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)pObj->field_18, (void*)pObj->ptrs[2], true);
        } else {
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)pObj->field_14, (void*)pObj->field_4C, true);
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)pObj->field_14, (void*)pObj->ptrs[0], true);
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)pObj->field_14, (void*)pObj->ptrs[1], true);
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)pObj->field_14, (void*)pObj->ptrs[2], true);
        }

        s32 i;
        u32 pMgr = ((UnkIntroMedalMgr*)lbl_804BF730)->field_7C;
        s32 count = (s32)fn_801F9410(lbl_804BF740);
        fn_801FF988((void*)pMgr);
        for (i = 0; i < count; i++) {
            fn_801FF958((void*)pMgr, i);
        }

        void* pPane = findPane__11RPSysLayoutFPCc((void*)pObj->field_04, (const char*)(lbl_80388B48 + 0x60));
        f32 value = lbl_804C2110;
        fn_801FF9D0((void*)pMgr, pPane, 0, value, value);
        fn_801FC7F8(pObj);
        fn_801FC9BC(pObj);
        pObj->field_6C = lbl_804C2110;
        pObj->field_64++;
    }
        // fall through
    case 2:
        if ((s32)fn_801F9410(lbl_804BF740) == 1) {
            fn_801FCC78(pObj, 0, 2, 1);
            fn_801FCC78(pObj, 1, 7, 0);
        } else {
            fn_801FCC78(pObj, 0, 2, 1);
            fn_801FCC78(pObj, 1, 7, 1);
        }

        calc__11RPSysLayoutFv((void*)pObj->field_04);

        if (fn_801FF9B0((void*)((UnkIntroMedalMgr*)lbl_804BF730)->field_7C) != 0) {
            pObj->field_64++;
        }

        pObj->byte_74 = 1;
        break;
    case 3:
        if (pObj->field_70 > lbl_804C2110) {
            pObj->field_70 -= lbl_804C2114;
            calc__11RPSysLayoutFv((void*)pObj->field_04);
            pObj->byte_74 = 1;
        } else {
            pObj->byte_74 = 0;
        }
        break;
    }
}
