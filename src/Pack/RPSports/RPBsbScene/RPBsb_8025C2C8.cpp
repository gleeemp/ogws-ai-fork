#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <nw4r/g3d.h>
#include <nw4r/math.h>
#include <revolution/MTX/mtx.h>

// Extern Functions
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_8025C0AC(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pVecA,
                            const nw4r::math::VEC3* pVecB, f32 ratio);
extern "C" void fn_801BEB18(nw4r::math::MTX34* pMtx);
extern "C" void fn_8026E8EC(Unk8026E8ECObj* pObj, int arg1, f32 arg2,
                            f32 arg3 = 0.0f);
extern "C" void fn_8026EA24(Unk8026E8ECObj* pObj, int arg1, f32 arg2,
                            f32 arg3 = 0.0f);
extern "C" f32 fn_801BEB1C(f32 arg);
extern "C" void fn_8026EB8C(Unk8026E8ECObj* pObj, f32 arg);
extern "C" void fn_802588A0(Unk803C591C* pObj, void* pArg, int arg2);
extern "C" void fn_8025AF38(Unk803C591C* pObj, void* pArg);
extern "C" RPGrpModel* fn_801C1444(RPSysKokeshi* pKokeshi);

/**
 * @brief Parameters of the table handler fn_8025E268
 *
 * The table at lbl_803C59C0 keeps this record at its last word; the handler
 * returns the ratio between the two bounds.
 *
 * TODO(fork): placeholder name; no symbol names the record.
 */
struct Unk8025E268 {
    u32 unk0; // at 0x0
    f32 unk4; // at 0x4
    f32 unk8; // at 0x8
    f32 unkC; // at 0xC
};

/**
 * @brief Parameters of the table handler fn_8025E280
 *
 * The table at lbl_803C59CC keeps this record at its last word; the handler
 * blends the two vectors by the ratio at 0x1C.
 *
 * TODO(fork): placeholder name; no symbol names the record.
 */
struct Unk8025E280Arg {
    u32 unk00;                 // at 0x0
    nw4r::math::VEC3 mVec04;   // at 0x4
    nw4r::math::VEC3 mVec10;   // at 0x10
    f32 mRatio;                // at 0x1C
};


extern "C" void fn_8025E290(u8* pObj) {
    fn_801C48F4(pObj, pObj + 0x248);
}

extern "C" void fn_8025DE74(u8* pObj) {
    fn_801C48F4(pObj, pObj + 0x168);
}

extern "C" u32 fn_8025E298(Unk803C591C* pObj, int index) {
    return pObj->mUnk4D0[index];
}

extern "C" void fn_8025E280(nw4r::math::VEC3* pOut, Unk8025E280Arg* pArg) {
    fn_8025C0AC(pOut, &pArg->mVec04, &pArg->mVec10, pArg->mRatio);
}

extern "C" void fn_8025D1B0(Unk803C591C* pObj) {
    pObj->mUnk278 = 0.0f;
    pObj->mUnk120 = 0.0f;
    fn_801BEB18(&pObj->mMtx400);
}

extern "C" void fn_801BEFC4(nw4r::math::MTX34* pOut, const nw4r::math::MTX34* pA,
                            const nw4r::math::MTX34* pB, f32 f);
extern "C" void fn_802734E0(RPBsbSoundObject* pObj, int arg1, f32 arg2, int arg3);
extern const f32 lbl_804BE04C;
extern f32 lbl_804BE034;
extern const f32 lbl_804C3430;
extern const f32 lbl_804C344C;
extern const f32 lbl_804C348C;



extern "C" void fn_8025CF68(Unk803C591C* pObj) {
    fn_801BEB18(&pObj->mMtx400);
    pObj->mUnk11C = 0;
    pObj->mUnk283 = 1;
}

extern "C" void fn_8025E2A8(Unk803C591C* pObj, s32 value) {
    for (int i = 0; i < 3; i++) {
        if (pObj->mUnk4D0[i] < 0) {
            pObj->mUnk4D0[i] = value;
            return;
        }
    }

    pObj->mUnk4D0[0] = pObj->mUnk4D0[1];
    pObj->mUnk4D0[1] = pObj->mUnk4D0[2];
    pObj->mUnk4D0[2] = value;
}

extern "C" bool fn_8025E2F8(Unk803C591C* pObj) {
    nw4r::math::VEC3 pos;

    pos.x = pObj->mVec2B8.x;
    pos.y = pObj->mVec2B8.y;
    pos.z = pObj->mVec2B8.z;

    if (pos.x > -0.7f && pos.x < 0.7f && pos.y > -0.5f && pos.y < 0.2f && pos.z < 0.0f) {
        return true;
    }

    return false;
}

extern "C" void fn_8025AE38(nw4r::math::VEC3* pOut, Unk803C591C* pObj);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_801BF3E8(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA, nw4r::math::VEC3* pB);
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA, nw4r::math::VEC3* pB);
extern "C" void fn_801BF32C(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pVec, f32 f);
extern "C" void fn_801BF308(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA, nw4r::math::VEC3* pB);
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut, const void* pMtx, s32 idx);
extern f32 lbl_804BE008;
extern f32 lbl_804BE00C;
extern f32 lbl_804BE010;
extern f32 lbl_804BE068;
extern f32 lbl_804BE06C;
extern const f32 lbl_804BE070;

/**
 * @brief Drives a range target's aim state for one frame
 *
 * The aim direction is the difference between the avatar's position
 * (fn_80258978) and the shot vector taken from the object's matrix at 0x7C,
 * with a second vector (fn_8025AE38) as the origin used to place the crosshair
 * at 0x4E0. The state at 0x11C runs 0 (place the crosshair) -> 1 (wait) ->
 * 2 (hold) -> 3 (follow the avatar), each on its own timer at 0x120.
 *
 * @param pObj Object
 */
// TODO(fork): 97.36% scheduling: case 3 loads the 0xE8 vector before mwcc loads
// the 0.0 bound; every other difference is a register name.
extern "C" void fn_8025C2C8(Unk803C591C* pObj) {
    nw4r::math::VEC3 vB0;  // at 0xb0
    nw4r::math::VEC3 vA4;  // at 0xa4
    nw4r::math::VEC3 v98;  // at 0x98
    nw4r::math::VEC3 v8C;  // at 0x8c
    nw4r::math::VEC3 v80;  // at 0x80
    nw4r::math::VEC3 v74;  // at 0x74
    nw4r::math::VEC3 v68;  // at 0x68
    nw4r::math::VEC3 v5C;  // at 0x5c
    nw4r::math::VEC3 v50;  // at 0x50
    nw4r::math::VEC3 v44;  // at 0x44
    nw4r::math::VEC3 v38;  // at 0x38
    nw4r::math::VEC3 v2C;  // at 0x2c
    nw4r::math::VEC3 v20;  // at 0x20
    nw4r::math::VEC3 v14;  // at 0x14
    nw4r::math::VEC3 v8;   // at 0x8

    fn_80258978(&vB0, pObj);
    fn_801BEC2C(&vA4, &pObj->mMtx7C, 2);
    fn_8025AE38(&v80, pObj);

    f32 f31 = lbl_804BE06C;

    fn_801BF32C(&v38, &vA4, 20.0f);
    fn_801BF308(&v2C, &vB0, &v38);

    v98.x = v2C.x;
    v98.z = v2C.z;
    v98.y = 14.0f;

    v74.x = 1.0f;
    v74.y = 0.0f;
    v74.z = 1.0f;

    fn_801BF3E8(&v20, &vB0, &v74);
    v68 = v20;

    v5C.x = pObj->mVecE8.x;
    v5C.y = pObj->mVecE8.y;
    v5C.z = pObj->mVecE8.z;
    v5C.y = 0.0f;

    fn_801BF1CC(&v50, &v68, &v5C);

    f32 mag = nw4r::math::VEC3Len(&v50);
    if (nw4r::math::VEC3Dot(&v50, &v74) < 0.0f) {
        mag *= -1.0f;
    }

    if (pObj->mUnk11C == 1 && mag > lbl_804BE008 && pObj->mUnk4EC == 0) {
        pObj->mUnk11C = 2;
        pObj->mUnk120 = fn_801BEB1C(lbl_804BE00C);
    }

    switch (pObj->mUnk11C) {
    case 0:
        v8C.x = fn_801BEB1C(lbl_804BE068) - 0.5f * lbl_804BE068;
        v8C.y = fn_801BEB1C(lbl_804BE068) - 0.5f * lbl_804BE068;
        v8C.z = fn_801BEB1C(lbl_804BE068) - 0.5f * lbl_804BE068;
        fn_801BF308(&v14, &v98, &v8C);
        pObj->mUnk4E0 = v14.x;
        pObj->mUnk4E4 = v14.y;
        pObj->mUnk4E8 = v14.z;
        pObj->mUnk120 = 30.0f + fn_801BEB1C(90.0f);
        pObj->mUnk11C++;
        break;

    case 1:
        pObj->mUnk120 -= 1.0f;
        if (pObj->mUnk120 < 0.0f) {
            pObj->mUnk11C = 0;
        }
        break;

    case 2:
        pObj->mUnk120 -= 1.0f;
        if (pObj->mUnk120 < 0.0f) {
            f32 value = lbl_804BE010 + fn_801BEB1C(30.0f);
            pObj->mUnk4EC = 1;
            pObj->mUnk11C = 3;
            pObj->mUnk120 = value;
        }
        break;

    case 3:
        pObj->mUnk4E0 = pObj->mVecE8.x;
        pObj->mUnk4E4 = pObj->mVecE8.y;
        pObj->mUnk4E8 = pObj->mVecE8.z;
        pObj->mUnk120 -= 1.0f;
        f31 = lbl_804BE070;
        if (pObj->mUnk120 < 0.0f) {
            pObj->mUnk11C = 0;
        }
        break;
    }

    fn_8025C0AC(&v8, &v80, (nw4r::math::VEC3*)&pObj->mUnk4E0, f31);
    v44 = v8;
    pObj->mVec148.x = v44.x;
    pObj->mVec148.y = v44.y;
    pObj->mVec148.z = v44.z;
}

extern "C" void fn_8025C5E4(Unk803C591C* pObj) {
    f32 value = fn_801BEB1C(1.0f);

    pObj->mpUnk48->mUnk0C = value + 0.5f;
    fn_8026EB8C(pObj->mpUnk48, pObj->mUnk118);
    fn_8026E8EC(pObj->mpUnk48, 6, 10.0f, 0.0f);
    pObj->mUnk287 = 0;
    pObj->mUnk4EC = 0;
    pObj->mUnk124 = 1;
    pObj->mUnk120 = 0.0f;
    pObj->mUnk11C = 0;
}

extern "C" void fn_8025DE7C(Unk803C591C* pObj) {
    nw4r::math::MTX34 mtx;

    fn_8025AF38(pObj, &mtx);

    RPGrpModel* pModel = pObj->mpKokeshi->GetNigaoeModel();
    nw4r::g3d::ScnObj* pScn = pModel->GetScnObj();
    if (pScn != NULL) {
        pScn->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }
    pModel->Calc();

    pModel = fn_801C1444(pObj->mpKokeshi);
    pScn = pModel->GetScnObj();
    if (pScn != NULL) {
        pScn->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &pObj->mMtx310);
    }
    pModel->Calc();
}

extern "C" void fn_8025D750(Unk803C591C* pObj) {
    f32 zero = 0.0f;

    pObj->mUnk120 = zero;
    pObj->mUnk11C = 0;
    pObj->mUnk460 = zero;
    pObj->mUnk285 = 1;
    fn_8026EA24(pObj->mpUnk48, 4, 5.0f, zero);
    pObj->mpKokeshi->GetBodyModel()->GetWorldMtx((u16)pObj->mUnkF8,
                                                 &pObj->mMtx430);
    fn_802588A0(pObj, &pObj->mMtx430, 0);
}

extern "C" f32 fn_8025E268(Unk8025E268* pObj) {
    f32 hi = pObj->unk8;
    f32 lo = pObj->unk4;
    f32 scale = pObj->unkC;
    return (hi - lo) * scale + lo;
}

extern const f32 lbl_804BE058;
extern const f32 lbl_804BE05C;
extern f32 lbl_804BDFD0;
extern "C" void fn_8025ABEC(nw4r::math::VEC3* pOut, void* pObj);

extern f32 lbl_804BDFE0;
extern "C" void fn_8025CB9C(Unk803C591C* pObj) {
    f32 zero = 0.0f;

    pObj->mUnk283 = 0;
    pObj->mUnk278 = zero;
    pObj->mUnk120 = zero;
    pObj->mpUnk48->mUnk0C = 1.0f;
    fn_8026EA24(pObj->mpUnk48, 1, lbl_804BDFE0, zero);
}

extern f32 lbl_804BDFFC;
extern "C" void fn_8025D404(Unk803C591C* pObj) {
    f32 zero = 0.0f;

    pObj->mUnk120 = zero;
    pObj->mUnk11C = 0;
    pObj->mUnk460 = 1.0f;
    pObj->mUnk285 = 0;
    fn_8026E8EC(pObj->mpUnk48, 3, lbl_804BDFFC, zero);
}

extern "C" void fn_80258A74(void* pObj);
extern "C" void fn_802587B8(void* pObj);
extern "C" void fn_80258790(void* pObj);
extern "C" f32 lbl_804BE018;

extern "C" void fn_8025E364(Unk803C591C* pObj) {
    fn_80258A74(pObj);

    pObj->unk3C();
    pObj->unk40();

    Mtx mtx;
    PSMTXConcat(pObj->mMtx310, pObj->mMtx370, mtx);

    Unk8025C2A8* pDraw = pObj->mpDraw2A8;
    for (s32 i = 0; i < 12; i++) {
        pDraw->mMtx.a[i] = ((f32*)mtx)[i];
    }

    pObj->mpDraw2A8->unk18();

    if (pObj->mUnkF4 != 0) {
        fn_802587B8(pObj);

        if (pObj->mUnk287 != 0) {
            fn_80258790(pObj);
            pObj->mpDraw2A8->unk1C();
        }
    }

    nw4r::math::VEC3 pos;
    fn_80258978(&pos, pObj);
    pObj->mpSound5C->unk48(&pos);

    nw4r::math::VEC3 out;
    fn_8025C0AC(&out, &pObj->mVec2D0, &pObj->mVec2C4, lbl_804BE018);
    pObj->mVec2D0.x = out.x;
    pObj->mVec2D0.y = out.y;
    pObj->mVec2D0.z = out.z;
}

// TODO(fork): 88.58% scheduling: retail loads the zero constant once for 0x4B4/0x4C8
// and the two globals early; ours reloads them at each store.
extern "C" void fn_8025C934(Unk803C591C* pObj) {
    nw4r::math::VEC3 v;

    pObj->mUnk283 = 0;
    f32 a = pObj->mUnk29C;
    pObj->mUnk278 = 0.0f;
    pObj->mpUnk48->mUnk0C = a;
    fn_8026EA24(pObj->mpUnk48, 2, pObj->mUnk290, pObj->mUnk294);
    fn_8025ABEC(&v, pObj);
    pObj->mUnk49C = pObj->mUnk4A8;
    pObj->mUnk4A4 = pObj->mUnk4B0;
    pObj->mUnk4A0 = pObj->mUnk4AC;
    pObj->mUnk4A8 = v.x;
    pObj->mUnk4AC = v.y;
    pObj->mUnk4B0 = v.z;
    pObj->mUnk4B4 = 0.0f;
    pObj->mUnk4B8 = lbl_804BE058;
    pObj->mUnk4C0 = pObj->mUnk4C4;
    pObj->mUnk4C4 = lbl_804BDFD0;
    pObj->mUnk4C8 = 0.0f;
    pObj->mUnk4CC = lbl_804BE05C;
}

extern "C" void fn_8025C188(nw4r::math::VEC3* pOut, void* pObj, nw4r::math::VEC3* pVec, f32 f);
extern "C" void fn_8025BF00(void* pThis, nw4r::math::VEC3* pVec, f32 f1, f32 f2, f32 f3, int arg4, int arg5);
extern "C" void fn_801BF308(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA, nw4r::math::VEC3* pB);
extern "C" void fn_801BF32C(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pVec, f32 f);
extern "C" int fn_8026E8D4(void* pObj);
extern nw4r::math::VEC3 lbl_804A69FC;
extern const f32 lbl_804C3430;
extern const f32 lbl_804C3448;
extern const f32 lbl_804C344C;
extern const f32 lbl_804C348C;
extern f32 lbl_804BDFE4;
extern f32 lbl_804BDFE8;
extern f32 lbl_804BDFB4;
extern f32 lbl_804BDFB8;
extern f32 lbl_804BE060;
extern f32 lbl_804BE064;
extern const f32 lbl_804BE038;
extern f32 lbl_804BE034;
extern f32 lbl_804BE050;
extern f32 lbl_804BE054;
extern f32 lbl_804BE0C8;

/**
 * @brief Callback object the target keeps at 0x50 (vtable pointer at 0x0)
 *
 * TODO(fork): placeholder name; fn_8025C664 asks it for the vector of an
 * index (0x24) and fn_8025D7D8 calls the slots at 0x28, 0x34 and 0x40.
 */
struct UnkD7D8Cb {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(nw4r::math::VEC3* pVec);
    virtual nw4r::math::VEC3 v9(int arg);
    virtual void v10();
    virtual f32 v11(f32 f);
    virtual void v12();
    virtual void v13();
    virtual f32 v14(f32 f);
};

// TODO(fork): 96.07% registers: the 0x490 clamp result and the alpha product still take different FPRs than retail (f4 for 0x490).
extern "C" void fn_8025CFA8(Unk803C591C* pObj) {
    f32 dt = pObj->mUnk118;
    f32 t = pObj->mUnk120 + dt;

    f32 ratio = t / lbl_804BE04C;
    pObj->mUnk120 = t;
    if (lbl_804C344C < ratio) {
        ratio = lbl_804C344C;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    nw4r::math::MTX34 mtx;
    fn_801BEFC4(&mtx, &pObj->mMtx3A0, &pObj->mMtx400, ratio);
    for (int i = 0; i < 12; i++) {
        ((f32*)&pObj->mMtx3D0)[i] = ((f32*)&mtx)[i];
    }

    pObj->mUnk4B4 += pObj->mUnk4B8 * dt;
    f32 b4 = pObj->mUnk4B4;
    if (b4 > lbl_804C344C) {
        b4 = lbl_804C344C;
    } else if (b4 < 0.0f) {
        b4 = 0.0f;
    }
    pObj->mUnk4B4 = b4;
    pObj->mUnk490 += pObj->mUnk494 * dt;
    f32 v90 = pObj->mUnk490;
    if (v90 > lbl_804C344C) {
        v90 = lbl_804C344C;
    } else if (v90 < 0.0f) {
        v90 = 0.0f;
    }
    pObj->mUnk490 = v90;

    pObj->mUnk278 += dt;
    f32 alpha = lbl_804BE034 * pObj->mUnk278;
    if (alpha > lbl_804C348C) {
        alpha = lbl_804C348C;
    } else if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    int alphaI = (int)alpha;

    Unk8025C2A8Color* pColor = pObj->mpDraw2A8->mpColor;
    if (pColor != NULL) {
        pColor->unk50(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    if (pObj->mUnk120 >= lbl_804BE04C) {
        if (pObj->mUnkF4 != 0) {
            fn_802734E0(pObj->mpSound5C, 0x18, lbl_804C344C, 0);
        }
        fn_801C48F4(pObj, (u8*)pObj + 0x1e8);
    }
}

// TODO(fork): 98.36% registers: the 0x490 clamp result lands in f1 where retail keeps it in f4.
extern "C" void fn_8025C664(Unk803C591C* pObj) {
    nw4r::math::VEC3 buf5C = ((UnkD7D8Cb*)pObj->mpUnk50)->v9(0);
    nw4r::math::VEC3 vec50;
    nw4r::math::VEC3 out44;
    nw4r::math::VEC3 out38;
    nw4r::math::VEC3 out2C;
    nw4r::math::VEC3 out20;
    nw4r::math::VEC3 v14;
    nw4r::math::VEC3 v8;

    f32 dt = pObj->mUnk118;
    fn_8025C188(&out44, pObj, &buf5C, dt);
    vec50 = out44;

    f32 f30 = 0.0f;
    f32 t = pObj->mpUnk48->mUnk10;
    if (t >= lbl_804BDFE4) {
        f32 scale = (t - lbl_804BDFE4) / lbl_804BDFE8;
        if (scale > lbl_804C344C) {
            scale = lbl_804C344C;
        } else if (scale < 0.0f) {
            scale = 0.0f;
        }
        f30 = scale;
    }

    fn_8025BF00(pObj, &buf5C, dt,
                (lbl_804BDFB4 - lbl_804BE060) * f30 + lbl_804BE060,
                (lbl_804BDFB8 - lbl_804BE064) * f30 + lbl_804BE064, 1, -1);

    fn_801BF308(&out38, &lbl_804A69FC, &vec50);
    fn_801BF32C(&out2C, &out38, f30);

    vec50 = out2C;
    v8 = out2C;

    if (pObj->mUnkF5 != 0) {
        v8.x = v8.x * lbl_804C3448;
    }

    v14.x = pObj->mMtx3D0.m[0][3];
    v14.y = pObj->mMtx3D0.m[1][3];
    v14.z = pObj->mMtx3D0.m[2][3];
    fn_8025C0AC(&out20, &v14, &v8, lbl_804C344C);

    v8 = out20;
    pObj->mMtx3D0.m[0][3] = v8.x;
    pObj->mMtx3D0.m[1][3] = v8.y;
    pObj->mMtx3D0.m[2][3] = v8.z;

    pObj->mUnk4B4 += pObj->mUnk4B8 * dt;
    f32 b4 = pObj->mUnk4B4;
    if (b4 > lbl_804C344C) {
        b4 = lbl_804C344C;
    } else if (b4 < 0.0f) {
        b4 = 0.0f;
    }
    pObj->mUnk4B4 = b4;
    pObj->mUnk490 += pObj->mUnk494 * dt;
    f32 v90 = pObj->mUnk490;
    if (v90 > lbl_804C344C) {
        v90 = lbl_804C344C;
    } else if (v90 < 0.0f) {
        v90 = 0.0f;
    }
    pObj->mUnk490 = v90;

    pObj->mUnk278 += dt;
    f32 alpha = lbl_804C348C - lbl_804BE038 * pObj->mUnk278;
    if (alpha > lbl_804C348C) {
        alpha = lbl_804C348C;
    } else if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    int alphaI = (int)alpha;

    Unk8025C2A8Color* pColor = pObj->mpDraw2A8->mpColor;
    if (pColor != NULL) {
        pColor->unk50(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    if (fn_8026E8D4(pObj->mpUnk48) != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x168);
    }
}

struct Unk8025C54 {
    u8 unk0[0x8]; // at 0x0
    void* unk8;   // at 0x8
};

extern "C" void fn_80254AD0(nw4r::math::VEC3* pOut, void* pArg);

// TODO(fork): 93.24% registers: the clamp stores and the float registers still differ; retail
// keeps the 0x4B4/0x490 values in f3/f4 across the branches.
extern "C" void fn_8025C9F4(Unk803C591C* pObj) {
    f32 dt = pObj->mUnk118;

    pObj->mUnk4B4 += pObj->mUnk4B8 * dt;
    f32 b4 = pObj->mUnk4B4;
    if (b4 > lbl_804C344C) {
        b4 = lbl_804C344C;
    } else if (b4 < 0.0f) {
        b4 = 0.0f;
    }
    pObj->mUnk4B4 = b4;
    pObj->mUnk490 += pObj->mUnk494 * dt;
    f32 v90 = pObj->mUnk490;
    if (v90 > lbl_804C344C) {
        v90 = lbl_804C344C;
    } else if (v90 < 0.0f) {
        v90 = 0.0f;
    }
    pObj->mUnk278 += dt;
    f32 alpha = lbl_804C348C - lbl_804BE038 * pObj->mUnk278;
    pObj->mUnk490 = v90;
    if (alpha > lbl_804C348C) {
        alpha = lbl_804C348C;
    } else if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    int alphaI = (int)alpha;

    Unk8025C2A8Color* pColor = pObj->mpDraw2A8->mpColor;
    if (pColor != NULL) {
        pColor->unk50(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    pObj->mUnk120 += dt;
    if (pObj->mUnk120 > pObj->mUnk298) {
        goto call;
    }
    if (pObj->mpUnk54 != NULL) {
        nw4r::math::VEC3 v;
        fn_80254AD0(&v, ((Unk8025C54*)pObj->mpUnk54)->unk8);
        bool hit;
        if (v.x < lbl_804BE0C8 || v.z < lbl_804BE0C8) {
            hit = true;
        } else {
            hit = false;
        }
        if (hit) {
            goto call;
        }
    }
    if (pObj->mpUnk54 == NULL) {
        return;
    }
    if (((u8*)((Unk8025C54*)pObj->mpUnk54)->unk8)[0xAB] == 0) {
        return;
    }
call:
    fn_801C48F4(pObj, (u8*)pObj + 0x228);
}

extern "C" void fn_801BEDCC(nw4r::math::VEC3* pOut, void* pA, void* pB, f32 t, int r0, int r1, int r2);
extern u8 lbl_804A6BB8[];
extern f32 lbl_804A69B4[3];
extern const f32 lbl_804C3440;
extern const f32 lbl_804C3490;

// TODO(fork): 98.18% registers: the frame time and the 0x490 clamp value take f4/f1 where
// retail keeps them in f5/f4, and the hit flag's false block sits before the compares.
extern "C" void fn_8025CBCC(Unk803C591C* pObj) {
    f32 b4;
    f32 v90;
    f32 dt = pObj->mUnk118;
    f32 alpha;
    int alphaI;
    nw4r::math::VEC3 v;

    {
        pObj->mUnk4B4 += pObj->mUnk4B8 * dt;
        b4 = pObj->mUnk4B4;
        if (b4 > lbl_804C344C) {
            b4 = lbl_804C344C;
        } else if (b4 < 0.0f) {
            b4 = 0.0f;
        }
        pObj->mUnk4B4 = b4;

        pObj->mUnk490 += pObj->mUnk494 * dt;
        v90 = pObj->mUnk490;
        if (v90 > lbl_804C344C) {
            v90 = lbl_804C344C;
        } else if (v90 < 0.0f) {
            v90 = 0.0f;
        }
        pObj->mUnk490 = v90;

        pObj->mUnk278 += dt;
        alpha = lbl_804BE034 * pObj->mUnk278;
        if (alpha > lbl_804C348C) {
            alpha = lbl_804C348C;
        } else if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        alphaI = (int)alpha;
    }

    Unk8025C2A8Color* pColor = pObj->mpDraw2A8->mpColor;
    if (pColor != NULL) {
        pColor->unk50(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    f32 t = pObj->mpUnk48->mUnk10;
    if (t > lbl_804BE054) {
        pObj->mpUnk48->mUnk0C = lbl_804C344C;
    }

    if (t >= lbl_804C3440 && t < lbl_804C3490) {
        int index = (int)t;
        f32 frac = t - (f32)index;
        f32 mtx[12];

        fn_801BEDCC((nw4r::math::VEC3*)mtx, lbl_804A6BB8 + index * 0x30, lbl_804A6BB8 + (index + 1) * 0x30, frac,
                    0, 1, 2);

        for (int i = 0; i < 12; i++) {
            pObj->mMtx430.a[i] = mtx[i];
        }

        if (pObj->mUnkF5 != 0) {
            f32 tmp0 = pObj->mMtx430.a[0];
            f32 tmp1 = pObj->mMtx430.a[1];
            f32 tmp2 = pObj->mMtx430.a[2];
            f32 tmp3 = pObj->mMtx430.a[3];
            pObj->mMtx430.a[0] = pObj->mMtx430.a[8];
            pObj->mMtx430.a[8] = tmp0;
            pObj->mMtx430.a[1] = pObj->mMtx430.a[9];
            pObj->mMtx430.a[9] = tmp1;
            pObj->mMtx430.a[2] = pObj->mMtx430.a[10];
            pObj->mMtx430.a[10] = tmp2;
            pObj->mMtx430.a[3] = pObj->mMtx430.a[11];
            pObj->mMtx430.a[11] = tmp3;
            fn_802588A0(pObj, pObj->mMtx430, 0);
        }
        pObj->mUnk460 = lbl_804C344C;
    } else {
        pObj->mUnk460 = 0.0f;
    }

    switch (pObj->mUnk11C) {
    case 0:
        if (pObj->mUnk278 > lbl_804BE050) {
            pObj->mUnk478 = pObj->mUnk484;
            pObj->mUnk47C = pObj->mUnk488;
            pObj->mUnk480 = pObj->mUnk48C;
            pObj->mUnk484 = lbl_804A69B4[0];
            pObj->mUnk488 = lbl_804A69B4[1];
            pObj->mUnk48C = lbl_804A69B4[2];
            pObj->mUnk490 = 0.0f;
            pObj->mUnk11C++;
        }
        break;

    case 1:
        if (pObj->mUnk278 > pObj->mUnk28C) {
            if (pObj->mUnk282 && pObj->mUnk281) {
                bool hit;
                if (pObj->mpUnk54 != NULL) {
                    fn_80254AD0(&v, ((Unk8025C54*)pObj->mpUnk54)->unk8);
                    hit = v.x < lbl_804BE0C8 || v.z < lbl_804BE0C8;
                } else {
                    hit = false;
                }
                if (hit) {
                    fn_801C48F4(pObj, (u8*)pObj + 0x228);
                } else {
                    fn_801C48F4(pObj, (u8*)pObj + 0x208);
                }
            } else {
                fn_801C48F4(pObj, (u8*)pObj + 0x228);
            }
            pObj->mVec2B8.x = 0.0f;
            pObj->mVec2B8.y = lbl_804C3448;
            pObj->mVec2B8.z = 0.0f;
        }
        break;
    }
}

/**
 * @brief View of the avatar's body model, whose vtable pointer sits at 0x44
 *
 * TODO(fork): placeholder. The class is RPGrpModel and the slot at 0x3C is its
 * GetWorldMtx(u16 idx, MTX34* pMtx); fn_8025D1C4 and fn_8025D430 reach it with
 * the index only, and the typed call (pObj->mpKokeshi->GetBodyModel()
 * ->GetWorldMtx(idx, &mtx)) costs both functions an instruction and 0.2 points,
 * so these two sites keep the one-argument view until the functions close.
 */
class RPGrpModelMtxView {
public:
    char unk00[0x44]; // at 0x0 (the vtable pointer is at 0x44)

    virtual void unk08(); // at 0x08
    virtual void unk0C(); // at 0x0C
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
    virtual void unk28(); // at 0x28
    virtual void unk2C(); // at 0x2C
    virtual void unk30(); // at 0x30
    virtual void unk34(); // at 0x34
    virtual void unk38(); // at 0x38
    virtual void unk3C(u16 idx, nw4r::math::MTX34* pMtx); // at 0x3C
};

extern "C" void fn_8025C1D0(nw4r::math::VEC3* pOut, void* pObj, f32 f);
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut, const void* pMtx, s32 idx);
nw4r::math::VEC3 lbl_804A6EDC;
extern f32 lbl_804BDF70;
extern f32 lbl_804BDFB4;
extern f32 lbl_804BDFB8;

extern "C" void fn_8025D1C4(Unk803C591C* pObj) {
    nw4r::math::MTX34 mtx;  // at 0x80
    nw4r::math::VEC3 v74;   // at 0x74
    nw4r::math::VEC3 v68;   // at 0x68
    nw4r::math::VEC3 v5c;   // at 0x5c
    nw4r::math::VEC3 v50;   // at 0x50
    nw4r::math::VEC3 v44;   // at 0x44
    nw4r::math::VEC3 v38;   // at 0x38
    nw4r::math::VEC3 v2c;   // at 0x2c
    nw4r::math::VEC3 v20;   // at 0x20
    nw4r::math::VEC3 v14;   // at 0x14
    nw4r::math::VEC3 v8;    // at 0x8

    f32 pitch = pObj->mUnk268;
    f32 dt = pObj->mUnk118;

    fn_8025C1D0(&v74, pObj, pitch);
    fn_8025BF00(pObj, &v74, dt, lbl_804BDFB4, lbl_804BDFB8, 1, -1);
    fn_8025C188(&v44, pObj, &v74, dt);

    v68 = v44;
    fn_801BF308(&v38, &lbl_804A69FC, &v68);
    v8 = v38;
    f32 rate = lbl_804BDF70;
    if (pObj->mUnkF5 != 0) {
        v8.x = v8.x * lbl_804C3448;
    }

    v14.x = pObj->mMtx3D0.m[0][3];
    v14.y = pObj->mMtx3D0.m[1][3];
    v14.z = pObj->mMtx3D0.m[2][3];
    fn_8025C0AC(&v20, &v14, &v8, rate);

    v8 = v20;
    pObj->mMtx3D0.m[0][3] = v8.x;
    pObj->mMtx3D0.m[1][3] = v8.y;
    pObj->mMtx3D0.m[2][3] = v8.z;

    RPGrpModelMtxView* pModel = (RPGrpModelMtxView*)pObj->mpKokeshi->GetBodyModel();
    pModel->unk3C((u16)pObj->mUnkF8, &mtx);

    v5c = lbl_804A6EDC;
    if (pObj->mUnkF5 != 0) {
        f32 tmp = v5c.x;
        v5c.x = v5c.z;
        v5c.z = tmp;
    }

    fn_801BEC2C(&v2c, &mtx, 3);
    fn_801BF308(&v50, &v2c, &v5c);

    pObj->mMtx430.m[0][3] = v50.x;
    pObj->mMtx430.m[1][3] = v50.y;
    pObj->mMtx430.m[2][3] = v50.z;

    switch (pObj->mUnk11C) {
    case 0:
        f32 step = lbl_804C344C / lbl_804BDFFC;
        pObj->mUnk460 -= step * dt;
        if (pObj->mUnk120 > lbl_804BDFFC) {
            fn_801C48F4(pObj, (u8*)pObj + 0x168);
        }
        break;
    }

    f32 value = pObj->mUnk460;
    if (value > lbl_804C344C) {
        value = lbl_804C344C;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    pObj->mUnk460 = value;
    pObj->mUnk120 += dt;
}

extern "C" void fn_8025BD6C(void* pThis, nw4r::math::VEC3* pVec, f32 f1, f32 f2, f32 f3);
extern "C" void fn_8025C13C(nw4r::math::VEC3* pOut, void* pObj, nw4r::math::VEC3* pVec, f32 f);
extern f32 lbl_804BE000;
extern f32 lbl_804BE004;
extern f32 lbl_804BDFF4;
extern f32 lbl_804BDFF8;
extern f32 lbl_804BE07C;
extern f32 lbl_804BF7BC;
extern const f32 lbl_804C3444;

extern "C" void fn_8025D430(Unk803C591C* pObj) {
    nw4r::math::MTX34 mtx;  // at 0x80
    nw4r::math::VEC3 v74;   // at 0x74
    nw4r::math::VEC3 v68;   // at 0x68
    nw4r::math::VEC3 v5c;   // at 0x5c
    nw4r::math::VEC3 v50;   // at 0x50
    nw4r::math::VEC3 v44;   // at 0x44
    nw4r::math::VEC3 v38;   // at 0x38
    nw4r::math::VEC3 v2c;   // at 0x2c
    nw4r::math::VEC3 v20;   // at 0x20
    nw4r::math::VEC3 v14;   // at 0x14
    nw4r::math::VEC3 v8;    // at 0x8

    f32 pitch = pObj->mUnk268;
    f32 dt = pObj->mUnk118;

    fn_8025C1D0(&v74, pObj, pitch);
    fn_8025BD6C(pObj, &v74, dt, lbl_804BE000, lbl_804BE004);
    fn_8025C13C(&v44, pObj, &v74, dt);

    v68 = v44;
    fn_801BF308(&v38, &lbl_804A69FC, &v68);
    v8 = v38;
    f32 rate = lbl_804BDF70;
    if (pObj->mUnkF5 != 0) {
        v8.x = v8.x * lbl_804C3448;
    }

    v14.x = pObj->mMtx3D0.m[0][3];
    v14.y = pObj->mMtx3D0.m[1][3];
    v14.z = pObj->mMtx3D0.m[2][3];
    fn_8025C0AC(&v20, &v14, &v8, rate);

    v8 = v20;
    pObj->mMtx3D0.m[0][3] = v8.x;
    pObj->mMtx3D0.m[1][3] = v8.y;
    pObj->mMtx3D0.m[2][3] = v8.z;

    RPGrpModelMtxView* pModel = (RPGrpModelMtxView*)pObj->mpKokeshi->GetBodyModel();
    pModel->unk3C((u16)pObj->mUnkF8, &mtx);

    v5c = lbl_804A6EDC;
    if (pObj->mUnkF5 != 0) {
        f32 tmp = v5c.x;
        v5c.x = v5c.z;
        v5c.z = tmp;
    }

    fn_801BEC2C(&v2c, &mtx, 3);
    fn_801BF308(&v50, &v2c, &v5c);

    pObj->mMtx430.m[0][3] = v50.x;
    pObj->mMtx430.m[1][3] = v50.y;
    pObj->mMtx430.m[2][3] = v50.z;

    switch (pObj->mUnk11C) {
    case 0:
        f32 step = lbl_804C344C / lbl_804BDFF4;
        pObj->mUnk460 += step * dt;
        if (pObj->mUnk120 > lbl_804BDFF4) {
            fn_8026EA24(pObj->mpUnk48, 5, lbl_804C3444, lbl_804C3430);
            pObj->mUnk460 = lbl_804C344C;
            pObj->mUnk120 = 0.0f;
            pObj->mUnk11C++;
        }
        break;

    case 1: {
        bool offTrack;
        if (pObj->mVec2B8.y < lbl_804BE07C || pObj->mVec2B8.z > lbl_804BF7BC) {
            offTrack = true;
        } else {
            offTrack = false;
        }

        if (offTrack) {
            pObj->mUnk120 = 0.0f;
            pObj->mUnk11C++;
        }
        break;
    }

    case 2:
        if (pObj->mUnk120 > lbl_804BDFF8) {
            fn_801C48F4(pObj, (u8*)pObj + 0x1a8);
        } else {
            bool offTrack;
            if (pObj->mVec2B8.y < lbl_804BE07C || pObj->mVec2B8.z > lbl_804BF7BC) {
                offTrack = true;
            } else {
                offTrack = false;
            }

            if (!offTrack) {
                pObj->mUnk11C = 1;
            }
        }
        break;
    }

    f32 value = pObj->mUnk460;
    if (value > lbl_804C344C) {
        value = lbl_804C344C;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    pObj->mUnk460 = value;
    pObj->mUnk120 += dt;
}

extern "C" void fn_802539B8(void* pObj, void* pArg);
extern "C" void fn_8025A694(nw4r::math::VEC3* pOut, void* pObj, f32* pArg);
extern "C" void fn_8025A80C(void* pObj, void* pArg);
extern f32 lbl_804BDF2C;
extern f32 lbl_804BDF48;
extern f32 lbl_804BDF84;
extern f32 lbl_804BDFCC;
extern f32 lbl_804BDFD0;
extern const f32 lbl_804BE044;
extern f32 lbl_804BE074;
extern f32 lbl_804BE078;
extern f32 lbl_804BF79C;
extern f32 lbl_804BF7B8;
extern const f32 lbl_804C3494;
extern const f32 lbl_804C3458;
extern const f32 lbl_804BE048;

// TODO(fork): 99.34% registers: retail loads 0x46C a second time for the in-range add and keeps
// the squared-length constants in f4/f5, ours reuses the first 0x46C load in f4; the flag also
// branches with the other one-bit test.
extern "C" void fn_8025D7D8(Unk803C591C* pObj) {
    nw4r::math::VEC3 v6c;   // at 0x6c
    nw4r::math::VEC3 v60;   // at 0x60
    nw4r::math::VEC3 v54;   // at 0x54
    nw4r::math::VEC3 v48;   // at 0x48
    nw4r::math::VEC3 v3c;   // at 0x3c
    nw4r::math::VEC3 v30;   // at 0x30
    nw4r::math::VEC3 v24;   // at 0x24
    nw4r::math::VEC3 v18;   // at 0x18
    nw4r::math::VEC3 vc;    // at 0xc
    f32 f8;     // at 0x8

    f32 dt = pObj->mUnk118;
    f32 t = pObj->mUnk268;
    UnkD7D8Cb* pCb = (UnkD7D8Cb*)pObj->mpUnk50;

    fn_8025C1D0(&v6c, pObj, t);
    fn_8025BF00(pObj, &v6c, dt, lbl_804BDFB4, lbl_804BDFB8, 1, -1);
    fn_8025C188(&v48, pObj, &v6c, dt);

    v60 = v48;
    fn_801BF308(&v3c, &lbl_804A69FC, &v60);
    vc = v3c;
    if (pObj->mUnkF5 != 0) {
        vc.x = vc.x * lbl_804C3448;
    }

    v18.x = pObj->mMtx3D0.m[0][3];
    v18.y = pObj->mMtx3D0.m[1][3];
    v18.z = pObj->mMtx3D0.m[2][3];
    fn_8025C0AC(&v24, &v18, &vc, lbl_804C344C);

    vc = v24;
    pObj->mMtx3D0.m[0][3] = vc.x;
    pObj->mMtx3D0.m[1][3] = vc.y;
    pObj->mMtx3D0.m[2][3] = vc.z;

    if (pObj->mUnk464 >= lbl_804C3430) {
        pObj->mUnk464 += dt;
        if (pObj->mUnk464 > lbl_804BE044) {
            if (pObj->mpUnk54 != NULL) {
                fn_802539B8((void*)pObj->mUnk2B0, pObj->mpUnk54);
                f8 = lbl_804C3430;
                fn_8025A694(&v30, pObj, &f8);
                pObj->mUnk468 = v30.x;
                pObj->mUnk46C = v30.y;
                pObj->mUnk470 = v30.z;
                f32 d = f8 * lbl_804BDFCC;
                if (d > lbl_804C3494) {
                    d = lbl_804C3494;
                } else if (d < lbl_804C3430) {
                    d = lbl_804C3430;
                }
                pObj->mUnk4C0 = lbl_804BDFD0;
                pObj->mUnk4C4 = d;
                pObj->mUnk464 = lbl_804C3448;
            }
        }
    }

    f32 alpha = lbl_804BE034 * lbl_804C3430;
    if (alpha > lbl_804C348C) {
        alpha = lbl_804C348C;
    } else if (alpha < lbl_804C3430) {
        alpha = lbl_804C3430;
    }
    int alphaI = (int)alpha;

    Unk8025C2A8Color* pColor = pObj->mpDraw2A8->mpColor;
    if (pColor != NULL) {
        pColor->unk50(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    if (lbl_804C3430 == t) {
        pObj->mUnk26C = pCb->v11(lbl_804BDF2C);
    }

    if (t >= pObj->mUnk26C) {
        f32 zero = lbl_804C3430;
        f32 len = lbl_804BDF2C;
        v54.x = zero;
        v54.y = zero;
        v54.z = len;
        pCb->v8(&v54);
        f32 d = pCb->v14(pObj->mUnk470 - pObj->mUnk468);

        pObj->mUnk4C8 = lbl_804C3430;
        pObj->mUnk4CC = lbl_804BE048;
        f32 len2 = pObj->mUnk468 * pObj->mUnk468 + pObj->mUnk46C * pObj->mUnk46C +
                   pObj->mUnk470 * pObj->mUnk470;
        bool hit = len2 <= lbl_804C3458;
        if (hit) {
            pObj->mUnk46C += d;
            fn_8025A80C(pObj, (u8*)pObj + 0x468);
        }

        pObj->mpUnk48->mUnk0C = lbl_804BDF84;
        fn_8026EA24(pObj->mpUnk48, 0, lbl_804BDF48, lbl_804BF79C);
        pObj->mUnk280 = 1;
        pObj->mUnk281 = 0;
        f32 one = lbl_804C344C;
        for (int i = 0; i < 12; i++) {
            pObj->mMtx3A0.a[i] = pObj->mMtx3D0.a[i];
        }
        if (pObj->mUnkF4 != 0) {
            fn_802734E0(pObj->mpSound5C, 4, one, pObj->mUnk108);
            fn_802734E0(pObj->mpSound5C, 5, one, pObj->mUnk108);
        }
        fn_801C48F4(pObj, (u8*)pObj + 0x1c8);
    } else if (pObj->mUnk284 != 0) {
        bool inBox;
        if (__fabs(pObj->mVec2B8.x) < lbl_804BE074 && pObj->mVec2B8.y > lbl_804BE078 &&
            pObj->mVec2B8.z < lbl_804BF7B8) {
            inBox = true;
        } else {
            inBox = false;
        }
        if (inBox) {
            fn_801C48F4(pObj, (u8*)pObj + 0x188);
        }
    }
}

extern "C" void fn_8025967C(Unk803C591C* pObj, f32 value);
extern "C" void fn_80258CF8(Unk803C591C* pObj, f32 value);
extern "C" void fn_80259164(Unk803C591C* pObj, const f32* pScale, void* pMtx);
extern "C" void fn_802590E0(Unk803C591C* pObj, f32 value);
extern "C" int fn_8025B2C0(Unk803C591C* pObj, f32 value);
extern "C" void fn_80254AAC(u8* pObj);
extern "C" void fn_8025DF10(Unk803C591C* pObj, f32 value);
extern f32 lbl_804BE0C0;

/**
 * @brief View of the shared static block based at lbl_804A69A8
 */
struct Unk804A69A8 {
    u8 pad_00[0xC];          // at 0x0
    f32 vec0C[3];            // at 0xC
    u8 pad_18[0x24 - 0x18];   // at 0x18
    f32 vec24[3];            // at 0x24
    u8 pad_30[0x54 - 0x30];   // at 0x30
    nw4r::math::VEC3 vec54;   // at 0x54
    u8 pad_60[0x138 - 0x60];  // at 0x60
    nw4r::math::MTX34 mtx138;            // at 0x138
    nw4r::math::MTX34 mtx168;            // at 0x168
    u8 pad_198[0x588 - 0x198]; // at 0x198
    u8 chain588[0xC];         // at 0x588
    f32 vec594[3];           // at 0x594
    u8 chain5A0[0xC];         // at 0x5A0
    f32 vec5AC[3];           // at 0x5AC
    u8 chain5B8[0xC];         // at 0x5B8
    f32 vec5C4[3];           // at 0x5C4
};
extern "C" Unk804A69A8 lbl_804A69A8;

extern "C" void fn_8025ABEC(nw4r::math::VEC3* pOut, void* pObj);
extern "C" void fn_801BF088(Quaternion* pOut, nw4r::math::VEC3* pA, nw4r::math::VEC3* pB);
extern "C" void fn_801BEB14(nw4r::math::MTX34* pMtx, Quaternion* pQuat);
extern "C" void fn_801BEAF4(nw4r::math::MTX34* pMtx, f32* pVec, f32 angle);
extern "C" void fn_801BF308(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA, nw4r::math::VEC3* pB);
extern f32 lbl_804BE040;
extern f32 lbl_804BE03C;

/**
 * @brief Updates the object's timers and state for a frame
 *
 * @param pObj Object
 * @param flag State flag stored at 0x288
 * @param arg1 Delta time
 * @param arg2 Value stored at 0x268
 */
/**
 * @brief Updates the object's timers and state for a frame
 *
 * @param pObj Object
 * @param flag State flag stored at 0x288
 * @param arg1 Delta time
 * @param arg2 Value stored at 0x268
 */
extern "C" void fn_8025E4CC(Unk803C591C* pObj, u8 flag, f32 arg1, f32 arg2) {
    if (pObj->mUnk270 > 0.0f) {
        pObj->mUnk270 -= arg1;
        arg1 = arg1 * pObj->mUnk274;
    }

    fn_8025967C(pObj, arg1);
    void* p2B4 = pObj->mpUnk2B4;
    pObj->mUnk118 = arg1;
    pObj->mUnk268 = arg2;
    pObj->mUnk288 = flag;
    if (p2B4 != NULL && *(u8*)((u8*)p2B4 + 0x485) != 0) {
        pObj->mUnk280 = 0;
        pObj->mUnk464 = 0.0f;
    }

    pObj->unk0C();

    if (pObj->mUnk285 != 0) {
        f32 value = pObj->mUnk30C + lbl_804BE0C0 * arg1;
        pObj->mUnk30C = value;
        if (value > lbl_804C344C) {
            pObj->mUnk30C = lbl_804C344C;
        }
    } else {
        f32 value = pObj->mUnk30C - lbl_804BE0C0 * arg1;
        pObj->mUnk30C = value;
        if (value < 0.0f) {
            pObj->mUnk30C = 0.0f;
        }
    }

    fn_80258CF8(pObj, arg1);

    static RPUtlVec3 sVec6F24(lbl_804C344C, lbl_804C344C, lbl_804C344C);

    fn_80259164(pObj, (f32*)&sVec6F24, (u8*)pObj + 0x7C);
    fn_802590E0(pObj, arg1);
    fn_8025DF10(pObj, arg1);

    u8* p54 = (u8*)pObj->mpUnk54;
    if (p54 != NULL) {
        u8 flag2 = *(u8*)(p54 + 0xD);
        u8* p8 = *(u8**)(p54 + 0x8);
        if (flag2 != 0 && *(u8*)(p8 + 0xAD) == 0 && *(u8*)(p8 + 0xA8) == 0) {
            if (fn_8025B2C0(pObj, arg1) != 0) {
                fn_80254AAC(p8);
            }
        }
    }

    for (int i = 0; i < 12; i++) {
        pObj->mMtx340.a[i] = pObj->mMtx310.a[i];
    }
}

extern "C" void fn_80259688(Unk803C591C* pObj);
extern "C" void fn_801BEB00(nw4r::math::MTX34* pMtx, f32 x, f32 y, f32 z);
extern "C" void fn_801C4914(Unk803C591C* pObj);
extern f32 lbl_804BDF50;
extern f32 lbl_804BDF54;
extern const f32 lbl_804C349C;
extern f32 lbl_804BE01C;
extern f32 lbl_804BE020;

/**
 * @brief Resets the object's state
 *
 * @param pObj Object
 */
// TODO(fork): 95.72% registers: retail materialises &vec24 and &mtx138 before the copies.
extern "C" void fn_8025E714(Unk803C591C* pObj) {
    nw4r::math::VEC3 v8;
    Unk804A69A8* pData = &lbl_804A69A8;

    fn_80259688(pObj);

    pObj->mVec2B8.x = 0.0f;
    pObj->mVec2B8.y = 1.0f;
    pObj->mVec2B8.z = 0.0f;
    pObj->mVec2C4.x = 0.0f;
    pObj->mVec2C4.y = 1.0f;
    pObj->mVec2C4.z = 0.0f;
    pObj->mVec2D0.x = 0.0f;
    pObj->mVec2D0.y = 1.0f;
    pObj->mVec2D0.z = 0.0f;
    fn_801BEB18(&pData->mtx138);

    pData->mtx138.m[0][3] = pData->vec24[0];
    pData->mtx138.m[1][3] = pData->vec24[1];
    pData->mtx138.m[2][3] = pData->vec24[2];
    fn_801BEB18(&pData->mtx168);
    fn_801BEB00(&pData->mtx168, 0.0f, lbl_804BDF50, 0.0f);

    fn_801BEB18(&pObj->mMtx370);
    if (pObj->mUnkF5 != 0) {
        fn_801BEB00(&pObj->mMtx370, 0.0f, lbl_804BDF54 - lbl_804C349C, 0.0f);
    } else {
        fn_801BEB00(&pObj->mMtx370, 0.0f, lbl_804BDF54, 0.0f);
    }

    pObj->mpDraw2A8->unk14();
    fn_801C4914(pObj);

    pObj->mUnk268 = 0.0f;
    pObj->mUnk26C = 0.0f;
    pObj->mUnk278 = 0.0f;
    pObj->mUnk27C = 0.0f;
    pObj->mUnk280 = 0;
    pObj->mUnk281 = 0;
    pObj->mUnk283 = 0;
    pObj->mUnk285 = 0;
    pObj->mUnk287 = 1;
    pObj->mUnk288 = 0;
    pObj->mUnk4EC = 0;
    pObj->mUnk4E8 = 0.0f;
    pObj->mUnk4E4 = 0.0f;
    pObj->mUnk4E0 = 0.0f;
    pObj->mUnk464 = 1.0f;
    pObj->mUnk468 = 0.0f;
    pObj->mUnk46C = 0.0f;
    pObj->mUnk470 = 0.0f;
    pObj->mUnk478 = pData->vec0C[0];
    pObj->mUnk47C = pData->vec0C[1];
    pObj->mUnk480 = pData->vec0C[2];
    pObj->mUnk484 = pData->vec0C[0];
    pObj->mUnk488 = pData->vec0C[1];
    pObj->mUnk48C = pData->vec0C[2];
    pObj->mUnk490 = 0.0f;
    pObj->mUnk494 = 0.0f;

    fn_8025ABEC(&v8, pObj);
    pObj->mUnk49C = v8.x;
    pObj->mUnk4A0 = v8.y;
    pObj->mUnk4A4 = v8.z;
    pObj->mUnk4A8 = v8.x;
    pObj->mUnk4AC = v8.y;
    pObj->mUnk4B0 = v8.z;
    pObj->mUnk4B4 = 0.0f;
    pObj->mUnk4B8 = 0.0f;
    pObj->mUnk4C0 = lbl_804BE01C;
    pObj->mUnk4C4 = lbl_804BE020;
    pObj->mUnk4C8 = lbl_804C344C;
    pObj->mUnk4CC = 0.0f;
    fn_801BEB18(&pObj->mMtx430);
    pObj->mUnk460 = 0.0f;
    fn_801BEB18((nw4r::math::MTX34*)&pObj->mMtx2DC);
    pObj->mUnk30C = 0.0f;
}

extern "C" void fn_8026EAC8(void* pObj, int arg1, f32 arg2);
extern f32 lbl_804BDF4C;
extern const f32 lbl_804C3498;

/**
 * @brief Initializes the object's state
 *
 * @param pObj Object
 */
// TODO(fork): 93.21% layout: retail anchors the local static sVec5C4 to the
// shared block (chain at lbl_804A69A8+0x5B8, object at +0x5C4, plain offsets
// off one base register), but that block is defined in RPBsbCharacter.cpp,
// another TU, so MWCC keeps our static on its own symbol. This TU's statics
// anchor to this TU's own .bss base instead (fn_8025DF10, +0x48/+0x60), whose
// offsets cannot equal retail's. The vec54 loads show retail's anchored
// pattern too (x off the base, y/z off a formed pointer); every spelling tried
// through the extern view (whole copy, components, reference, pointer) compiles
// identically. Honest fix: join the units or move the block's ownership
// (splits.txt), outside this file.
extern "C" void fn_8025DC58(Unk803C591C* pObj) {
    nw4r::math::VEC3 v2C;
    Unk804A69A8* pData = &lbl_804A69A8;
    nw4r::math::VEC3 out20;
    nw4r::math::VEC3 v14;
    nw4r::math::VEC3 v8;

    pObj->mpUnk48->mUnk0C = lbl_804C344C;
    fn_8026EB8C(pObj->mpUnk48, pObj->mUnk118);
    if (pObj->mUnk288 != 0) {
        fn_8026EAC8(pObj->mpUnk48, 3, lbl_804C3430);
    } else {
        fn_8026E8EC(pObj->mpUnk48, 3, lbl_804BDF4C, lbl_804C3430);
    }

    pObj->mUnk464 = lbl_804C3448;

    static RPUtlVec3 sVec5C4(lbl_804C3430, lbl_804C3430, lbl_804C3430);

    pObj->mUnk478 = sVec5C4.x;
    pObj->mUnk47C = sVec5C4.y;
    pObj->mUnk480 = sVec5C4.z;
    pObj->mUnk484 = sVec5C4.x;
    pObj->mUnk488 = sVec5C4.y;
    pObj->mUnk48C = sVec5C4.z;
    pObj->mUnk490 = lbl_804C3430;
    pObj->mUnk494 = lbl_804C3430;

    fn_8025ABEC(&v2C, pObj);
    pObj->mUnk49C = v2C.x;
    pObj->mUnk4A0 = v2C.y;
    pObj->mUnk4A4 = v2C.z;
    pObj->mUnk4A8 = v2C.x;
    pObj->mUnk4AC = v2C.y;
    pObj->mUnk4B0 = v2C.z;
    pObj->mUnk4B4 = lbl_804C3430;
    pObj->mUnk4B8 = lbl_804C3430;
    pObj->mUnk26C = lbl_804C3498;
    pObj->mUnk470 = lbl_804C3430;
    pObj->mUnk46C = lbl_804C3430;
    pObj->mUnk468 = lbl_804C3430;
    pObj->mUnk4C0 = lbl_804BDFD0;
    pObj->mUnk4C4 = lbl_804BDFD0;
    pObj->mUnk4C8 = lbl_804C3430;
    pObj->mUnk4CC = lbl_804C3430;
    pObj->mUnk283 = 0;
    pObj->mUnk285 = 0;
    pObj->mUnk460 = lbl_804C3430;
    pObj->mUnk287 = 1;

    v8 = pData->vec54;
    if (pObj->mUnkF5 != 0) {
        v8.x = v8.x * lbl_804C3448;
    }

    v14.x = pObj->mMtx3D0.m[0][3];
    v14.y = pObj->mMtx3D0.m[1][3];
    v14.z = pObj->mMtx3D0.m[2][3];
    fn_8025C0AC(&out20, &v14, &v8, lbl_804C344C);

    v8 = out20;
    pObj->mMtx3D0.m[0][3] = v8.x;
    pObj->mMtx3D0.m[1][3] = v8.y;
    pObj->mMtx3D0.m[2][3] = v8.z;
}

/**
 * @brief Updates the object's transform and matrices
 *
 * @param pObj Object
 * @param dt Delta time
 */
// TODO(fork): 97.03% layout: retail addresses sVec594 and sVec5AC off the object at
// lbl_804A69A8 (+0x594, +0x5AC); this unit's own .bss base puts them at +0x48 and +0x60.
extern "C" void fn_8025DF10(Unk803C591C* pObj, f32 dt) {
    nw4r::math::MTX34 mtx140;
    nw4r::math::MTX34 mtx110;
    nw4r::math::MTX34 mtxE0;
    nw4r::math::MTX34 mtxB0;
    nw4r::math::MTX34 mtx80;
    nw4r::math::VEC3 saved;
    nw4r::math::VEC3 offset;
    nw4r::math::VEC3 savedScale;
    Quaternion q;
    nw4r::math::VEC3 v38;

    f32 f31 = dt;

    pObj->mpKokeshi->GetBodyModel()->GetWorldMtx((u16)pObj->mUnkF8, &mtx140);
    fn_802588A0(pObj, &mtx140, 0);
    fn_801BEFC4(&mtx80, &mtx140, &pObj->mMtx430, pObj->mUnk460);
    for (int i = 0; i < 12; i++) {
        ((f32*)&mtx140)[i] = ((f32*)&mtx80)[i];
    }
    fn_802588A0(pObj, &mtx140, 0);

    static RPUtlVec3 sVec594(lbl_804C3430, lbl_804C3430, lbl_804C3430);

    saved.x = mtx140.m[0][3];
    saved.y = mtx140.m[1][3];
    saved.z = mtx140.m[2][3];
    mtx140.m[0][3] = sVec594.x;
    mtx140.m[1][3] = sVec594.y;
    mtx140.m[2][3] = sVec594.z;

    nw4r::math::VEC3 scale;

    fn_8025ABEC(&scale, pObj);
    savedScale = scale;
    offset = pObj->mVecSrc498.unk08();
    fn_801BF088(&q, &savedScale, &offset);
    fn_801BEB14(&mtx110, &q);

    static RPUtlVec3 sVec5AC(lbl_804C3448, lbl_804C3430, lbl_804C344C);

    pObj->mUnk4C8 += pObj->mUnk4CC * f31;
    pObj->mUnk4C8 = CLAMP(lbl_804C3430, lbl_804C344C, pObj->mUnk4C8);

    f31 = pObj->mFloatSrc4BC.unk08();
    fn_801BEAF4(&mtxE0, (f32*)&sVec5AC, f31);
    v38 = pObj->mVecSrc474.unk08();
    v38.y -= f31 * (f31 < lbl_804C3430 ? lbl_804BE040 : lbl_804BE03C);
    nw4r::math::VEC3 v8;

    fn_801BF308(&v8, &saved, &v38);

    mtx110.m[0][3] = v8.x;
    mtx110.m[1][3] = v8.y;
    mtx110.m[2][3] = v8.z;
    PSMTXConcat((const f32(*)[4])&mtx110, (const f32(*)[4])&mtxE0, (f32(*)[4])&mtxB0);
    PSMTXConcat((const f32(*)[4])&mtxB0, (const f32(*)[4])&mtx140, (f32(*)[4])&mtxB0);
    PSMTXConcat((const f32(*)[4])&mtxB0, (const f32(*)[4])&lbl_804A69A8.mtx138, (f32(*)[4])&mtxB0);
    PSMTXConcat((const f32(*)[4])&mtxB0, (const f32(*)[4])&lbl_804A69A8.mtx168, (f32(*)[4])&mtxB0);
    fn_802588A0(pObj, &mtxB0, 0);
    PSMTXConcat((const f32(*)[4])&mtxB0, (const f32(*)[4])&pObj->mMtx3D0, (f32(*)[4])&pObj->mMtx310);
}
