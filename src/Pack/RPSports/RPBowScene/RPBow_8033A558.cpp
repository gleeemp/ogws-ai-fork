#include <Pack/RPSports/RPBowScene/bowling.h>

// Declarations of functions defined in other units
extern "C" void fn_803154C4(void* pObj, int freeFlag);
extern "C" void fn_80315520(void* pObj, int freeFlag);
extern "C" void fn_803256C4(void* pObj, void* pBuf);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 count,
                              u32 elemSize);
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);

// Declarations of data defined in this unit
extern u8 lbl_804BCE80[];

/**
 * @brief Object operated on by this unit
 */
struct Unk8033A558 {
    // total size: 0x1D60
    u8 pad_00[0x20];       // offset 0x0, size 0x20
    u8 arr_0x20[0xD98];    // offset 0x20, size 0xD98
    u8 arr_0xDB8[0xFA8];   // offset 0xDB8, size 0xFA8
};

/**
 * @brief Object accessed by the last function of this unit
 */
struct Unk8033B66C {
    // total size: 0x29DC
    u8 pad_00[0x20DC];     // offset 0x0, size 0x20DC
    void* pUnk_0x20DC;     // offset 0x20DC, size 0x4
    void* pUnk_0x20E0;     // offset 0x20E0, size 0x4
    u8 pad_20E4[0x8F4];           // offset 0x20E4, size 0x8F4
    u8 field_0x29D8;       // offset 0x29D8, size 0x1
};

/**
 * @brief Passes a global buffer to another function
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8033A558(void* pObj) {
    fn_803256C4(pObj, &lbl_804BCE80);
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk8033A558* fn_8033B5D8(Unk8033A558* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __destroy_arr(pObj->arr_0xDB8, (void*)fn_803154C4, 0x108, 0xF);
            __destroy_arr(pObj->arr_0x20, (void*)fn_80315520, 0xE8, 0xF);
            __dt__18IRPSysHostIOSocketFv((IRPSysHostIOSocket*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8033B668() {}

/**
 * @brief Returns one of the two objects selected by a flag
 *
 * @param pObj Unknown object
 * @return Address 0xC8 bytes into the selected object
 */
extern "C" u8* fn_8033B66C(Unk8033B66C* pObj) {
    if (pObj->field_0x29D8 != 0) {
        return (u8*)pObj->pUnk_0x20E0 + 0xC8;
    }

    return (u8*)pObj->pUnk_0x20DC + 0xC8;
}

// ---------------------------------------------------------------------------
// fn_8033A564: builds 24 transform entries (2 blocks of 12) at +0x20F8 from
// 12 vectors of a rodata table and 11 origin vectors at +0x2954.
// ---------------------------------------------------------------------------

extern "C" void fn_8032A7E4(void* pEntry, f32* pVec, f32 f1, f32 f2, f32 f3,
                            void* p5, void* p6, void* p7, void* p8);

extern const f32 lbl_804C62BC;
extern const f32 lbl_804C62C4;
extern const f32 lbl_804C62D4;
extern const f32 lbl_804C62E4;
extern const f32 lbl_804C62F8;
extern const f32 lbl_804C6320;
extern const f32 lbl_804C6324;
extern const f32 lbl_804C6328;
extern const f32 lbl_804C632C;
extern const f64 lbl_804C6330;
extern u8 lbl_80392D28[];

/**
 * @brief Entry of the pointer array at +0x04
 */
struct Unk8033A564Entry {
    u8 pad_00[0x168];
    f32 field_0x168; // at 0x168
    f32 field_0x16C; // at 0x16C
};

/**
 * @brief One 0x58-byte transform entry built at +0x20F8
 */
struct Unk8033A564Out {
    nw4r::math::VEC3 row0;  // at 0x00
    nw4r::math::VEC3 row1;  // at 0x0C
    nw4r::math::VEC3 row2;  // at 0x18
    nw4r::math::VEC3 normal; // at 0x24
    nw4r::math::VEC3 vec30; // at 0x30
    nw4r::math::VEC3 vec3C; // at 0x3C
    nw4r::math::VEC3 vec48; // at 0x48
    f32 field_0x54;        // at 0x54
};

/**
 * @brief The lane object operated on by fn_8033A564
 */
struct Unk8033A564 {
    u8 pad_00[0x4];
    Unk8033A564Entry** ppEntries; // at 0x04
    f32* pFloats;                 // at 0x08
    u8 pad_0C[0x8];
    int field_0x14;               // at 0x14
    u8 pad_18[0x2080 - 0x18];
    f32 field_0x2080;             // at 0x2080
    f32 field_0x2084;             // at 0x2084
    int field_0x2088;             // at 0x2088
    f32 field_0x208C;             // at 0x208C
    f32 field_0x2090;             // at 0x2090
    f32 field_0x2094;             // at 0x2094
    f32 field_0x2098;             // at 0x2098
    f32 field_0x209C;             // at 0x209C
    f32 field_0x20A0;             // at 0x20A0
    f32 field_0x20A4;             // at 0x20A4
    u8 pad_20A8[0x294C - 0x20A8];
    u32 field_0x294C;             // at 0x294C
    u8 pad_2950[0x4];
    nw4r::math::VEC3 vec_0x2954[11]; // at 0x2954
};

/**
 * @brief The global scratch block lbl_804BCE80
 */
struct Unk804BCE80 {
    u8 pad_00[0x10];
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    u8 pad_1C[0x4];
    f32 field_0x20;
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2C;
    u8 pad_30[0x4];
    f32 field_0x34;
    u8 pad_38[0x54];
    f32 field_0x8C;
    f32 field_0x90;
    f32 field_0x94;
    u8 pad_98[0x10];
    f32 field_0xA8;
    u8 pad_AC[0xAC];
    u8 unk_0x158[0x6C];
};

/**
 * @brief Builds the lane's transform entries
 *
 * @param pObj Lane object
 */
extern "C" void fn_8033A564(void* pObj) {
    Unk8033A564* p = (Unk8033A564*)pObj;
    Unk804BCE80* g = (Unk804BCE80*)lbl_804BCE80;

    u32 n = p->field_0x294C + 1;
    if (p->field_0x2088 >= 1) {
        n = p->field_0x2088;
    }

    f32 f = (f32)(n - 1);
    g->field_0x14 = (lbl_804C62E4 * (f * p->field_0x2080) + p->field_0x208C) * lbl_804C62F8;
    if (g->field_0x14 < p->field_0x2090) {
        g->field_0x14 = p->field_0x2090;
    }

    f32 q = (f32)(p->field_0x294C - 3) / lbl_804C6320;
    if (q < lbl_804C62BC) {
        q = lbl_804C62BC;
    }
    if (q > lbl_804C62D4) {
        q = lbl_804C62D4;
    }
    g->field_0xA8 = lbl_804C6328 * q + lbl_804C6324;

    int count = 0;
    for (int i = 0; i < (int)n; i++) {
        f32 fi = (f32)i;
        f32 f28 = -fi * p->field_0x2084 - g->field_0x18;
        f32 f27 = lbl_804C62E4 * (-fi * p->field_0x2080);

        for (int j = 0; j <= i; j++) {
            f32 vec[3] = {f27, lbl_804C62BC, f28};
            fn_8032A7E4(p->ppEntries[count], vec, g->field_0x8C, g->field_0x90,
                        g->field_0x94, &g->unk_0x158[0x2C], &g->unk_0x158[0x6C],
                        &g->unk_0x158[0], &g->unk_0x158[0x4C]);
            count++;
            f27 += p->field_0x2080;
        }
    }
    p->field_0x14 = count;

    f32* pf = p->pFloats;
    pf[0] = g->field_0x10;
    pf[1] = g->field_0x20;
    pf[2] = g->field_0x24;
    pf[3] = g->field_0x28;
    pf[4] = g->field_0x2C;
    pf[5] = g->field_0x34;

    struct Table12 {
        u32 v[108];
    };
    Table12 table = *(const Table12*)lbl_80392D28;

    Unk8033A564Out* pOut = (Unk8033A564Out*)((u8*)p + 0x20F8);
    for (int m = 0; m < 2; m++) {
        for (int k = 0; k < 12; k++) {
            f32 f7 = p->field_0x20A4;
            f32 f9 = p->field_0x20A0;
            f32 f8;
            if (m == 0) {
                f8 = -lbl_804C62E4 * g->field_0x14 + f7;
            } else {
                f8 = lbl_804C62E4 * g->field_0x14 + f7;
            }

            const f32* pMtx = (const f32*)&table.v[k * 9];
            nw4r::math::VEC3 row0(f7 * pMtx[0], f9 * pMtx[1], lbl_804C632C * pMtx[2]);
            nw4r::math::VEC3 row1(f7 * pMtx[3], f9 * pMtx[4], lbl_804C632C * pMtx[5]);
            nw4r::math::VEC3 row2(f7 * pMtx[6], f9 * pMtx[7], lbl_804C632C * pMtx[8]);
            pOut->row0 = row0;
            pOut->row1 = row1;
            pOut->row2 = row2;

            nw4r::math::VEC3 t0 = row1 - row0;
            nw4r::math::VEC3 t1 = row2 - row0;
            VEC3Cross(&pOut->normal, &t0, &t1);
            VEC3Normalize(&pOut->normal, &pOut->normal);
            VEC3Cross(&pOut->vec30, &t0, &pOut->normal);
            nw4r::math::VEC3 t2 = row2 - row1;
            VEC3Cross(&pOut->vec3C, &t2, &pOut->normal);
            nw4r::math::VEC3 t3 = row0 - row2;
            VEC3Cross(&pOut->vec48, &t3, &pOut->normal);
            VEC3Normalize(&pOut->vec30, &pOut->vec30);
            VEC3Normalize(&pOut->vec3C, &pOut->vec3C);
            VEC3Normalize(&pOut->vec48, &pOut->vec48);
            nw4r::math::VEC3 t4 = row0 - row1;
            pOut->field_0x54 = -nw4r::math::VEC3Dot(&t4, &pOut->vec3C);

            pOut++;
        }
    }

    for (u32 i = 0; i < 2; i++) {
        for (u32 j = 0; j < 5; j++) {
            u32 idx = i * 5 + j;
            f32 v = (p->ppEntries[0]->field_0x168 / lbl_804C62C4) * (f32)idx -
                    p->ppEntries[0]->field_0x16C;
            p->vec_0x2954[idx].x = lbl_804C62BC;
            p->vec_0x2954[idx].y = v;
            p->vec_0x2954[idx].z = lbl_804C62BC;
        }
    }
    {
        f32 v = (p->ppEntries[0]->field_0x168 / lbl_804C62C4) * 10.0f -
                p->ppEntries[0]->field_0x16C;
        p->vec_0x2954[10].x = lbl_804C62BC;
        p->vec_0x2954[10].y = v;
        p->vec_0x2954[10].z = lbl_804C62BC;
    }
}

// ---------------------------------------------------------------------------
// fn_8033AC68: configures the lane from gBowlingPhysicsData (partial attempt:
// the first 0x2080..0x20C8 field block; the 0x200-byte copy that follows is
// field-by-field in retail and is not reproduced yet).
// ---------------------------------------------------------------------------

extern "C" void fn_80327858(void* pObj, int arg1, int arg2, void* pArg, f32 fArg);

extern const f32 lbl_804C62D8;
extern const f32 lbl_804C6338;
extern const f32 lbl_804C633C;
extern const f32 lbl_804C6340;
extern const f32 lbl_804C6344;
extern const f32 lbl_804C6348;
extern const f32 lbl_804C634C;
extern const f32 lbl_804C6350;
extern const f32 lbl_804C6354;
extern const f32 lbl_804C6358;
extern const f32 lbl_804C635C;
extern const f32 lbl_804C6360;
extern const f32 lbl_804C6364;
extern const f32 lbl_804C6368;
extern const f32 lbl_804C636C;
extern const f32 lbl_804C6370;
extern const f32 lbl_804C6374;
extern const f32 lbl_804C6378;

/**
 * @brief The lane configuration block written by fn_8033AC68
 */
struct Unk8033AC68 {
    u8 pad_00[0x2080];
    f32 field_0x2080;      // at 0x2080
    f32 field_0x2084;      // at 0x2084
    int field_0x2088;      // at 0x2088
    f32 field_0x208C;      // at 0x208C
    f32 field_0x2090;      // at 0x2090
    f32 field_0x2094;      // at 0x2094
    f32 field_0x2098;      // at 0x2098
    f32 field_0x209C;      // at 0x209C
    f32 field_0x20A0;      // at 0x20A0
    f32 field_0x20A4;      // at 0x20A4
    u8 field_0x20A8;       // at 0x20A8
    u8 pad_20A9[0x3];
    f32 field_0x20AC;      // at 0x20AC
    f32 field_0x20B0;      // at 0x20B0
    f32 field_0x20B4;      // at 0x20B4
    f32 field_0x20B8;      // at 0x20B8
    f32 field_0x20BC;      // at 0x20BC
    f32 field_0x20C0;      // at 0x20C0
    f32 field_0x20C4;      // at 0x20C4
    f32 field_0x20C8;      // at 0x20C8
    f32 field_0x20CC;      // at 0x20CC
    f32 field_0x20D0;      // at 0x20D0
    f32 field_0x20D4;      // at 0x20D4
    f32 field_0x20D8;      // at 0x20D8
    u32 field_0x20DC;      // at 0x20DC
    u32 field_0x20E0;      // at 0x20E0
    f32 field_0x20E4;      // at 0x20E4
    f32 field_0x20E8;      // at 0x20E8
    f32 field_0x20EC;      // at 0x20EC
    f32 field_0x20F0;      // at 0x20F0
    u8 field_0x20F4;       // at 0x20F4
    u8 field_0x20F5;       // at 0x20F5
    u8 field_0x20F6;       // at 0x20F6
    u8 field_0x20F7;       // at 0x20F7
};

/**
 * @brief Initializes the lane's shot configuration
 *
 * @param pObj Lane object
 * @param pArg Physics data pointer
 */
extern "C" void fn_8033AC68(void* pObj, void* pArg) {
    Unk8033AC68* p = (Unk8033AC68*)pObj;

    fn_80327858(pObj, 1, 0x5B, pArg, lbl_804C62BC);

    p->field_0x2088 = 0;
    p->field_0x20A8 = 0;
    p->field_0x20F5 = 0;
    p->field_0x2080 = lbl_804C6338;
    p->field_0x2084 = lbl_804C633C;
    p->field_0x2090 = lbl_804C62C4;
    p->field_0x208C = lbl_804C62F8;
    p->field_0x2094 = lbl_804C62F8;
    p->field_0x2098 = lbl_804C6340;
    p->field_0x209C = lbl_804C6344;
    p->field_0x20A4 = lbl_804C62D4;
    p->field_0x20A0 = lbl_804C6348;
    p->field_0x20AC = lbl_804C634C;
    p->field_0x20B0 = lbl_804C6350;
    p->field_0x20B4 = lbl_804C6354;
    p->field_0x20D0 = lbl_804C6358;
    p->field_0x20CC = lbl_804C635C;
    p->field_0x20D4 = lbl_804C6360;
    p->field_0x20D8 = lbl_804C62D8;
    p->field_0x20DC = 0x118;
    p->field_0x20E0 = 0x21C;
    p->field_0x20E4 = lbl_804C6364;
    p->field_0x20E8 = lbl_804C6368;
    p->field_0x20EC = lbl_804C636C;
    p->field_0x20F0 = lbl_804C62D8;
    p->field_0x20F4 = 0x96;
    p->field_0x20F6 = 0;
    p->field_0x20F7 = 0xFF;
    p->field_0x20B8 = lbl_804C6370;
    p->field_0x20BC = lbl_804C62E4;
    p->field_0x20C0 = lbl_804C6374;
    p->field_0x20C4 = lbl_804C62D4;
    p->field_0x20C8 = lbl_804C6378;

}
