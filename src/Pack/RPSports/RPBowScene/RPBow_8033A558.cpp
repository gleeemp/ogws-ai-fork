#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

namespace Bowling {

// Declarations of functions defined in other units
extern "C" void fn_803154C4(void* pItem, int freeFlag);
extern "C" void fn_80315520(void* pItem, int freeFlag);
extern "C" void fn_803256C4(Unk803CA770* pLane, void* pWork);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 size, u32 count);
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);

// Declarations of data defined in other units
extern "C" BowlingPhysicsData lbl_804BCE80;
//! The lane's twelve 3x3 transform matrices, copied by value per lane side
extern "C" const f32 lbl_80392D28[];

/**
 * @brief Item a lane's ppItems array points at
 *
 * fn_8033A564 reads the last two floats of the first item as the length and the origin of the
 * lane it lays out its triangles on; fn_8032A7E4 builds one of those triangles.
 */
struct Unk8032A7E4Item {
    char unk_00[0x168];  // at 0x0
    f32 field_0x168;     // at 0x168
    f32 field_0x16C;     // at 0x16C
};

/**
 * @brief The global work block lbl_804BCE80
 *
 * 0x2D0 bytes in .bss. fn_803256C4 fills it, fn_8033A564 reads its floats, and three other units
 * read single floats out of it, so its members keep their offsets until a shared declaration
 * exists.
 */
struct Unk804BCE80 {
    char unk_00[0x10];  // at 0x0
    f32 field_0x10;     // at 0x10
    f32 field_0x14;     // at 0x14
    f32 field_0x18;     // at 0x18
    char unk_1C[0x20 - 0x1C];  // at 0x1C
    f32 field_0x20;     // at 0x20
    f32 field_0x24;     // at 0x24
    f32 field_0x28;     // at 0x28
    f32 field_0x2C;     // at 0x2C
    char unk_30[0x34 - 0x30];  // at 0x30
    f32 field_0x34;     // at 0x34
    char unk_38[0x8C - 0x38];  // at 0x38
    f32 field_0x8C;     // at 0x8C
    f32 field_0x90;     // at 0x90
    f32 field_0x94;     // at 0x94
    char unk_98[0xA8 - 0x98];  // at 0x98
    f32 field_0xA8;     // at 0xA8
    char unk_AC[0x158 - 0xAC]; // at 0xAC
    //! Four buffers of the lane's shot model
    char unk_158[0x6C];  // at 0x158
};

extern "C" void fn_8032A7E4(Unk8032A7E4Item* pItem, f32* pVec, f32 f1, f32 f2, f32 f3,
                            void* p5, void* p6, void* p7, void* p8);
extern "C" void fn_80327858(Unk803CA770* pLane, int arg1, int arg2, void* pArg, f32 fArg);

// Constants of the lane layout
extern const f32 lbl_804C62BC;
extern const f32 lbl_804C62C4;
extern const f32 lbl_804C62D4;
extern const f32 lbl_804C62D8;
extern const f32 lbl_804C62E4;
extern const f32 lbl_804C62F8;
extern const f32 lbl_804C6320;
extern const f32 lbl_804C6324;
extern const f32 lbl_804C6328;
extern const f32 lbl_804C632C;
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
} // namespace Bowling


namespace Bowling {
/**
 * @brief Returns one of the two objects the lane selects by a flag
 *
 * @param pLane Lane object
 * @return Address 0xC8 bytes into the selected object
 */
extern "C" u8* fn_8033B66C(Unk803CA770* pLane) {
    if (pLane->field_0x29D8 != 0) {
        return (u8*)pLane->pUnk_0x20E0 + 0xC8;
    }

    return (u8*)pLane->pUnk_0x20DC + 0xC8;
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Unused stub, slot 0x2C of the lane's vtable
 */
extern "C" void fn_8033B668() {}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Destroys and optionally frees the specified lane object
 *
 * @param pLane Lane object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk803CA770* fn_8033B5D8(Unk803CA770* pLane, int freeFlag) {
    if (pLane != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pLane != NULL) {
            __destroy_arr(pLane->unkDB8, (void*)fn_803154C4, 0x108, 0xF);
            __destroy_arr(pLane->unk20, (void*)fn_80315520, 0xE8, 0xF);
            // TODO(fork): R13 kept, the base destructor's call (flag 0) is what the compiler
            // emits inside a destructor body, and that body needs the two element classes'
            // destructors out of line, which still live in RPBow_80313028.cpp by hand.
            __dt__18IRPSysHostIOSocketFv(pLane, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pLane);
        }
    }

    return pLane;
}
} // namespace Bowling

namespace Bowling {
// TODO(fork): 96.40% scheduling: the frame, both save areas and the first half match; what
// differs is inside the one struct assignment at the end, which copies the byte at 0x6 with
// the first six where retail copies it after the 0x7c..0x88 floats, keeps its f14 scratch
// slots 8 bytes from retail's, and starts the 0x8c..0xe4 run one member later.
/**
 * @brief Initializes the lane's shot configuration
 *
 * @param pLane Lane object
 * @param pArg Pin setter handed to the lane
 */
extern "C" void fn_8033AC68(Unk803CA770* pLane, void* pArg) {
    fn_80327858(pLane, 1, 0x5B, pArg, 0.0f);

    pLane->field_0x2088 = 0;
    pLane->field_0x20A8 = 0;
    pLane->field_0x20F5 = 0;
    pLane->field_0x2080 = 3.05f;
    pLane->field_0x2084 = 2.642f;
    pLane->field_0x2090 = 10.0f;
    pLane->field_0x208C = 2.0f;
    pLane->field_0x2094 = 2.0f;
    pLane->field_0x2098 = 0.2f;
    pLane->field_0x209C = 60.0f;
    pLane->field_0x20A4 = 1.0f;
    pLane->field_0x20A0 = 3.44131f;
    pLane->field_0x20AC = -0.4f;
    pLane->field_0x20B0 = 1.4f;
    pLane->field_0x20B4 = 0.001f;
    pLane->field_0x20D0 = -326.0f;
    pLane->field_0x20CC = 3.0f;
    pLane->field_0x20D4 = 0.015f;
    pLane->field_0x20D8 = 0.3f;
    pLane->pUnk_0x20DC = (void*)0x118;
    pLane->pUnk_0x20E0 = (void*)0x21C;
    pLane->field_0x20E4 = 20.9f;
    pLane->field_0x20E8 = 4.0f;
    pLane->field_0x20EC = -340.0f;
    pLane->field_0x20F0 = 0.3f;
    pLane->field_0x20F4 = 0x96;
    pLane->field_0x20F6 = 0;
    pLane->field_0x20F7 = 0xFF;
    pLane->field_0x20B8 = 0.01f;
    pLane->field_0x20BC = 0.5f;
    pLane->field_0x20C0 = 0.18f;
    pLane->field_0x20C4 = 1.0f;
    pLane->field_0x20C8 = -260.0f;

    lbl_804BCE80 = gBowlingPhysicsData;
    lbl_804BCE80.field_158 = 0.0f;
    lbl_804BCE80.field_10 = -330.0f;
    lbl_804BCE80.field_40 = -400.0f;
    lbl_804BCE80.field_BC = 0.6f;
    lbl_804BCE80.field_20C = 0.0f;
    lbl_804BCE80.field_210 = 0.0f;
    lbl_804BCE80.field_204 *= 0.5f;
    lbl_804BCE80.field_208 *= 0.5f;
    lbl_804BCE80.field_B8 = 0.00005f;
    lbl_804BCE80.field_70 = -0.004f;
    lbl_804BCE80.field_138 = 30;
    pLane->field_0x294C = 0;
}
} // namespace Bowling

namespace Bowling {
// ---------------------------------------------------------------------------
// fn_8033A564: builds 24 transform entries (2 blocks of 12) at +0x20F8 from
// 12 matrices of a rodata table and 11 origin vectors at +0x2954.
// ---------------------------------------------------------------------------

/**
 * @brief Builds the lane's transform entries and segment origins
 *
 * @param pLane Lane object
 */
// TODO(fork): 94.97% registers: the frame, the save area and the row construction match;
// what is left is the register assignment (pLane r29/r30, the triangle pointer r30/r24),
// the stack slots of the row and edge temporaries, three extra materialisations of the
// global work block in retail, and the pFloats block's six float load order.
extern "C" void fn_8033A564(Unk803CA770* pLane) {
    Unk804BCE80* g = (Unk804BCE80*)&lbl_804BCE80;
    int count = 0;

    u32 n = pLane->field_0x294C + 1;
    if (pLane->field_0x2088 >= 1) {
        n = pLane->field_0x2088;
    }

    f32 f = (f32)(n - 1);
    g->field_0x14 =
        (0.5f * (f * pLane->field_0x2080) + pLane->field_0x208C) * 2.0f;
    if (g->field_0x14 < pLane->field_0x2090) {
        g->field_0x14 = pLane->field_0x2090;
    }

    f32 q = (f32)(pLane->field_0x294C - 3) / 7.0f;
    if (q < 0.0f) {
        q = 0.0f;
    }
    if (q > 1.0f) {
        q = 1.0f;
    }
    g->field_0xA8 = 0.6f * q + 1.9f;

    for (int i = 0; i < (int)n; i++) {
        f32 f28 = -(f32)i * pLane->field_0x2084 + -g->field_0x18;
        f32 f27 = 0.5f * (-(f32)i * pLane->field_0x2080);

        for (int j = 0; j <= i; j++) {
            nw4r::math::VEC3 vec(f27, 0.0f, f28);
            fn_8032A7E4(pLane->ppItems[count++], &vec.x, g->field_0x8C, g->field_0x90,
                        g->field_0x94,
                        &g->unk_158[0x2C], &g->unk_158[0x6C], &g->unk_158[0], &g->unk_158[0x4C]);
            f27 += pLane->field_0x2080;
        }
    }
    f32 f10 = g->field_0x10;
    f32 f20 = g->field_0x20;
    f32 f24 = g->field_0x24;
    f32 f28 = g->field_0x28;
    f32 f2C = g->field_0x2C;
    f32 f34 = g->field_0x34;
    f32* pf = pLane->pFloats;
    pf[0] = f10;
    pf[1] = f20;
    pf[2] = f24;
    pf[3] = f28;
    pf[4] = f2C;
    pf[5] = f34;
    pLane->field_0x14 = count;

    // Twelve 3x3 matrices in .rodata, taken by value for each lane side
    struct Table12 {
        f32 mtx[12][9];
    };

    for (int m = 0; m < 2; m++) {
        Table12 table = *(const Table12*)lbl_80392D28;
        CollisionTriangleState* pTri = &pLane->field_0x20F8[m * 12];

        for (int k = 0; k < 12; k++) {
            f32 f7 = pLane->field_0x20A4;
            f32 f9 = pLane->field_0x20A0;
            f32 f8;
            if (m == 0) {
                f8 = -(0.5f * g->field_0x14 + f7);
            } else {
                f8 = 0.5f * g->field_0x14 + f7;
            }

            const f32* pMtx = table.mtx[k];
            pTri->vec0 = nw4r::math::VEC3(
                f7 * pMtx[0], f9 * pMtx[1], 500.0f * pMtx[2]);
            pTri->vec1 = nw4r::math::VEC3(
                f7 * pMtx[3], f9 * pMtx[4], 500.0f * pMtx[5]);
            pTri->vec2 = nw4r::math::VEC3(
                f7 * pMtx[6], f9 * pMtx[7], 500.0f * pMtx[8]);

            // Each vertex keeps its own side of the lane centre
            if (m == 1) {
                if (pTri->vec0.x > 0.0f) {
                    pTri->vec0.x = 0.0f;
                }
                if (pTri->vec1.x > 0.0f) {
                    pTri->vec1.x = 0.0f;
                }
                if (pTri->vec2.x > 0.0f) {
                    pTri->vec2.x = 0.0f;
                }
            } else {
                if (pTri->vec0.x < 0.0f) {
                    pTri->vec0.x = 0.0f;
                }
                if (pTri->vec1.x < 0.0f) {
                    pTri->vec1.x = 0.0f;
                }
                if (pTri->vec2.x < 0.0f) {
                    pTri->vec2.x = 0.0f;
                }
            }
            pTri->vec0.x += f8;
            pTri->vec1.x += f8;
            pTri->vec2.x += f8;

            nw4r::math::VEC3 e0 = pTri->vec1 - pTri->vec0;
            nw4r::math::VEC3 e1 = pTri->vec2 - pTri->vec0;
            nw4r::math::VEC3 e2 = pTri->vec2 - pTri->vec1;
            nw4r::math::VEC3 e3 = pTri->vec0 - pTri->vec2;
            VEC3Cross(&pTri->cross0, &e0, &e1);
            VEC3Normalize(&pTri->cross0, &pTri->cross0);
            VEC3Cross(&pTri->cross1, &e0, &pTri->cross0);
            VEC3Cross(&pTri->cross2, &e2, &pTri->cross0);
            VEC3Cross(&pTri->cross3, &e3, &pTri->cross0);
            VEC3Normalize(&pTri->cross1, &pTri->cross1);
            VEC3Normalize(&pTri->cross2, &pTri->cross2);
            VEC3Normalize(&pTri->cross3, &pTri->cross3);
            nw4r::math::VEC3 e4 = pTri->vec0 - pTri->vec1;
            pTri->edgeBias = -nw4r::math::VEC3Dot(&e4, &pTri->cross2);

            pTri++;
        }
    }

    // The eleven segment origins run down the lane from the pin deck
    for (int i = 0; i < 11; i++) {
        nw4r::math::VEC3 origin(0.0f,
                                (pLane->ppItems[0]->field_0x168 / 10.0f) * (f32)i -
                                    pLane->ppItems[0]->field_0x16C,
                                0.0f);
        pLane->field_0x2954[i] = origin;
    }
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Passes the global work block to the lane's shot model
 *
 * @param pLane Lane object
 */
extern "C" void fn_8033A558(Unk803CA770* pLane) {
    fn_803256C4(pLane, &lbl_804BCE80);
}
} // namespace Bowling
