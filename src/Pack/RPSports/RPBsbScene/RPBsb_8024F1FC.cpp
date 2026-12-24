#include <Pack/types_pack.h>
#include <Pack/RPKernel/RPSysAvatar.h>
#include <Pack/RPSports/RPBsbScene/RPBsbEnvironment.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8024F1FC.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>

#include <nw4r/math.h>

// Forward declarations
struct UnkScene;

// Extern Functions
extern "C" void fn_802651C4(u32 arg);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_80267584(u32 arg);
extern "C" void fn_801C4914(u32 arg);
extern "C" u32 fn_802656A4(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_8025762C(u32 arg0, int arg1, u32 arg2, u32 arg3, u32 arg4);
extern "C" void fn_8027162C(void* pObj);
extern "C" void fn_802718C8(void* pObj, f32 arg);
extern "C" void fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_8024F204(Unk8024F1FCGame* pObj, s32 arg);
extern "C" u32 fn_80271EE8(void* pObj);
extern "C" void fn_80278AF4(void* pObj, int arg);
extern "C" void fn_80271ADC(void* pObj);
extern "C" void fn_801BFD48(void* pObj, int arg1, int arg2);
extern "C" void fn_80271228(void* pObj, void* pArg, f32 f);
extern "C" void fn_80256B10(void* pObj, void* pArg);
extern "C" void fn_80268754(void* pObj);
extern "C" s32 fn_8027F8F0(void* pObj);
extern "C" void fn_80271564(void* pObj, f32 value);
extern "C" void fn_80271170(void* pObj, s32 arg);
extern "C" void fn_80270EBC(void* pObj);
extern "C" void fn_80274E98(void* pObj);
extern "C" void fn_8027169C(void* pObj, void* pArg);
extern "C" void fn_80278C80(void* pObj, s32 arg0, s32 arg1);
extern "C" void fn_80278C6C(void* pObj, s32 arg0, s32 arg1);
extern "C" Unk8024F1FCSeq* fn_802640B0(void* pObj, s32 arg);
extern "C" void fn_80257610(void* pArg, s32 arg);
extern "C" void fn_80275A44(void* pObj, s32 arg);
extern "C" void fn_80257738(void* pObj, s32 arg);
f32 lbl_804BDE18 = 20.0f;
f32 lbl_804BDE1C = 20.0f;
f32 lbl_804BDE20 = 60.0f;
f32 lbl_804BDE24 = 120.0f;
f32 lbl_804BDE28 = 180.0f;
f32 lbl_804BDE2C = 60.0f;
f32 lbl_804BDE30 = 20.0f;
f32 lbl_804BDE34 = 30.0f;
f32 lbl_804BDE38 = 120.0f;
f32 lbl_804BDE3C = 120.0f;
f32 lbl_804BDE40 = 200.0f;
f32 lbl_804BDE58 = 5.0f;
f32 lbl_804BDE5C = 320.0f;
extern "C" void fn_801F5634(void* pObj, s32 arg1, s32 arg2, void* pArg);
extern "C" void fn_8026DFA0(u32 arg0, s32 arg1);
extern "C" void fn_8025E290(void* pObj);
extern "C" void fn_80270F58(void* pObj, s32 arg);
extern "C" void fn_80271008(void* pObj, s32 arg);
extern "C" const u8 lbl_804C3304;
extern "C" const u8 lbl_804C3305;
extern "C" const u8 lbl_804C3306;
extern "C" const u8 lbl_804C3307;

/**
 * @brief Object with a table of virtual functions
 */
class UnkVirtual {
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
};

/**
 * @brief Polymorphic object whose vtable pointer sits at 0x28
 */
struct UnkBase28 {
    u8 pad[0x28]; // at 0x0
};

class UnkVirtual28 : public UnkBase28 {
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
    virtual void v10(f32 f);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34(void* pArg);
    virtual void v35();
};

/**
 * @brief Polymorphic object with one float parameter
 */
class UnkVirtualF {
public:
    virtual void v0();
    virtual void v1(f32 f);
};

/**
 * @brief Object with a pointer at 0x2B0
 */
struct Unk8024F1FC {
    u8 unk0[0x2B0]; // at 0x0
    u32 unk2B0;     // at 0x2B0
};

/**
 * @brief Object with fields at 0xF8/0xFC and a pointer at 0x118
 */
struct Unk8024FE48 {
    u8 unk0[0xF8];   // at 0x0
    f32 unkF8;       // at 0xF8
    u32 unkFC;       // at 0xFC
    u8 unk100[0x18]; // at 0x100
    u32 unk118;      // at 0x118
};

/**
 * @brief Object with a field at 0xF8 and a pointer at 0x278
 */
struct Unk8024FF90 {
    u8 unk0[0xF8];         // at 0x0
    f32 unkF8;             // at 0xF8
    u8 unkFC[0x278 - 0xFC]; // at 0xFC
    u32 unk278;            // at 0x278
};

/**
 * @brief Object with fields at 0xF8/0xFC
 */
struct Unk802507B8 {
    u8 unk0[0xF8]; // at 0x0
    f32 unkF8;     // at 0xF8
    u32 unkFC;     // at 0xFC
};

/**
 * @brief Non-polymorphic base holding 0x28 bytes
 */
struct UnkBase0x28 {
    u8 unk0[0x28]; // at 0x0
};

/**
 * @brief Object whose vtable pointer sits at 0x28
 */
struct Unk8025198C : public UnkBase0x28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    u8 unk2C[0xF0 - 0x2C]; // at 0x2C
    f32 unkF0;            // at 0xF0
};

/**
 * @brief Baseball scene with a large set of sub-objects
 */
struct UnkScene {
    u8 unk0[0x28];   // at 0x0
    UnkVirtual* unk28; // at 0x28
    u8 unk2C[0xC4];  // at 0x2C
    f32 unkF0;       // at 0xF0
    f32 unkF4;       // at 0xF4
    f32 unkF8;       // at 0xF8
    u32 unkFC;       // at 0xFC
    u32 unk100;      // at 0x100
    u8 unk104[0x4];  // at 0x104
    u32 unk108;      // at 0x108
    u32 unk10C;      // at 0x10C
    u8 unk110[0x8];  // at 0x110
    u32 unk118;      // at 0x118
    u32 unk11C;      // at 0x11C
    u32 unk120;      // at 0x120
    u8 unk124[0x4];  // at 0x124
    u32 unk128;      // at 0x128
    u8 unk12C[0x18]; // at 0x12C
    u8 unk144[0xE0]; // at 0x144
    u32 unk224;      // at 0x224
    u32 unk228;      // at 0x228
    u8 unk22C[0x4C]; // at 0x22C
    u32 unk278;      // at 0x278
    u32 unk27C;      // at 0x27C
    u32 unk280;      // at 0x280
    u32 unk284;      // at 0x284
    u32 unk288;      // at 0x288
    u32 unk28C;      // at 0x28C
    u32 unk290;      // at 0x290
    u32 unk294;      // at 0x294
    u8 unk298[0x18]; // at 0x298
    u32 unk2B0;      // at 0x2B0
    u32 unk2B4;      // at 0x2B4
    u32 unk2B8;      // at 0x2B8
    u32 unk2BC;      // at 0x2BC
};

/**
 * @brief Object with a pointer at 0x180
 */
struct Unk8024F460_2 {
    u8 unk0[0x180];  // at 0x0
    u32 unk180;      // at 0x180
};

/**
 * @brief Object with a field at 0x60
 */
struct Unk8024F460_1 {
    u8 unk0[0x60]; // at 0x0
    u32 unk60;     // at 0x60
};

/**
 * @brief Object with state fields at 0x20F/0x274/0x27C/0x280
 */
struct Unk80250AD0Obj {
    u8 unk0[0x20F];       // at 0x0
    u8 unk20F;           // at 0x20F
    u8 unk210[0x64];     // at 0x210
    u32 unk274;          // at 0x274
    u8 unk278[0x4];      // at 0x278
    u32 unk27C;          // at 0x27C
    u32 unk280;          // at 0x280
};

extern "C" void fn_801BEB18(f32* pMtx);
extern "C" void fn_801BEB00(f32* pMtx, f32 rx, f32 ry, f32 rz);
extern "C" void fn_8025E4CC(void* pObj, int arg1, f32 f1, f32 f2);
extern "C" const u8 lbl_804C32F8;
extern "C" const u8 lbl_804C32F9;
extern "C" const u8 lbl_804C32FA;
extern "C" const u8 lbl_804C32FB;
extern "C" f32 lbl_804A6454[3];
extern "C" f32 lbl_804BDE60;
extern "C" u8 lbl_804BF77C;
extern "C" const u8 lbl_804C32FC;
extern "C" const u8 lbl_804C32FD;
extern "C" const u8 lbl_804C32FE;
extern "C" const u8 lbl_804C32FF;

extern "C" s32 lbl_804BF740;
extern "C" void fn_80270E90(void* pObj);
extern "C" void fn_8024F4C4(Unk8024F1FCGame* pObj, s32 arg1, s32 arg2);
extern "C" void fn_80269AA0(void* pObj);
extern "C" void fn_80269AFC(void* pObj);
extern "C" void fn_802687FC(void* pObj);
extern "C" void fn_802717CC(void* pObj, void* pArg);
extern "C" void fn_802574C0(void* pObj, void* pArg);
extern "C" void fn_8027C98C(void* pObj, s32 arg);
extern "C" void fn_80253BB4(void* pObj, s32 arg);
extern "C" void fn_80264B18(void* pObj, s32 arg);
extern "C" void fn_8028A088(void* pObj, s32 arg);
extern "C" void fn_8028A0E4(void* pObj);
extern "C" void fn_80289F24(void* pObj);
extern "C" void fn_80289CC0(void* pObj);
extern "C" void fn_80289FD8(void* pObj, s32 arg1, s32 arg2, void* pArg);
extern "C" void fn_8028A234(void* pObj, s32 arg1, s32 arg2, void* pArg);
extern "C" void fn_80265590(void* pObj, s32 arg1, s32 arg2, void* pArg);
extern "C" void fn_8026542C(void* pObj);
extern "C" void fn_80265350(void* pObj);
extern "C" void fn_802652CC(void* pObj);
extern "C" s32 fn_801F9390(s32, s32);
extern "C" s32 fn_801F8E04(void* pMgr);
extern "C" s32 fn_801BEBC0(s32 max);
extern "C" f32 fn_801F8360(s32 pPlayer, s32 level);
extern "C" f32 fn_801BEB1C(f32 max);
extern "C" void fn_8025F390(void* pObj, s32 arg);
extern "C" void fn_801F813C(void* pObj, s32 arg);
extern "C" s32 fn_802656BC(void* pObj, s32 arg);
extern "C" s32 fn_8026755C(void* pObj, s32 arg);
extern "C" f32 fn_801EFA00(void* pObj, s32 arg);
extern "C" void fn_801EF944(void* pObj, s32 arg, f32 f);
extern "C" void fn_801EE840(void* pObj);
extern "C" void fn_8028A1D8(void* pObj);
extern "C" void* fn_8028A1B0(void* pObj);
extern "C" void* fn_8028A1B8(void* pObj);
extern "C" void fn_80257568(void* pObj, void* pArg);
extern "C" const f32 lbl_804C32C4;
extern "C" const f32 lbl_804C32B8;
extern "C" void fn_801EE518(void*, s32);
extern "C" void fn_801F7F34(s32);
extern "C" void fn_80270E1C(void*, s32, s32, s32);
extern "C" void fn_80271010(void*, s32);
extern "C" void fn_80273F24(void*, s32, s32);
extern "C" s32 fn_8028B4F8(void*);
extern "C" void fn_8028B50C(void*, void*);

extern "C" void fn_801F5298(void* pObj, s32 arg1, s32 arg2, s32 arg3);
extern "C" void fn_801F5014(void* pObj, s32 arg1, s32 arg2, s32 arg3, f32 f1, f32 f2);
extern "C" void fn_801FCD88(u32 pObj, u32 arg);
extern "C" void fn_801FCDA4(u32 pObj);
extern "C" s32 fn_801FCD90(u32 pObj);
extern "C" void fn_801F5248(void* pObj);
extern "C" void fn_801F4FDC(void* pObj, s32 arg);
extern "C" s32 fn_80271D74(void* pObj);
extern "C" void setSceneFadeColor__10RPSysSceneFQ34nw4r2ut5Color(void* pObj, void* pColor);
extern "C" void startFadeOut__10RPSysSceneFv(void* pObj);
extern "C" void startFadeIn__10RPSysSceneFv(void* pObj);
extern "C" u32 isSceneBlank__10RPSysSceneCFv(void* pObj);
extern "C" f32 lbl_804BF778;

extern "C" const f32 lbl_804C32C4;
extern "C" const f32 lbl_804C32B8;

extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" void fn_802638D0();
extern "C" void fn_80263878();
extern "C" void fn_80263680(u8* pObj, u8* pArg);
extern "C" void fn_8025749C(void* pOut, void* pIn);
extern "C" void fn_802591CC(u8* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802589B8(u8* pObj, void* pArg);
extern "C" s32 fn_801F93C4(s32 arg0, s32 arg1);
extern "C" s32 fn_80259538(u32 pObj);

extern "C" void* fn_80269DF4(u8* pObj);
extern "C" s32 fn_801F93C4(s32 arg0, s32 arg1);
extern "C" void fn_8025749C(void* pOut, void* pIn);
extern "C" void fn_802591CC(u8* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802591F4(u8* pObj);
extern "C" void fn_802589B8(u8* pObj, void* pArg);

extern "C" void fn_8025EB90();
extern "C" void fn_8025EBE8();
extern "C" void fn_8025924C(u8* pObj);

struct Vec3f {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

extern "C" void fn_80268750(void* pObj);

extern "C" void fn_8025198C(Unk8025198C* pObj, f32 arg) {
    pObj->unkF0 = arg;
    fn_8027162C(pObj);
    pObj->v1();
    fn_802718C8(pObj, arg);
    fn_801C4900(pObj, (u8*)pObj + 0x204);
}

extern "C" void fn_802518A0(Unk8024F1FCGame* pObj) {
    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x28();

    if (pObj->mpUnk120 != NULL) {
        pObj->mpUnk120->unk34();
    }

    fn_80268750(pObj->mpScore);
    pObj->mpUnk128->unk1C();

    if (pObj->mpUnk11C != NULL) {
        pObj->mpUnk11C->unk34();
    }

    f32* pDst = pObj->mpUnk2B0->mUnkD0;
    f32* pSrc = &pObj->mpData->mpUnk008->mUnk08;
    nw4r::math::VEC3 v;
    v.x = pSrc[0];
    v.y = pSrc[1];
    v.z = pSrc[2];
    pDst[0] = v.x;
    pDst[1] = v.y;
    pDst[2] = v.z;

    pObj->mpUnk2B0->unk10();
    pObj->mpUnk2B4->unk10();
    pObj->mpUnk2B8->unk10();
}

extern "C" void fn_802517D4(Unk8024F1FCGame* pObj) {
    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x48();
    pObj->mpUnk280->unk24();
    pObj->mpUnk284->unk24();
    pObj->mpUnk27C->unk24();
    pObj->mpUnk290->unk24();
    pObj->mpUnk288->unk24();
    pObj->mpUnk28C->unk24();
    pObj->mpUnk294->unk24();
    pObj->mpUnk2BC->unk24();
}

//! @brief Number of entries in the player database, which is the players in the match
//!
//! fabricated: nothing names this accessor and every other unit calls fn_801F8E04
//! directly, so the name is a guess. The inline frame is not: this function has to
//! read the count through one, because written out here the call gives the count
//! r30 and the walking index r31 instead of retail's r31 and r30, and the whole
//! tail follows that pair.
static inline s32 GetPlayerCount() {
    return fn_801F8E04((void*)lbl_804BF730->mpUnk90);
}

extern "C" void fn_802512FC(Unk8024F1FCGame* pObj, Unk8024F1FCArg* pArg) {
    s32 used[100];
    s32 index;
    s32 count = GetPlayerCount();
    s32 i;
    s32 j;

    index = fn_801BEBC0(count);

    for (i = 0; i < count; i++) {
        used[i] = 0;
    }

    pObj->mUnk274 = 0;

    f32 value = pArg->mUnk18;
    if (fn_801F8360(fn_801F9390(lbl_804BF740, -1), 0) >= 1300.0f) {
        value = fn_801BEB1C(1.1f);
        if (value > 1.0f) {
            value = 1.0f;
        } else if (value < 0.0f) {
            value = 0.0f;
        }
    }

    if (pArg->mUnk2A != 0) {
        s32 target = (s32)((1.0f - value) * (f32)(count - 1));
        s32 pos = target;
        if (target == 0) {
            pObj->mUnk274 = 1;
        }
        for (s32 k = 0; k < 9; k++) {
            pObj->mUnk250[k] = pos;
            used[pos] = 1;
            if (pos >= target) {
                pos++;
            } else {
                pos--;
            }
            if (pos >= count) {
                pos = target - 1;
            }
        }
        for (i = 0; i < 9; i++) {
            for (j = 0; j < count; j++) {
                if (used[index] == 0) {
                    break;
                }
                index += 1;
                index %= count;
            }
            pObj->mUnk22C[i] = index;
            used[index] = 1;
            index += 1;
            index %= count;
        }
    } else {
        for (i = 0; i < 9; i++) {
            pObj->mUnk22C[i] = index;
            used[index] = 1;
            index += 1;
            index %= count;
        }
        for (i = 0; i < 9; i++) {
            pObj->mUnk250[i] = index;
            used[index] = 1;
            index += 1;
            index %= count;
        }
    }
}

// TODO(fork): 95.96% registers: the callee-saved map is rotated (retail keeps
// pArg in r19, pGame in r18, next in r17, pArr in r16; ours the reverse), and
// our compiler hoists the per-outer walker inits (pArg+0x1C, pGame) out of the
// outer loop into persistent walkers with per-outer copies; retail recomputes
// them per outer iteration. The 0x22C read as one index expression (no pObj24
// walker) is what lifted 95.86 -> 95.96.
extern "C" void fn_80251104(Unk8024F1FCGame* pGame, void* pArg) {
    struct Vec {
        f32 x, y, z;
    } v;
    u8* pBase;
    u8* pEntry;
    u8* pElem;
    u8* pArr;
    s32 layout;
    s32 count;
    s32 outer;
    s32 inner;
    s32 off4F0;

    fn_8025749C(&v, *(void**)pArg);

    pGame->mpUnk2A0 = __construct_new_array(::operator new[](0x2C80),
                                           (void*)fn_8025EBE8, (void*)fn_8025EB90,
                                           0x4F0, 9);
    pGame->mpUnk2A4 = __construct_new_array(::operator new[](0x2C80),
                                           (void*)fn_8025EBE8, (void*)fn_8025EB90,
                                           0x4F0, 9);

    count = 0;
    outer = 0;
    off4F0 = 0;
    do {
        pBase = (u8*)pGame;
        pEntry = (u8*)pArg + 0x1C;
        inner = 0;
        do {
            if (*(u8*)(pEntry + 6) != 0) {
                layout = -1;
            } else {
                layout = fn_801F93C4(lbl_804BF740, inner);
            }

            if (inner == 0) {
                pElem = (u8*)((u32)pGame->mpUnk2A0 + off4F0);
            } else {
                pElem = (u8*)((u32)pGame->mpUnk2A4 + off4F0);
            }

            if (*(u8*)(pEntry + 6) != 0) {
                *(u32*)(pElem + 0x34) = 1;
                *(u8*)(pElem + 0xF6) = 1;
            } else {
                *(u32*)(pElem + 0x34) = (outer != 0);
                *(u8*)(pElem + 0xF6) = 0;
            }

            if (inner == 0) {
                pArr = (u8*)pGame->mpUnk2A0;
            } else {
                pArr = (u8*)pGame->mpUnk2A4;
            }

            if (outer > 0) {
                *(u32*)(pElem + 0x30) = fn_80259538((u32)pArr);
            }

            *(u32*)(pElem + 0x38) =
                *(u32*)((u8*)pGame + outer * 4 + inner * 0x24 + 0x22C);
            fn_802591CC(pElem, inner, layout);
            *(u32*)(pElem + 0x10C) = count;
            count++;
            *(u32*)(pElem + 0x114) = 0;
            *(u32*)(pElem + 0x4DC) = outer + 1;
            ((UnkVirtual28*)pElem)->v7();

            *(f32*)(pElem + 0xDC) = v.x;
            *(f32*)(pElem + 0xE0) = v.y;
            *(f32*)(pElem + 0xE4) = v.z;

            if (*(u32*)(pArr + 0x34) == 0) {
                *(u8*)(pElem + 0xF5) = *(u8*)(pEntry + 4);
            } else {
                fn_8025924C(pElem);
            }

            fn_802589B8(pElem, *(void**)(pBase + 0x12C));
            inner++;
            pEntry += 8;
            *(u8*)(pElem + 0x284) = 0;
            pBase += 4;
        } while (inner < 2);
        outer++;
        off4F0 += 0x4F0;
    } while (outer < 9);
}

// TODO(fork): matched at 100%, but the pObj member reads above still use raw-offset
// placeholders (MATCH-PENDING for a cleanup ticket). The pArg entries go through
// RPBsbTimer::mEntries now, which is what fixed the entry walker's colouring.
extern "C" void fn_80250F60(void* pObj, RPBsbTimer* pArg) {
    struct Vec {
        f32 x, y, z;
    } v;
    s32 states[2];
    RPBsbTimerEntry* pEntry;
    u8* p;
    s32 i;

    fn_8025749C(&v, pArg->mpUnk00);

    states[0] = 0x12;
    states[1] = 0x13;

    f32 f31v = 30.0f;
    pEntry = pArg->mEntries;
    i = 0;
    do {
        p = (u8*)::operator new(0x498);
        if (p != NULL) {
            p = (u8*)fn_80269DF4(p);
        }
        *(u8**)((u8*)pObj + i * 4 + 0x298) = p;

        s32 layout;
        if (pEntry[i].mUnk06 != 0) {
            layout = -1;
        } else {
            layout = fn_801F93C4(lbl_804BF740, i);
        }

        if (pEntry[i].mUnk06 != 0) {
            *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x34) = 1;
            *(u8*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0xF6) = 1;
        } else {
            *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x34) = 0;
            *(u8*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0xF6) = 0;
        }

        *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x38) =
            *(s32*)((u8*)pObj + i * 0x24 + 0x22C);
        fn_802591CC(*(u8**)((u8*)pObj + i * 4 + 0x298), i, layout);

        *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x10C) = states[i];
        *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x114) = 1;

        p = *(u8**)((u8*)pObj + i * 4 + 0x298);
        if (*(s32*)(p + 0x34) == 0) {
            p[0xF5] = pEntry[i].mUnk05;
        } else {
            fn_802591F4(p);
        }

        p = *(u8**)((u8*)pObj + i * 4 + 0x298);
        ((UnkVirtual28*)p)->v7();

        *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x234) = *(s32*)((u8*)pObj + 0x2B0);

        p = *(u8**)((u8*)pObj + i * 4 + 0x298);
        *(f32*)(p + 0xDC) = v.x;
        *(f32*)(p + 0xE0) = v.y;
        *(f32*)(p + 0xE4) = v.z;
        *(f32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x488) = f31v;

        fn_802589B8(*(u8**)((u8*)pObj + i * 4 + 0x298),
                    *(void**)((u8*)pObj + i * 4 + 0x12C));

        i++;
    } while (i < 2);
}

// TODO(fork): 96.61% registers: the body pairs instruction for instruction
// but the whole saved-register map is rotated from retail's.
extern "C" void fn_80250C64(void* pObj, void* pArg) {
    struct Vec {
        f32 x, y, z;
    } v;
    s32 a = *(s32*)pArg;

    fn_8025749C(&v, (void*)a);

    *(u32*)((u8*)pObj + 0x2A8) = (u32)__construct_new_array(
        ::operator new[](0x24C4), (void*)fn_802638D0, (void*)fn_80263878, 0x414, 9);
    *(u32*)((u8*)pObj + 0x2AC) = (u32)__construct_new_array(
        ::operator new[](0x24C4), (void*)fn_802638D0, (void*)fn_80263878, 0x414, 9);

    RPSysKokeshiGenInfo genInfo;
    s32 count = 0;
    s32 outer = 0;
    s32 off414 = 0;
    s32 off4F0 = 0;
    s32 off4 = 0;
    do {
        u8* pObj24 = (u8*)pObj + off4;
        u8* pEntry = (u8*)pArg + 0x1C;
        u8* pBase = (u8*)pObj;
        s32 inner = 0;
        do {
            s32 layout;
            if (*(u8*)(pEntry + 6) != 0) {
                layout = -1;
            } else {
                layout = fn_801F93C4(lbl_804BF740, inner);
            }

            u8* pElem;
            if (inner == 0) {
                pElem = (u8*)(*(u32*)((u8*)pObj + 0x2A8) + off414);
            } else {
                pElem = (u8*)(*(u32*)((u8*)pObj + 0x2AC) + off414);
            }

            u8* pSrc;
            if (inner == 0) {
                pSrc = (u8*)(*(u32*)((u8*)pObj + 0x2A0) + off4F0);
            } else {
                pSrc = (u8*)(*(u32*)((u8*)pObj + 0x2A4) + off4F0);
            }
            RPSysAvatar* pAvatar = *(RPSysAvatar**)(pSrc + 0x40);
            genInfo = pAvatar->GetGenInfo();

            if (*(u8*)(pEntry + 6) != 0) {
                *(u32*)(pElem + 0x34) = 1;
                *(u8*)(pElem + 0xF6) = 1;
            } else {
                *(u32*)(pElem + 0x34) = (outer != 0);
                *(u8*)(pElem + 0xF6) = 0;
            }

            if (outer > 0) {
                *(u32*)(pElem + 0x30) = fn_80259538(*(u32*)((u8*)pObj + 0x2A8));
            } else {
                *(u8*)(pElem + 0xF5) = *(u8*)(*(u32*)(pBase + 0x298) + 0xF5);
            }

            *(u32*)(pElem + 0x38) = *(u32*)(pObj24 + 0x22C);
            fn_802591CC(pElem, inner, layout);

            s32 next = outer + 1;
            if (next > 9) {
                next = 0xA;
            }
            *(u32*)(pElem + 0x10C) = count;
            count++;
            *(u32*)(pElem + 0x114) = next;
            *(u32*)(pElem + 0x234) = *(u32*)((u8*)pObj + 0x2B0);
            fn_802589B8(pElem, *(void**)(pBase + 0x12C));
            *(u32*)(pElem + 0x58) = a;
            fn_80263680(pElem, (u8*)&genInfo);

            inner++;
            pEntry += 8;
            *(f32*)(pElem + 0xDC) = v.x;
            pBase += 4;
            pObj24 += 0x24;
            *(f32*)(pElem + 0xE0) = v.y;
            *(f32*)(pElem + 0xE4) = v.z;
        } while (inner < 2);
        outer++;
        off4F0 += 0x4F0;
        off4 += 4;
        off414 += 0x414;
    } while (outer < 9);
}

extern "C" void fn_80250B74(Unk8024F1FCGame* pObj) {
    fn_80271ADC(pObj);
    pObj->mUnk224 = 0;
    pObj->mpUnk288->unk14();
    fn_801BFD48(pObj->mpUnk288, 0x3FFE, 0);
    fn_801BFD48(pObj->mpUnk280, 0x4000, 0);
    fn_801BFD48(pObj->mpUnk284, 0x4000, 0);
    fn_801BFD48(pObj->mpUnk28C, 0x3FFE, 0);
    fn_801BFD48(pObj->mpUnk2BC, 0x4000, 0);
    pObj->mpUnk280->unk14();
    pObj->mpUnk284->unk14();
    pObj->mpUnk28C->unk14();
    lbl_804BF840->setViews(0, 0);
    fn_801C48F4(pObj, &pObj->mActions[0]);
}

extern "C" void fn_80250AD0(UnkScene* pObj) {
    fn_8024F204((Unk8024F1FCGame*)pObj, 1);
    u32 result = fn_80271EE8(pObj);

    ((Unk80250AD0Obj*)pObj->unk108)->unk274 = pObj->unk120;
    ((Unk80250AD0Obj*)pObj->unk108)->unk27C = (u32)pObj;
    ((Unk80250AD0Obj*)pObj->unk108)->unk280 = pObj->unk2B0;
    fn_80278AF4((void*)pObj->unk108, 2);
    ((Unk80250AD0Obj*)pObj->unk108)->unk20F = result;
    fn_80278AF4((void*)pObj->unk10C, 1);
    ((Unk80250AD0Obj*)pObj->unk10C)->unk20F = result;
    lbl_804BF840->mUnkAC = 0;
    pObj->unkFC = 0;
    pObj->unkF8 = 0.0f;
}

extern "C" void fn_802507CC(void* pObj) {
    fn_80271564(pObj, *(f32*)((u8*)pObj + 0xF0));

    f32 f = *(f32*)((u8*)pObj + 0xF0);
    u32 v128 = *(u32*)((u8*)pObj + 0x128);

    *(u32*)((u8*)*(void**)((u8*)pObj + 0x11C) + 0x54) = v128;
    ((UnkVirtual28*)*(void**)((u8*)pObj + 0x11C))->v10(f);

    *(u32*)((u8*)*(void**)((u8*)pObj + 0x2B0) + 0x14) = v128;
    ((UnkVirtualF*)*(void**)((u8*)pObj + 0x2B0))->v1(f);

    fn_80256B10(*(void**)*(void**)((u8*)pObj + 0x100),
                *(void**)((u8*)pObj + 0x2B0));

    ((UnkVirtualF*)*(void**)((u8*)pObj + 0x2B4))->v1(f);
    ((UnkVirtualF*)*(void**)((u8*)pObj + 0x2B8))->v1(f);

    f32 sum = *(f32*)((u8*)pObj + 0xF8) + *(f32*)((u8*)pObj + 0xF0);
    *(f32*)((u8*)pObj + 0xF8) = sum;

    switch (*(s32*)((u8*)pObj + 0xFC)) {
    case 0:
        if (sum > lbl_804C32C4) {
            fn_801F5298(*(void**)((u8*)lbl_804BF730 + 0x6C), 4, 2, 0);
            fn_801F5014(*(void**)((u8*)lbl_804BF730 + 0x6C), 4, 3, 0,
                        lbl_804C32B8, lbl_804BF778);

            for (s32 i = 0; i < 2; i++) {
                u32 p = (i == 0) ? *(u32*)((u8*)pObj + 0x2A0)
                                : *(u32*)((u8*)pObj + 0x2A4);
                u8* pEntry = (u8*)*(u32*)((u8*)pObj + 0x100) + i * 8;

                if (*(u8*)(pEntry + 0x22) != 0) {
                    fn_801FCD88(*(u32*)((u8*)lbl_804BF730 + 0x78),
                                *(u32*)((u8*)p + 0x3C));
                }
            }

            *(f32*)((u8*)*(u32*)((u8*)lbl_804BF730 + 0x78) + 0x70) = 30.0f;
            fn_801FCDA4(*(u32*)((u8*)lbl_804BF730 + 0x78));

            *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
        }
        break;
    case 1:
        if (sum > lbl_804BDE18) {
            fn_80271008((UnkScene*)pObj, 0x4C);
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
        }
        break;
    case 2:
        if (fn_801FCD90(*(u32*)((u8*)lbl_804BF730 + 0x78)) != 0) {
            u32 color = 0xFFFFFFFF;

            setSceneFadeColor__10RPSysSceneFQ34nw4r2ut5Color(*(void**)((u8*)pObj + 0x140), &color);
            startFadeOut__10RPSysSceneFv(*(void**)((u8*)pObj + 0x140));
            if (fn_80271EE8(pObj) == 0) {
                lbl_804BF840->setViews(1, 0);
            }
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
        }
        break;
    case 3:
        if (isSceneBlank__10RPSysSceneCFv(*(void**)((u8*)pObj + 0x140))) {
            fn_801F5248(*(void**)((u8*)lbl_804BF730 + 0x6C));
            fn_801F4FDC(*(void**)((u8*)lbl_804BF730 + 0x6C), 3);
            lbl_804BF840->mUnkAC = 1;
            *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
        }
        break;
    case 4:
        if (sum > lbl_804BDE1C) {
            startFadeIn__10RPSysSceneFv(*(void**)((u8*)pObj + 0x140));
            if (fn_80271D74(pObj) != 0) {
                fn_80278AF4((void*)*(u32*)((u8*)pObj + 0x108), 3);
                fn_801C48F4(pObj, (u8*)pObj + 0x4C);
            } else {
                fn_801C48F4(pObj, (u8*)pObj + 0x164);
            }
        }
        break;
    }
}

extern "C" void fn_802507B8(Unk802507B8* pObj) {
    pObj->unkFC = 0;
    pObj->unkF8 = 0.0f;
}

extern "C" void fn_802506FC(Unk8024F1FCGame* pObj) {
    u8 arr[4];
    f32 f = pObj->mUnkF0;
    void* p = lbl_804BF730->mpUnk6C;

    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x8C(f);

    f32 sum = pObj->mUnkF8 + f;
    pObj->mUnkF8 = sum;

    switch (pObj->mUnkFC) {
    case 0:
        if (sum > lbl_804BDE34) {
            arr[0] = lbl_804C3304;
            arr[1] = lbl_804C3305;
            arr[2] = lbl_804C3306;
            arr[3] = lbl_804C3307;
            fn_801F5634(p, 5, 1, arr);
            fn_801C48F4(pObj, &pObj->mActions[1]);
        }
        break;
    }
}

extern "C" void fn_80250588(Unk8024F1FCGame* pObj) {
    pObj->mUnkFC = 0;
    pObj->mUnkF8 = 0.0f;

    pObj->mpUnk128->unk14();

    fn_8026DFA0((u32)pObj->mpUnk12C[pObj->mUnk224], 0);
    fn_8026DFA0((u32)pObj->mpUnk12C[pObj->mUnk224 ^ 1], 1);

    fn_80278AF4(pObj->mpUnk108, 0x15);
    fn_80275A44(pObj->mpUnk108, 1);

    lbl_804BF840->mUnkAC = 0;
    lbl_804BF840->setViews(1, 0);
    fn_80257738(pObj->mpData->mpUnk000, 1);

    u8* p;
    for (s32 i = 0; i < 2; i++) {
        p = (i == 0) ? (u8*)pObj->mpUnk2A0 : (u8*)pObj->mpUnk2A4;
        for (s32 j = 0; j < 9; j++) {
            ((Unk8024F1FCSeq*)p)->unk2C();
            fn_8025E290(p);
            p += 0x4F0;
        }
    }

    Unk8024F1FCSeq* pPanel = fn_802640B0(pObj->mpUnk2B0, 1);
    void* pArg = pObj->mpData->mpUnk000;
    pObj->mpUnk11C->mUnkF4 = 0;
    fn_80257610(pArg, 1);
    pPanel->mUnkF4 = 0;

    fn_80270F58(pObj, 0x38);
    fn_80271008(pObj, 0x4D);
}

// TODO(fork): 99.55% registers: the callee-saved FPR map and the i/p GPR pair differ; all instructions and offsets match.
extern "C" void fn_80250298(UnkScene* pObj) {
    f32 s = lbl_804BDE58;
    f32 f31 = pObj->unkF0;
    f32* pVec = (f32*)*(u32*)((u8*)*(void**)((u8*)pObj + 0x100) + 8);
    void* pMgr = *(void**)((u8*)lbl_804BF730 + 0x6C);
    nw4r::math::MTX34 mtx;
    f32 v[3] = {pVec[2], pVec[3], pVec[4]};
    f32 d[3] = {lbl_804C32C4 * s, lbl_804C32B8 * s, lbl_804C32C4 * s};
    f32 angle[3];
    u8 color[4];
    u8* p;

    for (s32 i = 0; i < 2; i++) {
        angle[0] = lbl_804A6454[0];
        angle[1] = lbl_804A6454[1];
        angle[2] = lbl_804A6454[2];

        fn_801BEB18(mtx.a);
        if (i == 0) {
            p = (u8*)*(u32*)((u8*)pObj + 0x2A0);
            fn_801BEB00(mtx.a, lbl_804C32B8, lbl_804BDE60, lbl_804C32B8);
        } else {
            p = (u8*)*(u32*)((u8*)pObj + 0x2A4);
            fn_801BEB00(mtx.a, lbl_804C32B8, 3.1415927f + lbl_804BDE60,
                        lbl_804C32B8);
            f32 t = angle[0];
            angle[0] = angle[2];
            angle[2] = t;
        }

        for (s32 j = 0; j < 9; j++) {
            mtx.m[0][3] = angle[0];
            mtx.m[1][3] = angle[1];
            mtx.m[2][3] = angle[2];

            *(f32*)(p + 0xE8) = v[0];
            *(f32*)(p + 0xEC) = v[1];
            *(f32*)(p + 0xF0) = v[2];
            for (s32 k = 0; k < 12; k++) {
                *(f32*)(p + 0x7C + k * 4) = mtx.a[k];
            }
            fn_8025E4CC(p, 0, lbl_804C32C4, lbl_804C32B8);

            if ((u32)p != pObj->unk120) {
                ((UnkVirtual28*)p)->v11();
            }

            angle[0] += d[0];
            angle[1] += d[1];
            angle[2] += d[2];
            p += 0x4F0;
        }
    }

    pObj->unkF8 += f31;
    switch (pObj->unkFC) {
    case 0:
        if (pObj->unkF8 > lbl_804BDE5C && lbl_804BF77C == 0) {
            color[0] = lbl_804C32FC;
            color[1] = lbl_804C32FD;
            color[2] = lbl_804C32FE;
            color[3] = lbl_804C32FF;
            fn_801F5634(pMgr, 5, 1, color);
            fn_801C48F4(pObj, (u8*)pObj + 0x184);
        }
        break;
    }
}

/**
 * @brief Switches the scene panels and resets the state
 *
 * @param pObj Object
 */
extern "C" void fn_802500F4(Unk8024F1FCGame* pObj) {
    pObj->mpUnk128->unk14();
    pObj->mpUnk120->unk2C();

    fn_8027169C(pObj, pObj->mpUnk120);

    if (fn_80271EE8(pObj) != 0) {
        lbl_804BF840->setViews(1, 1);
        fn_80257738(pObj->mpData->mpUnk000, 0);
    }

    fn_80275A44(pObj->mpUnk108, 0);
    lbl_804BF840->mUnkAC = 1;

    if (fn_80271EE8(pObj) != 0) {
        fn_80278C80(pObj->mpUnk108, 1, 1);
        fn_80278C6C(pObj->mpUnk10C, 2, 1);
        fn_80278AF4(pObj->mpUnk10C, 3);
    } else {
        if (pObj->mpData->GetSlotFlag(pObj->mUnk224) != 0) {
            fn_80278C6C(pObj->mpUnk108, 3, 1);
        } else {
            fn_80278C80(pObj->mpUnk108, 0, 1);
        }

        fn_80278C6C(pObj->mpUnk10C, 2, 1);
    }

    fn_80278AF4(pObj->mpUnk108, 0xE);
    fn_80278AF4(pObj->mpUnk10C, 3);

    Unk8024F1FCSeq* pPanel = fn_802640B0(pObj->mpUnk2B0, 1);
    void* pArg = pObj->mpData->mpUnk000;

    pObj->mpUnk11C->mUnkF4 = 0;
    fn_80257610(pArg, 1);
    pPanel->mUnkF4 = 1;
    fn_802651C4((u32)pObj->mpUnk2B0);

    f32 f = 0.0f;
    pObj->mUnkFC = 0;
    pObj->mUnkF8 = f;
}

/**
 * @brief Updates the widgets and the state of the scene
 *
 * @param pObj Object
 */
extern "C" void fn_8024FFA0(Unk8024F1FCGame* pObj) {
    fn_80271564(pObj, pObj->mUnkF0);

    f32 f = pObj->mUnkF0;
    u32 v128 = (u32)pObj->mpUnk128;

    pObj->mpUnk11C->mUnk54 = v128;
    pObj->mpUnk11C->unk30(f);

    pObj->mpUnk2B0->mUnk14 = v128;
    pObj->mpUnk2B0->unk0C(f);

    fn_80256B10(pObj->mpData->mpUnk000, pObj->mpUnk2B0);

    pObj->mpUnk2B4->unk0C(f);
    pObj->mpUnk2B8->unk0C(f);

    f32 sum = pObj->mUnkF8 + pObj->mUnkF0;
    pObj->mUnkF8 = sum;

    switch (pObj->mUnkFC) {
    case 0:
        if (sum > lbl_804BDE38) {
            fn_80271170(pObj, 0x4E);
            fn_80270EBC(pObj);
            fn_80274E98(pObj->mpUnk280);
            pObj->mUnkF8 = 0.0f;
            pObj->mUnkFC++;
        }
        break;
    case 1:
        if (sum > lbl_804BDE3C) {
            fn_801C48F4(pObj, &pObj->mActions[3]);
        }
        break;
    }
}

extern "C" void fn_8024FF90(Unk8024FF90* pObj) {
    pObj->unkF8 = 0.0f;
    fn_801C4914(pObj->unk278);
}

/**
 * @brief Updates the widgets of the scene
 *
 * @param pObj Object
 */
extern "C" void fn_8024FE60(Unk8024F1FCGame* pObj) {
    f32 f = pObj->mUnkF0;

    fn_80271228(pObj, pObj->mpUnk128, f);

    u32 v128 = (u32)pObj->mpUnk128;
    pObj->mpUnk11C->mUnk54 = v128;
    pObj->mpUnk11C->unk30(f);

    pObj->mpUnk2B0->mUnk14 = v128;
    pObj->mpUnk2B0->unk0C(f);

    fn_80256B10(pObj->mpData->mpUnk000, pObj->mpUnk2B0);

    pObj->mpUnk2B4->unk0C(f);

    pObj->mpUnk2B8->unk0C(f);

    pObj->unk90(pObj->mpScore->mpUnk0EC);

    fn_80268754(pObj->mpScore);

    pObj->mpUnk278->mUnk1DC = f;
    pObj->mpUnk278->unk0C();

    if (fn_8027F8F0(pObj->mpUnk278) != 0) {
        fn_801C48F4(pObj, &pObj->mActions[4]);
    }
}

extern "C" void fn_8024FE48(Unk8024FE48* pObj) {
    pObj->unkFC = 0;
    pObj->unkF8 = 0.0f;
    fn_80267584(pObj->unk118);
}

// TODO(fork): 100%, MATCH-PENDING for cleanup: the body still reads its members by offset
// ((u8*)pObj + 0xF8 and the stand-in UnkVirtual28/UnkVirtualF calls); it needs mUnkF8, mpUnk11C
// and mpUnk2B0->unk30() typed the way the rest of the file already writes them.
extern "C" void fn_8024F7C0(Unk8024F1FCGame* pObj) {
    f32 temp_f2;
    f32 temp_f31;
    void* temp_r3;
    void* temp_r30;
    s32 temp_r29;
    s32 temp_r28;
    s32 temp_r27;
    s32 temp_r26;
    u32 temp_r0;

    temp_r29 = *(u32*)((u8*)pObj + 0x104);
    temp_r28 = *(s32*)((u8*)lbl_804BF730 + 0x6C);
    temp_r26 = fn_801F9390(lbl_804BF740, -1);
    temp_r0 = *(u32*)((u8*)pObj + 0xFC);
    temp_f2 = *(f32*)((u8*)pObj + 0xF8) + *(f32*)((u8*)pObj + 0xF0);
    temp_r27 = *(s32*)((u8*)*(u32*)((u8*)pObj + 0x118) + 0x188);
    *(f32*)((u8*)pObj + 0xF8) = temp_f2;

    switch (temp_r0) {
    case 0:
        fn_80271564(pObj, pObj->mUnkF0);
        temp_f31 = *(f32*)((u8*)pObj + 0xF0);
        temp_r30 = (void*)*(u32*)((u8*)pObj + 0x128);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x11C) + 0x54) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x11C);
        ((UnkVirtual28*)temp_r3)->v10(temp_f31);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x2B0) + 0x14) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B0);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        fn_80256B10((void*)*(u32*)*(u32*)((u8*)pObj + 0x100),
                    (void*)*(u32*)((u8*)pObj + 0x2B0));
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B4);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B8);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        if (temp_r27 & 0x40000) {
            if (*(f32*)((u8*)pObj + 0xF8) > lbl_804BDE20) {
                fn_80273F24((void*)temp_r29, 0x15, 0);
                *(f32*)((u8*)pObj + 0xF8) = 0.0f;
                pObj->mUnkFC = pObj->mUnkFC + 1;
            }
        } else {
            pObj->mUnkFC = pObj->mUnkFC + 1;
        }
        return;
    case 1:
        fn_80271564(pObj, pObj->mUnkF0);
        temp_f31 = *(f32*)((u8*)pObj + 0xF0);
        temp_r30 = (void*)*(u32*)((u8*)pObj + 0x128);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x11C) + 0x54) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x11C);
        ((UnkVirtual28*)temp_r3)->v10(temp_f31);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x2B0) + 0x14) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B0);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        fn_80256B10((void*)*(u32*)*(u32*)((u8*)pObj + 0x100),
                    (void*)*(u32*)((u8*)pObj + 0x2B0));
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B4);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B8);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        if (*(f32*)((u8*)pObj + 0xF8) > lbl_804BDE24) {
            fn_80270E90(pObj);
            fn_80271170(pObj, 0x50);
            fn_80270F58(pObj, 0x3A);
            *(f32*)((u8*)pObj + 0xF8) = 0.0f;
            pObj->mUnkFC = pObj->mUnkFC + 1;
            return;
        }
        break;
    case 2:
        fn_80271564(pObj, pObj->mUnkF0);
        temp_f31 = *(f32*)((u8*)pObj + 0xF0);
        temp_r30 = (void*)*(u32*)((u8*)pObj + 0x128);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x11C) + 0x54) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x11C);
        ((UnkVirtual28*)temp_r3)->v10(temp_f31);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x2B0) + 0x14) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B0);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        fn_80256B10((void*)*(u32*)*(u32*)((u8*)pObj + 0x100),
                    (void*)*(u32*)((u8*)pObj + 0x2B0));
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B4);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B8);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        if (*(f32*)((u8*)pObj + 0xF8) > lbl_804BDE28) {
            if (fn_80271EE8(pObj) != 0) {
                if (temp_r27 & 0x02000000) {
                    fn_80270E1C(pObj, 4, 0, 1);
                } else {
                    temp_r3 = (void*)*(u32*)((u8*)pObj + 0x128);
                    ((UnkVirtual*)temp_r3)->v3();
                    fn_80270E1C(pObj, 4, 1, 1);
                    if (temp_r27 & 0x800000) {
                        fn_80278AF4((void*)*(u32*)((u8*)pObj + 0x108), 0xF);
                    } else if (*(s32*)((u8*)pObj + 0x228) == 0) {
                        fn_80278AF4((void*)*(u32*)((u8*)pObj + 0x108), 0xF);
                    } else {
                        fn_8024F4C4((Unk8024F1FCGame*)pObj, 0, 1);
                        pObj->mpUnk120->mUnk124 = 0;
                        pObj->mpUnk120->mUnkF4 = 1;
                        fn_80278AF4((void*)*(u32*)((u8*)pObj + 0x108), 0x11);
                    }
                }
            } else if (temp_r27 & 0x02000000) {
                fn_80270E1C(pObj, 4, 0, 1);
            } else if (temp_r27 & 0x800000) {
                fn_80270E1C(pObj, 4, 1, 1);
                if (pObj->mUnk274 != 0) {
                    fn_801F7F34(temp_r26);
                }
            } else {
                fn_80270E1C(pObj, 4, -1, 1);
            }
            *(f32*)((u8*)pObj + 0xF8) = 0.0f;
            pObj->mUnkFC = pObj->mUnkFC + 1;
            return;
        }
        break;
    case 3:
        fn_80271564(pObj, pObj->mUnkF0);
        temp_f31 = *(f32*)((u8*)pObj + 0xF0);
        temp_r30 = (void*)*(u32*)((u8*)pObj + 0x128);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x11C) + 0x54) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x11C);
        ((UnkVirtual28*)temp_r3)->v10(temp_f31);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x2B0) + 0x14) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B0);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        fn_80256B10((void*)*(u32*)*(u32*)((u8*)pObj + 0x100),
                    (void*)*(u32*)((u8*)pObj + 0x2B0));
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B4);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B8);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        if (*(f32*)((u8*)pObj + 0xF8) > lbl_804BDE40) {
            fn_80271010(pObj, 0);
            *(f32*)((u8*)pObj + 0xF8) = 0.0f;
            pObj->mUnkFC = pObj->mUnkFC + 1;
            return;
        }
        break;
    case 4:
        fn_80271564(pObj, pObj->mUnkF0);
        temp_f31 = *(f32*)((u8*)pObj + 0xF0);
        temp_r30 = (void*)*(u32*)((u8*)pObj + 0x128);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x11C) + 0x54) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x11C);
        ((UnkVirtual28*)temp_r3)->v10(temp_f31);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x2B0) + 0x14) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B0);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        fn_80256B10((void*)*(u32*)*(u32*)((u8*)pObj + 0x100),
                    (void*)*(u32*)((u8*)pObj + 0x2B0));
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B4);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B8);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        if (*(f32*)((u8*)pObj + 0xF8) > lbl_804BDE2C) {
            u8 color[4];
            color[0] = lbl_804C32F8;
            color[1] = lbl_804C32F9;
            color[2] = lbl_804C32FA;
            color[3] = lbl_804C32FB;
            fn_801F5634((void*)temp_r28, 5, 1, color);
            pObj->mUnkFC = pObj->mUnkFC + 1;
            return;
        }
        break;
    case 5:
        fn_80278AF4((void*)*(u32*)((u8*)pObj + 0x108), 0x14);
        *(f32*)((u8*)pObj + 0xF8) = 0.0f;
        pObj->mUnkFC = pObj->mUnkFC + 1;
        return;
    case 6:
        if (temp_f2 > lbl_804BDE30) {
            fn_801EE518(lbl_804BF730, 0);
            *(u32*)((u8*)*(u32*)((u8*)pObj + 0x290) + 0x34) =
                *(u32*)((u8*)*(u32*)((u8*)pObj + 0x28C) + 0x50);
            *(u32*)((u8*)*(u32*)((u8*)pObj + 0x290) + 0x38) =
                *(u32*)((u8*)*(u32*)((u8*)pObj + 0x28C) + 0x54);
            fn_8028B50C((void*)*(u32*)((u8*)pObj + 0x290),
                        (void*)*(u32*)((u8*)pObj + 0x118));
            *(u8*)((u8*)*(u32*)*(u32*)((u8*)pObj + 0x100) + 0x5C) = 0;
            *(f32*)((u8*)pObj + 0xF8) = 0.0f;
            pObj->mUnkFC = pObj->mUnkFC + 1;
            return;
        }
        break;
    case 7:
        if (fn_8028B4F8((void*)*(u32*)((u8*)pObj + 0x290)) != 0) {
            fn_801C48F4(pObj, (u8*)pObj + 0x1E4);
        }
        break;
    }
}

extern "C" void fn_8024F5F0(Unk8024F1FCGame* pObj) {
    if (fn_80271EE8(pObj) == 0) {
        fn_801F813C((void*)fn_801F9390((s32)lbl_804BF740, -1), 1);
    }

    void* pLayout = lbl_804BF730->mpUnk68;
    void* pTarget = pObj->mpScore->mpUnk180;

    s32 x0 = fn_802656BC(pTarget, 0);
    s32 x1 = fn_802656BC(pTarget, 1);
    s32 y0 = fn_8026755C(pObj->mpScore, 0);
    s32 y1 = fn_8026755C(pObj->mpScore, 1);

    s32 dx;
    s32 dy;
    if (pObj->mpUnk12C[0]->unk1C() != 0) {
        dx = x1 - x0;
        dy = y1 - y0;
    } else {
        dx = x0 - x1;
        dy = y0 - y1;
    }

    f32 angleX = (f32)dx / 3.0f * 120.0f;
    if (angleX > 120.0f) {
        angleX = 120.0f;
    } else if (angleX < -120.0f) {
        angleX = -120.0f;
    }

    f32 angleY = (f32)dy * 0.1f;
    f32 value = 0.65f * NW4R_MATH_FIDX_TO_RAD(nw4r::math::AtanFIdx(angleY));
    value *= 150.0f;
    value = 0.91f * fn_801EFA00(pLayout, 0) + value;
    value = 150.0f * pObj->mpData->mUnk18 + value;

    if (value > 10000.0f) {
        value = 10000.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }

    if (fn_80271EE8(pObj) == 0) {
        fn_801EF944(pLayout, 0, value);
    }
    fn_801EE840(lbl_804BF730);
}

extern "C" void fn_8024F5EC() {}

extern "C" void fn_8024F5E8() {}

extern "C" void fn_8024F5E4() {}

// TODO(fork): 94.4% scheduling: the two float constants load after the store
// to 0x274, retail loads them around it.
extern "C" void fn_8024F4C4(Unk8024F1FCGame* pGame, s32 arg1, s32 arg2) {
    if (arg1 == 0) {
        fn_8025F390(pGame->mpUnk120->mpUnk2A8, 0);
    }

    fn_8028A1D8(pGame->mpUnk2B8);

    if (arg2 != 0) {
        pGame->mpUnk120 = (Unk8024F1FCSeq*)fn_8028A1B0(pGame->mpUnk2B8);
    } else {
        pGame->mpUnk120 = (Unk8024F1FCSeq*)fn_8028A1B8(pGame->mpUnk2B8);
    }

    pGame->mpUnk120->mpUnk2B4 = pGame->mpUnk298[pGame->mUnk224 ^ 1];
    pGame->mpUnk120->unk2C();
    fn_8027169C(pGame, pGame->mpUnk120);
    fn_8025F390(pGame->mpUnk120->mpUnk2A8, 1);
    fn_80257568(pGame->mpData->mpUnk000, pGame->mpUnk120);
    pGame->mpUnk108->mpUnk274 = (Unk8026F120*)pGame->mpUnk120;
    fn_8025E4CC(pGame->mpUnk120, 1, lbl_804C32C4, lbl_804C32B8);
    fn_8025E4CC(pGame->mpUnk120, 1, lbl_804C32C4, lbl_804C32B8);
    pGame->mpUnk12C[pGame->mUnk224]->mpUnk0C = pGame->mpUnk120;
}

extern "C" void fn_8024F460(UnkScene* pObj) {
    Unk8024F460_2* p118 = (Unk8024F460_2*)pObj->unk118;
    Unk8024F460_1* p180 = (Unk8024F460_1*)p118->unk180;
    u32 value = p180->unk60;

    fn_8025762C(*(u32*)pObj->unk100, 1, pObj->unk228, value,
                fn_802656A4(p180, pObj->unk228, value));
}

extern "C" void fn_8024F204(Unk8024F1FCGame* pObj, s32 arg) {
    if (pObj->mpUnk11C != NULL) {
        fn_80269AA0(pObj->mpUnk11C);
    }

    if (arg != 0) {
        pObj->mUnk224 = 0;
        pObj->mUnk228 = 0;
    } else {
        pObj->mUnk224 ^= 1;
        pObj->mUnk228 ^= 1;
        fn_802687FC(pObj->mpScore);
    }

    u32 mode = pObj->mUnk224;
    u32 v;
    s32 k;
    s32 j;
    s32 i;
    u32 mode2;
    u32 sel;
    u8* pTable1;
    if (mode == 0) {
        pTable1 = (u8*)pObj->mpUnk2A8;
    } else {
        pTable1 = (u8*)pObj->mpUnk2AC;
    }

    pObj->mpUnk2B4->mUnk8 = mode;
    for (i = 0; i < 9; i++) {
        fn_80289FD8(pObj->mpUnk2B4, mode, i, pTable1);
        pTable1 += 0x414;
    }
    fn_80289F24(pObj->mpUnk2B4);
    fn_80289CC0(pObj->mpUnk2B4);

    mode2 = pObj->mUnk224;
    u8* pTable2;
    if (mode2 == 0) {
        pTable2 = (u8*)pObj->mpUnk2A0;
    } else {
        pTable2 = (u8*)pObj->mpUnk2A4;
    }

    pObj->mpUnk2B8->mUnk8 = mode2;
    for (j = 0; j < 9; j++) {
        fn_8028A234(pObj->mpUnk2B8, mode2, j, pTable2);
        pTable2 += 0x4F0;
    }
    fn_8028A0E4(pObj->mpUnk2B8);

    fn_8024F4C4(pObj, arg, 0);

    sel = pObj->mUnk224 ^ 1;
    pObj->mpUnk11C = (Unk8024F1FCSeq*)pObj->mpUnk298[sel];
    u8* pTable3;
    if (sel == 0) {
        pTable3 = (u8*)pObj->mpUnk2A8;
    } else {
        pTable3 = (u8*)pObj->mpUnk2AC;
    }

    pObj->mpUnk2B0->mUnk8 = sel;
    for (k = 0; k < 9; k++) {
        fn_80265590(pObj->mpUnk2B0, sel, k, pTable3);
        pTable3 += 0x414;
    }
    fn_8026542C(pObj->mpUnk2B0);
    fn_80265350(pObj->mpUnk2B0);
    fn_802652CC(pObj->mpUnk2B0);

    fn_802717CC(pObj, pObj->mpUnk11C);
    fn_80269AFC(pObj->mpUnk11C);
    fn_802574C0(pObj->mpData->mpUnk000, pObj->mpUnk11C);
    fn_8027C98C(pObj->mpUnk28C, pObj->mUnk228);

    fn_8026DFA0((u32)pObj->mpUnk12C[pObj->mUnk224], 0);
    fn_8026DFA0((u32)pObj->mpUnk12C[pObj->mUnk224 ^ 1], 1);

    pObj->mpUnk10C->mpUnk274 = (Unk8026F120*)pObj->mpUnk11C;

    if (fn_80271EE8(pObj) != 0) {
        v = 2;
        if (pObj->mUnk224 == 0) {
            v = 1;
        }
        fn_80253BB4(pObj->mpUnk128, v);
        fn_8028A088(pObj->mpUnk2B8, v);
        fn_80264B18(pObj->mpUnk2B0, v);
    }
}

extern "C" void fn_8024F1FC(Unk8024F1FC* pObj) {
    fn_802651C4(pObj->unk2B0);
}
