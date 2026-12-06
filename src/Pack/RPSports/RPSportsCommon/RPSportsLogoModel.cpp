#include <decomp/decomp.h>
#include <types.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>

struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Callback list with three parallel pointer-to-member-function arrays
 */
struct RPSportsLogoModelCallback {
    s32 m0;     // at 0x0
    s32 m4;     // at 0x4
    s32 m8;     // at 0x8
    s32 mC;     // at 0xC
    u8 m10;     // at 0x10
    u8 m11;     // at 0x11
    u8 mPad12[2];
    RPSportsLogoModelCallback* m14; // at 0x14
    Vec3* m18;  // at 0x18
    Vec3* m1C;  // at 0x1C
    Vec3* m20;  // at 0x20
    s32 m24;    // at 0x24
    u8 m28;     // at 0x28
};

typedef void (RPSportsLogoModelCallback::*Callback)(void);

// Extern Functions
extern "C" void fn_801EA6AC(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_801EA70C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_801EA76C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE;

/**
 * @brief Constructor
 */
extern "C" RPSportsLogoModelCallback* fn_801EA458(RPSportsLogoModelCallback* pThis) {
    pThis->m0 = 0;
    pThis->m4 = 0;
    pThis->m14 = (RPSportsLogoModelCallback*)-1;
    pThis->m8 = 0;
    pThis->m18 = (Vec3*)-1;
    pThis->mC = 0;
    pThis->m1C = (Vec3*)-1;
    // Clears both flag bytes at 0x10 through one word store
    *(u32*)&pThis->m10 = 0;
    pThis->m20 = (Vec3*)-1;
    pThis->m24 = -1;
    pThis->m28 = 0;
    return pThis;
}

/**
 * @brief Sets the current entry and flags the lists dirty
 */
extern "C" void fn_801EA51C(RPSportsLogoModelCallback* pThis, Vec3* pEntry) {
    pThis->m8 = (s32)pEntry;
    pThis->m10 = 1;
    pThis->m11 = 1;
}

/**
 * @brief Resets the list to a single entry
 */
extern "C" void fn_801EA530(RPSportsLogoModelCallback* pThis, Vec3* pEntry) {
    pThis->m4 = (u32)pEntry;
    pThis->m0 = (u32)pEntry;
    pThis->m8 = (s32)pEntry;
    pThis->m10 = 1;
    pThis->m11 = 0;
    pThis->mC = 0;
}

/**
 * @brief Stores a pair of entries at the given index
 */
extern "C" void fn_801EA554(RPSportsLogoModelCallback* pThis, const Vec3* pA, const Vec3* pB, s32 index) {
    pThis->m18[index] = *pA;
    pThis->m1C[index] = *pB;
}

/**
 * @brief Initializes the callback lists
 *
 * @param pThis Object
 * @param pTarget Member function target
 * @param count Number of entries
 */
extern "C" RPSportsLogoModelCallback* fn_801EA598(RPSportsLogoModelCallback* pThis,
                                                  RPSportsLogoModelCallback* pTarget, u32 count) {
    pThis->m24 = count;
    pThis->m14 = pTarget;
    pThis->m18 = (Vec3*)new Callback[pThis->m24];
    pThis->m1C = (Vec3*)new Callback[pThis->m24];
    pThis->m20 = (Vec3*)new Callback[pThis->m24];

    for (s32 i = 0; i < pThis->m24; i++) {
        ((Callback*)pThis->m18)[i] = NULL;
        ((Callback*)pThis->m1C)[i] = NULL;
        ((Callback*)pThis->m20)[i] = NULL;
    }

    return pThis;
}

/**
 * @brief Tests whether the given entry is the active one
 */
extern "C" bool fn_801EA678(RPSportsLogoModelCallback* pThis, s32 entry) {
    bool result = false;

    if (entry == pThis->m0) {
        if (entry == pThis->m8 || pThis->m10 == 0) {
            result = true;
        }
    }

    return result;
}

/**
 * @brief Advances the list state and runs the current callback
 */
extern "C" void fn_801EA490(RPSportsLogoModelCallback* pThis) {
    if (pThis->m10 != 0) {
        if (pThis->m11 != 0) {
            fn_801EA76C(pThis);
        }

        pThis->m4 = pThis->m0;
        pThis->m0 = pThis->m8;
        pThis->m10 = 0;
        pThis->mC = 0;
        fn_801EA6AC(pThis);
    }

    fn_801EA70C(pThis);

    if (pThis->mC < 0x7FFFFFFF) {
        pThis->mC++;
    }
}

/**
 * @brief Runs the first callback of the current entry
 */
extern "C" void fn_801EA6AC(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE {
    if (((Callback*)pThis->m18)[pThis->m0] != NULL) {
        (pThis->m14->*((Callback*)pThis->m18)[pThis->m0])();
    }
}

/**
 * @brief Runs the second callback of the current entry
 */
extern "C" void fn_801EA70C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE {
    if (((Callback*)pThis->m1C)[pThis->m0] != NULL) {
        (pThis->m14->*((Callback*)pThis->m1C)[pThis->m0])();
    }
}

/**
 * @brief Runs the third callback of the current entry
 */
extern "C" void fn_801EA76C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE {
    if (((Callback*)pThis->m20)[pThis->m0] != NULL) {
        (pThis->m14->*((Callback*)pThis->m20)[pThis->m0])();
    }
}

/**
 * @brief Object with a view index and a world position
 */
struct Unk801EA7CC {
    u8 pad0[4];            // at 0x0
    u8 unk4;               // at 0x4
    u8 pad5[0xB];          // at 0x5
    nw4r::math::VEC3 unk10; // at 0x10
};

/**
 * @brief Converts a screen position to world space through the current view
 */
extern "C" void fn_801EA7CC(Unk801EA7CC* pThis, const nw4r::math::VEC2& rScreenPos) {
    RPGrpRenderer::GetCurrent()->GetView(pThis->unk4)->GetScreenToWorld(&pThis->unk10, rScreenPos);
}

/**
 * @brief Object with a model, a camera and transform fields
 */
struct Unk801EA7EC {
    u8 pad0[0x8];          // at 0x0
    RPGrpModel* pModel;    // at 0x8
    RPGrpCamera* pCamera;  // at 0xC
    f32 field_0x10;        // at 0x10
    f32 field_0x14;        // at 0x14
    f32 field_0x18;        // at 0x18
    f32 field_0x1C;        // at 0x1C
    f32 field_0x20;        // at 0x20
    f32 field_0x24;        // at 0x24
};

/**
 * @brief Updates the model transform and draws it
 */
extern "C" void fn_801EA7EC(Unk801EA7EC* pObj) {
    pObj->pCamera->CalcMatrix();

    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx._03 = pObj->field_0x10;
    mtx._13 = pObj->field_0x14;
    mtx._23 = pObj->field_0x18;

    nw4r::g3d::ScnObj* pScnObj = pObj->pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    nw4r::math::VEC3& rScale = const_cast<nw4r::math::VEC3&>(pObj->pModel->GetBaseScale());
    rScale.x = pObj->field_0x1C;
    rScale.y = pObj->field_0x20;
    rScale.z = pObj->field_0x24;

    pObj->pModel->UpdateFrame();
    pObj->pModel->Calc();
    pObj->pModel->Entry();
}

extern "C" f32 lbl_804C1F50;
extern "C" f32 lbl_804C1F54;
extern "C" f32 lbl_804C1F58;

/**
 * @brief Base with the vtable pointer at 0x68
 */
struct Unk801EA890AnmBase {
    u8 pad_0x68[0x68]; // at 0x0
};

/**
 * @brief Animation object seen through its vtable
 */
class Unk801EA890Anm : public Unk801EA890AnmBase {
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
    virtual void v12();
    virtual void v13();
    virtual void v14(int arg0, int arg1, f32 arg2);
};

/**
 * @brief Object with a model, a camera and animation fields
 */
struct Unk801EA890 {
    u8 pad0[0x8];          // at 0x0
    RPGrpModel* pModel;    // at 0x8
    RPGrpCamera* pCamera;  // at 0xC
    f32 unk10;             // at 0x10
    f32 unk14;             // at 0x14
    f32 unk18;             // at 0x18
    f32 unk1C;             // at 0x1C
    f32 unk20;             // at 0x20
    f32 unk24;             // at 0x24
};

/**
 * @brief Resets the camera and animation state
 */
