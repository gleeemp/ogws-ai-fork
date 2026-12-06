#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub, int flags);
void fn_80216EA8(void* pObj);

// Extern Data
extern u8 lbl_803C48D0[];
}

/**
 * @brief Tennis scene object, as seen by this unit
 */
struct Unk802385EC {
    void** vtable;   // at 0x0
    s32 unk04;       // at 0x4
    u8 pad_08[0x8];  // at 0x8
    s32 unk10;       // at 0x10
    u8 pad_14[0x24]; // at 0x14
    s32 unk38;       // at 0x38
    s32 unk3C;       // at 0x3C
    s32 unk40;       // at 0x40
    s32 unk44;       // at 0x44
    f32 unk48;       // at 0x48
};

/**
 * @brief Object passed to fn_80238920
 */
struct Unk80238920Arg {
    u8 pad_00[0xBC]; // at 0x0
    s32 unkBC;       // at 0xBC
};

extern "C" void fn_80238920(Unk802385EC* pSelf, Unk80238920Arg* pArg,
                            int mode) {
    switch (mode) {
    case 0:
        pArg->unkBC = 2;
        pSelf->unk04 = 2;
        break;
    case 1:
        break;
    }
}

extern "C" void fn_80238944(Unk802385EC* pSelf) {
    pSelf->unk04 = 1;
    pSelf->unk10 = 0;
}

extern "C" void fn_80238958(void) {}

extern "C" void fn_8023895C(Unk802385EC* pSelf) {
    pSelf->unk38 = 0;
    pSelf->unk3C = 10;
    pSelf->unk40 = 0;
    pSelf->unk44 = 0;
    pSelf->unk48 = 0.0f;
}

extern "C" Unk802385EC* fn_80238980(Unk802385EC* pSelf) {
    fn_80216EA8(pSelf);
    pSelf->vtable = (void**)lbl_803C48D0;
    return pSelf;
}

extern "C" Unk802385EC* fn_802389BC(Unk802385EC* pSelf, int flags) {
    if (pSelf != NULL) {
        if (pSelf != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pSelf, 0);
        }
        if (flags > 0) {
            ::operator delete(pSelf);
        }
    }
    return pSelf;
}

//! Stand-in for the objects whose virtuals are called
class Vt80238C50 {
public:
    virtual void v0();       // at 0x08
    virtual void v1();       // at 0x0C
    virtual void v2();       // at 0x10
    virtual void v3();       // at 0x14
    virtual void v4(s32 v);  // at 0x18
};

/**
 * @brief Object holding the scene state, as seen by fn_80238C50
 */
struct Unk80238C50Ctx {
    u8 pad_00[0x10];  // at 0x0
    s32 field_10;     // at 0x10
    struct Unk80238A18At14* field_14; // at 0x14
    struct Unk80238D2CChainA* field_18; // at 0x18
    void* field_1C;   // at 0x1C
    u8 pad_20[0x4];   // at 0x20
    struct Unk80238D2CMgr* field_24; // at 0x24
    struct Unk80238A18At28* field_28; // at 0x28
    u8 pad_2C[0x4];   // at 0x2C
    struct Unk80238C50Sub* field_30; // at 0x30
};

/**
 * @brief Sub-object of Unk80238C50Ctx
 */
struct Unk80238C50Sub {
    u8 pad_00[0x8];  // at 0x0
    void* field_08;  // at 0x8
    void* field_0C;  // at 0xC
    u8 pad_10[0xC];  // at 0x10
    void* field_1C;  // at 0x1C
    void* field_20;  // at 0x20
};

/**
 * @brief Audio manager, as seen by fn_80238C50
 */
struct Unk80238C50Audio {
    u8 pad_00[0x924]; // at 0x0
    void* field_924;  // at 0x924
};

/**
 * @brief Object at lbl_804BF730, as seen by fn_80238C50
 */
struct Unk80238C50Other {
    u8 pad_00[0x6C]; // at 0x0
    void* field_6C;  // at 0x6C
    void* field_70;  // at 0x70
};

extern Unk80238C50Ctx* lbl_804BF768;
extern Unk80238C50Other* lbl_804BF730;
extern Unk80238C50Audio* spInstance__13RPSndAudioMgr;

extern "C" {
s32 fn_80234204(void* pObj, s32 a, s32 b);
s32 fn_802341BC(void* pObj, s32 a);
void fn_801F8750(void* pObj);
void fn_80246F80(void* pObj);
void fn_801EE838(void* pObj);
}

/**
 * @brief Reacts to scene events: plays sounds and finishes the scene
 */
extern "C" void fn_80238C50(void) {
    Unk80238C50Ctx* pCtx = lbl_804BF768;

    if (fn_80234204(lbl_804BF768->field_24, 0xFC, 0x3C) == 0) {
        if (fn_802341BC(lbl_804BF768->field_24, 0x106) != 0) {
            fn_801F8750(lbl_804BF730->field_70);

            void* pSink = spInstance__13RPSndAudioMgr->field_924;
            if (pSink != NULL) {
                if (pSink != NULL) {
                    ((Vt80238C50*)pSink)->v4(5);
                }
            }
        }

        if (fn_80234204(lbl_804BF768->field_24, 0x109, 0xB4) == 0) {
            if (fn_802341BC(lbl_804BF768->field_24, 0x116) != 0) {
                fn_80246F80(pCtx->field_30->field_1C);
                fn_801EE838(lbl_804BF730);
                pCtx->field_10 = 1;
            }
        }
    }
}


/**
 * @brief Object at lbl_804BF770, as seen by fn_80238D2C
 */
struct Unk80238D2CP770 {
    u8 pad_00[0x1C]; // at 0x0
    s32 field_1C;    // at 0x1C
};

/**
 * @brief Chained objects reached through the context's field at 0x18
 */
struct Unk80238D2CChainC {
    u8 pad_00[0x4]; // at 0x0
    void* field_04; // at 0x4
};

struct Unk80238D2CChainB {
    u8 pad_00[0x38];            // at 0x0
    Unk80238D2CChainC* field_38; // at 0x38
};

struct Unk80238D2CChainA {
    u8 pad_00[0x4];             // at 0x0
    Unk80238D2CChainB* field_04; // at 0x4
};

/**
 * @brief Object returned by fn_8022C5C0
 */
struct Unk80238D2CRes {
    u8 pad_000[0x1C4]; // at 0x0
    s32 field_1C4;     // at 0x1C4
};

/**
 * @brief Object at lbl_804BF768->field_0x188
 */
struct Unk80238D2COther {
    u8 pad_00[0x4];  // at 0x0
    s32 field_04;    // at 0x4
    u8 pad_08[0x30]; // at 0x8
    void* field_38;  // at 0x38
    void* field_3C;  // at 0x3C
};

/**
 * @brief Manager object whose field_188 is used by fn_80238D2C
 */
struct Unk80238D2CMgr {
    u8 pad_000[0x188]; // at 0x0
    void* field_188;   // at 0x188
};

extern Unk80238D2CP770* lbl_804BF770;
extern void* lbl_804BF740;

extern "C" {
void fn_80246EEC(void* p1, void* p2);
void fn_80247450(void* p1, void* p2);
void* fn_8022C5C0(void* pObj);
void fn_80240FE0(void* pObj);
void fn_80241044(void* p1, void* p2, s32 p3);
void fn_80206AE8(void* p1, void* p2);
void fn_80206A10(void* p1, s32 p2, void* p3);
void fn_801F9150(void* p1, void* p2, void* p3);
void fn_80206A30(void* p1, s32 p2);
void fn_80234128(void* pObj, s32 a);
}

/**
 * @brief Updates the scene's player and sound state
 */
// TODO(fork): 98.92% registers: instruction stream matches retail; pCtx/pOther/p8 sit in r31/r30/r29 where
// retail has r29/r31/r30, and three declaration orders did not break the allocator's tie.
extern "C" void fn_80238D2C(void) {
    u8 sp8[0x20];
    Unk80238C50Ctx* pCtx = lbl_804BF768;
    Unk80238C50Sub* pSub = pCtx->field_30;
    Unk80238D2COther* pOther = (Unk80238D2COther*)pCtx->field_24->field_188;
    void* p8 = pSub->field_08;

    if (pSub->field_1C != 0) {
        fn_80246EEC(pSub->field_1C, pOther->field_38);
    }

    if (pCtx->field_30->field_20 != 0) {
        fn_80247450(pCtx->field_30->field_20, pOther->field_3C);
    }

    if (pOther->field_04 == 1) {
        Unk80238D2CRes* pRes = (Unk80238D2CRes*)fn_8022C5C0(pCtx->field_1C);

        if (pRes != NULL && pRes->field_1C4 == 1) {
            fn_80240FE0(p8);
        } else {
            fn_80241044(p8, lbl_804BF768->field_18->field_04, 0);
        }
    }

    if (pOther->field_04 == 3) {
        fn_80240FE0(p8);

        if (lbl_804BF770->field_1C != 0) {
            fn_80234128(lbl_804BF768->field_24, 0x1C);
        } else {
            Unk80238D2CChainC* pChain = pCtx->field_18->field_04->field_38;
            void* p4 = pChain->field_04;

            fn_80206AE8(sp8, pChain);
            fn_80206A10(sp8, 0, pOther->field_38);
            fn_801F9150(lbl_804BF740, sp8, p4);
            fn_80234128(lbl_804BF768->field_24, 0x1B);
            fn_80206A30(sp8, -1);
        }
    }
}

extern "C" {
s32 fn_80234160(void* pObj, s32 a);
s32 fn_801F8748(void* pObj);
void fn_801F8890(void* pObj, s32 a);
void fn_80234130(void* pObj, s32 a, s32 b, void* pArg);
void fn_802474F4(void* pObj);
void fn_80246F90(void* pObj);
void fn_80216DB8(void* pObj);
void fn_802209F4(void* pObj, s32 a);
}

/**
 * @brief Updates the scene's sound and marker state
 */
// TODO(fork): 99.49% registers: pCtx/p770 sit in r31/r28 where retail has r28/r31; the rest matches.
extern "C" void fn_80238E78(void) {
    Unk80238C50Ctx* pCtx = lbl_804BF768;
    Unk80238D2CMgr* pMgr = pCtx->field_24;
    Unk80238D2COther* pOther = (Unk80238D2COther*)pMgr->field_188;
    Unk80238D2CChainA* field18 = pCtx->field_18;
    Unk80238D2CP770* p770 = lbl_804BF770;

    if (fn_802341BC(pMgr, 0x88) != 0) {
        fn_801F8890(lbl_804BF730->field_70, 0x44);
    }

    if (fn_80234160(lbl_804BF768->field_24, 0x8B) != 0) {
        s32 ret = fn_801F8748(lbl_804BF730->field_70);

        if (ret != 0) {
            return;
        }

        fn_80234130(lbl_804BF768->field_24, 0x8B, ret, lbl_804BF768);
    }

    if (fn_802341BC(lbl_804BF768->field_24, 0xA0) != 0) {
        if (p770->field_1C != 0) {
            fn_802474F4(pCtx->field_30->field_20);
            fn_80247450(pCtx->field_30->field_20, pOther->field_3C);
        } else {
            fn_80246F90(pCtx->field_30->field_1C);
        }
    }

    if (fn_802341BC(lbl_804BF768->field_24, 0xAC) != 0) {
        fn_80216DB8(pOther);
        fn_802209F4(field18, 4);
        fn_80234128(lbl_804BF768->field_24, 0x1A);
    }
}

/**
 * @brief Objects reached through the context's fields 0x14 and 0x28
 */
struct Unk80238A18At50 {
    u8 pad_00[0x50]; // at 0x0
    struct Unk80238A18At50b* field_50; // at 0x50
};

struct Unk80238A18At50b {
    u8 pad_00[0x70]; // at 0x0
    s32 field_70;    // at 0x70
};

struct Unk80238A18At14 {
    u8 pad_00[0x18];       // at 0x0
    Unk80238A18At50* field_18; // at 0x18
};

struct Unk80238A18At28 {
    u8 pad_00[0x30]; // at 0x0
    void* field_30;  // at 0x30
    u8 pad_34[0x10]; // at 0x34
    void* field_44;  // at 0x44
};

/**
 * @brief Object at lbl_804BF768->field_0x188, as seen by fn_80238A18
 */
struct Unk80238A18Other {
    u8 pad_00[0x3C]; // at 0x0
    s32 field_3C;    // at 0x3C
    u8 pad_40[0x8];  // at 0x40
    f32 field_48;    // at 0x48
};

extern void* lbl_804BF708;
extern u8 lbl_804C2B90;
extern u8 lbl_804C2B91;
extern u8 lbl_804C2B92;
extern u8 lbl_804C2B93;
extern f32 lbl_804C2B94;
extern f32 lbl_804C2B98;
extern f32 lbl_804C2B9C;

extern "C" {
void fn_801F5634(void* p1, s32 p2, s32 p3, u8* p4, u8 p5, u8 p6, u8 p7);
void fn_80232A20(void* pObj);
void fn_80240074(void* pObj);
void fn_802287E4(void* p1, s32 p2, s32 p3);
void fn_802474E4(void* pObj);
void fn_80216DB8(void* pObj);
void fn_801E746C(void* pObj, u16 value);
void fn_801E7440(void* pObj);
}

/**
 * @brief Reacts to scene events: sound effects, player state and the timer
 */
extern "C" void fn_80238A18(void) {
    Unk80238C50Ctx* pCtx = lbl_804BF768;
    Unk80238A18Other* pOther = (Unk80238A18Other*)lbl_804BF768->field_24->field_188;

    if (pOther->field_3C > 0) {
        if (fn_80234204(lbl_804BF768->field_24, 0x129, 0x78) == 0) {
            if (fn_802341BC(lbl_804BF768->field_24, 0x12F) != 0) {
                u8 sp8[4];
                sp8[0] = lbl_804C2B90;
                sp8[1] = lbl_804C2B91;
                sp8[2] = lbl_804C2B92;
                sp8[3] = lbl_804C2B93;
                fn_801F5634(lbl_804BF730->field_6C, 7, 0, sp8, lbl_804C2B92,
                            lbl_804C2B91, lbl_804C2B90);
            }
            if (fn_80234204(lbl_804BF768->field_24, 0x130, 1) == 0) {
                fn_80216DB8(pOther);
                fn_80232A20(pCtx->field_28->field_30);
                fn_80232A20(pCtx->field_28->field_44);
                fn_80240074(pCtx->field_30->field_08);
                fn_80240074(pCtx->field_30->field_0C);
                fn_802287E4(pCtx->field_14->field_18, 0, 0);
                pCtx->field_14->field_18->field_50->field_70 = 0;
                fn_80234128(lbl_804BF768->field_24, 0x1A);
            }
        }
    } else if (fn_80234204(lbl_804BF768->field_24, 0x14B, 0x3C) == 0) {
        if (fn_802341BC(lbl_804BF768->field_24, 0x155) != 0) {
            fn_801F8750(lbl_804BF730->field_70);

            void* pSink = spInstance__13RPSndAudioMgr->field_924;
            if (pSink != NULL) {
                if (pSink != NULL) {
                    ((Vt80238C50*)pSink)->v4(5);
                }
            }
        }
        if (fn_80234204(lbl_804BF768->field_24, 0x15A, 0xB4) == 0) {
            if (fn_802341BC(lbl_804BF768->field_24, 0x161) != 0) {
                fn_802474E4(pCtx->field_30->field_20);
            }

            f32 value = pOther->field_48 * lbl_804C2B94;
            void* pSingleton = lbl_804BF708;
            s32 rounded;

            if (value >= lbl_804C2B9C) {
                rounded = (s32)(value + lbl_804C2B98);
            } else {
                rounded = (s32)(value - lbl_804C2B98);
            }

            fn_801E746C(pSingleton, (u16)rounded);
            fn_801E7440(pSingleton);
        }
    }
}
