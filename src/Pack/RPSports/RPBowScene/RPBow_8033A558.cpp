#include <cmath>
#include <Pack/RPAudio.h>
#include <Pack/RPSports/RPBowScene/RPBow_Entry.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <egg/gfxe/eggDrawGX.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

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
// TODO(fork): 96.82% registers: the instruction sequence now matches retail end to end
// (signed n, the work block accessed through one cached pointer plus direct field_14
// accesses, the pFloats locals declared then assigned in reverse, the triangle pointer
// walking per lane side); what is left is the register assignment and the low stack
// temp block (retail puts the segment-origin temps at 0x8-0x10 below the k-body VEC3
// temps at 0x14-0x34, this body lays them out the other way round).
extern "C" void fn_8033A564(Unk803CA770* pLane) {
    Unk804BCE80* g = (Unk804BCE80*)&lbl_804BCE80;
    int count = 0;

    int n = pLane->field_0x294C + 1;
    if (pLane->field_0x2088 >= 1) {
        n = pLane->field_0x2088;
    }

    f32 f = (f32)(n - 1);
    lbl_804BCE80.field_14 =
        (0.5f * (f * pLane->field_0x2080) + pLane->field_0x208C) * 2.0f;
    if (lbl_804BCE80.field_14 < pLane->field_0x2090) {
        lbl_804BCE80.field_14 = pLane->field_0x2090;
    }

    f32 q = (f32)(pLane->field_0x294C - 3) / 7.0f;
    if (q < 0.0f) {
        q = 0.0f;
    }
    if (q > 1.0f) {
        q = 1.0f;
    }
    g->field_0xA8 = 0.6f * q + 1.9f;

    for (int i = 0; i < n; i++) {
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
    f32 f10, f20, f24, f28, f2C, f34;
    f34 = g->field_0x34;
    f2C = g->field_0x2C;
    f28 = g->field_0x28;
    f24 = g->field_0x24;
    f20 = g->field_0x20;
    f10 = g->field_0x10;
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

    CollisionTriangleState* pBase = pLane->field_0x20F8;
    for (int m = 0; m < 2; m++) {
        Table12 table = *(const Table12*)lbl_80392D28;
        CollisionTriangleState* pTri = pBase;

        for (int k = 0; k < 12; k++) {
            f32 f7 = pLane->field_0x20A4;
            f32 f9 = pLane->field_0x20A0;
            f32 f8;
            if (m == 0) {
                f8 = -(0.5f * lbl_804BCE80.field_14 + f7);
            } else {
                f8 = 0.5f * lbl_804BCE80.field_14 + f7;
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
        pBase += 12;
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

// Declarations of functions defined in other units
extern "C" void fn_8032889C(void* pObj, f32* pVec);

/**
 * @brief Object operated on by fn_80338724
 */
struct Unk80338724 {
    // total size: 0x74
    u8 pad_00[0x70];  // offset 0x0, size 0x70
    f32 field_0x70;   // offset 0x70, size 0x4
};

// Extern Functions
extern "C" void fn_8033C3B0(void* p1, void* p2, void* p3, void* p4, void* p5,
                            void* p6, void* p7, f32 f);

// ---------------------------------------------------------------------------
// fn_803381DC
// ---------------------------------------------------------------------------

extern "C" void fn_80329350(void* pObj);

extern "C" void fn_80329658(Bowling::PinPhysicsBody* pPin, bool b0, bool b1,
                            bool b2);

extern "C" void fn_80323A60(void* pLane, void* pData);
extern "C" void fn_801C3ABC(f32 x, f32 y, f32 z);

/**
 * @brief Hands one vertex to the position writer
 *
 * fabricated: retail evaluates the position's three arguments last to first, which a
 * direct call here does not reproduce.
 */
static inline void Position3f(f32 x, f32 y, f32 z) {
    fn_801C3ABC(x, y, z);
}

extern "C" void fn_801C3AD0(u32 color, s32 num, s32 zMode);
extern "C" void fn_801C3AB8();

/**
 * @brief Global work block of the bowling physics, 0x2D0 bytes in .bss
 *
 * RPBow_8033A558.cpp initialises it and this unit reads three flags and two floats out
 * of it. Its owning unit declares it the same way; bowling.h holds the type.
 */
extern "C" Bowling::BowlingPhysicsData lbl_804BCE80;

namespace Bowling {
void fn_803345F0(LaneContext* pLane);
}

/**
 * @brief Lane object as fn_803381DC sees it
 *
 * The argument comes straight from fn_803345F0's signature, so the object is a
 * LaneContext; but the lane is declared twice in bowling.h and neither declaration
 * covers the shot-configuration half this unit reads (0x209C to 0x2938): Unk803CA770
 * has those floats, the dot and the triangles, and misses the pin manager at 0x4,
 * while LaneContext has the pin manager and reads 0x20C8 as the obstacle manager and
 * 0x20D1 onwards as hit flags. RPBow_80313028.cpp allocates one and stores it as the
 * other, so the two are one class and this view goes away once they are merged.
 *
 * TODO(fork): R4 kept at this declaration, the members above are the half of the
 * object no header class declares yet; the layout here is the disassembly's.
 */
struct Unk803381DC {
    u8 pad_00[0x4];                              // at 0x0
    Bowling::PinManager* pPinManager;            // at 0x4
    Bowling::LaneBvhData* pLaneBvhData;           // at 0x8
    u8 pad_0C[0x8];                              // at 0xC
    int pinCount;                                // at 0x14
    u8 pad_18[0x209C - 0x18];                     // at 0x18
    f32 field_0x209C;                            // at 0x209C
    u8 pad_20A0[0x8];                            // at 0x20A0
    u8 field_0x20A8;                             // at 0x20A8
    u8 pad_20A9[0x3];                            // at 0x20A9
    f32 field_0x20AC;                            // at 0x20AC
    f32 field_0x20B0;                            // at 0x20B0
    u8 pad_20B4[0x14];                           // at 0x20B4
    f32 field_0x20C8;                            // at 0x20C8
    u8 pad_20CC[0x18];                           // at 0x20CC
    f32 field_0x20E4;                            // at 0x20E4
    f32 field_0x20E8;                            // at 0x20E8
    f32 field_0x20EC;                            // at 0x20EC
    f32 field_0x20F0;                            // at 0x20F0
    u8 field_0x20F4;                             // at 0x20F4
    u8 field_0x20F5;                             // at 0x20F5
    u8 field_0x20F6;                             // at 0x20F6
    u8 field_0x20F7;                             // at 0x20F7
    Bowling::CollisionTriangleState field_0x20F8[2][12]; // at 0x20F8
};

// ---------------------------------------------------------------------------
// fn_80339E5C
// ---------------------------------------------------------------------------

extern "C" void fn_80328918(Bowling::PinPhysicsBody* pPin,
                            nw4r::math::VEC3* pVec);

extern "C" void fn_803281C4(Bowling::PinPhysicsBody* pPin,
                           const nw4r::math::VEC3& rPos,
                           const nw4r::math::VEC3& rImpulse, int arg, int arg2,
                           f32 f);

extern "C" void fn_80316070(void* pSnd, u8 arg, f32 f);
extern u8 lbl_804C62B8;
extern u8 lbl_804C62B9;
extern u8 lbl_804C62BA;

// ---------------------------------------------------------------------------
// fn_803395E4
// ---------------------------------------------------------------------------

extern "C" void fn_80329E04(Bowling::PinPhysicsBody* pPin);

extern "C" void fn_8031617C(TRPSndObject<RP_MAX_CONTROLLERS, RP_MAX_CONTROLLERS>* pSound,
                           int mode, f32 volume, f32 pitch);

extern "C" void fn_80315A88(void* pSound, u32 id, int mode, f32 value);
extern "C" void fn_80315998(void* pSound, u32 id, int count, f32 value);
extern "C" void fn_80315C58(void* pSound, u32 id, int variant, f32 value);

extern "C" void fn_80315F14(RPBowBallSndObject* pSound, int mode,
                           f32 volume);

extern "C" f32 lbl_804BF9C0;

// ---------------------------------------------------------------------------
// fn_80338760
// ---------------------------------------------------------------------------

/**
 * @brief Contact of the ball with one lane triangle
 */
struct Unk80338760Contact {
    nw4r::math::VEC3 point;   // offset 0x0
    nw4r::math::VEC3 normal;  // offset 0xC
    f32 depth;                // offset 0x18
};

extern "C" int fn_80329480(Bowling::LaneBvhData* pBvh,
                          Bowling::LaneContact* pOut, int count,
                          const nw4r::math::VEC3* pPos, f32 radius, f32 arg5);

extern "C" bool fn_803349E0(Unk80338760Contact* pOut,
                           const nw4r::math::VEC3* pPos, const void* pBox,
                           const nw4r::math::VEC3* pNormal,
                           const nw4r::math::VEC3* pEdge0,
                           const nw4r::math::VEC3* pEdge1,
                           const nw4r::math::VEC3* pEdge2, f32 radius, f32 d);

extern "C" void fn_80323D0C(void* pObj, Bowling::BowlingPhysicsData* pData,
                           f32* pOut0, f32* pOut1, f32 z);

extern "C" void fn_801C5240(Bowling::BallBody* pBall, s32 count,
                           UnkA20* pContacts, EGG::Vector3f* pOut,
                           void* pOutElems, s32 flag);

/**
 * @brief Lane fields past the ones LaneContext models yet
 */
struct Unk80338760Lane {
    u8 pad_00[0x20B4];                                     // at 0x0
    f32 field_0x20B4;                                      // at 0x20B4
    f32 field_0x20B8;                                      // at 0x20B8
    f32 field_0x20BC;                                      // at 0x20BC
    f32 field_0x20C0;                                      // at 0x20C0
    f32 field_0x20C4;                                      // at 0x20C4
    f32 field_0x20C8;                                      // at 0x20C8
    f32 field_0x20CC;                                      // at 0x20CC
    f32 field_0x20D0;                                      // at 0x20D0
    f32 field_0x20D4;                                      // at 0x20D4
    f32 field_0x20D8;                                      // at 0x20D8
    int field_0x20DC;                                      // at 0x20DC
    int field_0x20E0;                                      // at 0x20E0
    f32 field_0x20E4;                                      // at 0x20E4
    f32 field_0x20E8;                                      // at 0x20E8
    f32 field_0x20EC;                                      // at 0x20EC
    f32 field_0x20F0;                                      // at 0x20F0
    u8 field_0x20F4;                                       // at 0x20F4
    u8 field_0x20F5;                                       // at 0x20F5
    u8 field_0x20F6;                                       // at 0x20F6
    u8 field_0x20F7;                                       // at 0x20F7
    Bowling::CollisionTriangleState triangles[2][12];      // at 0x20F8
    u8 pad_2938[0x29DC - 0x2938];                          // at 0x2938
};

/**
 * @brief Resolves the pin slices against the lane and the ball
 *
 * Called with the lane, one pin body, the physics data and three transforms.
 */
// TODO(fork): 92.96% layout: the instruction sequence now matches retail end to end
// (VEC3 operators for the slice vectors, the diff slice copy, up constructed inside the
// loop, per-branch pos expressions); what is left is stack-slot packing — retail packs
// its low temps into 15 consecutive slots where this body leaves gaps, so every local
// below the arrays sits at another offset (frame 0x250 against retail's 0x240).
extern "C" void fn_80339E5C(Bowling::LaneContext* pLane,
                           Bowling::PinPhysicsBody* pPin,
                           Bowling::BowlingPhysicsData* pData, void* /* unused */,
                           nw4r::math::MTX34* pMtx, nw4r::math::MTX34* pPrevMtx,
                           nw4r::math::MTX34* pInvMtx) {
    EGG::Vector3f axes[3];
    axes[0].set(0.0f, 1.0f, 0.0f);
    axes[1].set(1.0f, 0.0f, 0.0f);
    axes[2].set(-1.0f, 0.0f, 0.0f);

    EGG::Vector3f offsets[3];
    offsets[0].set(0.0f, 0.0f, 0.0f);
    offsets[1].set(0.5f * -pData->field_14, 0.0f, 0.0f);
    offsets[2].set(0.5f * pData->field_14, 0.0f, 0.0f);

    f32 scales[3];
    scales[0] = pData->field_9C;
    scales[1] = pLane->field_0x2094;
    scales[2] = pLane->field_0x2094;

    u8 flags[3];
    flags[0] = lbl_804C62B8;
    flags[1] = lbl_804C62B9;
    flags[2] = lbl_804C62BA;

    if (pPin->position.x < (pData->field_8C - pData->field_90) +
                               0.5f * -pData->field_14) {
        flags[1] = 1;
    }
    if (pPin->position.x > 0.5f * pData->field_14 -
                               (pData->field_8C - pData->field_90)) {
        flags[2] = 1;
    }

    EGG::Vector3f vPin(pPin->position.x, pPin->position.y, pPin->position.z);
    nw4r::math::VEC3 diff = *pLane->pBall->GetPosition() - vPin;
    if (PSVECMag(diff) < 1.5f + (pData->field_110 + (pData->field_8C - pData->field_90))) {
        scales[1] = 1.0f;
        scales[2] = 1.0f;
    }

    for (int i = 0; i < 3; i++) {
        if (flags[i] == 0) {
            continue;
        }

        nw4r::math::VEC3 vAxis = axes[i];
        nw4r::math::VEC3 vOffset = offsets[i];

        nw4r::math::VEC3 vNormal;
        VEC3TransformNormal(&vNormal, pInvMtx, &vAxis);

        nw4r::math::VEC3 vSide;
        nw4r::math::VEC3 vCross;
        nw4r::math::VEC3 up(0.0f, 1.0f, 0.0f);

        if (nw4r::math::VEC3Dot(&up, &vNormal) >= 0.999999f) {
            vCross = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
        } else {
            PSVECCrossProduct(up, vNormal, vCross);
            PSVECNormalize(vCross, vCross);
        }

        PSVECCrossProduct(up, vCross, vSide);
        PSVECNormalize(vSide, vSide);

        for (int k = 0; k < 11; k += 2) {
            int count = (k == 0) ? 2 : 1;

            for (int j = 0; j < count; j++) {
                const nw4r::math::VEC3& rSeg = pLane->field_0x2954[k];

                nw4r::math::VEC3 pos;
                if (j != 0) {
                    pos = rSeg + -vSide * pPin->unkPtr_0x254[k];
                } else {
                    pos = rSeg + vSide * pPin->unkPtr_0x254[k];
                }

                EGG::Vector3f point;
                PSMTXMultVec(*pMtx, pos, point);

                EGG::Vector3f d;
                nw4r::math::VEC3Sub(&d, &point, &vOffset);
                f32 dist = -nw4r::math::VEC3Dot(&d, &vAxis);

                if (dist <= 0.0f) {
                    continue;
                }

                EGG::Vector3f point2;
                PSMTXMultVec(*pPrevMtx, pos, point2);

                EGG::Vector3f delta;
                nw4r::math::VEC3Sub(&delta, &point, &point2);

                EGG::Vector3f shift;
                nw4r::math::VEC3Scale(&shift, &vAxis, dist);

                EGG::Vector3f scaled;
                nw4r::math::VEC3Scale(&scaled, &shift, pData->field_154);
                fn_80328918(pPin, (nw4r::math::VEC3*)&scaled);

                f32 dist2 = -nw4r::math::VEC3Dot(&delta, &vAxis);
                if (dist2 < 0.0f) {
                    continue;
                }
                if (dist2 < dist) {
                    dist2 = dist;
                }

                EGG::Vector3f normal;
                nw4r::math::VEC3Scale(&normal, &vAxis,
                                      dist2 * scales[i] + pData->field_98);
                fn_803281C4(pPin, point, normal, 1, 1, pData->field_F8);

                if (pPin->flag_0x26A == 0 && pData->field_246 != 0 && k != 0) {
                    f32 ratio = (dist2 - pData->field_22C) /
                                (pData->field_230 - pData->field_22C);
                    if (ratio > 0.0f) {
                        if (ratio > 1.0f) {
                            ratio = 1.0f;
                        }
                        fn_80316070(pPin->unkPtr_0x298, pLane->flag_0x2078,
                                    ratio);
                        pPin->flag_0x26A = 1;
                    }
                }

                if (i == 0) {
                    EGG::Vector3f dir = delta;
                    dir.y = 0.0f;

                    if (dir.x * dir.x + dir.z * dir.z != 0.0f) {
                        EGG::Vector3f n(-dir.x, -dir.y, -dir.z);
                        PSVECNormalize(n, n);

                        f32 f = pData->field_A0 * dist2;
                        EGG::Vector3f push;
                        nw4r::math::VEC3Scale(&push, &n, f);

                        if (nw4r::math::VEC3Dot(&dir, &dir) <
                            nw4r::math::VEC3Dot(&push, &push)) {
                            EGG::Vector3f raw(-dir.x, -dir.y, -dir.z);
                            fn_803281C4(pPin, point, raw, 1, 1,
                                        pData->field_A4);
                        } else {
                            fn_803281C4(pPin, point, push, 1, 1,
                                        pData->field_A4);
                        }
                    }
                }
            }
        }
    }
}

/**
 * @brief Resolves the contacts between the slices of every pair of pins
 *
 * @param pLane Lane
 * @param pData Physics parameters
 * @param pThrow Throw state
 */
// TODO(fork): 94.45% registers: retail holds a*4, (a/30)*4 and both bits in callee-saved
// registers where this body spills them, and retail's temp area carries 0x20 more below the
// radius array, so every stack local sits at another offset and the paired-single blocks of
// the pair loop pick other scratch registers; the pA/pB locals were the earlier wall
// (repeating the member expression frees two registers, 87.21 -> 94.45).
extern "C" void fn_803395E4(Bowling::LaneContext* pLane,
                           Bowling::BowlingPhysicsData* pData,
                           Bowling::ThrowContext* pThrow) {
    if (pThrow->flag_0xFB || pThrow->flag_0x58) {
        for (int i = 0; i < pLane->pinCount; i++) {
            if (pLane->pinFlags.pinBits[i / 30] & (1 << (i % 30))) {
                fn_80329E04(pLane->pPinManager->pPinBodies[i]);
            }
        }
    }

    Bowling::PinPhysicsBody* pPin0 = pLane->pPinManager->pPinBodies[0];
    f32 sliceRadiusSq[8];
    for (int k = 0; k < 8; k++) {
        f32 radius = pPin0->pinVecs[k].field_0x18 + 2.4f;
        sliceRadiusSq[k] = radius * radius;
    }

    for (int a = 0; a < pLane->pinCount - 1; a++) {
        for (int b = a + 1; b < pLane->pinCount; b++) {
            f32 dx = pLane->pPinManager->pPinBodies[a]->position.x -
                     pLane->pPinManager->pPinBodies[b]->position.x;
            if (dx < -4.7f || dx > 4.7f) {
                continue;
            }
            f32 dz = pLane->pPinManager->pPinBodies[a]->position.z -
                     pLane->pPinManager->pPinBodies[b]->position.z;
            if (dz < -4.7f || dz > 4.7f) {
                continue;
            }
            if (dx * dx + dz * dz > 4.7f * 4.7f) {
                continue;
            }

            const Bowling::PinSubVecs* pVecsA =
                pLane->pPinManager->pPinBodies[a]->pinVecs;
            const Bowling::PinSubVecs* pVecsB =
                pLane->pPinManager->pPinBodies[b]->pinVecs;

            bool hitA[8];
            bool hitB[8];
            for (int k = 0; k < 8; k++) {
                nw4r::math::VEC3 fromB;
                fromB = pVecsA[k].vec1 -
                        pLane->pPinManager->pPinBodies[b]->position;
                if (nw4r::math::VEC3Dot(&fromB, &fromB) < sliceRadiusSq[k]) {
                    hitA[k] = true;
                } else {
                    hitA[k] = false;
                }
                nw4r::math::VEC3 fromA;
                fromA = pVecsB[k].vec1 -
                        pLane->pPinManager->pPinBodies[a]->position;
                if (nw4r::math::VEC3Dot(&fromA, &fromA) < sliceRadiusSq[k]) {
                    hitB[k] = true;
                } else {
                    hitB[k] = false;
                }
            }

            for (int m = 0; m < 8; m++) {
                if (!hitA[m]) {
                    continue;
                }

                const Bowling::PinSubVecs* pVecA = &pVecsA[m];

                for (int k = 0; k < 8; k++) {
                    if (!hitB[k]) {
                        continue;
                    }

                    const Bowling::PinSubVecs* pVecB = &pVecsB[k];
                    f32 reach = pVecA->field_0x18 + pVecB->field_0x18;

                    nw4r::math::VEC3 delta;
                    delta.x = pVecA->vec1.x - pVecB->vec1.x;
                    if (delta.x < -reach || delta.x > reach) {
                        continue;
                    }
                    delta.y = pVecA->vec1.y - pVecB->vec1.y;
                    if (delta.y < -reach || delta.y > reach) {
                        continue;
                    }
                    delta.z = pVecA->vec1.z - pVecB->vec1.z;
                    if (delta.z < -reach || delta.z > reach) {
                        continue;
                    }

                    f32 distSq = nw4r::math::VEC3Dot(&delta, &delta);
                    if (distSq >= reach * reach) {
                        continue;
                    }

                    f32 dist = sqrt(distSq);
                    nw4r::math::VEC3 normal = delta * (1.0f / dist);
                    f32 overlap = 0.5f * (reach - dist);

                    nw4r::math::VEC3 relative = pVecB->vec2 - pVecA->vec2;
                    f32 speedA =
                        std::fabs(nw4r::math::VEC3Dot(&pVecA->vec2, &normal));
                    f32 speedB =
                        std::fabs(nw4r::math::VEC3Dot(&pVecB->vec2, &normal));
                    f32 closing =
                        0.5f * nw4r::math::VEC3Dot(&relative, &normal);
                    if (speedA < lbl_804BF9C0) {
                        speedA = lbl_804BF9C0;
                    }
                    if (speedB < lbl_804BF9C0) {
                        speedB = lbl_804BF9C0;
                    }

                    f32 total = speedA + speedB;
                    f32 shareA = speedB / total;
                    f32 shareB = speedA / total;

                    f32 strength =
                        overlap * pData->field_68 + closing * pData->field_6C;
                    nw4r::math::VEC3 push = normal * strength;
                    nw4r::math::VEC3 pull = -normal * strength;
                    nw4r::math::VEC3 impulseA = push * shareA;
                    nw4r::math::VEC3 impulseB = pull * shareB;

                    if (closing > 0.0f) {
                        impulseA += normal * pData->field_C0 * closing;
                        impulseB += -normal * pData->field_C0 * closing;
                    }

                    fn_803281C4(pLane->pPinManager->pPinBodies[a],
                                pVecA->vec1 - normal * pVecA->field_0x18,
                                impulseA, 1, 1, pData->field_C4);
                    fn_803281C4(pLane->pPinManager->pPinBodies[b],
                                pVecB->vec1 + normal * pVecB->field_0x18,
                                impulseB, 1, 1, pData->field_C4);

                    if (!(pLane->pPinManager->pPinBodies[a]->hitPinBits[b / 30] & (1 << (b % 30))) &&
                        pData->field_245) {
                        f32 volume =
                            (closing - pData->field_224) /
                            (pData->field_228 - pData->field_224);
                        if (volume > 0.0f) {
                            if (volume > 1.0f) {
                                volume = 1.0f;
                            }
                            fn_8031617C(pLane->pPinManager->pPinBodies[a]->unkPtr_0x298,
                                        pLane->flag_0x2078, volume, volume);
                            pLane->pPinManager->pPinBodies[a]->hitPinBits[b / 30] |=
                            1 << (b % 30);
                            pLane->pPinManager->pPinBodies[b]->hitPinBits[a / 30] |=
                            1 << (a % 30);
                        }
                    }
                }
            }
        }
    }
}

/**
 * @brief Chooses the easing value by the ball's distance off the lane's centre
 *
 * @param pLane Lane object; the ball it holds at 0x18 carries the position tested
 * @param p2 Second argument
 * @param pData Physics parameters the lane's width comes from
 * @param p4 Fourth argument
 * @param p5 Fifth argument
 * @param p6 Sixth argument
 * @param p7 Seventh argument
 * @param f Easing value
 */
extern "C" void fn_803394C0(Bowling::LaneContext* pLane, void* p2,
                            Bowling::BowlingPhysicsData* pData, void* p4,
                            void* p5, void* p6, void* p7, f32 f) {
    f32 span = 0.5f * pData->field_14 -
               (pData->field_8C - pData->field_90) - 1.8f -
               pData->field_110;

    if (pLane->pBall->GetPosition()->x < -span ||
        pLane->pBall->GetPosition()->x > span) {
        fn_8033C3B0(pLane, p2, pData, p4, p5, p6, p7, 0.0f);
    } else {
        fn_8033C3B0(pLane, p2, pData, p4, p5, p6, p7, f);
    }
}

/**
 * @brief Empty constructor
 */
UnkA20::UnkA20() {}

/**
 * @brief Handles the ball's lane contacts and their sound and effect responses
 *
 * @param pLane Lane
 * @param pData Physics parameters
 * @param pThrow Throw state
 */
// TODO(fork): 98.70% layout: the instruction count (855) and the frame (0x1290) now match
// retail — the effect branch computes scale and pos before the RPSysEffect construction with
// the negated normal staged first, and the SetVelocity calls wrap their vector argument in
// EGG::Vector3f(...) as in fn_8033B88C; what is left is the stack-slot packing inside the
// frame (retail puts the contact struct at 0x13c and the effect at 0x160, this body packs
// them lower) and the float register assignment in the effect branch's paired-single block.
extern "C" void fn_80338760(Bowling::LaneContext* pLane,
                           Bowling::BowlingPhysicsData* pData,
                           Bowling::ThrowContext* pThrow, bool /* unused */) {
    Bowling::LaneContact records[0x40];
    int count =
        fn_80329480(pLane->pLaneBvhData, records, 0x40,
                    (const nw4r::math::VEC3*)pLane->pBall->GetPosition(),
                    pLane->pBall->motion.field_0x0C, pLane->field_0x209C);

    Unk80338760Lane* pView = (Unk80338760Lane*)pLane;

    bool topHit = false;
    for (int outer = 0; outer < 2; outer++) {
        for (int inner = 0; inner < 12; inner++) {
            Bowling::CollisionTriangleState* pTri =
                &pView->triangles[outer][inner];

            Unk80338760Contact contact;
            if (!fn_803349E0(&contact,
                             (const nw4r::math::VEC3*)pLane->pBall->GetPosition(),
                             pTri, &pTri->cross0, &pTri->cross1,
                             &pTri->cross2, &pTri->cross3,
                             pLane->pBall->motion.field_0x0C, pTri->edgeBias)) {
                continue;
            }

            if (count < 0x40) {
                records[count].normal = contact.normal;
                records[count].depth = contact.depth;
                records[count].point = contact.point;
                records[count].type = 2;
                if (contact.normal.y > 0.8f) {
                    topHit = true;
                }
                count++;
            }

            f32 negDot =
                -nw4r::math::VEC3Dot(&contact.normal, pLane->pBall->GetVelocity());
            bool sideOk = true;
            if (pLane->pBall->GetPosition()->x > 0.0f) {
                if (contact.normal.x > 0.5f) {
                    sideOk = false;
                }
            } else {
                if (contact.normal.x < -0.5f) {
                    sideOk = false;
                }
            }

            if (negDot > 0.0f && contact.normal.y < 0.5f &&
                pLane->pBall->GetPosition()->z > pView->field_0x20C8 && sideOk) {
                f32 ratio =
                    (negDot - pView->field_0x20B8) /
                    (pView->field_0x20C0 - pView->field_0x20B8);
                if (ratio > 0.0f) {
                    if (ratio > 1.0f) {
                        ratio = 1.0f;
                    }

                    f32 scale =
                        pView->field_0x20BC +
                        ratio * (pView->field_0x20C4 - pView->field_0x20BC);
                    nw4r::math::VEC3 pos =
                        nw4r::math::VEC3(
                            pLane->throwContext.ballMtx.m[0][3],
                            pLane->throwContext.ballMtx.m[1][3],
                            pLane->throwContext.ballMtx.m[2][3]) +
                        -contact.normal *
                            (Bowling::gBowlingPhysicsData.field_110 -
                             contact.depth);

                    RPSysEffect effect("Bow_wall_hit02", 0, 0);
                    effect.create();
                    effect.setPos(pos);
                    effect.setScale(nw4r::math::VEC3(scale, scale, scale));
                    effect.update();
                }
            }

            f32 soundRatio =
                (negDot - pView->field_0x20D4) /
                (pView->field_0x20D8 - pView->field_0x20D4);
            if (soundRatio > 0.0f) {
                if (soundRatio > 1.0f) {
                    soundRatio = 1.0f;
                }
                fn_80315A88(pLane->pBallSound, 0x2C, 0, soundRatio);
            }
        }
    }

    UnkA20 elems[0x40];

    f32 left;
    f32 right;
    if (pThrow->flag_0xB4) {
        fn_80323D0C(pLane, pData, &left, &right, -150.0f);
    } else {
        fn_80323D0C(pLane, pData, &left, &right,
                    pLane->pBall->GetPosition()->z);
    }

    for (int i = 0; i < count; i++) {
        UnkA20& rElem = elems[i];
        const Bowling::LaneContact& rContact = records[i];
        static_cast<Bowling::BallHook&>(rElem) = pThrow->hook;
        rElem.field_0x0C.x = rContact.normal.x;
        rElem.field_0x0C.y = rContact.normal.y;
        rElem.field_0x0C.z = rContact.normal.z;
        rElem.field_0x18 = rContact.depth;
        rElem.field_0x04 = left;
        rElem.field_0x08 = right;

        if (pLane->pBall->GetPosition()->z < pData->field_10) {
            rElem.field_0x04 = 0.05f;
            rElem.field_0x08 = 0.05f;
            rElem.asFloat_0x00 = pLane->field_0x2098;
            rElem.field_0x1C = 2.0f;
            pLane->field_0x2951 = 1;
        }

        if (!pThrow->flag_0xA9 && rContact.type == 3) {
            f32 volume =
                (-pLane->pBall->GetVelocity()->z - pData->field_234) /
                (pData->field_238 - pData->field_234);
            if (volume > 0.0f) {
                if (volume > 1.0f) {
                    volume = 1.0f;
                }
                fn_80315F14(pLane->pBallSound, pLane->flag_0x2078, volume);
                pThrow->flag_0xA9 = 1;
            }
        }
    }

    if (pThrow->flag_0xB4 || pThrow->flag_0xFB ||
        pLane->pBall->GetPosition()->z < pData->field_10) {
        nw4r::math::VEC3 vel = *pLane->pBall->GetVelocity();
        vel.x *= 0.98f;
        vel.z *= 0.98f;
        pLane->pBall->SetVelocity(EGG::Vector3f(vel));
    }

    if (count != 0) {
        if (pLane->pBall->GetPosition()->z < pData->field_10) {
            pLane->pBall->spin = pLane->pBall->spin * 0.95f;
        }

        EGG::Vector3f delta[3];
        fn_801C5240(pLane->pBall, count, elems, delta, NULL, 1);

        f32 velY = pLane->pBall->GetVelocity()->y;
        pLane->pBall->SetPosition(*pLane->pBall->GetPosition() + delta[0]);
        pLane->pBall->SetVelocity(*pLane->pBall->GetVelocity() + delta[1]);
        pLane->pBall->spin = pLane->pBall->spin + delta[2];

        if (pLane->pBall->GetPosition()->z > pData->field_10 &&
            !pThrow->flag_0xB4 && pLane->field_0x2951 == 0 &&
            !pThrow->flag_0xFB && pLane->pBall->GetVelocity()->z < 0.0f) {
            f32 speed = PSVECMag((const Vec*)pLane->pBall->GetVelocity());
            if (speed == 0.0f) {
                nw4r::math::VEC3 vel(0.0f, 0.0f, -pData->field_124);
                pLane->pBall->SetVelocity(EGG::Vector3f(vel));
            } else if (speed < pData->field_124) {
                nw4r::math::VEC3 dir;
                PSVECNormalize((const Vec*)pLane->pBall->GetVelocity(),
                               (Vec*)&dir);
                pLane->pBall->SetVelocity(EGG::Vector3f(dir * pData->field_124));
            }
        }

        if (pLane->pBall->GetPosition()->z > pData->field_10) {
            f32 volume = (-velY - pData->field_214) /
                         (pData->field_218 - pData->field_214);
            if (volume > 0.0f) {
                fn_80315998(pLane->pBallSound, 1,
                            pThrow->field_0xCC / 4, volume);
                fn_80315A88(pLane->pBallSound, 2, pLane->flag_0x2078,
                            volume);
            } else {
                volume =
                    PSVECMag((const Vec*)pLane->pBall->GetVelocity()) /
                    pData->field_23C;
                fn_80315C58(pLane->pBallSound, 0x11, pLane->flag_0x2078,
                            volume);
            }
        }
    }

    if (pThrow->throwState == 2) {
        f32 speed = PSVECMag((const Vec*)pLane->pBall->GetVelocity());
        f32 limit = PSVECMag((const Vec*)&pThrow->field_0x4C);
        if (speed > limit) {
            nw4r::math::VEC3 vel = *pLane->pBall->GetVelocity();
            PSVECNormalize((const Vec*)&vel, (Vec*)&vel);
            limit = PSVECMag((const Vec*)&pThrow->field_0x4C);
            pLane->pBall->SetVelocity(EGG::Vector3f(vel * limit));
        }
        pThrow->field_0x4C = *pLane->pBall->GetVelocity();
    }

    f32 xLimit = 0.5f * lbl_804BCE80.field_14 + 2.0f;
    if (pLane->pBall->GetPosition()->x < -xLimit ||
        pLane->pBall->GetPosition()->x > xLimit) {
        if (pThrow->field_0x104 == 0) {
            pThrow->flag_0x58 = 1;
            pLane->field_0x2950 = 1;
        }
    }

    if (topHit) {
        f32 x = pLane->pBall->GetPosition()->x;
        nw4r::math::VEC3 correction(0.0f, 0.0f, 0.0f);
        f32 half = 0.5f * pData->field_14;
        if (x > 0.0f) {
            if (x < half + pLane->field_0x20AC) {
                correction.x = -pView->field_0x20B4;
            }
            if (x > half + pLane->field_0x20B0) {
                correction.x = pView->field_0x20B4;
            }
        } else {
            if (x > -half - pLane->field_0x20AC) {
                correction.x = pView->field_0x20B4;
            }
            if (x < -half - pLane->field_0x20B0) {
                correction.x = -pView->field_0x20B4;
            }
        }
        pLane->pBall->SetVelocity(*pLane->pBall->GetVelocity() +
                                  EGG::Vector3f(correction));
    }

    if (pThrow->field_0x104 == 0) {
        if (pLane->pBall->GetPosition()->z < pView->field_0x20D0 &&
            pLane->pBall->GetPosition()->y > pView->field_0x20CC &&
            pLane->field_0x294C == 12) {
            pThrow->field_0x104 = 1;
            RPSndAudioMgr::instance()->startSystemSe(
                static_cast<unsigned int>(0x2d));
        }
    } else {
        pThrow->field_0x104 = pThrow->field_0x104 + 1;
        int limit = pLane->field_0x29D8 ? pView->field_0x20E0
                                        : pView->field_0x20DC;
        if (pThrow->field_0x104 == limit) {
            for (int i = 0; i < pLane->pinCount; i++) {
                pLane->pPinManager->pPinBodies[i]->field_0x2B0 = 0x28;
            }
        }
    }
}

/**
 * @brief Passes a vector built around one float of the object to another function
 *
 * @param pUnk Unknown, not read
 * @param pObj Object to pass on
 * @param pData Object the vector reads
 */
extern "C" void fn_80338724(void* /* unused */, void* pObj, Unk80338724* pData) {
    f32 vec[3];

    vec[1] = pData->field_0x70;
    vec[0] = 0.0f;
    vec[2] = 0.0f;
    fn_8032889C(pObj, vec);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80338720() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_8033871C() {}

/**
 * @brief Draws the lane markers and the pin spheres
 *
 * @param pLane Lane object
 */
extern "C" void fn_803381DC(Unk803381DC* pLane) {
    Bowling::BowlingPhysicsData* pData = &lbl_804BCE80;

    fn_80329350(pLane->pLaneBvhData);

    for (int i = 0; i < pLane->pinCount; i++) {
        Bowling::PinPhysicsBody* pPin = pLane->pPinManager->pPinBodies[i];
        if (pPin->isActive) {
            fn_80329658(pPin, pData->flag_00 != 0, pData->flag_01 != 0,
                        pData->flag_02 != 0);
        }
    }

    Bowling::fn_803345F0((Bowling::LaneContext*)pLane);
    fn_80323A60(pLane, pData);

    if (pLane->field_0x20A8) {
        f32 f28 = pLane->field_0x209C;

        fn_801C3AD0(0x8080FF80, 4, 1);
        fn_801C3ABC(-f28, 0.0f, 0.0f);
        fn_801C3ABC(-f28, 0.0f, -300.0f);
        fn_801C3ABC(-f28, 10.0f, 0.0f);
        fn_801C3ABC(-f28, 10.0f, -300.0f);
        fn_801C3AB8();

        fn_801C3AD0(0x8080FF80, 4, 1);
        fn_801C3ABC(f28, 0.0f, 0.0f);
        fn_801C3ABC(f28, 10.0f, 0.0f);
        fn_801C3ABC(f28, 0.0f, -300.0f);
        fn_801C3ABC(f28, 10.0f, -300.0f);
        fn_801C3AB8();

        f28 = 50.0f;

        fn_801C3AD0(0x8080FF80, 4, 1);
        Position3f(-f28, 0.0f, pData->field_40);
        Position3f(-f28, 5.0f, pData->field_40);
        Position3f(f28, 0.0f, pData->field_40);
        Position3f(f28, 5.0f, pData->field_40);
        fn_801C3AB8();

        fn_801C3AD0(0x80FF8080, 4, 1);
        Position3f(-f28, 0.0f, pData->field_10);
        Position3f(-f28, 5.0f, pData->field_10);
        Position3f(f28, 0.0f, pData->field_10);
        Position3f(f28, 5.0f, pData->field_10);
        fn_801C3AB8();

        fn_801C3AD0(0x80FFFF80, 4, 1);
        Position3f(-f28, 0.0f, pLane->field_0x20C8);
        Position3f(-f28, 5.0f, pLane->field_0x20C8);
        Position3f(f28, 0.0f, pLane->field_0x20C8);
        Position3f(f28, 5.0f, pLane->field_0x20C8);
        fn_801C3AB8();

    nw4r::math::VEC3 vec(-1.0f, 1.0f, -1.0f);
    nw4r::math::VEC3Normalize(&vec, &vec);

    for (int outer = 0; outer < 2; outer++) {
        for (int inner = 0; inner < 12; inner++) {
            Bowling::CollisionTriangleState* pTri =
                &pLane->field_0x20F8[outer][inner];
            f32 dot = nw4r::math::VEC3Dot(&pTri->cross0, &vec);
            if (dot < 0.0f) {
                dot = 0.0f;
            }
            int c = (int)(255.0f * (0.7f * dot + 0.3f));
            fn_801C3AD0(0x80000000 | c | (c << 8) | (c << 16), 3, 1);
            Position3f(pTri->vec0.x, pTri->vec0.y, pTri->vec0.z);
            Position3f(pTri->vec1.x, pTri->vec1.y, pTri->vec1.z);
            Position3f(pTri->vec2.x, pTri->vec2.y, pTri->vec2.z);
            fn_801C3AB8();
        }
    }

    f32 f = 0.5f * pData->field_14 + pLane->field_0x20AC;
    fn_801C3AD0(0x80FFFF80, 4, 1);
    fn_801C3ABC(f, 0.0f, 0.0f);
    fn_801C3ABC(f, 0.0f, -300.0f);
    fn_801C3ABC(f, 10.0f, 0.0f);
    fn_801C3ABC(f, 10.0f, -300.0f);
    fn_801C3AB8();

    f = 0.5f * pData->field_14 + pLane->field_0x20B0;
    fn_801C3AD0(0x80FFFF80, 4, 1);
    fn_801C3ABC(f, 0.0f, 0.0f);
    fn_801C3ABC(f, 0.0f, -300.0f);
    fn_801C3ABC(f, 10.0f, 0.0f);
    fn_801C3ABC(f, 10.0f, -300.0f);
    fn_801C3AB8();
    }

    EGG::DrawGX::BeginDrawSphere();

    for (int i = 0; i < 2; i++) {
        nw4r::math::MTX34 mtx;
        PSMTXIdentity(mtx);

        f32 s = pLane->field_0x20F0;
        nw4r::math::VEC3 scale(s, s, s);
        nw4r::math::MTX34Scale(&mtx, &scale, &mtx);

        nw4r::math::VEC3 trans(
            i == 0 ? pLane->field_0x20E4 : -pLane->field_0x20E4,
            pLane->field_0x20E8, pLane->field_0x20EC);
        nw4r::math::MTX34Trans(&mtx, &trans, &mtx);

        GXColor color;
        color.r = pLane->field_0x20F4;
        color.g = pLane->field_0x20F5;
        color.b = pLane->field_0x20F6;
        color.a = pLane->field_0x20F7;

        EGG::DrawGX::DrawDLWorld(EGG::DrawGX::DL_SPHERE_8X16, mtx, color);
    }
}
