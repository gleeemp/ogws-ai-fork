#include <Pack/RPSports/RPBsbScene.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/types_pack.h>
#include <nw4r/math.h>

/**
 * @brief Object with a vtable as its first member
 */
class UnkBsbVtObj {
public:
    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
    virtual void vf05(); // at 0x1C
    virtual void vf06(); // at 0x20
    virtual void vf07(); // at 0x24
    virtual void vf08(); // at 0x28
    virtual void vf09(); // at 0x2C
    virtual void vf10(); // at 0x30
    virtual void vf11(); // at 0x34
};

/**
 * @brief Object whose vtable pointer is at 0x28
 */
struct UnkBsbVtObj28 {
    u8 pad_00[0x28]; // offset 0x0, size 0x28

    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
    virtual void vf05(); // at 0x1C
    virtual void vf06(); // at 0x20
    virtual void vf07(); // at 0x24
    virtual void vf08(); // at 0x28
    virtual void vf09(); // at 0x2C
    virtual void vf10(); // at 0x30
    virtual void vf11(); // at 0x34

    u8 pad_2C[0x256];   // offset 0x2C, size 0x256
    u8 field_0x282;     // offset 0x282, size 0x1
    u8 pad_283[0x25];   // offset 0x283, size 0x25
    void* field_0x2A8;  // offset 0x2A8, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8026F6AC {
    u8 pad_00[0x28];        // offset 0x0, size 0x28

    virtual void vf00();   // at 0x8
    virtual void vf01();   // at 0xC

    u8 pad_2C[0xC4];        // offset 0x2C, size 0xC4
    f32 field_0xF0;         // offset 0xF0, size 0x4
    u8 pad_F4[0xC];         // offset 0xF4, size 0xC
    void** ppField100;      // offset 0x100, size 0x4
    u8 pad_104[0x14];       // offset 0x104, size 0x14
    void* pObj118;          // offset 0x118, size 0x4
    UnkBsbVtObj28* pObj11C; // offset 0x11C, size 0x4
    UnkBsbVtObj28* pObj120; // offset 0x120, size 0x4
    u8 pad_124[0x4];        // offset 0x124, size 0x4
    UnkBsbVtObj* pObj128;   // offset 0x128, size 0x4
    u8 pad_12C[0xD8];       // offset 0x12C, size 0xD8
    UnkBsbVtObj* pObj204;   // offset 0x204, size 0x4
    UnkBsbVtObj* pObj208;   // offset 0x208, size 0x4
    UnkBsbVtObj* pObj20C;   // offset 0x20C, size 0x4
    UnkBsbVtObj* pObj210;   // offset 0x210, size 0x4
    UnkBsbVtObj* pObj214;   // offset 0x214, size 0x4
    u8 pad_218[0x4];        // offset 0x218, size 0x4
    u32 field_0x21C;        // offset 0x21C, size 0x4
    u32 field_0x220;        // offset 0x220, size 0x4
    u32 field_0x224;        // offset 0x224, size 0x4
    u32 field_0x228;        // offset 0x228, size 0x4
    u32 field_0x22C;        // offset 0x22C, size 0x4
    f32 field_0x230;        // offset 0x230, size 0x4
    f32 field_0x234;        // offset 0x234, size 0x4
};

// Declarations of functions defined in other units
extern "C" void fn_801C48F4(void* pObj, void* pSub);
extern "C" void fn_802718C8(Unk8026F6AC* pObj, f32 value);
extern "C" void fn_801C4900(void* pObj, void* pSub);
extern "C" void fn_80268750(void* pObj);
extern "C" void fn_80274A74(UnkBsbVtObj* pObj, s32 request);
extern "C" void fn_80206AE8(void* pObj);
extern "C" void fn_80206A10(void* pObj, int index, u32 value);
extern "C" void fn_801F9150(void* pMgr, void* pObj, int value);
extern "C" void fn_80206A30(void* pObj, int value);
extern "C" void fn_80271ADC(Unk8026F6AC* pObj);
extern "C" void fn_801BFD48(UnkBsbVtObj* pObj, int a, int b);
extern "C" void fn_802717CC(Unk8026F6AC* pObj, UnkBsbVtObj28* pSub);
extern "C" void fn_8027169C(Unk8026F6AC* pObj, UnkBsbVtObj28* pSub);
extern "C" void fn_8025F390(void* pObj, int value);
extern "C" void fn_80257568(void* pObj, UnkBsbVtObj28* pSub);
extern "C" void fn_802574C0(void* pObj, UnkBsbVtObj28* pSub);

// Extern Data
//! @brief Zero value
//! @brief Limit of the counter at 0x220 when 0x21C is clear
extern s32 lbl_804BE2F0;
//! @brief Limit of the counter at 0x220 when 0x21C is set
extern s32 lbl_804BE2F4;
//! @brief Manager passed to fn_801F9150
extern void* lbl_804BF740;

//! @brief Zero, read by the neighbouring units of this scene as well
extern "C" const f32 lbl_804C3808;
//! @brief One, read by the neighbouring units of this scene as well
extern "C" const f32 lbl_804C380C;

/**
 * @brief Sets a value and updates the objects held by this unit
 *
 * @param pObj Object
 * @param value Value
 */
extern "C" void fn_8026F9CC(Unk8026F6AC* pObj, f32 value) {
    pObj->field_0xF0 = value;
    pObj->vf01();
    fn_802718C8(pObj, value);
    fn_801C4900(pObj, (u8*)pObj + 0xCC);
}

/**
 * @brief Releases the objects held by this unit
 *
 * @param pObj Object
 */
extern "C" void fn_8026F95C(Unk8026F6AC* pObj) {
    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x28();

    pObj->pObj11C->vf11();
    pObj->pObj120->vf11();

    fn_80268750(pObj->pObj118);

    pObj->pObj128->vf05();
}

/**
 * @brief Calls a virtual function on each object held by this unit
 *
 * @param pObj Object
 */
extern "C" void fn_8026F8CC(Unk8026F6AC* pObj) {
    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x48();

    pObj->pObj20C->vf07();
    pObj->pObj208->vf07();
    pObj->pObj204->vf07();
    pObj->pObj210->vf07();
    pObj->pObj214->vf07();
}

/**
 * @brief Gets the 0x230 value as an integer
 *
 * @param pObj Object
 */
extern "C" s32 fn_8026F8B0(Unk8026F6AC* pObj) {
    return (s32)pObj->field_0x230;
}

/**
 * @brief Builds a stack request object and submits it
 *
 * @param pObj Object
 */
extern "C" void fn_8026F838(Unk8026F6AC* pObj) {
    u8 obj[0x30];
    void* pMgr = lbl_804BF740;

    fn_80206AE8(obj);
    fn_80206A10(obj, 0, pObj->field_0x224);
    fn_80206A10(obj, 1, pObj->field_0x22C);
    fn_801F9150(pMgr, obj, -1);
    fn_80206A30(obj, -1);
}

/**
 * @brief Passes the sub-object at 0x144 to fn_801C48F4
 *
 * @param pObj Object
 */
extern "C" void fn_8026F830(Unk8026F6AC* pObj) {
    fn_801C48F4(pObj, (u8*)pObj + 0x144);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8026F82C() {}

/**
 * @brief Sets up the sub-objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_8026F734(Unk8026F6AC* pObj) {
    void* pEntry;

    fn_80271ADC(pObj);

    pObj->pObj210->vf03();
    fn_801BFD48(pObj->pObj210, 0x3FFE, 0);
    pObj->pObj214->vf03();
    fn_801BFD48(pObj->pObj214, 0x3FFE, 0);

    fn_802717CC(pObj, pObj->pObj11C);
    fn_8027169C(pObj, pObj->pObj120);
    fn_8025F390(pObj->pObj120->field_0x2A8, 1);

    pEntry = *pObj->ppField100;
    fn_80257568(pEntry, pObj->pObj120);
    fn_802574C0(pEntry, pObj->pObj11C);

    f32 zero = lbl_804C3808;
    pObj->field_0x220 = 0;
    pObj->field_0x224 = 0;
    pObj->field_0x230 = zero;
    pObj->field_0x234 = zero;
    pObj->field_0x228 = 0;
    pObj->field_0x22C = 0;
    pObj->field_0x21C = 1;

    fn_801C48F4(pObj, (u8*)pObj + 0x2C);
}

/**
 * @brief Gets how much the counter at 0x220 may still grow
 */
static inline s32 GetRemain(const Unk8026F6AC* pObj) {
    s32 remain;
    if (pObj->field_0x21C == 0) {
        remain = lbl_804BE2F0 - pObj->field_0x220;
    } else {
        remain = lbl_804BE2F4 - pObj->field_0x220;
    }
    return remain;
}

/**
 * @brief Resets this object and starts its layout animation
 *
 * @param pObj Object
 */
extern "C" void fn_8026F6AC(Unk8026F6AC* pObj) {
    f32 zero = lbl_804C3808;

    pObj->field_0x220 = 0;
    pObj->field_0x224 = 0;
    pObj->field_0x230 = zero;
    pObj->field_0x234 = zero;
    pObj->field_0x228 = 0;
    pObj->field_0x22C = 0;

    fn_80274A74(pObj->pObj20C, GetRemain(pObj));

    pObj->pObj120->field_0x282 = 1;
    pObj->pObj128->vf03();
}

extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_80271564(void* pObj, f32 arg);
extern "C" void fn_80274A18(void* pObj);
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_80270FE0(void* pObj, s32 arg);
extern "C" void fn_80271010(void* pObj, s32 arg);
extern "C" s32 fn_80271C58(void* pObj);
extern "C" void fn_80270A70(void* p1, void* p2, void* p3, void* p4);
extern "C" s32 fn_80273E2C(void* pObj);
extern "C" void fn_80274A58(void* pObj, s32 arg);
extern "C" void fn_80278AF4(void* pObj, s32 arg);
extern "C" void fn_8027524C(void* pObj);
extern "C" void fn_801BF1CC(void* pOut, void* pIn, void* pMtx);
extern "C" f32 fn_8020634C(f32 x);
extern "C" void fn_80253470(void* pObj);
extern "C" void fn_80253DBC(void* pObj, s32 arg);
extern "C" void fn_80254AD0(void* pOut, void* pIn);
extern "C" void fn_8025749C(void* pOut, void* pIn);
extern "C" void fn_802685A4(void* pOut, void* pIn);
extern "C" void fn_8026884C(void* pObj);
extern "C" void fn_8026C834(void* pObj, u8 arg, s32 count);
extern "C" f32 fn_80271900(void* pObj);
extern "C" void fn_8027192C(void* pObj, void* p2, void* p3);
extern "C" void fn_80271994(void* pObj, void* p2, void* p3, s32 p4);
extern "C" s32 fn_80270F40(void* pObj, void* pArg);
extern "C" void fn_80270F58(void* pObj, s32 arg);
extern "C" void fn_802718EC(void* pObj, void* p2);
extern "C" void fn_80273F24(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_80274A24(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8027529C(void* pObj, s32 arg);
extern "C" void fn_802710CC(void* pObj, s32 arg);
extern "C" void fn_80271170(void* pObj, s32 arg);

// Tuning values
s32 lbl_804BE2F0 = 3;
s32 lbl_804BE2F4 = 10;
f32 lbl_804BE2F8 = 60.0f;
f32 lbl_804BE2FC = 120.0f;
f32 lbl_804BE300 = 30.0f;
f32 lbl_804BE304 = 180.0f;

/**
 * @brief Updates the effect object with the current speed
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F658(Unk803C6148* pObj) {
    f32 speed = pObj->mUnkF0;
    fn_80271564(pObj, speed);
    pObj->mpUnk11C->unk30(pObj->mUnkF0);
    fn_801C48F4(pObj, (u8*)pObj + 0x164);
}

/**
 * @brief Starts the object's effect and advances its counter
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F580(Unk803C6148* pObj) {
    Unk8026F130* p130 = pObj->mpUnk130;
    Unk8026F128* p128 = pObj->mpUnk128;

    p128->VF_0x14();
    p130->mpUnk14 = p128;

    if (pObj->mUnk21C == 0) {
        fn_8026C834(p130, pObj->mpUnk120->mUnkF5, 0);
    } else {
        s32 n = pObj->mUnk224;
        s32 v = 0;

        if (n >= 1 && n <= 5) {
            v = 1;
        } else if (n > 5) {
            v = n - 4;
        }
        if (v > 5) {
            v = 5;
        }
        fn_8026C834(p130, pObj->mpUnk120->mUnkF5, v);
    }

    fn_8026884C(pObj->mpUnk118);
    fn_802718EC(pObj, p128);
}

/**
 * @brief Updates the effect object and resets its region when it finished
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F528(Unk803C6148* pObj) {
    pObj->VF_0x8C(pObj->mUnkF0);
    if (pObj->mpUnk11C->mUnk485 != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x184);
    }
}

/**
 * @brief Advances the object's counter and updates its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F4A8(Unk803C6148* pObj) {
    pObj->mUnk220 += 1;
    s32 remain;
    if (pObj->mUnk21C == 0) {
        remain = lbl_804BE2F0 - pObj->mUnk220;
    } else {
        remain = lbl_804BE2F4 - pObj->mUnk220;
    }
    fn_80274A58(pObj->mpUnk20C, remain);
    if (fn_80271C58(pObj) != 0) {
        fn_80270A70(pObj->mpUnkEC, pObj->mpUnk120, pObj->mpUnk128, pObj->mpUnk130);
    }
}

/**
 * @brief Updates the object's collision and state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F3BC(Unk803C6148* pObj) {
    Unk8026F128Inner* pInner;
    u32 flags;
    Unk8026F128* p128;
    Vec vec;

    p128 = pObj->mpUnk128;
    pInner = p128->mpUnk08;
    fn_80254AD0(&vec, pInner);

    flags = pObj->mpUnk118->mUnk188;
    pObj->VF_0x8C(pObj->mUnkF0);

    if (pInner->mUnkAC != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x1A4);
    } else if ((flags & 0x10000) != 0) {
        fn_80253DBC(p128, 0);
        fn_80253470(p128);
        fn_80270F58(pObj, 0x86);
        fn_80270F58(pObj, 0x41);
        pObj->mUnkF8 = 80.0f;
        fn_801C48F4(pObj, (u8*)pObj + 0x1C4);
    }

    fn_80271994(pObj, pObj->mpUnk208, p128, 0);
}

/**
 * @brief Resets the effect object's timer
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F38C(Unk803C6148* pObj) {
    Unk8026F100Effect* pTarget = *pObj->mppUnk100;
    Unk8026F128* p128 = pObj->mpUnk128;

    pObj->mUnkF8 = lbl_804C3808;
    pTarget->mUnk58 = 0.75f;
    pObj->mpUnk108->mpUnk270 = p128;
    fn_80278AF4(pObj->mpUnk108, 5);
}

// Functions called by the scene update functions below

/**
 * @brief Updates the object's animation and dispatches its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F2B4(Unk803C6148* pObj) {
    u32 flags;
    Unk8026F128* p128;
    Vec vec;

    p128 = pObj->mpUnk128;
    fn_80254AD0(&vec, p128->mpUnk08);

    flags = pObj->mpUnk118->mUnk188;
    pObj->VF_0x8C(pObj->mUnkF0);

    pObj->mUnkF8 += pObj->mUnkF0;
    if ((flags & 0x3C04) != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x1C4);
    } else if (fn_80270F40(pObj, &vec) != 0 || pObj->mUnkF8 > 900.0f) {
        pObj->mUnkF8 = lbl_804C3808;
        fn_801C48F4(pObj, (u8*)pObj + 0x1C4);
    }

    fn_8027192C(pObj, pObj->mpUnk204, p128);
}

/**
 * @brief Gets the difference between the limit of the current mode and the count
 */
static inline s32 GetRemain(const Unk803C6148* pObj) {
    return (pObj->mUnk21C == 0) ? lbl_804BE2F0 - pObj->mUnk220
                                 : lbl_804BE2F4 - pObj->mUnk220;
}

extern "C" void fn_8026ECCC(Unk803C6148* pObj, void* pArg, s32 arg3);

/**
 * @brief Updates the object's action state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F0B4(Unk803C6148* pObj) {
    Unk8026F128Inner* pInner = pObj->mpUnk128->mpUnk08;
    u32 flags;
    Unk8026F100Effect* p100 = *pObj->mppUnk100;
    Vec vec;

    fn_80254AD0(&vec, pInner);

    flags = pObj->mpUnk118->mUnk188;

    if ((flags & 0x404) != 0) {
        pObj->mUnkF8 = (pInner->mUnkAB != 0) ? 80.0f : 160.0f;
        fn_8027524C(pObj->mpUnk204);
    } else if ((flags & 0x1800) != 0) {
        if ((flags & 0x1000) != 0) {
            fn_80274A24(pObj->mpUnk20C, 1, GetRemain(pObj));
            fn_80273F24(pObj->mpUnk104, 0xC, 0);
            fn_802710CC(pObj, 1);
            fn_80271170(pObj, 0x33);
        } else if ((flags & 0x800) != 0) {
            fn_80274A24(pObj->mpUnk20C, 0, GetRemain(pObj));
            fn_80273F24(pObj->mpUnk104, 0xB, 0);
            fn_802710CC(pObj, 0);
            fn_80271170(pObj, 0x33);
        }

        Vec vec2;
        p100->mUnk58 = lbl_804C380C;
        pObj->mpUnk108->mUnk20D = 1;
        s32 n = pObj->mUnk224;
        pObj->mUnk224 = n + 1;
        fn_802685A4(&vec2, pObj->mpUnk118);
        fn_8026ECCC(pObj, &vec2, 1);
        pObj->mUnkF8 = 80.0f;
    } else if ((flags & 0x2000) != 0) {
        fn_8026ECCC(pObj, &vec, 0);
        pObj->mUnkF8 = 120.0f;
    }

    if ((flags & 0x800) == 0 && (flags & 0x1000) == 0 && (flags & 0x10000) == 0) {
        fn_80270F58(pObj, 0x86);
        fn_80270F58(pObj, 0x41);
    }
}

/**
 * @brief Advances the scene timer and recycles the effect
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F03C(Unk803C6148* pObj) {
    f32 f = pObj->mUnkF0;

    pObj->VF_0x8C(f);

    pObj->mUnkF8 -= pObj->mUnkF0;
    if (pObj->mUnkF8 < lbl_804C3808) {
        pObj->mUnkF8 = lbl_804C3808;
        if (fn_80273E2C(pObj->mpUnk104) == 0) {
            fn_801C48F4(pObj, (u8*)pObj + 0x1E4);
        }
    }
}

// Functions called by the scene update functions below

/**
 * @brief Resets the effect object and updates its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026EFE0(Unk803C6148* pObj) {
    Unk8026F100Effect* pTarget = *pObj->mppUnk100;

    pObj->mUnkF8 = lbl_804BE300;
    fn_80278AF4(pObj->mpUnk108, 3);
    fn_8027524C(pObj->mpUnk204);
    pTarget->mUnk58 = 0.4f;
}

/**
 * @brief Advances the scene timer and dispatches on its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026EF48(Unk803C6148* pObj) {
    f32 f = pObj->mUnkF0;

    pObj->VF_0x8C(f);

    pObj->mUnkF8 -= pObj->mUnkF0;
    if (pObj->mUnkF8 < lbl_804C3808) {
        pObj->mUnkF8 = lbl_804C3808;
        if (pObj->mUnk220 >= ((pObj->mUnk21C == 0) ? lbl_804BE2F0 : lbl_804BE2F4)) {
            fn_801C48F4(pObj, (u8*)pObj + 0xAC);
        } else {
            fn_801C48F4(pObj, (u8*)pObj + 0x164);
        }
    }
}

/**
 * @brief Resets the object's timer fields
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8026EF30(Unk803C6148* pObj) {
    f32 zero = lbl_804C3808;

    pObj->mUnkFC = 0;
    pObj->mUnkF8 = zero;
    fn_80274A18(pObj->mpUnk20C);
}

/**
 * @brief Advances the object's state machine
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026EE48(Unk803C6148* pObj) {
    f32 f = pObj->mUnkF0;

    pObj->VF_0x8C(f);
    pObj->mUnkF8 += f;
    switch (pObj->mUnkFC) {
    case 0:
        if (pObj->mUnkF8 > lbl_804BE2F8) {
            fn_801F8750(lbl_804BF730->mpUnk70);
            fn_80270FE0(pObj, 5);
            (*pObj->mppUnk100)->mUnk5C = 0;
            pObj->mUnkF8 = lbl_804C3808;
            pObj->mUnkFC++;
        }
        break;
    case 1:
        if (pObj->mUnkF8 > lbl_804BE2FC) {
            fn_80271010(pObj, 1);
            fn_801C48F4(pObj, (u8*)pObj + 0xCC);
        }
        break;
    }
}

/**
 * @brief Updates the object's motion and state
 *
 * @param pObj Scene object
 * @param pArg Matrix argument
 * @param arg3 Whether to accumulate the distance
 */
extern "C" void fn_8026ECCC(Unk803C6148* pObj, void* pArg, s32 arg3) {
    Vec vecA;
    Vec vecB;

    fn_8025749C(&vecA, *pObj->mppUnk100);
    fn_801BF1CC(&vecB, pArg, &vecA);
    vecB.y = lbl_804C3808;

    f32 mag = PSVECMag(&vecB);
    f32 speed = fn_80271900(pObj);
    s32 v = (s32)(mag * speed);

    if (v > pObj->mUnk228) {
        pObj->mUnk228 = v;
    }

    s32 iv = (s32)fn_8020634C((f32)v);
    if (arg3 != 0) {
        pObj->mUnk22C += iv;
    }
    fn_8027529C(pObj->mpUnk204, iv);

    f32 scale = lbl_804BE304;
    f32 r = mag * fn_80271900(pObj) / scale;

    if (r > lbl_804C380C) {
        r = lbl_804C380C;
    } else if (r < lbl_804C3808) {
        r = lbl_804C3808;
    }

    f32 bump = 100.0f * (r * r);
    f32 acc = pObj->mUnk230 + bump;

    pObj->mUnk230 = acc;
    if (acc > 1000.0f) {
        acc = 1000.0f;
    } else if (acc < lbl_804C3808) {
        acc = lbl_804C3808;
    }
    pObj->mUnk230 = acc;
}

// sdata2 constants of this unit
extern "C" const f32 lbl_804C3808 = 0.0f;
extern "C" const f32 lbl_804C380C = 1.0f;
