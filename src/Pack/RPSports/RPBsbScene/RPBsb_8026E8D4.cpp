#include <Pack/RPSports/RPBsbScene.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026E8D4.h>
#include <Pack/types_pack.h>
#include <nw4r/math.h>

/**
 * @brief Object holding two floats compared by fn_8026E8D4
 */
struct Unk8026E8D4 {
    char pad0[0x10]; // at 0x0
    f32 unk10;       // at 0x10
    f32 unk14;       // at 0x14
};

/**
 * @brief Object holding a pointer and the field read from it
 */
struct Unk8026EC4CArg {
    char pad0[0x2C];  // at 0x0
    s32 unk2C;        // at 0x2C
};

/**
 * @brief Object storing a pointer and its field
 */
struct Unk8026EC4C {
    void* unk0;  // at 0x0
    void* unk4;  // at 0x4
    s32 unk8;    // at 0x8
};

/**
 * @brief Polymorphic part of the object at 0x4, its vtable pointer sits at 0x44
 */
struct Unk8026EC18VtBase {
    char pad0[0x44]; // at 0x0
};

struct Unk8026EC18Vt : public Unk8026EC18VtBase {
    virtual s32 v00();
    virtual s32 v01();
    virtual s32 v02();
    virtual s32 v03();
    virtual s32 v04();
    virtual s32 v05();
    virtual s32 v06();
    virtual s32 v07();
    virtual s32 v08();
    virtual s32 v09();
    virtual s32 v10();
    virtual s32 v11();
    virtual s32 v12();
    virtual s32 v13();
    virtual s32 v14();
    virtual s32 v15();
    virtual s32 v16();
    virtual s32 v17();
    virtual s32 v18();
    virtual s32 v19();
    virtual s32 v20();
};

/**
 * @brief Wrapper holding the object at offset 0x4
 */
struct Unk8026EC18 {
    char pad0[0x4];         // at 0x0
    Unk8026EC18Vt* unk4;    // at 0x4
};

/**
 * @brief Constructor
 */
Unk8026EC9C::Unk8026EC9C()
    : unk4(NULL), unk8(0), unkC(1.0f), unk10(0.0f), unk14(0.0f) {}

/**
 * @brief Destructor
 */
Unk8026EC9C::~Unk8026EC9C() {}

/**
 * @brief Stores the pointer and its field 0x2C
 *
 * @param pObj Object to update
 * @param pOther Object to read
 */
extern "C" void fn_8026EC4C(Unk8026EC4C* pObj, Unk8026EC4CArg* pOther) {
    pObj->unk4 = pOther;
    pObj->unk8 = pOther->unk2C;
}

/**
 * @brief Calls the function at offset 0x58 of the table
 *
 * @param pObj Wrapper object
 * @return Function result, truncated to 16 bits
 */
extern "C" u16 fn_8026EC18(Unk8026EC18* pObj) {
    return pObj->unk4->v20();
}

/**
 * @brief Advances the object's timer and forwards the delta
 *
 * @param pObj Object to advance
 * @param f Scale
 */
extern "C" void fn_8026EB8C(Unk8026E8ECObj* pObj, f32 f) {
    f32 d = pObj->mUnk0C * f;
    s16 n = pObj->mpUnk08->mUnk12;

    if (n >= 0) {
        pObj->mpUnk08->VF_0x5C(0, (u16)n, d);
    }

    pObj->mUnk10 += d;
    if (pObj->mUnk10 > pObj->mUnk14) {
        pObj->mUnk10 = pObj->mUnk14;
    }
}

/**
 * @brief Applies a shot parameter through the scene interface
 *
 * @param pObj Object to update
 * @param arg Shot index
 * @param value Shot parameter
 */
extern "C" void fn_8026EAC8(Unk8026E8ECObj* pObj, s32 arg, f32 value) {
    pObj->mpUnk08->VF_0x40(0, arg, value);
    pObj->mpUnk08->VF_0x1C(0, 1, 0);
    pObj->mUnk10 = value;
    pObj->mUnk14 = (f32)pObj->mpUnk08->VF_0x4C(0, arg);
}

/**
 * @brief Calls two table entries and stores the results
 *
 * @param pObj Object to update
 * @param arg Shot index passed to the table entries
 * @param arg2 Unused
 * @param f Value stored at 0x10
 */
extern "C" void fn_8026EA24(Unk8026E8ECObj* pObj, s32 arg, f32 arg2, f32 f) {
    (void)arg2;
    pObj->mpUnk08->VF_0x38(0, arg);
    pObj->mUnk10 = f;
    s32 r = pObj->mpUnk08->VF_0x4C(0, arg);
    pObj->mUnk14 = (f32)r;
}

/**
 * @brief Applies a shot parameter through one of two interface entries
 *
 * @param pObj Object to update
 * @param arg Shot index
 * @param f Unused
 * @param value Shot parameter
 */
extern "C" void fn_8026E8EC(Unk8026E8ECObj* pObj, s32 arg, f32 f, f32 value) {
    Unk8026E8ECParam* pParam = pObj->mpUnk08;

    (void)f;
    if (pParam->mUnk12 < 0) {
        pParam->VF_0x40(0, arg, value);
        pObj->mpUnk08->VF_0x1C(0, 1, 0);
        pObj->mUnk10 = value;
        pObj->mUnk14 = (f32)pObj->mpUnk08->VF_0x4C(0, arg);
    } else {
        pParam->VF_0x38(0, arg);
        pObj->mUnk10 = value;
        pObj->mUnk14 = (f32)pObj->mpUnk08->VF_0x4C(0, arg);
    }
}

/**
 * @brief Tests whether the object's two floats are equal
 *
 * @param pObj Object to test
 * @return Whether the floats are equal
 */
extern "C" s32 fn_8026E8D4(Unk8026E8D4* pObj) {
    return pObj->unk10 == pObj->unk14;
}
