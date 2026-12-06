#include <string.h>
#include <Pack/types_pack.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPUtility/RPUtlRandom.h>

// ---------------------------------------------------------------------------
// Types
// ---------------------------------------------------------------------------

/**
 * @brief Entry of the golf configuration table
 */
struct GolCfgEntry {
    // total size: 0x24
    char* name;   // at 0x0
    s32 field_04; // at 0x4
    s32 field_08; // at 0x8
    f32 field_0C; // at 0xC
    f32 field_10; // at 0x10
    f32 field_14; // at 0x14
    f32 field_18; // at 0x18
    f32 field_1C; // at 0x1C
    f32 field_20; // at 0x20
};

/**
 * @brief Golf configuration
 */
class RPGolConfig : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolConfig(); // at 0x0

    s32 field_04[9][4];   // at 0x4
    s32 field_94;         // at 0x94
    s32 field_98;         // at 0x98
    u8 field_9C;          // at 0x9C
    u8 field_9D;          // at 0x9D
    u8 pad_9E[0x2];       // at 0x9E
    s32 field_A0;         // at 0xA0
    s32 field_A4;         // at 0xA4
    s32 field_A8;         // at 0xA8
    s32 field_AC;         // at 0xAC
    s32 field_B0;         // at 0xB0
    s32 field_B4;         // at 0xB4
    s32 field_B8;         // at 0xB8
    s32 field_BC;         // at 0xBC
    s32 field_C0;         // at 0xC0
    s32 field_C4[0x10];   // at 0xC4
    s32 field_104[0x10];  // at 0x104
    s32 field_144[16][32]; // at 0x144
    s32 field_944[16][32]; // at 0x944
    s32 field_1144;        // at 0x1144
    s32 field_1148[11];    // at 0x1148
    s32 field_1174[11][32]; // at 0x1174
    s32 field_16F4[11][32]; // at 0x16F4
};

// ---------------------------------------------------------------------------
// Externs
// ---------------------------------------------------------------------------

extern "C" {
// Extern Functions
void* fn_80292294(void* pArg);
RPGolConfig* fn_8029D9FC(RPGolConfig* pObj);
void fn_8029D4BC(RPGolConfig* pObj);
void fn_8029D6E0(RPGolConfig* pObj);
void fn_8029D778(RPGolConfig* pObj);
void fn_8029DCF4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_8029E084(const char* pName);
void fn_801E7498(void* pSys, s32 value, s32 i, s32 j);
void fn_8029CF24(RPGolConfig* pObj);
void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);

// Extern Data
RPGolConfig* lbl_804BF8C4;
u8 lbl_804BF8C0;
void* lbl_804BF868;
void* lbl_804BF8D0;
const char* lbl_804BE848;
const char lbl_8038E610[];
const char* lbl_804BE84C;
const char* lbl_804BE850;
GolCfgEntry lbl_803C7AA0[];
u32 lbl_804A8B54[];
u32 lbl_804A8B78[];
}

// ---------------------------------------------------------------------------
// Functions
// ---------------------------------------------------------------------------

extern "C" void fn_8029CAA8(void) {}

extern "C" u8 fn_8029CB14(void) {
    return lbl_804BF8C0;
}

extern "C" s32 fn_8029D970(void) {
    return 1;
}

extern "C" void fn_8029D994(RPGolConfig* pObj) {
    pObj->field_A4 = 0;
}

extern "C" s32 fn_8029D0B8(void) {
    return lbl_804BF8C4->field_98 + 1;
}

extern "C" s32 fn_8029D0C8(s32 idx) {
    return lbl_803C7AA0[idx].field_04;
}

extern "C" s32 fn_8029D0E0(void) {
    return lbl_803C7AA0[lbl_804BF8C4->field_98].field_04;
}

extern "C" void fn_8029D960(RPGolConfig* pObj, s32 idx, s32 value) {
    pObj->field_C4[idx] = value;
}

extern "C" s32 fn_8029D978(void) {
    return *(s32*)&lbl_803C7AA0[lbl_804BF8C4->field_98];
}

extern "C" void fn_8029CAAC(f32* pValue) {
    *pValue += lbl_803C7AA0[lbl_804BF8C4->field_98].field_14;
}

extern "C" void fn_8029CAD8(f32* pValue) {
    GolCfgEntry* pEntry = &lbl_803C7AA0[lbl_804BF8C4->field_98];
    pValue[0] += pEntry->field_0C;
    pValue[2] += pEntry->field_10;
}

extern "C" void fn_8029CE74(RPGolConfig* pObj, u32* pOut1, u32* pOut2) {
    *pOut1 = lbl_804A8B54[pObj->field_98];
    *pOut2 = lbl_804A8B78[pObj->field_98];
}

extern "C" s32 fn_8029CE58(void) {
    s32 v = 3;
    if (lbl_804BF8C4->field_94 == 9) {
        v = 9;
    }
    return v;
}

extern "C" u32 fn_8029D438(void) {
    return lbl_803C7AA0[lbl_804BF8C4->field_98].field_08 == 3;
}

extern "C" u32 fn_8029D464(void) {
    return lbl_803C7AA0[lbl_804BF8C4->field_98].field_08 == 2;
}

extern "C" u32 fn_8029D490(void) {
    return lbl_803C7AA0[lbl_804BF8C4->field_98].field_08 == 1;
}

extern "C" s32 fn_8029CB1C(s32 fallback) {
    s32 v = fallback;
    switch (lbl_804BF8C4->field_94) {
    case 9:
        v = 0;
        break;
    case 10:
        v = 0;
        break;
    case 11:
        v = 3;
        break;
    case 12:
        v = 6;
        break;
    }
    return lbl_804BF8C4->field_98 - v;
}

extern "C" u32 fn_8029CB74(s32 fallback) {
    s32 v = fallback;
    switch (lbl_804BF8C4->field_94) {
    case 9:
        v = 0;
        break;
    case 10:
        v = 0;
        break;
    case 11:
        v = 3;
        break;
    case 12:
        v = 6;
        break;
    }
    return lbl_804BF8C4->field_98 - v == 0;
}

extern "C" s32 fn_8029CE04(s32 value) {
    s32 v = lbl_804BF8C4->field_94;
    switch (v) {
    case 9:
        v = 0;
        break;
    case 10:
        v = 0;
        break;
    case 11:
        v = 3;
        break;
    case 12:
        v = 6;
        break;
    }
    return v + value;
}

extern "C" void fn_8029CA4C(void) {
    GolCfgEntry* pEntry = &lbl_803C7AA0[lbl_804BF8C4->field_98];
    f32* p = &pEntry->field_18;
    bool allZero = *p == 0.0f && p[1] == 0.0f && p[2] == 0.0f;
    if (allZero) {
        fn_80292294(lbl_804BF868);
    }
}

extern "C" void fn_8029CEA8(RPGolConfig* pObj) {
    switch (pObj->field_94) {
    case 9:
    default:
        fn_8029DCF4(0, 8, 0, 15);
        break;
    case 10:
        fn_8029DCF4(0, 2, 0, 5);
        break;
    case 11:
        fn_8029DCF4(3, 5, 5, 10);
        break;
    case 12:
        fn_8029DCF4(6, 8, 10, 15);
        break;
    }
}

extern "C" void fn_8029D238(RPGolConfig* pObj, s32 arg1, s32 arg2) {
    pObj->field_BC = 0;
    while (pObj->field_BC < 16) {
        if (pObj->field_C4[pObj->field_BC] == arg1) {
            break;
        }
        pObj->field_BC++;
    }
    pObj->field_C0 = 0;
    while (pObj->field_C0 < pObj->field_104[pObj->field_BC]) {
        if (pObj->field_144[pObj->field_BC][pObj->field_C0] == arg2) {
            return;
        }
        pObj->field_C0++;
    }
}

extern "C" void fn_8029DC7C(void) {
    delete lbl_804BF8C4;
    lbl_804BF8C4 = NULL;
}

extern "C" void fn_8029DCC0(void) {
    RPGolConfig* pObj = (RPGolConfig*)::operator new(0x1C74);
    if (pObj != NULL) {
        pObj = fn_8029D9FC(pObj);
    }
    lbl_804BF8C4 = pObj;
}

extern "C" RPGolConfig* fn_8029D9A0(RPGolConfig* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

struct GolSys {
    u8 pad_00[0x8];
    s32 field_08;  // at 0x8
    s32 field_0C;  // at 0xC
    s32 field_10;  // at 0x10
    u8 pad_14[0xAC - 0x14];
    s32 field_AC;  // at 0xAC
};

extern "C" GolSys* lbl_804BF708;

extern "C" void fn_8029D6E0(RPGolConfig* pObj) {
    switch (lbl_804BF708->field_0C) {
    case 0:
        pObj->field_98 = fn_8029E084(lbl_804BE848);
        pObj->field_94 = 6;
        break;
    case 1:
        pObj->field_98 = fn_8029E084(lbl_804BE84C);
        pObj->field_94 = 7;
        break;
    case 2:
        pObj->field_98 = fn_8029E084(lbl_804BE850);
        pObj->field_94 = 8;
        break;
    }
}

extern "C" void fn_8029D778(RPGolConfig* pObj) {
    switch (lbl_804BF708->field_0C) {
    case 0:
        pObj->field_98 = fn_8029E084(lbl_804BE848);
        pObj->field_94 = 3;
        break;
    case 1:
        pObj->field_98 = fn_8029E084(lbl_804BE84C);
        pObj->field_94 = 4;
        break;
    case 2:
        pObj->field_98 = fn_8029E084(lbl_804BE850);
        pObj->field_94 = 5;
        break;
    }
}

extern "C" void fn_8029D810(RPGolConfig* pObj) {
    GolSys* pSys = lbl_804BF708;
    pObj->field_94 = 2;
    switch (pSys->field_08) {
    case 0:
        lbl_804BF8C0 = 0;
        ((void (*)(RPGolConfig*))fn_8029D778)(pObj);
        return;
    case 1:
        lbl_804BF8C0 = 0;
        ((void (*)(RPGolConfig*))fn_8029D6E0)(pObj);
        return;
    case 2:
        ((void (*)(RPGolConfig*))fn_8029D4BC)(pObj);
        return;
    default:
        lbl_804BF8C0 = 0;
        break;
    }
}

extern "C" s32 fn_8029CFF0(RPGolConfig* pObj) {
    ((void (*)(RPGolConfig*))fn_8029CF24)(pObj);
    if (pObj->field_98 + 1 == lbl_804BF708->field_10 - 4) {
        return 1;
    }
    switch (pObj->field_94) {
    case 9:
        if (pObj->field_98 >= 8) return 0;
        break;
    case 10:
        if (pObj->field_98 >= 2) return 0;
        break;
    case 11:
        if (pObj->field_98 >= 5) return 0;
        break;
    case 12:
        if (pObj->field_98 >= 8) return 0;
        break;
    }
    lbl_804BF708->field_10 = pObj->field_98 + 5;
    return 1;
}

extern "C" void fn_8029CF24(RPGolConfig* pObj) {
    GolSys* pSys = lbl_804BF708;
    *(s32*)((u8*)pObj + pObj->field_98 * 0x10 + 0x4) = *(s32*)((u8*)lbl_804BF8D0 + 0x7C);
    *(s32*)((u8*)pObj + pObj->field_98 * 0x10 + 0x8) = *(s32*)((u8*)lbl_804BF8D0 + 0x148);
    *(s32*)((u8*)pObj + pObj->field_98 * 0x10 + 0xC) = *(s32*)((u8*)lbl_804BF8D0 + 0x214);
    *(s32*)((u8*)pObj + pObj->field_98 * 0x10 + 0x10) = *(s32*)((u8*)lbl_804BF8D0 + 0x2E0);
    for (u32 i = 0; i < 9; i++) {
        for (s32 j = 0; j < 4; j++) {
            fn_801E7498(pSys, *(s32*)((u8*)pObj + i * 0x10 + j * 4 + 0x4), i, j);
        }
    }
}

extern "C" u32 fn_8029D3AC(void) {
    bool b = (lbl_804BF8C4->field_94 == 3 || lbl_804BF8C4->field_94 == 6) ||
             (lbl_804BF8C4->field_94 == 4 || lbl_804BF8C4->field_94 == 7);
    if (b) {
        return 1;
    }
    bool c = lbl_804BF8C4->field_94 == 5 || lbl_804BF8C4->field_94 == 8;
    if (c) {
        return 1;
    }
    return 0;
}

extern "C" s32 fn_8029CC54(s32 arg0, s32 arg1) {
    s32 v = lbl_804BF8C4->field_94;
    switch (v) {
    case 9:
        v = 0;
        break;
    case 10:
        v = 0;
        break;
    case 11:
        v = 3;
        break;
    case 12:
        v = 6;
        break;
    }
    return lbl_804BF8C4->field_04[v + arg0][arg1];
}

extern "C" s32 fn_8029CBD4(s32 arg0, s32 arg1) {
    s32 v = lbl_804BF8C4->field_94;
    switch (v) {
    case 9:
        v = 0;
        break;
    case 10:
        v = 0;
        break;
    case 11:
        v = 3;
        break;
    case 12:
        v = 6;
        break;
    }
    return lbl_804BF8C4->field_04[v + arg0][arg1] -
           lbl_803C7AA0[v + arg0].field_04;
}

extern "C" void fn_8029D2C4(RPGolConfig* pObj, s32 idx, s32* pOut1, s32* pOut2) {
    s32 n = *(s32*)((u8*)pObj + 0x1148 + idx * 4);
    s32 r = RPUtlRandom::getU32(n);
    *pOut1 = *(s32*)((u8*)pObj + 0x1174 + idx * 0x80 + r * 4);
    *pOut2 = *(s32*)((u8*)pObj + 0x16F4 + idx * 0x80 + r * 4);
}

extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 size, u32 count);
extern "C" void* fn_8029E5EC(void* pObj, int freeFlag);

extern "C" void fn_8029E5D0(void) {
    __destroy_arr(lbl_803C7AA0, (void*)fn_8029E5EC, 0x24, 0xF);
}

extern "C" void* fn_8029E5EC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* spActiveController__19RPSysCoreController;
extern "C" u32 fn_801E7480(void* pObj, s32 row, s32 col);

static inline u8 GetActiveControllerBit() {
    return (u8)((*(u32*)((u8*)spActiveController__19RPSysCoreController + 0x14) >>
                 8) &
                1);
}

extern "C" void fn_8029D4BC(RPGolConfig* pObj) {
    GolSys* pSys = lbl_804BF708;
    pObj->field_98 = pSys->field_10 - 4;

    switch (pSys->field_AC) {
    case 0:
        if (lbl_804BF708->field_10 == 0) {
            lbl_804BF8C0 = GetActiveControllerBit();
            pObj->field_98 = 0;
        }
        pObj->field_94 = 9;
        break;
    case 1:
        if (lbl_804BF708->field_10 == 0) {
            lbl_804BF8C0 = GetActiveControllerBit();
            pObj->field_98 = 0;
        }
        pObj->field_94 = 10;
        break;
    case 2:
        if (lbl_804BF708->field_10 == 0) {
            lbl_804BF8C0 = GetActiveControllerBit();
            pObj->field_98 = 3;
        }
        pObj->field_94 = 11;
        break;
    case 3:
        if (lbl_804BF708->field_10 == 0) {
            lbl_804BF8C0 = GetActiveControllerBit();
            pObj->field_98 = 6;
        }
        pObj->field_94 = 12;
        break;
    default:
        lbl_804BF8C0 = 0;
        break;
    }

    GolSys* pSys2 = lbl_804BF708;
    if (pSys2->field_10 == 0) {
        s32* p = (s32*)((u8*)pObj + 4);
        for (s32 i = 0; i < 0x24; i++) {
            p[i] = 0;
        }
        ((void (*)(RPGolConfig*))fn_8029CEA8)(pObj);
    } else {
        for (u32 i = 0; i < 9; i++) {
            s32* p = (s32*)((u8*)pObj + i * 0x10);
            for (s32 j = 0; j < 4; j++) {
                *++p = fn_801E7480(pSys2, i, j);
            }
        }
    }
}

extern "C" void fn_8029D100(RPGolConfig* pObj) {
    pObj->field_BC = -1;
    s32 count = 0;
    if (pObj->field_C4[0] != -1) {
        count = 1;
    }
    if (pObj->field_C4[1] != -1) {
        count++;
    }
    if (pObj->field_C4[2] != -1) {
        count++;
    }
    u32 r = RPUtlRandom::getU32(count);
    if (pObj->field_C4[0] != -1) {
        if (r-- == 0) {
            pObj->field_BC = 0;
            return;
        }
    }
    if (pObj->field_C4[1] != -1) {
        if (r-- == 0) {
            pObj->field_BC = 1;
            return;
        }
    }
    if (pObj->field_C4[2] != -1) {
        if (r == 0) {
            pObj->field_BC = 2;
        }
    }
}

extern "C" void fn_8029DEA8(s32 count, s32* pArray);

extern "C" void fn_8029DCF4(s32 start, s32 end, s32 min, s32 max) {
    s32 arr8[8];
    s32 arr16[16];
    s32 nPicked;
    s32 idx;
    s32 i;

    fn_8029DEA8(8, arr8);
    fn_8029DEA8(16, arr16);

    nPicked = 0;
    idx = 0;

    for (i = 0; i < 9; i++) {
        if (i < start || i > end) {
            lbl_804A8B54[i] = 8;
            lbl_804A8B78[i] = 16;
            continue;
        }

        s32 v;
        do {
            v = arr16[idx++];
        } while (v < min || max < v);

        lbl_804A8B78[i] = v;

        if (nPicked >= 8) {
            if (v == 0) {
                lbl_804A8B54[i] = 0;
            } else {
                s32 j = start + (s32)RPUtlRandom::getU32(end - start);
                lbl_804A8B78[j] = 0;
                lbl_804A8B54[i] = lbl_804A8B54[j];
            }
        } else {
            lbl_804A8B54[i] = arr8[nPicked];
            if (v > 0) {
                nPicked++;
            }
        }
    }
}

extern "C" void fn_8029DEA8(s32 count, s32* pArray) {
    for (s32 i = 0; i < count; i++) {
        pArray[i] = -count;
    }

    u32 nPicked = 0;
    for (s32 i = 0; i < count; i++) {
        u32 r = RPUtlRandom::getU32(count - nPicked);
        for (s32 j = 0; j < count; j++) {
            if (pArray[j] < 0) {
                if ((s32)--r < 0) {
                    nPicked++;
                    pArray[j] += count;
                    pArray[i] += j;
                    break;
                }
            }
        }
    }
}

extern "C" s32 fn_8029E084(const char* pName) {
    for (s32 i = 0; i < 15; i++) {
        if (strcmp(pName, lbl_803C7AA0[i].name) == 0) {
            return i;
        }
    }
    const char* p = lbl_8038E610;
    return fn_8029E084(p);
}

// TODO(fork): 98.20% registers: the instruction sequence matches retail, which
// keeps the two table cursors in r8/r4; MWCC here swaps the pair.
extern "C" void fn_8029D86C(RPGolConfig* pObj, s32 idx, s32 value, s32 group,
                            s32 mode) {
    if (mode == 0 && group == 0) {
        pObj->field_1144 = value;
        for (s32 i = 0; i < 16; i++) {
            if (pObj->field_C4[i] != -1) {
                fn_8029D86C(pObj, i, value, 0, 1);
            }
        }
    } else {
        s32* pCount = &pObj->field_104[idx];
        s32 n = *pCount;
        *pCount = n + 1;
        pObj->field_144[idx][n] = value;
        pObj->field_944[idx][n] = group;
        s32* pCount2 = &pObj->field_1148[group];
        s32 m = *pCount2;
        *pCount2 = m + 1;
        pObj->field_1174[group][m] = pObj->field_C4[idx];
        pObj->field_16F4[group][m] = value;
    }
}
