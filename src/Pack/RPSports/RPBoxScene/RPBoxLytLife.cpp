#include <Pack/types_pack.h>

#include <revolution/MTX/mtx.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysEffectBase.h>

/**
 * @brief Object operated on by the functions in this unit
 */
struct Unk80311DB8Part;

struct Unk80311DB8 {
    char pad0[0x8];
    Unk80311DB8Part* mp8; // at 0x8
    void* mpArr[10];      // at 0xC
    u8 m34;               // at 0x34
    u8 m35;               // at 0x35
    char pad36[0x38 - 0x36];
    f32 m38;              // at 0x38
    f32 m3C;              // at 0x3C
    f32 m40;              // at 0x40
    f32 m44;              // at 0x44
    u8 m48;               // at 0x48
    char pad49[0x4C - 0x49];
    s32 m4C;              // at 0x4C
    Mtx m50;              // at 0x50
    void* mp80;           // at 0x80
    s32 m84;              // at 0x84
    s32 m88;              // at 0x88
    s32 m8C;              // at 0x8C
    s32 m90;              // at 0x90
    s32 m94;              // at 0x94
};

// fabricated: vtable object reached through the sub object's arrays
struct Unk80311DB8Part {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20(bool);
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50(u8, u8, u8, u8);
    virtual void v54();
    virtual void v58(u8);
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68(f32*);
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78(f32*);
    virtual void v7C();
    virtual void v80(f32*);
    virtual void v84();
    virtual void v88();
};

// fabricated: pair of parts held at 0x70
struct Unk80311DB8Pair {
    Unk80311DB8Part* mp0; // at 0x0
    Unk80311DB8Part* mp1; // at 0x4
};

/**
 * @brief Sub object held by the array of Unk80311DB8
 */
class Unk80311DB8Sub : public RP_DEBUG_STUB_1 {
public:
    virtual void init(u32 drawGroup, s32 kind); // at 0xC

    f32 m4[12];                     // at 0x4
    u8 m34;                         // at 0x34
    char pad35[0x38 - 0x35];
    f32 m38;                        // at 0x38
    f32 m3C;                        // at 0x3C
    f32 m40;                        // at 0x40
    f32 m44;                        // at 0x44
    f32 m48;                        // at 0x48
    f32 m4C;                        // at 0x4C
    u8 m50;                         // at 0x50
    char pad51[0x54 - 0x51];
    f32 m54;                        // at 0x54
    s32 m58;                        // at 0x58
    char pad5C[0x60 - 0x5C];
    f32 m60;                        // at 0x60
    f32 m64;                        // at 0x64
    f32 m68;                        // at 0x68
    Unk80311DB8Part** mpp6C;         // at 0x6C
    Unk80311DB8Pair* mp70;           // at 0x70
};

extern u8* lbl_804BF958;
extern f64 lbl_804C5A88;
extern "C" void fn_802ECAEC(void*, s32);
extern "C" void fn_80312D0C(Unk80311DB8Sub* pObj);
extern char lbl_803920E8[];

extern f32 lbl_804C5A5C;
extern f32 lbl_804C5A90;
extern f32 lbl_804C5A94;
extern f32 lbl_804C5A98;
extern f32 lbl_804C5A9C;
extern f32 lbl_804C5AA0;
extern f32 lbl_804C5AA4;

/**
 * @brief Clamps a point to the box around a center
 */
extern "C" s32 fn_8031241C(void*, f32* pOut, f32* pIn, f32* pCenter) {
    f32 cx = pCenter[0];
    f32 cy = pCenter[1];
    f32 nx = -cx;
    f32 ny = -cy;
    f32 a = lbl_804C5A90 + nx;
    f32 s = lbl_804C5A98;
    f32 t = lbl_804C5A9C;
    f32 ym = cy - t;
    f32 xmin = s * pIn[0] + a;
    f32 b = lbl_804C5AA0 + ny;
    f32 w = lbl_804C5AA4;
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
        ((Unk80311DB8Sub*)pObj->mpArr[i])->m54 = scale;
    }
}

/**
 * @brief Does nothing
 */
extern "C" void fn_803129C0() {}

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
                            fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 1);
                        } else {
                            fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 3);
                        }
                    } else if (pObj->m48 != 0) {
                        fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 0);
                    } else {
                        fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 4);
                    }
                    break;
                case 1:
                    if (pObj->m48 != 0) {
                        fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 2);
                    } else {
                        fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 5);
                    }
                    break;
                case 3:
                    fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 0);
                    break;
                case 4:
                    fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 1);
                    break;
                }
        }
        Unk80311DB8Sub* pSub = (Unk80311DB8Sub*)pObj->mpArr[pObj->m8C];
        s32 state = pSub->m58;
        if (state != 2) {
            if (state != 2) {
                Unk80311DB8Part* pPart = pSub->mpp6C[state];
                pPart->v18();
            }
            Unk80311DB8Part* pPart = pSub->mp70->mp1;
            pPart->v0C();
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
            Unk80311DB8Sub* pSub = (Unk80311DB8Sub*)pObj->mpArr[index];
            s32 state = pSub->m58;
            if (state != 0) {
                if (state != 2) {
                    Unk80311DB8Part* pPart = pSub->mpp6C[state];
                    pPart->v18();
                }
                Unk80311DB8Part* pPart = pSub->mpp6C[0];
                pPart->v0C();
                pPart = pSub->mp70->mp0;
                pPart->v0C();
                pSub->m58 = 0;
            }
        }
        pObj->m8C++;
        switch (pObj->m94) {
        case 0:
            if (pObj->m48 != 0) {
                fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 6);
            } else {
                fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 7);
            }
            break;
        case 1:
            fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 8);
            break;
        case 2:
            break;
        case 3:
            fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 6);
            break;
        case 4:
            fn_802ECAEC(*(void**)(lbl_804BF958 + 0xA4), 7);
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
        pObj->mp8->v20(pObj->m34 == 0);
        for (int i = 0; i < 10; i++) {
            ((Unk80311DB8Sub*)pObj->mpArr[i])->m34 = 0;
        }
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
    pObj->mp8->v20(pObj->m34 == 0);

    for (int i = 0; i < 10; i++) {
        ((Unk80311DB8Sub*)pObj->mpArr[i])->m34 = 0;
    }

    pObj->m35 = 0;
    pObj->m48 = 0;
    pObj->m34 = 0;
    pObj->mp8->v18();
    pObj->mp8->v0C();
    pObj->mp8->v20(pObj->m34 == 0);

    for (int i = 0; i < 10; i++) {
        fn_80312D0C((Unk80311DB8Sub*)pObj->mpArr[i]);
    }
}

/**
 * @brief Creates the life gauge effect and its segments
 *
 * @param pObj Object to fill
 * @param drawGroup Drawing group of the effect
 * @param kind Which set of effects to create
 */
extern "C" void fn_80312AF0(Unk80311DB8* pObj, u32 drawGroup, s32 kind) {
    pObj->m84 = kind;
    pObj->mp8 = (Unk80311DB8Part*)new RPSysEffect(lbl_803920E8 + 0x96, drawGroup, 0);

    for (int i = 0; i < 10; i++) {
        Unk80311DB8Sub* pSub = new Unk80311DB8Sub;
        pObj->mpArr[i] = pSub;
        pSub->init(drawGroup, kind);
    }
}
