#include <string.h>
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <egg/math/eggVector.h>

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
    EGG::Vector3f field_18; // at 0x18
};

// ---------------------------------------------------------------------------
// Externs
// ---------------------------------------------------------------------------

extern "C" {
// Extern Functions
void* fn_80292294(void* pArg);
void fn_8029D4BC(RPGolConfig* pObj);
void fn_8029D810(RPGolConfig* pObj);
void fn_8029D6E0(RPGolConfig* pObj);
void fn_8029D778(RPGolConfig* pObj);
void fn_8029DCF4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_8029E084(const char* pName);
void fn_801E7498(void* pSys, s32 value, s32 i, s32 j);
void fn_8029CF24(RPGolConfig* pObj);

// Extern Data
RPGolConfig* lbl_804BF8C4;
u8 lbl_804BF8C0;
void* lbl_804BF868;
RPGolPlayerManager* lbl_804BF8D0;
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
    f32* p = &pEntry->field_18.x;
    bool allZero = p[0] == 0.0f && p[1] == 0.0f && p[2] == 0.0f;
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
    lbl_804BF8C4 = new RPGolConfig();
}

/**
 * @brief Constructor
 */
RPGolConfig::RPGolConfig() {
    field_98 = 0xF;
    ((void (*)(RPGolConfig*))fn_8029D810)(this);

    field_9C = 1;
    field_9D = 0;
    field_A0 = 0;
    field_A4 = 0;
    field_A8 = 2;
    field_AC = 0;
    field_B0 = 0;
    field_B4 = 0;
    field_B8 = 0;
    field_BC = 0;
    field_C0 = 0;

    for (s32 i = 0; i < 16; i++) {
        field_C4[i] = -1;
        field_104[i] = 0;
        for (s32 j = 0; j < 32; j++) {
            field_144[i][j] = -1;
        }
    }

    field_1144 = -1;
    for (s32 i = 0; i < 11; i++) {
        field_1148[i] = 0;
        for (s32 j = 0; j < 32; j++) {
            field_1174[i][j] = -1;
            field_16F4[i][j] = -1;
        }
    }
}

/**
 * @brief Destructor
 */
RPGolConfig::~RPGolConfig() {}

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
    pObj->field_04[pObj->field_98][0] = lbl_804BF8D0->mPlayers[0].mUnk78;
    pObj->field_04[pObj->field_98][1] = lbl_804BF8D0->mPlayers[1].mUnk78;
    pObj->field_04[pObj->field_98][2] = lbl_804BF8D0->mPlayers[2].mUnk78;
    pObj->field_04[pObj->field_98][3] = lbl_804BF8D0->mPlayers[3].mUnk78;
    for (u32 i = 0; i < 9; i++) {
        for (s32 j = 0; j < 4; j++) {
            fn_801E7498(pSys, pObj->field_04[i][j], i, j);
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
    s32 n = pObj->field_1148[idx];
    s32 r = RPUtlRandom::getU32(n);
    *pOut1 = pObj->field_1174[idx][r];
    *pOut2 = pObj->field_16F4[idx][r];
}

extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 size, u32 count);
extern "C" void* fn_8029E5EC(void* pObj, int freeFlag);

// TODO(fork): 57.73% scheduling: the target is the compiler-made static init of a global table (frame 0x130); this hand-written version has a 0x100 frame and different float-register allocation.
extern "C" u32 lbl_804A896C[];
extern "C" u8 lbl_804A8B48[];
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pArg);
extern "C" void fn_8029E5D0(void);

extern "C" void fn_8029E2E8(void) {
    u32* pTable;
    u32* pSrc;
    f32 f00;
    f32 f01;
    f32 f02;
    f32 f03;
    f32 f04;
    f32 f05;
    f32 f06;
    f32 f07;
    f32 f08;
    f32 f09;
    f32 f10;
    f32 f11;
    f32 f12;
    f32 f13;
    f32 f14;
    f32 f15;
    f32 f16;
    f32 f17;
    f32 f18;
    f32 f19;
    f32 f20;
    f32 f21;
    f32 f22;
    f32 f23;
    f32 f24;
    f32 f25;
    f32 f26;
    f32 f27;
    f32 f28;
    f32 f29;

    pTable = (u32*)lbl_803C7AA0;
    pSrc = (u32*)lbl_804A896C;
    f00 = 93.0f;
    f01 = 140.3f;
    f02 = -1522.8f;
    f03 = 160.5f;
    f04 = -6.6f;
    f05 = -374.2f;
    f06 = -489.7f;
    f07 = -42.5f;
    f08 = -2095.6f;
    f09 = -79.4f;
    f10 = 3.9f;
    f11 = -710.0f;
    f12 = 409.2f;
    f13 = 2.2f;
    f14 = -1959.8f;
    f15 = 199.8f;
    f16 = 110.5f;
    f17 = -1720.0f;
    f18 = 554.0f;
    f19 = 107.8f;
    f20 = -316.6f;
    f21 = 335.0f;
    f22 = 195.1f;
    f23 = -861.0f;
    f24 = -257.2f;
    f25 = -61.8f;
    f26 = -1466.4f;
    f27 = 0.0f;
    f28 = -24.0f;
    f29 = -910.0f;

    pTable[6] = *(u32*)&f00;
    pTable[7] = *(u32*)&f01;
    pTable[8] = *(u32*)&f02;
    pTable[15] = *(u32*)&f03;
    pTable[16] = *(u32*)&f04;
    pTable[17] = *(u32*)&f05;
    pTable[24] = *(u32*)&f06;
    pTable[25] = *(u32*)&f07;
    pTable[26] = *(u32*)&f08;
    pTable[33] = *(u32*)&f09;
    pTable[34] = *(u32*)&f10;
    pTable[35] = *(u32*)&f11;
    pTable[42] = *(u32*)&f12;
    pTable[43] = *(u32*)&f13;
    pTable[44] = *(u32*)&f14;
    pTable[51] = *(u32*)&f15;
    pTable[52] = *(u32*)&f16;
    pTable[53] = *(u32*)&f17;
    pTable[60] = *(u32*)&f18;
    pTable[61] = *(u32*)&f19;
    pTable[62] = *(u32*)&f20;
    pTable[69] = *(u32*)&f21;
    pTable[70] = *(u32*)&f22;
    pTable[71] = *(u32*)&f23;
    pTable[78] = *(u32*)&f24;
    pTable[79] = *(u32*)&f25;
    pTable[80] = *(u32*)&f26;
    pTable[87] = *(u32*)&f27;
    pTable[88] = *(u32*)&f28;
    pTable[89] = *(u32*)&f29;
    pTable[96] = pSrc[0];
    pTable[97] = pSrc[1];
    pTable[98] = pSrc[2];
    pTable[105] = pSrc[0];
    pTable[106] = pSrc[1];
    pTable[107] = pSrc[2];
    pTable[114] = pSrc[0];
    pTable[115] = pSrc[1];
    pTable[116] = pSrc[2];
    pTable[123] = pSrc[0];
    pTable[124] = pSrc[1];
    pTable[125] = pSrc[2];

    __register_global_object(NULL, (void*)fn_8029E5D0, lbl_804A8B48);
}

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

//! Loads the state of every hole and player
static inline void LoadStates(RPGolConfig* pObj, GolSys* pSys) {
    for (u32 i = 0; i < 9; i++) {
        for (s32 j = 0; j < 4; j++) {
            pObj->field_04[i][j] = fn_801E7480(pSys, i, j);
        }
    }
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
        s32* p = &pObj->field_04[0][0];
        for (s32 i = 0; i < 0x24; i++) {
            p[i] = 0;
        }
        ((void (*)(RPGolConfig*))fn_8029CEA8)(pObj);
    } else {
        LoadStates(pObj, pSys2);
    }
}

// TODO(fork): 99.62% registers: the inlined RPUtlRandom::getU32 float temporaries land in f2/f3 swapped.
extern "C" void fn_8029D100(RPGolConfig* pObj) {
    pObj->field_BC = -1;
    s32 count = 0;
    for (s32 i = 0; i < 3; i++) {
        if (pObj->field_C4[i] != -1) {
            count++;
        }
    }
    u32 r = RPUtlRandom::getU32(count);
    for (s32 i = 0; i < 3; i++) {
        if (pObj->field_C4[i] != -1) {
            if (r-- == 0) {
                pObj->field_BC = i;
                return;
            }
        }
    }
}

// TODO(fork): 95.67% registers: the loop keeps pObj in r9, sum in r10; retail has pObj r10, sum r11.
// fabricated: the switch is the file's repeated course-base lookup, but no symbol names it.
static inline s32 GetGolConfigBase(s32 type) {
    s32 base;
    switch (type) {
    case 9:
        base = 0;
        break;
    case 10:
        base = 0;
        break;
    case 11:
        base = 3;
        break;
    case 12:
        base = 6;
        break;
    }
    return base;
}

extern "C" s32 fn_8029CCBC(s32 idx, s32 flag) {
    s32 sum = 0;
    s32 count = lbl_804BF8C4->field_98 - GetGolConfigBase(lbl_804BF8C4->field_94);
    if (flag != 0) {
        count++;
    }
    for (s32 i = 0; i < count; i++) {
        s32 table = lbl_803C7AA0[GetGolConfigBase(lbl_804BF8C4->field_94) + i].field_04;
        s32 value = lbl_804BF8C4->field_04[GetGolConfigBase(lbl_804BF8C4->field_94) + i][idx];
        sum += value - table;
    }
    return sum;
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
        s32 n = pObj->field_104[idx]++;
        pObj->field_144[idx][n] = value;
        pObj->field_944[idx][n] = group;
        s32 m = pObj->field_1148[group]++;
        pObj->field_1174[group][m] = pObj->field_C4[idx];
        pObj->field_16F4[group][m] = value;
    }
}
