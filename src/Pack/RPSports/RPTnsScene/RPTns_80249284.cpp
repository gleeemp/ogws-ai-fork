#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <egg/math.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>
#include <math.h>

extern "C" {
/**
 * @brief Global object at lbl_804A6398
 */
struct Unk804A6398 {
    f32 field_0x0;  // offset 0x0, size 0x4
    f32 field_0x4;  // offset 0x4, size 0x4
    f32 field_0x8;  // offset 0x8, size 0x4
};

// Declarations of functions defined in other units
extern "C" void fn_801BE340(void* pObj);
// Declarations of data defined in other units
Unk804A6398 lbl_804A6398;
extern "C" Vec lbl_804A4770;
extern "C" void fn_801BD9F4(nw4r::math::VEC3* pOut,
                            const nw4r::math::MTX33* pMtx,
                            const nw4r::math::VEC3* pVec);
extern "C" s32 fn_801BC7C8(void* pObj, f32* pVec, f32 radius);
extern "C" s32 fn_801BC418(void* pObj, f32* pOut);
extern "C" s32 fn_8023BEF4(void* pObj, f32* pVec, f32* pOut1, f32* pOut2,
                           f32 radius);
extern "C" void fn_801BE348(void* pObj);
extern "C" void fn_801BD8C0(void* pDst0, void* pDst1, void* pSrc);

/**
 * @brief Dispatches on the flag at 0x4C
 */
void fn_80249284(Unk8024846C* pObj) {
    if (pObj->field_0x4C != 0) {
        fn_801BE340((void*)pObj->field_0x48);
    } else {
        fn_801BE340(pObj);
    }
}

/**
 * @brief Resets the three global floats
 */
void fn_802499D8(void) {
    lbl_804A6398.field_0x0 = 0.0f;
    lbl_804A6398.field_0x4 = 9.0f;
    lbl_804A6398.field_0x8 = 0.0f;
}

/**
 * @brief Destroys and optionally frees an object
 */
void* fn_8024997C(Unk803C4E48* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The head destructor checks the pointer again before the base one
        pObj->UnkDebugHead::~UnkDebugHead();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

// Declarations of data defined in other units, used by fn_8024A5CC
extern void* lbl_804BF768;
extern "C" void* fn_801BE444(void* pObj);

// Declarations of data defined in other units
extern "C" u32 lbl_803C4E48[];

/**
 * @brief Constructor
 */
void* fn_80249908(Unk8024846C* pObj) {
    fn_801BE444(pObj);
    pObj->field_0x00 = (u32)lbl_803C4E48;

    void* p1 = ::operator new(0x44);
    if (p1 != NULL) {
        p1 = fn_801BE444(p1);
    }
    pObj->field_0x44 = (u32)p1;

    void* p2 = ::operator new(0x44);
    if (p2 != NULL) {
        p2 = fn_801BE444(p2);
    }
    pObj->field_0x48 = (u32)p2;
    pObj->field_0x4C = 0;
    return pObj;
}

struct Unk8024929C {
    u8 pad_00[0x8];
    EGG::Vector3f mPos;    // at 0x8
    nw4r::math::MTX33 mMtx; // at 0x14
    u8 pad_38[0x50 - 0x38];
    EGG::Vector3f mTarget; // at 0x50
};

/**
 * @brief Advances the object along its facing direction until it is clear
 */
// TODO(fork): 92.64% registers: retail holds the object in r31 and the vector in r28,
// and its hit record and scaled products sit elsewhere in the frame.
void fn_8024929C(void* pObj, f32* pVec) {
    u8* pBytes = (u8*)pObj;
    Unk8024929C* pSelf = (Unk8024929C*)pObj;

    if (*(s32*)((u8*)*(void**)((u8*)lbl_804BF768 + 0x2C) + 0x14) != 1) {
        f32 boundsMin[3];
        f32 boundsMax[3];
        nw4r::math::VEC3 fwd;
        EGG::Vector3f diff;
        f32 len;
        f32 stepLen;
        s32 found;
        s32 i;

        fn_801BD9F4(&fwd, &pSelf->mMtx,
                    (const nw4r::math::VEC3*)&lbl_804A6398);

        pSelf->mTarget.x = pSelf->mPos.x + fwd.x;
        pSelf->mTarget.y = pSelf->mPos.y + fwd.y;
        pSelf->mTarget.z = pSelf->mPos.z + fwd.z;

        diff.x = pSelf->mTarget.x - pVec[0];
        diff.y = pSelf->mTarget.y - pVec[1];
        diff.z = pSelf->mTarget.z - pVec[2];

        len = PSVECMag((const Vec*)diff);

        if (len == 0.0f) {
            diff.x = lbl_804A4770.x;
            diff.y = lbl_804A4770.y;
            diff.z = lbl_804A4770.z;
        } else {
            f32 scale = 2.0f / len;
            diff *= scale;
        }

        {
            void* pSub = *(void**)((u8*)lbl_804BF768 + 0x28);
            void* pCtx2 = *(void**)((u8*)pSub + 0x38);
            void* pCtx = *(void**)((u8*)*(void**)((u8*)pSub + 0x34) + 0xC);

            EGG::Vector3f step = *(const EGG::Vector3f*)pVec;
            stepLen = 0.0f;
            const f32 zero = 0.0f;
            const f32 one = 2.0f;

            for (;;) {
                if (stepLen + one >= len) {
                    stepLen = len;
                    step = pSelf->mTarget;
                } else {
                    stepLen += one;
                    step.x += diff.x;
                    step.y += diff.y;
                    step.z += diff.z;
                }

                boundsMin[0] = boundsMin[1] = boundsMin[2] = zero;
                boundsMax[0] = boundsMax[1] = boundsMax[2] = zero;
                found = 0;

                if (fn_801BC7C8(pCtx, &step.x, 2.7f) != 0) {
                    f32 hit[4];
                    while (fn_801BC418(pCtx, hit) != 0) {
                        f32 scaled[3];
                        scaled[0] = hit[0] * hit[3];
                        scaled[1] = hit[1] * hit[3];
                        scaled[2] = hit[2] * hit[3];
                        for (i = 0; i < 3; i++) {
                            if (scaled[i] < boundsMin[i]) {
                                boundsMin[i] = scaled[i];
                            } else if (scaled[i] > boundsMax[i]) {
                                boundsMax[i] = scaled[i];
                            }
                        }
                        found = 1;
                    }
                }

                if (pCtx2 != NULL) {
                    f32 outVec[3];
                    f32 outScale[3];
                    if (fn_8023BEF4(pCtx2, &step.x, outVec, outScale,
                                    2.7f) != 0) {
                        f32 scaled[3];
                        scaled[0] = outVec[0] * outScale[0];
                        scaled[1] = outVec[1] * outScale[0];
                        scaled[2] = outVec[2] * outScale[0];
                        for (i = 0; i < 3; i++) {
                            if (scaled[i] < boundsMin[i]) {
                                boundsMin[i] = scaled[i];
                            } else if (scaled[i] > boundsMax[i]) {
                                boundsMax[i] = scaled[i];
                            }
                        }
                        found = 1;
                    }
                }

                if (found != 0) {
                    step.x += boundsMin[0] + boundsMax[0];
                    step.y += boundsMin[1] + boundsMax[1];
                    step.z += boundsMin[2] + boundsMax[2];
                    pSelf->mPos.x = step.x - fwd.x;
                    pSelf->mPos.y = step.y - fwd.y;
                    pSelf->mPos.z = step.z - fwd.z;
                    break;
                }

                if (!(stepLen < len)) {
                    break;
                }
            }
        }
    }

    fn_801BE348(pObj);
    {
        RPGrpModel* pModel = (RPGrpModel*)*(void**)(pBytes + 4);
        void* pResult = (void*)pModel->GetWorldMtx(0);
        void* p44 = *(void**)(pBytes + 0x44);
        fn_801BD8C0((u8*)p44 + 8, (u8*)p44 + 0x14, pResult);
        fn_801BE348(p44);
        void* p48 = *(void**)(pBytes + 0x48);
        fn_801BD8C0((u8*)p48 + 8, (u8*)p48 + 0x14, pResult);
        fn_801BE348(p48);
    }
}

// Declarations of functions defined in other units, used by fn_80249740
extern "C" void fn_801BE3CC(void* pObj, u16 handle, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);

// Declarations of data defined in other units, used by fn_80249740

/**
 * @brief Object reached at +0x44 of the training scene, as fn_80249740 sees it
 */
struct Unk80249740Model {
    u8 pad_00[0x4];   // at 0x0
    RPGrpModel* mp04; // at 0x4
};

/**
 * @brief Creates the model resources of the training scene
 */
// TODO(fork): 99.12% layout/types: retail passes a fifth, defaulted-zero
// argument to the 0x10 vtable slot of RegistFromResFile; widening the pure
// virtual reaches 100% but its definitions live in RPGrpModelAnmImplement.cpp,
// outside this ticket's files (the same shape is noted in RPSportsLytTitleBG.cpp).
extern "C" void fn_80249740(Unk8024846C* pObj) {
    RPUtlGameResourceMgr* pResMgr = RPUtlGameResourceMgr::instance();
    RPGrpModelResManager* pModelResMgr = RPGrpModelResManager::GetCurrent();

    void* pFile = pResMgr->getFile("G3D/tns_racket.brres", 0);
    RPGrpHandle handle = pModelResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile);
    fn_801BE3CC(pObj, handle, "tns_racket", 2, -1, 0, 3);

    RPGrpModelAnm* pAnm = ((RPGrpModel*)pObj->field_0x04)->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexPat, 1);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexPat, 0, handle,
                            "tns_racket");
    pAnm->Start(RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
    pAnm->SetFrame(RPGrpModelAnm::Anm_TexPat, 0, 2.0f);

    pFile = pResMgr->getFile("G3D/tns_r_shadow.brres", 0);
    handle = pModelResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile);
    fn_801BE3CC((void*)pObj->field_0x44, handle, "tns_r_shadow", 2, -1, 0,
                0);
    ((Unk80249740Model*)pObj->field_0x44)->mp04->CreateBoundingInfo(1);

    pFile = pResMgr->getFile("G3D/tns_r_color.brres", 0);
    handle = pModelResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile);
    fn_801BE3CC((void*)pObj->field_0x48, handle, "tns_r_color", 2, -1, 0,
                0x100);
}

} // extern "C"
