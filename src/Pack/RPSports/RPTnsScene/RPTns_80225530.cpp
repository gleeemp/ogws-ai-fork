#include <Pack/RPSports/RPTnsScene.h>

// Extern Functions
extern "C" void fn_801BE340(void* pObj);
extern "C" void fn_80249284(void* pObj);
extern "C" void fn_80225A00(void* pObj, int arg1, int arg2);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int flag);

/**
 * @brief Sub-object pointed to by the object
 */
struct UnkTnsSub {
    u8 pad_00[0x4]; // offset 0x0, size 0x4
    u32 field_4;   // offset 0x4, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct UnkTns8022775C {
    u8 pad_00[0x4C];  // offset 0x0, size 0x4C
    UnkTnsSub* p4C;   // offset 0x4C, size 0x4
    UnkTnsSub* p50;   // offset 0x50, size 0x4
    UnkTnsSub* p54;   // offset 0x54, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct UnkTns80226D58 {
    u8 pad_00[0x8];   // offset 0x0, size 0x8
    void* field_8;    // offset 0x8, size 0x4
    u8 pad_C[0x40];   // offset 0xC, size 0x40
    void* field_4C;   // offset 0x4C, size 0x4
    void* field_50;   // offset 0x50, size 0x4
    void* field_54;   // offset 0x54, size 0x4
};

/**
 * @brief Stores three values into the object's sub-objects
 */
extern "C" void fn_8022775C(UnkTns8022775C* pObj, u32 arg0, u32 arg1,
                            u32 arg2) {
    pObj->p4C->field_4 = arg0;
    pObj->p50->field_4 = arg1;
    pObj->p54->field_4 = arg2;
}

/**
 * @brief Releases the object's sub-objects
 */
extern "C" void fn_80226D58(UnkTns80226D58* pObj) {
    fn_801BE340(pObj->field_50);
    fn_801BE340(pObj->field_4C);
    fn_801BE340(pObj->field_54);
    fn_80249284(pObj->field_8);
}

/**
 * @brief Forwards to a helper with fixed arguments
 */
extern "C" void fn_80226D4C(void* pObj) {
    fn_80225A00(pObj, 5, 1);
}

/**
 * @brief Forwards to a helper depending on the mode
 */
extern "C" void fn_80226D00(void* pObj, int mode) {
    switch (mode) {
    case 0:
        fn_80225A00(pObj, 3, 1);
        return;
    case 1:
        fn_80225A00(pObj, 4, 1);
        return;
    case 2:
        fn_80225A00(pObj, 7, 1);
        return;
    }
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_80227874(void* pObj, int flag) {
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

/**
 * @brief Vector of three floats
 */
struct UnkTnsVec3 {
    f32 x; // offset 0x0, size 0x4
    f32 y; // offset 0x4, size 0x4
    f32 z; // offset 0x8, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct UnkTns80227BD8 {
    u8 pad_00[0x4];   // offset 0x0, size 0x4
    u32 field_4;      // offset 0x4, size 0x4
    u8 pad_08[0x8];   // offset 0x8, size 0x8
    u32 field_10;     // offset 0x10, size 0x4
    u32 field_14;     // offset 0x14, size 0x4
    u32 field_18[1];  // offset 0x18, size 0x4
    u8 pad_1C[0x7C];  // offset 0x1C, size 0x7C
    u32 field_98;     // offset 0x98, size 0x4
    u32 field_9C;     // offset 0x9C, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct UnkTns80227BD8Arg {
    u8 pad_00[0x40];  // offset 0x0, size 0x40
    u32 field_40;     // offset 0x40, size 0x4
    u8 pad_44[0x78];  // offset 0x44, size 0x78
    u32 field_BC;     // offset 0xBC, size 0x4
};

extern "C" f32 lbl_804C2774;
extern "C" f32 lbl_804C26F8;
extern "C" f32 lbl_804C2778;
extern "C" UnkTnsVec3 lbl_804A6030[3];

/**
 * @brief Initialises the three skill vectors
 */
// TODO(fork): 80.33% registers: retail materialises one address per element
// (addi r5/r4/r3 off the base) for the y/z stores and keeps the base for x;
// mwcc folds the three element addresses into the base (15 instructions
// against retail's 18).
extern "C" void fn_802278D0() {
    lbl_804A6030[0].x = lbl_804C2774;
    lbl_804A6030[0].y = lbl_804C26F8;
    lbl_804A6030[0].z = lbl_804C2778;
    lbl_804A6030[1].x = lbl_804C26F8;
    lbl_804A6030[1].y = lbl_804C26F8;
    lbl_804A6030[1].z = lbl_804C26F8;
    lbl_804A6030[2].x = lbl_804C26F8;
    lbl_804A6030[2].y = lbl_804C26F8;
    lbl_804A6030[2].z = lbl_804C26F8;
}

extern void* lbl_804BF768;
extern void* lbl_804BF770;

extern "C" void fn_80216C14(void* pObj, u32 id);
extern "C" void fn_80216B98(void* pObj, void* pArg, s32 arg0, s32 arg1);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80227C3C(void* pObj, void* pArg, u32 value);
extern "C" void fn_80242E4C(void* pObj, s32 index, u32 value);
extern "C" void fn_801C7CA0(void* pObj);

/**
 * @brief Object operated on by this unit
 */
struct UnkTns80227918 {
    u8 pad_00[0x38];  // 0x0
    u8 pad_38[0x40];  // 0x38
    s32 field_78;     // 0x78
    u8 pad_7C[0xC];    // 0x7C
    s32 field_88;     // 0x88
    u8 pad_8C[0x20];   // 0x8C
    s32 field_AC;     // 0xAC
};

/**
 * @brief Advances the sequence counter and notifies the scene
 */
// TODO(fork): 99.19% registers: the row counter (field_78) stays in r6,
// retail keeps it in r0 and the limit in r6.
extern "C" void fn_80227918(UnkTns80227918* pObj, s32 arg1) {
    s32 target = pObj->field_AC;
    s32 limit = *(s32*)((u8*)lbl_804BF770 + 0xC);

    if (pObj->field_78 < limit) {
        s32* pCount =
            (s32*)((u8*)pObj + arg1 * 0x14 + pObj->field_78 * 4 + 0x38);
        s32 count = *pCount + 1;
        *pCount = count;

        if (count == target) {
            s32 half = (limit + 1) / 2;
            s32* pTally = (s32*)((u8*)pObj + arg1 * 4 + 0x60);
            s32 tally = *pTally + 1;
            *pTally = tally;

            if (half == tally) {
                pObj->field_88 = 3;
                fn_80216C14(pObj, 0x39);
            } else {
                pObj->field_88 = 2;
                s32 next = pObj->field_78 + 1;
                pObj->field_78 = next;
                *(s32*)((u8*)pObj + next * 4 + 0x38) = 0;
                *(s32*)((u8*)pObj + pObj->field_78 * 4 + 0x4C) = 0;
            }
        }

        fn_80242E4C(
            *(void**)((u8*)(*(void**)((u8*)lbl_804BF768 + 0x30)) + 0x10),
            arg1, *pCount);
    }
}

/**
 * @brief Object operated on by this unit
 */
struct UnkTns80227A10 {
    u8 pad_00[0x4];   // 0x0
    s32 field_4;      // 0x4
    u8 pad_08[0x8];   // 0x8
    u32 field_10;     // 0x10
    u8 pad_14[0x6C];  // 0x14
    s32 field_80;     // 0x80
    s32 field_84;     // 0x84
};

/**
 * @brief Handles the mode-specific scene transitions
 */
extern "C" void fn_80227A10(UnkTns80227A10* pObj, void* pArg, int mode) {
    switch (mode) {
    case 0:
        if (pObj->field_4 != 2) {
            break;
        }
        fn_80216C14(pObj, 0x36);
        fn_80227C3C(pObj, pArg, pObj->field_10);
        pObj->field_80 = 1;
        fn_80216B98(pObj, pArg, 0, -1);
        break;
    case 1:
        if (pObj->field_4 != 2) {
            break;
        }
        fn_80216C14(pObj, 0x38);
        fn_80227C3C(pObj, pArg, pObj->field_10);
        break;
    case 2:
        if (pObj->field_4 != 2) {
            break;
        }
        fn_80216C14(pObj, 0x35);
        fn_80227C3C(pObj, pArg, pObj->field_10 ^ 1);
        fn_80216B98(pObj, pArg, 2, -1);
        break;
    case 3:
        fn_80216C14(pObj, 0x38);
        if (pObj->field_84 == -1) {
            pObj->field_84 = 1;
        } else {
            pObj->field_84 = pObj->field_84 + 1;
        }
        if (pObj->field_84 == 1) {
            pObj->field_80 = 2;
            fn_80216C9C(pObj, pArg, 6);
        } else {
            pObj->field_80 = 3;
            fn_80227C3C(pObj, pArg, pObj->field_10);
        }
        break;
    case 4:
        fn_80216C14(pObj, 0x38);
        fn_80216C9C(pObj, pArg, 6);
        pObj->field_80 = 4;
        if (pObj->field_84 == -1) {
            pObj->field_84 = 0;
        }
        break;
    case 5:
        break;
    case 6:
        if (pObj->field_4 != 3) {
            pObj->field_4 = 3;
        }
        break;
    case 7:
    case 8:
        break;
    case 9:
        fn_801C7CA0(*(void**)((u8*)lbl_804BF768 + 0x2C));
        break;
    }
}

/**
 * @brief Updates the object's state from the argument and mode
 */
extern "C" void fn_80227BD8(UnkTns80227BD8* pObj, UnkTns80227BD8Arg* pArg,
                            int mode) {
    switch (mode) {
    case 0:
        pArg->field_BC = 2;
        pObj->field_4 = 2;
        pObj->field_9C = pArg->field_40;
        break;
    case 1:
        u32 prev = pObj->field_14;
        u32 val = pObj->field_18[pArg->field_40] & 1;
        pObj->field_98 = pObj->field_9C;
        pObj->field_10 = (prev ^ val) ^ 1;
        pObj->field_9C = pArg->field_40;
        break;
    }
}

extern "C" int fn_80225C60(void* pObj, int idx) {
    if (*(int*)(*(int*)((u8*)pObj + 0xAC) + 0x14) != 0) {
        switch (idx) {
        case 0:
            idx = 5;
            break;
        case 1:
            idx = 6;
            break;
        case 2:
            idx = 3;
            break;
        case 3:
            idx = 4;
            break;
        case 4:
            idx = 0xC;
            break;
        case 5:
            idx = 0xD;
            break;
        case 6:
            idx = 0xA;
            break;
        case 7:
            idx = 0xB;
            break;
        case 8:
            idx = 0x10;
            break;
        case 9:
            idx = 0x11;
            break;
        case 10:
            idx = 0xE;
            break;
        case 11:
            idx = 0xF;
            break;
        case 12:
            idx = 2;
            break;
        case 13:
            idx = 1;
            break;
        case 14:
            idx = 9;
            break;
        case 15:
            idx = 8;
            break;
        case 16:
        case 17:
            break;
        }
    }
    return idx;
}
