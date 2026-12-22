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
