#include <types.h>

// Declarations of data defined in other units
extern "C" void* spInstance__17RPSysProjectLocal;
extern "C" void* spInstance__16RPSysQueuedScene;
extern "C" void* spInstance__13RPSysSceneMgr;
extern "C" void* sInstance__Q23EGG17CoreControllerMgr;

// Declarations of functions defined in other units
extern "C" void fn_801C9778(void* pObj, int enable);
extern "C" void fn_801D67BC(void* pObj, int arg);
extern "C" int fn_801D9700(void* pObj, int arg0, u16 arg1, u16 arg2);
extern "C" void* fn_801D973C(void* pObj, int idx);
extern "C" int fn_801DF0A4(void* pObj, int arg0, int arg1, int arg2);
extern "C" int fn_801DF184(void* pObj);
extern "C" void fn_801DF49C(void* pObj);
extern "C" void fn_801DFBF0(void* pObj, int arg0, int arg1);
extern "C" void returnToMenu__13RPSysSceneMgrFb(void* pMgr, bool arg);
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr,
                                                              int idx);

//! Object whose virtual methods are called by this unit
class UnkVirtualObject {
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
};

/**
 * @brief Stores a value and updates the layout object
 */
extern "C" void fn_801E2BF4(void* pObj, int, int arg2) {
    *(int*)((u8*)pObj + 0x28) = arg2;

    UnkVirtualObject* pUnk = *(UnkVirtualObject**)((u8*)pObj + 0x38);
    pUnk->v0();
}

/**
 * @brief Updates the layout object unless the scene state is excluded
 */
extern "C" void fn_801E237C(void* pObj) {
    int state = *(int*)((u8*)pObj + 0xC);

    if (state < 0) {
        return;
    }
    if (state == 0x10) {
        return;
    }
    if (state == 0x13) {
        return;
    }

    UnkVirtualObject* pUnk = *(UnkVirtualObject**)((u8*)pObj + 0x38);
    pUnk->v3();
}

/**
 * @brief Converts an entry index to a text identifier
 */
extern "C" int fn_801DFFE0(void* pObj, int idx);

struct PairE2274 {
    int idx;
    int id;
};

extern "C" PairE2274 fn_801E2274(void* pObj) {
    int idx;
    switch (*(int*)((u8*)pObj + 4)) {
    case 0:
        idx = 0;
        break;
    case 1:
        idx = 1;
        break;
    case 2: {
        void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
            sInstance__Q23EGG17CoreControllerMgr, *(int*)((u8*)pObj + 0x1C));
        idx = *(int*)((u8*)pCtrl + 4) + 2;
        break;
    }
    default:
        idx = 1;
        break;
    }
    PairE2274 pair;
    pair.idx = idx;
    pair.id = fn_801DFFE0(pObj, idx);
    return pair;
}

extern "C" int fn_801DFFE0(void* pObj, int idx) {
    if (idx == 1) {
        int value = *(int*)pObj;

        if (value > 5 && value < 9) {
            return value - 6;
        }
        if (value > 0xA && value < 0xE) {
            return value - 8;
        }
        return -1;
    }

    u8* pEntry = *(u8**)((u8*)pObj + 0x20) + idx * 0x18;

    return *(int*)pObj + *(int*)(pEntry + 0xC) * 10 - 5;
}

/**
 * @brief Updates the layout objects unless the scene state is excluded
 */
extern "C" void fn_801E2308(void* pObj) {
    int state = *(int*)((u8*)pObj + 0xC);

    if (state >= 0 && state != 0x10 && state != 0x13) {
        fn_801DF49C(*(void**)((u8*)pObj + 0x38));
        (*(UnkVirtualObject**)((u8*)pObj + 0x34))->v3();
        (*(UnkVirtualObject**)((u8*)pObj + 0x30))->v3();
    }
}

/**
 * @brief Advances the scene state
 */
extern "C" void fn_801E162C(void* pObj, int arg) {
    int state = *(int*)((u8*)pObj + 0x10);

    if (state == 1) {
        if (arg != 0) {
            fn_801DF0A4(*(void**)((u8*)pObj + 0x38), *(int*)pObj, 2, 0);
            fn_801C9778(*(void**)((u8*)pObj + 0x30), 0);
            fn_801DFBF0(pObj, *(int*)((u8*)pObj + 0x18), *(int*)pObj);
            *(int*)((u8*)pObj + 0xC) = 0xE;
        } else {
            *(int*)((u8*)pObj + 0xC) = 1;
        }
    } else if (state == 2) {
        *(int*)((u8*)pObj + 0xC) = 0xC;
    } else if (state == 3) {
        if (arg != 0) {
            *(int*)((u8*)pObj + 0xC) = 0xC;
        } else {
            returnToMenu__13RPSysSceneMgrFb(spInstance__13RPSysSceneMgr, 0);
            *(int*)((u8*)pObj + 0xC) = 0x15;
        }
    } else if (state == 4) {
        *(int*)((u8*)pObj + 0xC) = 0xC;
    }
}

struct Entry16 {
    u32 f0;
    s32 f4;
    u32 f8;
    u32 fC;
};

extern "C" int fn_801DFDCC(void* pObj) {
    int sel;

    if (*(int*)pObj == 4) {
        int value = *(int*)((u8*)pObj + 8);

        if (value >= 0xA && value < 0xE) {
            return 0xE;
        }
        return 9;
    }

    if (*(int*)pObj == 3) {
        int value = *(int*)((u8*)pObj + 8);

        if (value >= 0xA) {
            if (value <= 0xE) {
                switch (*(int*)((u8*)pObj + 4)) {
                case 0:
                    sel = 0;
                    break;

                case 1:
                    sel = 1;
                    break;

                case 2:
                    sel = *(int*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                                      sInstance__Q23EGG17CoreControllerMgr,
                                      *(int*)((u8*)pObj + 0x1C)) +
                                  4) +
                          2;
                    break;

                default:
                    sel = 1;
                    break;
                }

                int ret = 0xA;
                if (*(int*)(*(u8**)((u8*)pObj + 0x20) + sel * 0x18 + 0x14) <= 5) {
                    ret = 5;
                }
                return ret;
            }
        }
        return 5;
    }
    return 5;
}

extern "C" int fn_801DFEC4(void* pObj) {
    int sel;

    switch (*(int*)((u8*)pObj + 4)) {
    case 0:
        sel = 0;
        break;

    case 1:
        sel = 1;
        break;

    case 2:
        sel = *(int*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                          sInstance__Q23EGG17CoreControllerMgr,
                          *(int*)((u8*)pObj + 0x1C)) +
                      4) +
              2;
        break;

    default:
        sel = 1;
        break;
    }

    for (int i = 0; i < 4; i++) {
        u8* pEntry = (u8*)(sel * 0x18) + (u32)*(u8**)((u8*)pObj + 0x20);
        int value = *(int*)(pEntry + 0xC) * 10;
        int limit = *(int*)(pEntry + 0x14);
        int arg = i + value;

        if (i < limit && fn_801D9700(*(void**)((u8*)pObj + 0x24), sel,
                                     (u16)arg,
                                     (u16) * (int*)((u8*)pObj + 0x18)) == 0) {
            if (sel == 1) {
                return i < 3 ? i + 6 : 0xB;
            }
            return i + 5;
        }
    }

    int ret = 5;
    if (sel == 1) {
        ret = 6;
    }
    return ret;
}

extern "C" void fn_801E01E4(void* pObj) {
    int count = 0;
    int i;
    for (i = 0; i < *(int*)((u8*)pObj + 0x18); i++) {
        Entry16 e = *(Entry16*)fn_801D973C(*(void**)((u8*)pObj + 0x24), i);
        if (e.f4 == 0 || ((s8*)&e)[0xA] == 0) {
            count++;
        }
    }
    if (*(int*)(*(int*)((u8*)pObj + 0x20) + 8) > count) {
        *(int*)((u8*)pObj + 4) = 0;
    } else {
        *(int*)((u8*)pObj + 4) = 1;
    }
    int ret = fn_801DFEC4(pObj);
    *(int*)pObj = ret;
    *(int*)((u8*)pObj + 8) = ret;
}

struct Entry18 {
    u8 active; // 0x0
    u8 pad[3];
    s32 f4;  // 0x4
    s32 f8;  // 0x8
    s32 fC;  // 0xC
    s32 f10; // 0x10
    s32 f14; // 0x14
};

struct Mgr18 {
    u8 pad[0x20];
    Entry18* entries; // 0x20
    u8* ctrl;         // 0x24
};

extern "C" void fn_801E05A8(void* pObj, int arg1, int arg2) {
    Mgr18* pMgr = (Mgr18*)pObj;
    if (arg1 != 0) {
        int idx = arg2 + 2;
        if (pMgr->entries[idx].active != 0) {
            return;
        }
        pMgr->entries[idx].active = 1;
        pMgr->entries[idx].f4 = 0;
        pMgr->entries[idx].f8 = (pMgr->ctrl + idx)[0x53];
        pMgr->entries[idx].fC = 0;
        pMgr->entries[idx].f10 = 1;
        pMgr->entries[idx].f14 = (pMgr->ctrl + idx)[0x53];
    } else {
        for (int i = 2; i < 6; i++) {
            pMgr->entries[i].active = 0;
            pMgr->entries[i].f4 = 0;
            pMgr->entries[i].f8 = 0;
            pMgr->entries[i].fC = 0;
            pMgr->entries[i].f10 = 1;
            pMgr->entries[i].f14 = 0;
        }
    }
}

extern "C" void fn_801E12E8(void* pObj, u8* pFlag1, u8* pFlag2);

extern "C" void fn_801E218C(void* pObj, int arg) {
    u8 flag1 = 1;
    u8 flag2 = 0;
    fn_801E12E8(pObj, &flag1, &flag2);
    int bSkip = 0;
    if (*(int*)((u8*)spInstance__17RPSysProjectLocal + 0xC) == 0 &&
        *(int*)((u8*)spInstance__16RPSysQueuedScene + 8) == 0xB) {
        bSkip = 1;
    } else {
        fn_801D67BC(*(void**)((u8*)pObj + 0x2C), *(int*)((u8*)pObj + 0x18));
    }
    if (fn_801DF184(*(void**)((u8*)pObj + 0x38)) == 0 && arg != 0) {
        if (flag1 != 0 && flag2 == 0) {
            fn_801C9778(*(void**)((u8*)pObj + 0x30), 1);
        }
        if (bSkip != 0) {
            fn_801D67BC(*(void**)((u8*)pObj + 0x2C), *(int*)((u8*)pObj + 0x18));
        }
        *(int*)((u8*)pObj + 0xC) = 1;
    }
}

struct Entry0x18 {
    u8 active;
    u8 pad[7];
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad2[4];
};

//! Object whose entry selection this unit's frame functions update
struct RPSportsObj {
    s32 sel;                  // 0x0
    s32 mode;                 // 0x4
    s32 unk8;                 // 0x8
    s32 state;                // 0xC
    s32 unk10;                // 0x10
    s32 unk14;                // 0x14
    s32 channel;              // 0x18
    s32 chan;                 // 0x1C
    Entry18* entries;         // 0x20
    u8* ctrl;                 // 0x24
    void* unk28;              // 0x28
    void* unk2C;              // 0x2C
    UnkVirtualObject* unk30;  // 0x30
    UnkVirtualObject* unk34;  // 0x34
    UnkVirtualObject* layout; // 0x38
};

extern "C" u8 fn_801D9300(void* pObj);
extern "C" void fn_801D98F0(void* pObj, int idx);
extern "C" void fn_801DE840(void* pObj, int arg);
extern "C" void fn_801E1708(void* pObj, int arg);

extern "C" void fn_801E1BD8(void* pObj) {
    if (fn_801D9300(*(void**)((u8*)pObj + 0x24)) != 0) {
        return;
    }
    int i;
    for (i = 0; i < 6; i++) {
        fn_801D98F0(*(void**)((u8*)pObj + 0x24), i);
    }
    for (i = 0; i < 0xF; i++) {
        fn_801DF0A4(*(void**)((u8*)pObj + 0x38), i, 0, 0);
    }
    int sel = *(int*)pObj;
    if (sel == 0) {
        Entry0x18* entries = *(Entry0x18**)((u8*)pObj + 0x20);
        if (entries[sel].f8 > 0) {
            *(int*)((u8*)pObj + 0xC) = 0xC;
        } else {
            fn_801E1708(pObj, 3);
        }
    } else if (sel == 1) {
        *(int*)((u8*)pObj + 0xC) = 0xC;
    } else {
        void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
            sInstance__Q23EGG17CoreControllerMgr, *(int*)((u8*)pObj + 0x1C));
        int idx = *(int*)((u8*)pCtrl + 4) + 2;
        Entry0x18* entries = *(Entry0x18**)((u8*)pObj + 0x20);
        if (entries[idx].active != 0) {
            if (entries[idx].f8 > 0) {
                *(int*)((u8*)pObj + 0xC) = 0xC;
            } else {
                fn_801E1708(pObj, 2);
            }
        } else {
            fn_801DE840(*(void**)((u8*)pObj + 0x38), 1);
            *(int*)((u8*)pObj + 0xC) = 8;
        }
    }
}

extern "C" void* lbl_804BF5A0;
extern "C" void fn_801A40BC(void* p, int a, int b, int c, int d, ...);
extern "C" void fn_801A20F4(void* p, int idx);

extern "C" void fn_801E1708(void* pObj, int arg) {
    void* p = lbl_804BF5A0;
    if (arg == 1) {
        if (*(int*)((u8*)spInstance__17RPSysProjectLocal + 0xC) == 0) {
            fn_801A40BC(p, 0, 0x104, 0, 0);
            *(u8*)((u8*)p + 0xAF) = 0;
            *(u8*)((u8*)p + 0xB0) = 0;
            *(u8*)((u8*)p + 0xAB) = 0;
            *(u8*)((u8*)p + 0xAC) = 0;
            *(u8*)((u8*)p + 0xAD) = 0;
            *(u8*)((u8*)p + 0xAE) = 0;
        } else {
            fn_801A40BC(p, 0, 0x105, 0, 0);
            *(u8*)((u8*)p + 0xAF) = 0;
            *(u8*)((u8*)p + 0xB0) = 0;
            *(u8*)((u8*)p + 0xAB) = 0;
            *(u8*)((u8*)p + 0xAC) = 0;
            *(u8*)((u8*)p + 0xAD) = 0;
            *(u8*)((u8*)p + 0xAE) = 0;
        }
    } else if (arg == 2) {
        fn_801A40BC(p, 0, 0xFB, 0, 0);
    } else if (arg == 3) {
        fn_801A40BC(p, 0, 0xFA, 0, 0);
        *(u8*)((u8*)p + 0xAF) = 0;
        *(u8*)((u8*)p + 0xB0) = 0;
        *(u8*)((u8*)p + 0xAB) = 0;
        *(u8*)((u8*)p + 0xAC) = 0;
        *(u8*)((u8*)p + 0xAD) = 0;
        *(u8*)((u8*)p + 0xAE) = 0;
    } else if (arg == 4) {
        fn_801A40BC(p, 0, 0xA1, 0, 0);
    }
    fn_801A20F4(p, *(int*)((u8*)pObj + 0x18));
    *(int*)((u8*)pObj + 0x10) = arg;
    *(int*)((u8*)pObj + 0xC) = 0x14;
}

/**
 * @brief Tests whether the entry for the given identifier is selectable
 */
extern "C" bool fn_801E0048(void* pObj, int arg) {
    Mgr18* pMgr = (Mgr18*)pObj;

    if (arg == 0) {
        return true;
    }
    if (arg == 1) {
        return true;
    }
    if (arg == 2) {
        return true;
    }
    if (arg < 3) {
        return true;
    }
    if (arg == 3) {
        int i = *(int*)((u8*)pObj + 4);
        return !(i == 0 ? pMgr->entries[i].fC >= pMgr->entries[i].f10 - 1 : 1);
    }
    if (arg == 4) {
        int i = *(int*)((u8*)pObj + 4);
        return !(i == 0 ? pMgr->entries[i].fC == 0 : 1);
    }
    if (*(int*)((u8*)pObj + 4) == 0) {
        return pMgr->entries[0].f14 + 5 - arg > 0;
    }
    if (*(int*)((u8*)pObj + 4) == 1) {
        return arg >= 6 && arg < 9 || arg >= 0xB && arg < 0xE;
    }

    void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
        sInstance__Q23EGG17CoreControllerMgr, *(int*)((u8*)pObj + 0x1C));

    return arg - 5 < pMgr->entries[*(int*)((u8*)pCtrl + 4) + 2].f14;
}

extern "C" int fn_801DF0B4(void* pObj, int idx, void* pos);

struct CursorPos {
    int x;
    int y;
};

extern "C" void* spInstance__18RPSysCursorDrawMgr;
extern "C" void* getPlayerCursorPos__18RPSysCursorDrawMgrCFQ218RPSysCursorDrawMgr7EPlayer(
    void* pMgr, int player);

/**
 * @brief Selects the entry under the player's cursor and advances the scene state
 */
extern "C" void fn_801E1880(void* pObj) {
    if (fn_801D9300(*(void**)((u8*)pObj + 0x24)) != 0xFF) {
        return;
    }

    switch (*(int*)((u8*)pObj + 4)) {
    case 0:
    case 1:
        break;
    case 2:
        getNthController__Q23EGG17CoreControllerMgrFi(
            sInstance__Q23EGG17CoreControllerMgr, *(int*)((u8*)pObj + 0x1C));
        break;
    }

    CursorPos pos = *(CursorPos*)getPlayerCursorPos__18RPSysCursorDrawMgrCFQ218RPSysCursorDrawMgr7EPlayer(
        spInstance__18RPSysCursorDrawMgr, *(int*)((u8*)pObj + 0x18));
    fn_801C9778(*(void**)((u8*)pObj + 0x30), 1);

    for (int i = 0; i < 0xF; i++) {
        if (fn_801E0048(pObj, i)) {
            if (fn_801DF0B4(*(void**)((u8*)pObj + 0x38), i, &pos)) {
                *(int*)((u8*)pObj) = i;
                fn_801C9778(*(void**)((u8*)pObj + 0x30), 0);
            }
        }
    }

    int ret;
    if (*(int*)((u8*)pObj) >= 5 && *(int*)((u8*)pObj) < 0xF) {
        int idx;
        switch (*(int*)((u8*)pObj + 4)) {
        case 0:
            idx = 0;
            break;
        case 1:
            idx = 1;
            break;
        case 2: {
            void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(int*)((u8*)pObj + 0x1C));
            idx = *(int*)((u8*)pCtrl + 4) + 2;
            break;
        }
        default:
            idx = 1;
            break;
        }
        int id = fn_801DFFE0(pObj, idx);
        ret = fn_801D9700(*(void**)((u8*)pObj + 0x24), idx, (u16)id,
                          (u16) * (int*)((u8*)pObj + 0x18));
    } else {
        ret = 0;
    }
    if (ret == 0) {
        fn_801DF0A4(*(void**)((u8*)pObj + 0x38), *(int*)((u8*)pObj), 1, 0);
    }

    int sel = *(int*)((u8*)pObj);
    if (sel != 3 && sel != 4) {
        *(int*)((u8*)pObj + 8) = sel;
    }
    *(int*)((u8*)pObj + 0xC) = 1;
}

extern "C" void fn_801E02B0(void* pObj, int arg);
extern "C" void fn_801D930C(void* pObj, int arg);
extern "C" int fn_801DEBE8(void* pObj);
extern "C" void fn_801DECB8(void* pObj, int arg);
extern "C" int fn_801DEEAC(void* pObj);
extern "C" void fn_801DEC00(void* pObj, int arg);
extern "C" void fn_801DE958(void* pObj, int a, int b, int c);

/**
 * @brief Updates the selected entry and advances the scene state
 */
extern "C" void fn_801E1A2C(void* pObj) {
    fn_801E02B0(pObj, 0);
    fn_801D930C(*(void**)((u8*)pObj + 0x24), 1);

    int v = *(int*)((u8*)pObj + 4) == 0
                ? (*(Entry18**)((u8*)pObj + 0x20))[*(int*)((u8*)pObj + 4)].fC == 0
                : 1;
    if (v == 0) {
        fn_801DE958(*(void**)((u8*)pObj + 0x38), 0, 1, 0);
    }

    int v2 = *(int*)((u8*)pObj + 4) == 0
                 ? (*(Entry18**)((u8*)pObj + 0x20))[*(int*)((u8*)pObj + 4)].fC >=
                       (*(Entry18**)((u8*)pObj + 0x20))[*(int*)((u8*)pObj + 4)].f10 - 1
                 : 1;
    if (v2 == 0) {
        fn_801DE958(*(void**)((u8*)pObj + 0x38), 1, 1, 0);
    }

    int idx;
    switch (*(int*)((u8*)pObj + 4)) {
    case 0:
        idx = 0;
        break;
    case 1:
        idx = 1;
        break;
    case 2: {
        void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
            sInstance__Q23EGG17CoreControllerMgr, *(int*)((u8*)pObj + 0x1C));
        idx = *(int*)((u8*)pCtrl + 4) + 2;
        break;
    }
    default:
        idx = 1;
        break;
    }

    Entry0x18* entry = (Entry0x18*)(*(u8**)((u8*)pObj + 0x20) + idx * 0x18);
    if (entry->f8 > 0) {
        int ret = fn_801DFEC4(pObj);
        *(int*)pObj = ret;
        *(int*)((u8*)pObj + 8) = ret;
    } else {
        int mode = *(int*)((u8*)pObj + 4);
        *(int*)pObj = mode;
        *(int*)((u8*)pObj + 8) = mode;
        fn_801DF0A4(*(void**)((u8*)pObj + 0x38), mode, 1, 0);
        for (int i = 5; i < 0xF; i++) {
            fn_801DF0A4(*(void**)((u8*)pObj + 0x38), i, 0, 0);
        }
    }

    *(int*)((u8*)pObj + 0xC) = 0xD;
}

/**
 * @brief Selects the entry under the player's cursor and advances the scene state
 */
extern "C" void fn_801E1D14(void* pObj) {
    if (fn_801DEBE8(*(void**)((u8*)pObj + 0x38)) != 0) {
        return;
    }
    fn_801DECB8(*(void**)((u8*)pObj + 0x38), 1);
    fn_801E02B0(pObj, 0);

    CursorPos pos = *(CursorPos*)getPlayerCursorPos__18RPSysCursorDrawMgrCFQ218RPSysCursorDrawMgr7EPlayer(
        spInstance__18RPSysCursorDrawMgr, *(int*)((u8*)pObj + 0x18));
    for (int i = 0; i < 0xF; i++) {
        fn_801DF0A4(*(void**)((u8*)pObj + 0x38), i, 0, 0);
    }

    int mode = fn_801DFDCC(pObj);
    *(int*)pObj = mode;
    *(int*)((u8*)pObj + 8) = mode;
    fn_801C9778(*(void**)((u8*)pObj + 0x30), 1);

    for (int i = 0; i < 0xF; i++) {
        if (fn_801E0048(pObj, i)) {
            if (fn_801DF0B4(*(void**)((u8*)pObj + 0x38), i, &pos)) {
                *(int*)pObj = i;
                fn_801C9778(*(void**)((u8*)pObj + 0x30), 0);
            }
        }
    }

    int ret;
    if (*(int*)((u8*)pObj) >= 5 && *(int*)((u8*)pObj) < 0xF) {
        int idx;
        switch (*(int*)((u8*)pObj + 4)) {
        case 0:
            idx = 0;
            break;
        case 1:
            idx = 1;
            break;
        case 2: {
            void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(int*)((u8*)pObj + 0x1C));
            idx = *(int*)((u8*)pCtrl + 4) + 2;
            break;
        }
        default:
            idx = 1;
            break;
        }
        int id = fn_801DFFE0(pObj, idx);
        ret = fn_801D9700(*(void**)((u8*)pObj + 0x24), idx, (u16)id,
                          (u16) * (int*)((u8*)pObj + 0x18));
    } else {
        ret = 0;
    }
    if (ret == 0) {
        fn_801DF0A4(*(void**)((u8*)pObj + 0x38), *(int*)((u8*)pObj), 1, 0);
    }

    int sel = *(int*)((u8*)pObj);
    if (sel != 3 && sel != 4) {
        *(int*)((u8*)pObj + 8) = sel;
    }
    *(int*)((u8*)pObj + 0xC) = 1;
}

/**
 * @brief Updates the entry of the player when the cursor leaves it
 */
extern "C" void fn_801E1EE8(void* pObj) {
    if (fn_801DEEAC(*(void**)((u8*)pObj + 0x38)) == 0) {
        return;
    }

    RPSportsObj* p = (RPSportsObj*)pObj;
    int v1 = p->mode == 0 ? p->entries[p->mode].fC == 0 : 1;
    int v2 = p->mode == 0 ? p->entries[p->mode].fC >= p->entries[p->mode].f10 - 1 : 1;

    if (*(int*)pObj == 3) {
        fn_801DEC00(*(void**)((u8*)pObj + 0x38), 1);
        fn_801E02B0(pObj, 1);

        int idx;
        switch (*(int*)((u8*)pObj + 4)) {
        case 0:
            idx = 0;
            break;
        case 1:
            idx = 1;
            break;
        case 2: {
            void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(int*)((u8*)pObj + 0x1C));
            idx = *(int*)((u8*)pCtrl + 4) + 2;
            break;
        }
        default:
            idx = 1;
            break;
        }

        if ((*(Entry18**)((u8*)pObj + 0x20))[idx].f10 > 1) {
            if (v1 != 0) {
                fn_801DE958(*(void**)((u8*)pObj + 0x38), 0, 1, 0);
            }
            if (*(int*)((u8*)pObj + 4) == 0
                    ? (*(Entry18**)((u8*)pObj + 0x20))[*(int*)((u8*)pObj + 4)].fC >=
                          (*(Entry18**)((u8*)pObj + 0x20))[*(int*)((u8*)pObj + 4)].f10 - 1
                    : 1) {
                fn_801DE958(*(void**)((u8*)pObj + 0x38), 1, 0, 0);
            }
        }
    } else {
        fn_801DEC00(*(void**)((u8*)pObj + 0x38), 0);
        fn_801E02B0(pObj, -1);

        int idx;
        switch (*(int*)((u8*)pObj + 4)) {
        case 0:
            idx = 0;
            break;
        case 1:
            idx = 1;
            break;
        case 2: {
            void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(int*)((u8*)pObj + 0x1C));
            idx = *(int*)((u8*)pCtrl + 4) + 2;
            break;
        }
        default:
            idx = 1;
            break;
        }

        if ((*(Entry18**)((u8*)pObj + 0x20))[idx].f10 > 1) {
            if (v2 != 0) {
                fn_801DE958(*(void**)((u8*)pObj + 0x38), 1, 1, 0);
            }
            if (*(int*)((u8*)pObj + 4) == 0
                    ? (*(Entry18**)((u8*)pObj + 0x20))[*(int*)((u8*)pObj + 4)].fC == 0
                    : 1) {
                fn_801DE958(*(void**)((u8*)pObj + 0x38), 0, 0, 0);
            }
        }
    }

    *(int*)((u8*)pObj + 0xC) = 4;
}

extern "C" void fn_801E02B0(void* pObj, int arg);

extern "C" void fn_801E12E8(void* pObj, u8* pFlag1, u8* pFlag2);
