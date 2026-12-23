#include <Pack/types_pack.h>

#include <revolution/MTX/mtx.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLytLife.h>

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

/**
 * @brief Creates the life gauge effect and its segments
 *
 * @param pObj Object to fill
 * @param drawGroup Drawing group of the effect
 * @param kind Which set of effects to create
 */
extern "C" void fn_80312AF0(Unk80311DB8* pObj, u32 drawGroup, s32 kind) {
    pObj->m84 = kind;
    pObj->mp8 = new RPSysEffect(lbl_803920E8 + 0x96, drawGroup, 0);

    for (int i = 0; i < 10; i++) {
        Unk80311DB8Sub* pSub = new Unk80311DB8Sub;
        pObj->mpArr[i] = pSub;
        pSub->init(drawGroup, kind);
    }
}

/**
 * @brief Resets the life gauge and its segments
 */
extern "C" void fn_803129C4(Unk80311DB8* pObj) {
    PSMTXIdentity(pObj->m50);
    pObj->m88 = -1;
    pObj->m4C = 0;
    pObj->m34 = 0;
    pObj->mp8->setDisableDraw(pObj->m34 == 0);

    for (int i = 0; i < 10; i++) {
        pObj->mpArr[i]->m34 = 0;
    }

    pObj->m35 = 0;
    pObj->m48 = 0;
    pObj->m34 = 0;
    pObj->mp8->forceKill();
    pObj->mp8->create();
    pObj->mp8->setDisableDraw(pObj->m34 == 0);

    for (int i = 0; i < 10; i++) {
        fn_80312D0C(pObj->mpArr[i]);
    }
}

/**
 * @brief Does nothing
 */
extern "C" void fn_803129C0() {}

/**
 * @brief Enables or disables the effects of all segments
 */
extern "C" void fn_803128EC(Unk80311DB8* pObj, s32 mode) {
    u32 j;
    Unk80311DB8Sub* pSub;
    for (int i = 0; i < 10; i++) {
        pSub = pObj->mpArr[i];
        for (j = 0; j < 2; j++) {
            pSub->mpp6C[(u8)j]->setDisableDraw(
                (pSub->m58 == (u8)j) * (mode * pSub->m34) == 0);
        }
        for (j = 0; j < 2; j++) {
            pSub->mp70[(u8)j]->setDisableDraw((mode * pSub->m34) == 0);
        }
    }
}

/**
 * @brief Shows the gauge and refreshes its effects
 */
extern "C" void fn_80312790(Unk80311DB8* pObj, f32 farg0, f32 farg1) {
    pObj->mp8->setColor((u8)0xFF);
    s32 i;
    u8 j;
    Unk80311DB8Sub* pSub;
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
extern "C" void fn_803124C0(Unk80311DB8* pObj, RPGrpView* pView,
                            const nw4r::math::VEC2& rPos, f32 scale) {
    nw4r::math::VEC2 pos = rPos;
    nw4r::math::VEC2 scaled;

    pObj->mp80 = pView->GetEnableCamera();
    RPGrpCamera* pCamera = pView->GetEnableCamera();
    pObj->m50 = pCamera->mWorldMtx;

    if (scale > 0.0f) {
        pObj->m48 = 1;
        scaled.x = pObj->m44 * 1.1f * 110.0f * 0.85f;
        scaled.y = pObj->m44 * 1.1f * 110.0f * 0.85f;
        pos.x += 0.5f * scaled.x + scale;
    } else {
        pObj->m48 = 0;
        scaled.x = 121.0f * pObj->m44;
        scaled.y = 121.0f * pObj->m44;
        pos.x += scale - 0.5f * scaled.x;
    }

    RPGrpScreen* pScreen = pView->GetEnableScreen();
    nw4r::math::VEC2 center;
    center.x = 0.5f * pScreen->GetWidth();
    center.y = 0.5f * pScreen->GetHeight();

    pObj->m35 = fn_8031241C(pObj, &pos.x, &scaled.x, &center.x);
    pView->GetScreenToWorld(&pObj->m38, pos);
}

/**
 * @brief Clamps a point to the box around a center
 */
extern "C" s32 fn_8031241C(void*, f32* pOut, f32* pIn, f32* pCenter) {
    f32 cx = pCenter[0];
    f32 cy = pCenter[1];
    f32 nx = -cx;
    f32 ny = -cy;
    f32 a = 10.0f + nx;
    f32 s = 0.5f;
    f32 t = 3.0f;
    f32 ym = cy - t;
    f32 xmin = s * pIn[0] + a;
    f32 b = 60.0f + ny;
    f32 w = -1.0f;
    f32 x0 = pOut[0];
    f32 ymax = ym - s * pIn[1];
    f32 xmax = w * xmin;
    f32 ymin = s * pIn[1] + b;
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

// TODO(fork): 99.82% registers: the sweep loop and late-segment locals use r24/r25/r26 swapped against retail.
/**
 * @brief Starts a sweep between two gauge positions
 *
 * @param pObj Object to update
 * @param farg0 Start position
 * @param farg1 End position
 */
extern "C" void fn_80311E10(Unk80311DB8* pObj, f32 farg0, f32 farg1) {
    u8 i;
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
        Unk80311DB8Sub* pSub = pObj->mpArr[y];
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

// TODO(fork): 88.03% scheduling: the segment vector writes and stack temporaries are ordered differently from retail.
/**
 * @brief Updates the life gauge state and animates its segments
 *
 * @param pObj Object to update
 * @param flag Gauge mode
 */
extern "C" void fn_8031125C(Unk80311DB8* pObj, bool flag) {
    s32 timer = pObj->m88;
    pObj->m94 = flag;
    if (timer > 0) {
        pObj->m88 = timer - 1;
    }

    switch (pObj->m4C) {
    case 0:
        break;
    case 1:
        if (pObj->m88 == 0) {
            pObj->m4C = 0;
        }
        break;
    case 2:
        fn_80311BC4(pObj);
        break;
    case 3:
        fn_80311A34(pObj);
        break;
    case 4:
        if (pObj->m88 > 0) {
            u8 alpha = (u8)((pObj->m88 * 255) / 25);
            pObj->mp8->setColor(alpha);
            for (int i = 0; i < 10; i++) {
                Unk80311DB8Sub* pSub = pObj->mpArr[i];
                pSub->m50 = alpha;
                for (u8 j = 0; j < 2; j++) {
                    pSub->mp70[(u8)j]->setColor(0xFF, 0xFF, 0xFF, alpha);
                }
            }
        } else {
            pObj->mp8->setColor(0xFF);
            for (int i = 0; i < 10; i++) {
                Unk80311DB8Sub* pSub = pObj->mpArr[i];
                pSub->m50 = 0xFF;
                for (u8 j = 0; j < 2; j++) {
                    pSub->mp70[(u8)j]->setColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
            }
            pObj->m34 = 0;
            pObj->mp8->setDisableDraw(pObj->m34 == 0);
            for (int i = 0; i < 10; i++) {
                pObj->mpArr[i]->m34 = 0;
            }
            pObj->m4C = 0;
        }
        break;
    }

    f32 scale = 1.0f;
    nw4r::math::MTX34 mtx;
    if (pObj->m34 != 0) {
        RPGrpCamera* pCamera = pObj->mp80;
        pObj->m50 = pCamera->mWorldMtx;
        PSMTXCopy(pCamera->mWorldMtx, pObj->m50);
        PSMTXCopy(pObj->m50, mtx);
        mtx.m[0][3] = pObj->m38.x;
        mtx.m[1][3] = pObj->m38.y;
        mtx.m[2][3] = pObj->m38.z;
        pObj->mp8->setMtx(mtx);
        if (pObj->m48 != 0) {
            scale = 0.85f * pObj->m44;
            f32 v = 110.0f * scale;
            pObj->mp8->setScale(nw4r::math::VEC3(v, v, v));
        } else {
            scale = pObj->m44;
            f32 v = 110.0f * scale;
            pObj->mp8->setScale(nw4r::math::VEC3(v, v, v));
        }
        pObj->mp8->update();
    }

    for (int i = 0; i < 10; i++) {
        pObj->mpArr[i]->m54 = scale;
        f32 angle =
            (360.0f - 36.0f * (f32)i - 18.0f) * 0.017453292f;
        nw4r::math::VEC3 rot;
        rot = nw4r::math::VEC3(0.0f, 0.0f, angle);
        pObj->mpArr[i]->m44 = rot;
        mtx.m[0][3] = pObj->m38.x;
        mtx.m[1][3] = pObj->m38.y;
        mtx.m[2][3] = pObj->m38.z;

        nw4r::math::VEC3 vec0;
        vec0.y = 110.0f *
                 (scale * (0.185f * nw4r::math::CosFIdx(40.743664f * angle)));
        vec0.x = 110.0f *
                 (scale * (0.185f * nw4r::math::SinFIdx(40.743664f * angle)));
        vec0.z = 0.0f;
        nw4r::math::VEC3 vec1;
        vec1.y = 110.0f *
                 (scale * (0.25f * nw4r::math::CosFIdx(40.743664f * angle)));
        vec1.x = 110.0f *
                 (scale * (0.25f * nw4r::math::SinFIdx(40.743664f * angle)));
        vec1.z = 0.0f;

        pObj->mpArr[i]->m4 = mtx;
        nw4r::math::VEC3TransformNormal(&vec0, &pObj->m50, &vec0);
        nw4r::math::VEC3TransformNormal(&vec1, &pObj->m50, &vec1);
        nw4r::math::VEC3 a0;
        nw4r::math::VEC3 a1;
        a0 = pObj->m38 + vec1;
        a1 = pObj->m38 + vec0;
        pObj->mpArr[i]->m38 = a0;
        pObj->mpArr[i]->m60 = a1;
    }

    for (int i = 0; i < 10; i++) {
        Unk80311DB8Sub* pSub = pObj->mpArr[i];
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
        fn_80312BA8(pObj->mpArr[i]);
    }
}
