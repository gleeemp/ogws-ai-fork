#include <Pack/types_pack.h>
#include <revolution/MTX/mtx.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLytLife.h>
#include <types.h>

/**
 * @brief Scene object at lbl_804BF958, as far as this unit reaches into it
 */
struct Unk804BF958LytLife {
    char unk0[0xA4]; // at 0x0
    void* unkA4;     // at 0xA4
};

extern Unk804BF958LytLife* lbl_804BF958;
extern f64 lbl_804C5A88;
extern "C" void fn_802ECAEC(void*, s32);
extern "C" void fn_80312D0C(Unk80311DB8Sub* pObj);
extern "C" void fn_80311E10(Unk80311DB8* pObj, f32 farg0, f32 farg1);
extern "C" s32 fn_8031241C(void*, f32* pOut, f32* pIn, f32* pCenter);
extern "C" void fn_80312BA8(Unk80311DB8Sub* pObj);
extern char lbl_803920E8[];

// fabricated
/**
 * @brief Shows or hides the effects of one segment
 *
 * @param pSub Segment
 * @param mode Whether the effects are shown
 */
static inline void ShowSegment(Unk80311DB8Sub* pSub, s32 mode) {
    u32 j;

    for (j = 0; j < 2; j++) {
        pSub->mpp6C[(u8)j]->setDisableDraw(
            (pSub->m58 == (u8)j) * (mode * pSub->m34) == 0);
    }
    for (j = 0; j < 2; j++) {
        pSub->mp70[(u8)j]->setDisableDraw((mode * pSub->m34) == 0);
    }
}

// Extern Data
extern const char* lbl_804C5A30;
extern const char* lbl_804C5A34;
extern const char* lbl_804C5A38;
extern const char* lbl_804C5A3C;
extern const char* lbl_804C5A40;
extern const char* lbl_804C5A44;
extern const char* lbl_804C5A48;
extern const char* lbl_804C5A4C;

/**
 * @brief Destructor
 */
Unk80311DB8::~Unk80311DB8() {}

/**
 * @brief Destructor
 */
Unk80311DB8Sub::~Unk80311DB8Sub() {}

/**
 * @brief Creates the effects held by the specified object
 *
 * @param pObj Object to fill
 * @param drawGroup Drawing group of the effects
 * @param kind Which set of effects to create
 */
void Unk80311DB8Sub::init(u32 drawGroup, s32 kind) {
    mpp6C = new RPSysEffect*[2];
    mp70 = new RPSysEffect*[2];

    if (kind == 1) {
        const char* names0[2] = {lbl_804C5A30, lbl_804C5A34};

        for (int i = 0; i < 2; i++) {
            mpp6C[i] = new RPSysEffect(names0[i], drawGroup, 0);
        }

        const char* names1[2] = {lbl_804C5A38, lbl_804C5A3C};

        for (int i = 0; i < 2; i++) {
            mp70[i] = new RPSysEffect(names1[i], drawGroup, 0);
        }
    } else {
        const char* names2[2] = {lbl_804C5A40, lbl_804C5A44};

        for (int i = 0; i < 2; i++) {
            mpp6C[i] = new RPSysEffect(names2[i], drawGroup, 0);
        }

        const char* names3[2] = {lbl_804C5A48, lbl_804C5A4C};

        for (int i = 0; i < 2; i++) {
            mp70[i] = new RPSysEffect(names3[i], drawGroup, 0);
        }
    }
}

/**
 * @brief Resets the state of the specified object
 */
extern "C" void fn_80312D0C(Unk80311DB8Sub* pObj) {
    pObj->m38.x = 0.0f;
    pObj->m38.y = 0.0f;
    pObj->m38.z = 0.0f;
    pObj->m44.x = 0.0f;
    pObj->m44.y = 0.0f;
    pObj->m44.z = 0.0f;
    pObj->m50 = 0xFF;
    pObj->m58 = 2;
    pObj->m54 = 1.0f;
    pObj->m34 = 0;

    PSMTXIdentity(pObj->m4);

    for (u8 i = 0; i < 2; i++) {
        pObj->mpp6C[i]->forceKill();
    }
}

/**
 * @brief Updates the effects held by the specified object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80312BA8(Unk80311DB8Sub* pObj) {
    f32 scale1;
    f32 scale0;
    nw4r::math::VEC3 vec0;
    nw4r::math::VEC3 vec1;

    scale0 = 55.0f;
    scale1 = 50.0f;

    for (u8 i = 0; i < 2; i++) {
        if (i == 0) {
            f32 scale = scale0 * pObj->m54;

            vec0.x = scale;
            vec0.y = scale;
            vec0.z = scale;

            pObj->mp70[i]->setScale(vec0);
        } else {
            f32 scale = scale1 * pObj->m54;

            vec1.x = scale;
            vec1.y = scale;
            vec1.z = scale;

            pObj->mp70[i]->setScale(vec1);
        }

        if (i == 0) {
            pObj->mp70[i]->setPos(pObj->m38);
        } else {
            pObj->mp70[i]->setPos(pObj->m60);
        }

        pObj->mp70[i]->setDisableDraw(pObj->m34 == 0);
        pObj->mp70[i]->update();
    }
}

/**
 * @brief Creates the life gauge effect and its segments
 *
 * @param pObj Object to fill
 * @param drawGroup Drawing group of the effect
 * @param kind Which set of effects to create
 */
void Unk80311DB8::unk20(u32 drawGroup, s32 kind) {
    m84 = kind;
    mp8 = new RPSysEffect(lbl_803920E8 + 0x96, drawGroup, 0);

    for (int i = 0; i < 10; i++) {
        Unk80311DB8Sub* pSub = new Unk80311DB8Sub;
        mpArr[i] = pSub;
        pSub->init(drawGroup, kind);
    }
}

/**
 * @brief Resets the life gauge and its segments
 */
void Unk80311DB8::unk24() {
    PSMTXIdentity(m50);
    m88 = -1;
    m4C = 0;
    m34 = 0;
    mp8->setDisableDraw(m34 == 0);

    for (int i = 0; i < 10; i++) {
        mpArr[i]->m34 = 0;
    }

    m35 = 0;
    m48 = 0;
    m34 = 0;
    mp8->forceKill();
    mp8->create();
    mp8->setDisableDraw(m34 == 0);

    for (int i = 0; i < 10; i++) {
        fn_80312D0C(mpArr[i]);
    }
}

/**
 * @brief Does nothing
 */
void Unk80311DB8::unk2C() {}

/**
 * @brief Enables or disables the effects of all segments
 */
extern "C" void fn_803128EC(Unk80311DB8* pObj, s32 mode) {
    for (int i = 0; i < 10; i++) {
        ShowSegment(pObj->mpArr[i], mode);
    }
}

// TODO(fork): 99.54% registers: pSub and j sit where retail has them, but the
// walk over mpArr gets the top saved register here and the lowest one in retail,
// which puts the counter in r27 instead of r30. Retail colours the counter
// before the walker, so its walker was a local, not a strength-reduction temp; an
// explicit walking pointer declared last fixes the ranking but folds the 0xC into
// the pointer init (addi + 0-offset loads against retail's mr + 0xC loads) and
// scores 96.93%, below this body; cast/offset shapes reach 0 differing instructions
// but are raw-offset fakematches. Body unchanged.
// Replaying the GPR colouring from the mwcc_trace dump reproduces ours exactly, and
// swapping the vreg numbers of the counter and the walker reproduces retail's exactly, so
// retail's frontend created the walker temp first. 18 honest loop shapes (for/while/do-while,
// scopes, locals, store order) all keep our order; only raw-cast offset shapes reach 0.
/**
 * @brief Shows the gauge and refreshes its effects
 */
extern "C" void fn_80312790(Unk80311DB8* pObj, f32 farg0, f32 farg1) {
    pObj->mp8->setColor((u8)0xFF);
    Unk80311DB8Sub* pSub;
    u8 j;
    s32 i;
    for (i = 0; i < 10; i++) {
        pSub = pObj->mpArr[i];
        pSub->m50 = 0xFF;
        for (j = 0; j < 2; j++) {
            pSub->mp70[(u8)j]->setColor(0xFF, 0xFF, 0xFF, 0xFF);
        }
    }
    fn_80311E10(pObj, farg0, farg1);
    if (pObj->m34 == 0) {
        pObj->mp8->create();
        pObj->m34 = 1;
        pObj->mp8->setDisableDraw(pObj->m34 == 0);
        for (int i = 0; i < 10; i++) {
            pObj->mpArr[i]->m34 = 1;
        }
    }
}

/**
 * @brief Resets or finishes the life gauge
 *
 * @param pObj Object
 * @param mode 1 to finish the gauge, 0 to reset it
 */
extern "C" void fn_803126B8(Unk80311DB8* pObj, s32 mode) {
    pObj->m4C = 0;
    if (mode == 1) {
        if (pObj->m34 != 0) {
            pObj->m4C = 4;
            pObj->m88 = 0x19;
        }
    } else if (pObj->m34 != 0) {
        pObj->m34 = 0;
        pObj->mp8->setDisableDraw(pObj->m34 == 0);
        for (int i = 0; i < 10; i++) {
            pObj->mpArr[i]->m34 = 0;
        }
    }
}

/**
 * @brief Projects the gauge into screen space
 */
void Unk80311DB8::unk30(RPGrpView* pView,
                        const nw4r::math::VEC2* pPos, f32 scale) {
    nw4r::math::VEC2 pos = *pPos;
    nw4r::math::VEC2 scaled;

    mp80 = pView->GetEnableCamera();
    RPGrpCamera* pCamera = pView->GetEnableCamera();
    m50 = pCamera->mWorldMtx;

    if (scale > 0.0f) {
        m48 = 1;
        scaled.x = m44 * 1.1f * 110.0f * 0.85f;
        scaled.y = m44 * 1.1f * 110.0f * 0.85f;
        pos.x += 0.5f * scaled.x + scale;
    } else {
        m48 = 0;
        scaled.x = 121.0f * m44;
        scaled.y = 121.0f * m44;
        pos.x += scale - 0.5f * scaled.x;
    }

    RPGrpScreen* pScreen = pView->GetEnableScreen();
    nw4r::math::VEC2 center;
    center.x = 0.5f * pScreen->GetWidth();
    center.y = 0.5f * pScreen->GetHeight();

    m35 = fn_8031241C(this, &pos.x, &scaled.x, &center.x);
    pView->GetScreenToWorld(&m38, pos);
}

// TODO(fork): 95.61% registers: the instructions and their order match, only the FPR colouring differs.
// All 721 declaration orders of the seven float locals, the reverse included, colour it identically, and
// reading pOut[0] in the two compares instead of the x0 local drops it to 78.3%. An earlier batch added ~60
// spellings (statement orders, expression shapes, const, inline helpers): all canonicalise to the
// same colouring; a LytLifeSpan inline-helper family reaches 21 differing instructions vs 24 but only
// by moving the schedule off retail's, so it is not the original structure.
// A greedy-colouring replay of the mwcc_trace dump (descending vreg, lowest free
// FPR) reproduces our 24 differing instructions exactly and proves no declaration or
// creation order under CW's numbering convention reaches retail's assignment (retail
// needs x0 coloured before xmin). 1200 operand-order, const and parameter combos plus
// const-ref bindings all score 24 or worse: the wall is structural.
/**
 * @brief Clamps a point to the box around a center
 */
extern "C" s32 fn_8031241C(void*, f32* pOut, f32* pIn, f32* pCenter) {
    f32 nx = -pCenter[0];
    f32 ny = -pCenter[1];
    f32 xmin = 0.5f * pIn[0] + (10.0f + nx);
    f32 ymax = (pCenter[1] - 3.0f) - 0.5f * pIn[1];
    f32 ymin = 0.5f * pIn[1] + (60.0f + ny);
    f32 xmax = -1.0f * xmin;
    f32 x0 = pOut[0];
    s32 res;

    if (x0 > xmax) {
        pOut[0] = xmax;
        res = 1;
    } else if (x0 < xmin) {
        pOut[0] = xmin;
        res = 1;
    } else {
        res = 0;
    }
    f32 y0 = pOut[1];
    if (y0 > ymax) {
        pOut[1] = ymax;
        return 1;
    }
    if (y0 < ymin) {
        pOut[1] = ymin;
        return 1;
    }
    return res;
}

// TODO(fork): 99.88% registers: retail keeps the walk over mpArr in the last loop
// in r24 and its counter in r26, and ours exchanges the two. Hoisting the
// farg1>0 block's pSub to the top of the function fixed that block (it now reuses
// r25 as retail does, 99.82 -> 99.88); the last loop still exchanges counter and
// walker. Retail colours the counter before the walker, so its walker was a local;
// an explicit walking pointer fixes the ranking but folds the 0xC into the init and
// scores worse, and cast/offset shapes that reach 0 are raw-offset fakematches.
// The same wall as fn_80312790 (counter/walker creation order); the while form
// scores the same 7 differing instructions, a function-scope counter is worse (11).
/**
 * @brief Starts a sweep between two gauge positions
 *
 * @param pObj Object to update
 * @param farg0 Start position
 * @param farg1 End position
 */
extern "C" void fn_80311E10(Unk80311DB8* pObj, f32 farg0, f32 farg1) {
    u8 i;
    Unk80311DB8Sub* pSub;
    f32 fx = 10.0f * farg0;
    s8 x = (s8)(s32)fx;
    if (fx == (f32)(s32)fx && x > 0) {
        x--;
    }
    if (x >= 0xA) {
        x = 9;
    }

    f32 fy = 10.0f * farg1;
    s8 y = (s8)(s32)fy;
    if (fy == (f32)(s32)fy && y > 0) {
        y--;
    }
    if (y >= 0xA) {
        y = 9;
    }

    if (farg0 < farg1) {
        if (pObj->m4C != 3) {
            x--;
            s8 lim = x;
            if (lim >= 0xA) {
                lim = 9;
            }
            for (i = 0; i < 0xA; i++) {
                if ((s32)i <= lim) {
                    Unk80311DB8Sub* pSub = pObj->mpArr[i];
                    s32 state = pSub->m58;
                    if (state != 0) {
                        if (state != 2) {
                            RPSysEffect* pEffect = pSub->mpp6C[state];
                            pEffect->forceKill();
                        }
                        RPSysEffect* pEffect = pSub->mpp6C[0];
                        pEffect->create();
                        pSub->m58 = 0;
                    }
                } else {
                    Unk80311DB8Sub* pSub = pObj->mpArr[i];
                    s32 state = pSub->m58;
                    if (state != 2) {
                        if (state != 2) {
                            RPSysEffect* pEffect = pSub->mpp6C[state];
                            pEffect->forceKill();
                        }
                        pSub->m58 = 2;
                    }
                }
            }
            pObj->m4C = 3;
            pObj->m88 = 0xC;
            pObj->m8C = x;
            pObj->m90 = y;
        }
        return;
    }

    if (farg1 == farg0 && 0.0f == farg1) {
        for (i = 0; i < 0xA; i++) {
            if ((s32)i <= -1) {
                Unk80311DB8Sub* pSub = pObj->mpArr[i];
                s32 state = pSub->m58;
                if (state != 0) {
                    if (state != 2) {
                        RPSysEffect* pEffect = pSub->mpp6C[state];
                        pEffect->forceKill();
                    }
                    RPSysEffect* pEffect = pSub->mpp6C[0];
                    pEffect->create();
                    pSub->m58 = 0;
                }
            } else {
                Unk80311DB8Sub* pSub = pObj->mpArr[i];
                s32 state = pSub->m58;
                if (state != 2) {
                    if (state != 2) {
                        RPSysEffect* pEffect = pSub->mpp6C[state];
                        pEffect->forceKill();
                    }
                    pSub->m58 = 2;
                }
            }
        }
    } else {
        s8 lim = x;
        if (x >= 0xA) {
            lim = 9;
        }
        for (i = 0; i < 0xA; i++) {
            if ((s32)i <= lim) {
                Unk80311DB8Sub* pSub = pObj->mpArr[i];
                s32 state = pSub->m58;
                if (state != 0) {
                    if (state != 2) {
                        RPSysEffect* pEffect = pSub->mpp6C[state];
                        pEffect->forceKill();
                    }
                    RPSysEffect* pEffect = pSub->mpp6C[0];
                    pEffect->create();
                    pSub->m58 = 0;
                }
            } else {
                Unk80311DB8Sub* pSub = pObj->mpArr[i];
                s32 state = pSub->m58;
                if (state != 2) {
                    if (state != 2) {
                        RPSysEffect* pEffect = pSub->mpp6C[state];
                        pEffect->forceKill();
                    }
                    pSub->m58 = 2;
                }
            }
        }
    }

    pObj->m4C = 1;
    pObj->m88 = 0x10;
    if (farg1 > 0.0f) {
        pObj->m90 = y;
        pSub = pObj->mpArr[y];
        s32 state = pSub->m58;
        if (state != 1) {
            if (state != 2) {
                RPSysEffect* pEffect = pSub->mpp6C[state];
                pEffect->forceKill();
            }
            RPSysEffect* pEffect = pSub->mpp6C[1];
            pEffect->create();
            pSub->m58 = 1;
        }
    } else {
        pObj->m90 = -1;
    }

    if (farg1 == farg0 && 0.0f == farg1) {
        return;
    }

    if ((f32)(pObj->m90 + 1) < 5.0f && pObj->m90 != x) {
        switch (pObj->m94) {
        case 0:
            if (pObj->m84 == 0) {
                if (pObj->m48 != 0) {
                    fn_802ECAEC(lbl_804BF958->unkA4, 1);
                } else {
                    fn_802ECAEC(lbl_804BF958->unkA4, 3);
                }
            } else if (pObj->m48 != 0) {
                fn_802ECAEC(lbl_804BF958->unkA4, 0);
            } else {
                fn_802ECAEC(lbl_804BF958->unkA4, 4);
            }
            break;
        case 1:
            if (pObj->m48 != 0) {
                fn_802ECAEC(lbl_804BF958->unkA4, 2);
            } else {
                fn_802ECAEC(lbl_804BF958->unkA4, 5);
            }
            break;
        case 3:
            fn_802ECAEC(lbl_804BF958->unkA4, 0);
            break;
        case 4:
            fn_802ECAEC(lbl_804BF958->unkA4, 1);
            break;
        }
    }

    for (s32 j = pObj->m90 + 1; j <= x; j++) {
        Unk80311DB8Sub* pSub = pObj->mpArr[j];
        s32 state = pSub->m58;
        if (state != 2) {
            if (state != 2) {
                RPSysEffect* pEffect = pSub->mpp6C[state];
                pEffect->forceKill();
            }
            RPSysEffect* pEffect = pSub->mp70[1];
            pEffect->create();
            pSub->m58 = 2;
        }
    }
}

/**
 * @brief Scales the object and its sub objects
 */
extern "C" void fn_80311DB8(Unk80311DB8* pObj, f32 scale) {
    pObj->m44 = scale;
    for (int i = 0; i < 10; i++) {
        pObj->mpArr[i]->m54 = scale;
    }
}

/**
 * @brief Steps the life gauge backwards while it is below the limit
 */
extern "C" void fn_80311BC4(Unk80311DB8* pObj) {
    if (pObj->m88 == 0) {
        if ((f64)pObj->m8C < lbl_804C5A88) {
            switch (pObj->m94) {
            case 0:
                    if (pObj->m84 == 0) {
                        if (pObj->m48 != 0) {
                            fn_802ECAEC(lbl_804BF958->unkA4, 1);
                        } else {
                            fn_802ECAEC(lbl_804BF958->unkA4, 3);
                        }
                    } else if (pObj->m48 != 0) {
                        fn_802ECAEC(lbl_804BF958->unkA4, 0);
                    } else {
                        fn_802ECAEC(lbl_804BF958->unkA4, 4);
                    }
                    break;
                case 1:
                    if (pObj->m48 != 0) {
                        fn_802ECAEC(lbl_804BF958->unkA4, 2);
                    } else {
                        fn_802ECAEC(lbl_804BF958->unkA4, 5);
                    }
                    break;
                case 3:
                    fn_802ECAEC(lbl_804BF958->unkA4, 0);
                    break;
                case 4:
                    fn_802ECAEC(lbl_804BF958->unkA4, 1);
                    break;
                }
        }
        Unk80311DB8Sub* pSub = pObj->mpArr[pObj->m8C];
        s32 state = pSub->m58;
        if (state != 2) {
            if (state != 2) {
                RPSysEffect* pEffect = pSub->mpp6C[state];
                pEffect->forceKill();
            }
            RPSysEffect* pEffect = pSub->mp70[1];
            pEffect->create();
            pSub->m58 = 2;
        }
        pObj->m8C--;
        if (pObj->m8C <= pObj->m90) {
            pObj->m4C = 1;
            pObj->m88 = 0x10;
        } else {
            pObj->m88 = 0;
        }
    }
}

/**
 * @brief Advances the sub object state machine and plays the mode sound
 */
extern "C" void fn_80311A34(Unk80311DB8* pObj) {
    if (pObj->m88 == 0) {
        s32 index = pObj->m8C;
        if (index >= 0) {
            Unk80311DB8Sub* pSub = pObj->mpArr[index];
            s32 state = pSub->m58;
            if (state != 0) {
                if (state != 2) {
                    RPSysEffect* pEffect = pSub->mpp6C[state];
                    pEffect->forceKill();
                }
                RPSysEffect* pEffect = pSub->mpp6C[0];
                pEffect->create();
                pEffect = pSub->mp70[0];
                pEffect->create();
                pSub->m58 = 0;
            }
        }
        pObj->m8C++;
        switch (pObj->m94) {
        case 0:
            if (pObj->m48 != 0) {
                fn_802ECAEC(lbl_804BF958->unkA4, 6);
            } else {
                fn_802ECAEC(lbl_804BF958->unkA4, 7);
            }
            break;
        case 1:
            fn_802ECAEC(lbl_804BF958->unkA4, 8);
            break;
        case 2:
            break;
        case 3:
            fn_802ECAEC(lbl_804BF958->unkA4, 6);
            break;
        case 4:
            fn_802ECAEC(lbl_804BF958->unkA4, 7);
            break;
        }
        if (pObj->m8C > pObj->m90) {
            pObj->m4C = 1;
            pObj->m88 = 0x1E;
        } else {
            pObj->m88 = 0xA;
        }
    }
}

// TODO(fork): 92.39% layout/types: keeping the angle in the rotation vector and the two sine/cosine
// results in scalars, as retail reloads them from the frame, lifted this from 89.91%; naming the
// setScale vector in each branch instead of passing a temporary moved those two argument slots up to
// 0x50 and 0x5C, where retail keeps them. What is left is the way each vector reaches its member:
// retail copies the rotation and the two segment sums into a second temporary word by word and then
// stores the three components, which is also why retail's frame is 0x1A0 against our 0x180, and the
// registers of the two fade loops differ throughout. An earlier batch re-tried the member writes (sums inline,
// named copies, ctor-inline): all score below this body; the word copy stays reachable only through
// POD hops or invented setters, which are fakes.
// Retail word-copies each stored vector into a second stack temporary (stfs, lwz,
// stw) and then stores the member with float moves; nw4r's _VEC3 exists to force exactly
// those word copies and a copy local reproduces them, but every spelling above this body
// needs a redundant copy local (best consistent 169 vs 216 differing instructions), a
// temporary with no meaning. Direct expressions score 214. 87 combos over 4 sweeps.
/**
 * @brief Updates the life gauge state and animates its segments
 *
 * @param flag Gauge mode
 */
void Unk80311DB8::unk28(bool flag) {
    s32 timer = m88;
    m94 = flag;
    if (timer > 0) {
        m88 = timer - 1;
    }

    switch (m4C) {
    case 0:
        break;
    case 1:
        if (m88 == 0) {
            m4C = 0;
        }
        break;
    case 2:
        fn_80311BC4(this);
        break;
    case 3:
        fn_80311A34(this);
        break;
    case 4:
        if (m88 > 0) {
            u8 alpha = (u8)((m88 * 255) / 25);
            mp8->setColor(alpha);
            for (int i = 0; i < 10; i++) {
                Unk80311DB8Sub* pSub = mpArr[i];
                pSub->m50 = alpha;
                for (u8 j = 0; j < 2; j++) {
                    pSub->mp70[(u8)j]->setColor(0xFF, 0xFF, 0xFF, alpha);
                }
            }
        } else {
            mp8->setColor(0xFF);
            for (int i = 0; i < 10; i++) {
                Unk80311DB8Sub* pSub = mpArr[i];
                pSub->m50 = 0xFF;
                for (u8 j = 0; j < 2; j++) {
                    pSub->mp70[(u8)j]->setColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
            }
            m34 = 0;
            mp8->setDisableDraw(m34 == 0);
            for (int i = 0; i < 10; i++) {
                mpArr[i]->m34 = 0;
            }
            m4C = 0;
        }
        break;
    }

    f32 scale = 1.0f;
    nw4r::math::MTX34 mtx;
    if (m34 != 0) {
        RPGrpCamera* pCamera = mp80;
        m50 = pCamera->mWorldMtx;
        PSMTXCopy(pCamera->mWorldMtx, m50);
        PSMTXCopy(m50, mtx);
        mtx.m[0][3] = m38.x;
        mtx.m[1][3] = m38.y;
        mtx.m[2][3] = m38.z;
        mp8->setMtx(mtx);
        if (m48 != 0) {
            scale = 0.85f * m44;
            f32 v = 110.0f * scale;
            nw4r::math::VEC3 vec(v, v, v);
            mp8->setScale(vec);
        } else {
            scale = m44;
            f32 v = 110.0f * scale;
            nw4r::math::VEC3 vec(v, v, v);
            mp8->setScale(vec);
        }
        mp8->update();
    }

    for (int i = 0; i < 10; i++) {
        mpArr[i]->m54 = scale;
        nw4r::math::VEC3 rot(
            0.0f, 0.0f, (360.0f - 36.0f * (f32)i - 18.0f) * 0.017453292f);
        mpArr[i]->m44 = rot;
        mtx.m[0][3] = m38.x;
        mtx.m[1][3] = m38.y;
        mtx.m[2][3] = m38.z;

        nw4r::math::VEC3 vec0;
        f32 innerY =
            110.0f * (scale * (0.185f * nw4r::math::CosFIdx(40.743664f * rot.z)));
        f32 innerX =
            110.0f * (scale * (0.185f * nw4r::math::SinFIdx(40.743664f * rot.z)));
        vec0.y = innerY;
        vec0.x = innerX;
        vec0.z = 0.0f;
        nw4r::math::VEC3 vec1;
        f32 outerY =
            110.0f * (scale * (0.25f * nw4r::math::CosFIdx(40.743664f * rot.z)));
        f32 outerX =
            110.0f * (scale * (0.25f * nw4r::math::SinFIdx(40.743664f * rot.z)));
        vec1.y = outerY;
        vec1.x = outerX;
        vec1.z = 0.0f;

        mpArr[i]->m4 = mtx;
        nw4r::math::VEC3TransformNormal(&vec0, &m50, &vec0);
        nw4r::math::VEC3TransformNormal(&vec1, &m50, &vec1);
        nw4r::math::VEC3 outer = m38 + vec1;
        nw4r::math::VEC3 inner = m38 + vec0;
        mpArr[i]->m38 = outer;
        mpArr[i]->m60 = inner;
    }

    for (int i = 0; i < 10; i++) {
        Unk80311DB8Sub* pSub = mpArr[i];
        s32 state = pSub->m58;
        if (state != 2) {
            u8 st = (u8)state;
            f32 v = 110.0f * pSub->m54;
            nw4r::math::VEC3 vec(v, v, v);
            pSub->mpp6C[st]->setScale(vec);
            pSub->mpp6C[st]->setParticleRotate(pSub->m44);
            pSub->mpp6C[st]->setMtx(pSub->m4);
            pSub->mpp6C[st]->setColor(0xFF, 0xFF, 0xFF, pSub->m50);
            pSub->mpp6C[st]->setDisableDraw(
                (pSub->m58 == st) * pSub->m34 == 0);
            pSub->mpp6C[st]->update();
        }
    }

    for (int i = 0; i < 10; i++) {
        fn_80312BA8(mpArr[i]);
    }
}
