#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>

#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>

#include <Pack/RPGraphics/RPGrpModelMaterial.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023D998.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <cstring>

#include <Pack/RPGraphics/RPGrpModelResManager.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>

#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <Pack/RPUtility/RPUtlModel.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023BD9C.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub, int flags);
void fn_80218998(void* pArg);
void fn_80218AE4(void* pArg);
void fn_80218C28(void* pArg);
void fn_801BE340(void* pArg);
void fn_801BE348(void* pArg);

// Extern Data
extern u8 lbl_803C4990[];      // Virtual function table
f32 lbl_804A60F0[4];
extern Unk8023A7D4Context* lbl_804BF768;

// Extern Functions
void fn_801BC564(void* p1, void* p2, void* p3, f32* p4);
int fn_801BC418(void* p1, void* p2);
int fn_8023A7D4(Unk803C4990* pSelf, f32 a, f32 b, f32 c,
                const nw4r::math::VEC3* pPos, const nw4r::math::VEC3* pDir);
}

/**
 * @brief Destructor
 */
Unk803C49F8::~Unk803C49F8() {}

/**
 * @brief Constructor
 */
Unk803C49F8::Unk803C49F8(int type) : mpModel(NULL) {
    switch (type) {
    case 0:
        mUnk0C = 0.0f;
        break;
    case 1:
        mUnk0C = -180.0f;
        break;
    case 2:
        mUnk0C = 180.0f;
        break;
    }
}
extern "C" f32 lbl_804A4788[3];
extern "C" nw4r::math::VEC3 lbl_804A4794;
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);
extern "C" nw4r::math::VEC3 lbl_804A4794;

// Extern Functions
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);

// Extern Data
extern f32 lbl_804A4788[3];

extern "C" int fn_80223F7C(void* pObj, f32* pVec, f32 a, f32 b, f32 c);
extern "C" void fn_80223114(void* pObj, int a, int b);
extern "C" int fn_8021CAF8(void* pObj);
extern "C" void fn_801C7E80(void* pObj, int a, f32* pMtx, void* pSelf);

/**
 * @brief Object tested by the collision test
 *
 * TODO(fork): placeholder name and layout; nothing names the class.
 */
struct Unk8023C1C8Target {
    u8 pad_00[0x8];       // at 0x0
    nw4r::math::_VEC3 vec08; // at 0x8
    u8 pad_14[0x1B0];      // at 0x14
    s32 unk1C4;           // at 0x1C4
    u32 unk1C8;           // at 0x1C8
    u8 pad_1CC[0x10];     // at 0x1CC
    u8* p1DC;             // at 0x1DC
    u8 pad_1E0[0x4];      // at 0x1E0
    u32 unk1E4;           // at 0x1E4
    u32 unk1E8;           // at 0x1E8
};

// Extern Functions
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);

// Extern Data
extern Unk802356E4At770* lbl_804BF770;

/**
 * @brief Creates the resources of this unit's animated object
 */
extern "C" void fn_8023C4C8(Unk803C49F8* pSelf) {
    const char* pName;

    switch (lbl_804BF770->mUnk20) {
    case 1:
        pSelf->mType = 1;
        pName = "G3D/tns_Field_b.brres";
        break;
    case 0:
        pName = "G3D/tns_Field_a.brres";
        pSelf->mType = 0;
        break;
    }

    RPUtlGameResourceMgr* pRes = RPUtlGameResourceMgr::instance();
    RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();

    pMgr->CreateData(RPGrpModelResManager::Type_ResFile,
                     pRes->getFile(pName, 2));
    RPGrpHandle handle =
        pMgr->CreateData(RPGrpModelResManager::Type_ResFile,
                         pRes->getFile("G3D/tns_net_a.brres", 2));

    pSelf->mpModel = (Unk801BE444*)new Unk803C17E8;
    fn_801BE3CC(pSelf->mpModel, handle, "tns_net_a", 2, -1, 0, 0);
    pSelf->mpModel->mVec08.x = pSelf->mUnk0C;

    RPGrpModelAnm* pAnm = pSelf->mpModel->mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 2);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 0, handle,
                            "tns_net_a_back", 0);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 1, handle,
                            "tns_net_a_front", 0);
}

/**
 * @brief Frees the model of the object
 */
extern "C" void fn_8023C4C0(Unk803C49F8* pObj) {
    fn_801BE348(pObj->mpModel);
}

/**
 * @brief Drops the model of the object
 */
extern "C" void fn_8023C4B8(Unk803C49F8* pObj) {
    fn_801BE340(pObj->mpModel);
}

extern "C" bool fn_8023BD9C(void* pUnused, const nw4r::math::VEC3* pA, const nw4r::math::_VEC3* pB, f32 range, nw4r::math::VEC3* pOut, f32* pDist);

extern "C" int fn_8023BEF4(void* pUnused, const nw4r::math::_VEC3* pA, nw4r::math::VEC3* pOut, f32* pDist, f32 range);

/**
 * @brief Tests the animated object against a target and updates its flags
 */
extern "C" void fn_8023C1C8(Unk803C49F8* pSelf,
                            Unk8023C1C8Target* pTarget, int flag) {
    if (pTarget->unk1C4 == 2) {
        return;
    }

    nw4r::math::_VEC3 pos = pTarget->vec08;
    nw4r::math::VEC3 vecOut;
    nw4r::math::VEC3 vecA;
    f32 dist;
    f32 mtx[12];
    f32 range;
    int hit;
    RPGrpModelAnm* pAnm;

    pos.x -= pSelf->mUnk0C;

    range = lbl_804BF768->mpUnk1C->mUnkC;

    if (pSelf->mType != 0) {
        vecA.y = 5.4f;
        vecA.z = 0.0f;
        vecA.x = 63.95f;
        hit = fn_8023BD9C(pSelf, &vecA, &pos, range, &vecOut, &dist);
        vecA.x = -63.95f;
        hit |= fn_8023BD9C(pSelf, &vecA, &pos, range, &vecOut, &dist);

        if (hit != 0 && fn_80223F7C(pTarget, (f32*)&vecOut, dist, 0.2f, 0.5f) != 0) {
            pTarget->unk1E4 |= 0x40;
            pTarget->unk1E8 |= 0x40;
            if (flag != 0) {
                fn_80223114(pTarget, 0x21, !(pos.z >= 0.0f));
            }
            return;
        }
    }

    hit = fn_8023BEF4(pSelf, &pos, &vecOut, &dist, range);
    if (hit != 0) {
        f32 f2;
        f32 f3;

        if (hit == 1) {
            f3 = 0.05f;
            f2 = 0.2f;
        } else {
            f3 = 0.3f;
            f2 = 0.2f;
        }

        if (fn_80223F7C(pTarget, (f32*)&vecOut, dist, f2, f3) != 0) {
            pTarget->unk1E4 |= 2;
            pTarget->unk1E8 |= 2;

            if (flag != 0 && (pTarget->unk1C8 & 1) != 0) {
                int b = (fn_8021CAF8(pTarget->p1DC) == 0);
                int nb = !b;
                fn_80223114(pTarget, 0x1B, nb);
                pAnm = pSelf->mpModel->mpModel->GetModelAnm();

                if (nb == 0) {
                    pAnm->Start(RPGrpModelAnm::Anm_Chr, 1, 0.0f);
                    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 1, 1.0f);
                } else {
                    pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);
                    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 0, 1.0f);
                }

                PSMTXIdentity((f32(*)[4])mtx);
                if (!nb) {
                    mtx[11] = 1.0f;
                } else {
                    mtx[11] = -1.0f;
                }
                fn_801C7E80(lbl_804BF768->mpUnk2C, 5, mtx, pSelf);
            }
        }
    }
}

extern "C" void fn_8023C0F8(Unk803C49F8* pObj, s32 arg, f32 frame) {
    RPGrpModelAnm* pAnm = pObj->mpModel->mpModel->GetModelAnm();

    if (arg == 0) {
        pAnm->Start(RPGrpModelAnm::Anm_Chr, 1, 0.0f);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 1, frame);
    } else {
        pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 0, frame);
    }
}

/**
 * @brief Tests a position against a capsule and builds the contact vector
 */
extern "C" int fn_8023BEF4(void* pUnused, const nw4r::math::_VEC3* pA,
                           nw4r::math::VEC3* pOut, f32* pDist, f32 range) {
    (void)pUnused;
    f32 halfWidth = 63.95f;
    f32 len;
    f32 dy;
    f32 dist;

    if (pA->x >= halfWidth + range) {
        return 0;
    }
    if (pA->x <= -halfWidth - range) {
        return 0;
    }
    if (pA->y >= 10.7f + range) {
        return 0;
    }
    if (pA->z >= range) {
        return 0;
    }
    if (pA->z <= -range) {
        return 0;
    }

    dy = pA->y - (9.15f + 1.5500002f * nw4r::math::FAbs(pA->x) / halfWidth);
    if (dy > 0.0f) {
        len = dy * dy + pA->z * pA->z;
        dist = nw4r::math::FSqrt(len);
        *pDist = range - dist;
        if (*pDist <= 0.0f) {
            return 0;
        }
        if (dist == 0.0f) {
            pOut->x = lbl_804A4788[0];
            pOut->y = lbl_804A4788[1];
            pOut->z = lbl_804A4788[2];
        } else {
            dist = 1.0f / dist;
            pOut->x = 0.0f;
            pOut->y = dy * dist;
            pOut->z = pA->z * dist;
        }
        return 1;
    }

    if (pA->z >= 0.0f) {
        *pDist = range - pA->z;
        pOut->y = 0.0f;
        pOut->x = 0.0f;
        pOut->z = 1.0f;
    } else {
        *pDist = range + pA->z;
        pOut->y = 0.0f;
        pOut->x = 0.0f;
        pOut->z = -1.0f;
    }
    return 2;
}

/**
 * @brief Tests two positions and builds the horizontal vector between them
 */
extern "C" bool fn_8023BD9C(void* pUnused, const nw4r::math::VEC3* pA,
                            const nw4r::math::_VEC3* pB, f32 range,
                            nw4r::math::VEC3* pOut, f32* pDist) {
    (void)pUnused;
    nw4r::math::VEC3 delta;

    delta.x = pB->x - pA->x;
    delta.y = pB->y - pA->y;
    delta.z = pB->z - pA->z;

    if (delta.y >= 5.4f + range) {
        return false;
    }

    f32 distSq = delta.x * delta.x + delta.z * delta.z;
    f32 dist;

    if (distSq <= 0.0f) {
        dist = 0.0f;
    } else {
        dist = distSq * nw4r::math::FrSqrt(distSq);
    }

    if (dist >= 1.0f + range) {
        return false;
    }

    pOut->x = delta.x;
    pOut->y = 0.0f;
    pOut->z = delta.z;

    if (fn_801BE1A8(pOut, pOut) == 0) {
        pOut->x = lbl_804A4794.x;
        pOut->y = lbl_804A4794.y;
        pOut->z = lbl_804A4794.z;
    }

    *pDist = (1.0f + range) - dist;
    return true;
}
