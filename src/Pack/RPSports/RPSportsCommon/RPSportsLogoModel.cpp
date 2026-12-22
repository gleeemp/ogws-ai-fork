#include <decomp/decomp.h>
#include <types.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};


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
    pThis->m18 = (Callback*)-1;
    pThis->mC = 0;
    pThis->m1C = (Callback*)-1;
    // Clears both flag bytes at 0x10 through one word store
    *(u32*)&pThis->m10 = 0;
    pThis->m20 = (Callback*)-1;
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
extern "C" void fn_801EA554(RPSportsLogoModelCallback* pThis, const Callback& rA, const Callback& rB, u32 index) {
    pThis->m18[index] = rA;
    pThis->m1C[index] = rB;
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
    pThis->m18 = new Callback[pThis->m24];
    pThis->m1C = new Callback[pThis->m24];
    pThis->m20 = new Callback[pThis->m24];

    for (s32 i = 0; i < pThis->m24; i++) {
        pThis->m18[i] = NULL;
        pThis->m1C[i] = NULL;
        pThis->m20[i] = NULL;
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
    if (pThis->m18[pThis->m0] != NULL) {
        (pThis->m14->*pThis->m18[pThis->m0])();
    }
}

/**
 * @brief Runs the second callback of the current entry
 */
extern "C" void fn_801EA70C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE {
    if (pThis->m1C[pThis->m0] != NULL) {
        (pThis->m14->*pThis->m1C[pThis->m0])();
    }
}

/**
 * @brief Runs the third callback of the current entry
 */
extern "C" void fn_801EA76C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE {
    if (pThis->m20[pThis->m0] != NULL) {
        (pThis->m14->*pThis->m20[pThis->m0])();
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
 * @brief Grants access to the protected members of RPGrpModel
 */
class RPGrpModelAccessor : public RPGrpModel {
public:
    static RPGrpModelAnm* GetModelAnm(RPGrpModel* pModel) {
        return pModel->*(&RPGrpModelAccessor::mpModelAnm);
    }

    static void SetDrawScene(RPGrpModel* pModel, u8 drawScene) {
        pModel->*(&RPGrpModelAccessor::mDrawScene) = drawScene;
    }
};


/**
 * @brief Resets the camera position and animation state
 *
 * @param pThis Object with the model and camera
 */
extern "C" void fn_801EA890(Unk801EA890* pThis) {
    f32 a = 0.0f;
    f32 c = 13.0f;
    f32 b = 65.0f;

    nw4r::math::VEC3 v(a, a, b);
    pThis->pCamera->mPosition = v;

    pThis->unk10 = a;
    pThis->unk14 = a;
    pThis->unk18 = a;
    pThis->unk1C = c;
    pThis->unk20 = c;
    pThis->unk24 = c;

    Unk801EA890Anm* pAnm =
        (Unk801EA890Anm*)RPGrpModelAccessor::GetModelAnm(pThis->pModel);
    pAnm->v14(0, 0, a);
}

/**
 * @brief Object holding the logo model
 */
struct Unk801EA90C {
    u8 pad0[5];         // at 0x0
    u8 unk5;            // at 0x5
    u8 pad6[2];         // at 0x6
    RPGrpModel* pModel; // at 0x8
};

/**
 * @brief Animation object seen through its vtable
 * @details The Regist slot takes a fourth argument the class header omits.
 */
class Unk801EA90CAnm {
public:
    u8 pad_0x68[0x68]; // at 0x0

    virtual void v0();
    virtual void Regist(int anm, int idx, u16 handle, u32 flags);
};

/**
 * @brief Creates the logo model from its resource archive
 *
 * @param pThis Object holding the model
 * @param pArchive Resource archive, or NULL for the common one
 */
extern "C" void fn_801EA90C(Unk801EA90C* pThis, EGG::Archive* pArchive) {
    if (pArchive == NULL) {
        pArchive = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    }

    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();

    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, "G3D/logo_model.brres", NULL);
    RPGrpHandle fileHandle =
        pResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);

    void* pMdl = pResMgr->GetPtr(RPGrpModelResManager::Type_ResMdl, fileHandle,
                                 "logo_model");
    RPGrpHandle mdlHandle =
        pResMgr->CreateData(RPGrpModelResManager::Type_ResMdl, pMdl, 0);

    void* pChr = pResMgr->GetPtr(RPGrpModelResManager::Type_ResAnmChr,
                                 fileHandle, "logo_model");
    RPGrpHandle chrHandle =
        pResMgr->CreateData(RPGrpModelResManager::Type_ResAnmChr, pChr, 0);

    pThis->pModel = RPGrpModel::Construct(mdlHandle, 1, 0, 0);

    RPGrpModelAccessor::GetModelAnm(pThis->pModel)
        ->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
    ((Unk801EA90CAnm*)RPGrpModelAccessor::GetModelAnm(pThis->pModel))
        ->Regist(RPGrpModelAnm::Anm_Chr, 0, chrHandle, 0);

    RPGrpModelAccessor::SetDrawScene(pThis->pModel, pThis->unk5);
}
