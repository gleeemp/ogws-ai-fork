#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <cstring>

extern "C" {
// Extern Functions
void fn_80218AE4(Unk803C38F8* pArg);
s32 fn_8021CAD4(void* pArg);
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub, int flags);
void fn_80218998(void* pArg, void* pArg2);
void fn_80218C28(void* pArg);
void fn_80218D2C(void* pArg);

// Extern Data
extern u8 lbl_803C48D0[];
extern u8 lbl_803C44D0[];
extern const f32 lbl_804C29A0;
extern const f32 lbl_804C29D0;
extern const f32 lbl_804C29D4;
extern const f32 lbl_804C29D8;
extern const f32 lbl_804C29E0;
extern const f32 lbl_804C29E4;
extern const f32 lbl_804C29E8;
extern f32 lbl_804A6078[18];
extern Vec* lbl_804BDDF8;
extern RPTnsSndMgr* lbl_804BF768;
}

/**
 * @brief Tennis scene state, as seen by this unit
 */
struct Unk8022EEB4 {
    void** vtable;        // at 0x0
    void* p04;            // at 0x4
    u8 pad_08[0x2E0];      // at 0x8
    f32 unk2E8;           // at 0x2E8
    u8 pad_2EC[0xC];      // at 0x2EC
    s32 unk2F8;           // at 0x2F8
    u8 pad_2FC[0x4];      // at 0x2FC
    s32 unk300;           // at 0x300
    u8 pad_304[0x54];     // at 0x304
    void* p358;           // at 0x358
};

/**
 * @brief Object with a virtual function at vtable offset 0x4C
 */
class UnkVt8022EF18 {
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
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
};

struct UnkChainA {
    u8 pad_00[0x24]; // at 0x0
    void* p24;      // at 0x24
};


// TODO(fork): R13 kept, the destructor chain is inlined: retail's body calls the
// RP_DEBUG_STUB_2 destructor directly with flag 0 after three null guards, but the
// fork's Unk803C38F8 and Unk803C3950 destructors are out of line, so a written-out
// destructor of the derived class calls Unk803C38F8's own destructor after one
// guard instead. The same wall was left as a TODO on fn_8023BD18 in RPTns_8023A7D4.
extern "C" Unk8022EEB4* fn_8022F18C(Unk8022EEB4* pSelf, int flags) {
    if (pSelf != NULL) {
        if (pSelf != NULL) {
            if (pSelf != NULL) {
                __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pSelf, 0);
            }
        }
        if (flags > 0) {
            ::operator delete(pSelf);
        }
    }
    return pSelf;
}

extern "C" Unk8022EEB4* fn_8022F144(Unk8022EEB4* pSelf) {
    fn_80218D2C(pSelf);
    pSelf->vtable = (void**)lbl_803C44D0;
    pSelf->p358 = ::operator new[](0xD70);
    return pSelf;
}

extern "C" void fn_8022F140(Unk8022EEB4* pSelf) {
    fn_80218C28(pSelf);
}

/**
 * @brief Places the marker array around the object
 *
 * @param pObj Object
 */
extern "C" void fn_8022F06C(Unk803C38F8* pObj) {
    fn_80218AE4(pObj);

    s32 mode = fn_8021CAD4(pObj->mpSound);
    const Vec* pPos = &lbl_804BDDF8[mode != 0];

    f32 x = pPos->x;

    pObj->mPos.x = x;
    pObj->mPos.y = pPos->y;
    pObj->mPos.z = pPos->z;

    // The marker is mirrored when the view is
    if ((s32)pObj->mpSound->mpUnk38->mUnk14 != 0) {
        pObj->mPos.x = -x;
    }

    pObj->mUnk4C.x = pObj->mPos.x;
    pObj->mUnk4C.y = pObj->mPos.y;
    pObj->mUnk4C.z = pObj->mPos.z;

    TrailEntry* pEntry = &pObj->mTrail[31];
    do {
        pEntry->x = pObj->mPos.x;
        pEntry->y = pObj->mPos.y;
        pEntry->z = pObj->mPos.z;
        pEntry->w = lbl_804C29E0;
        pEntry->state = 3;
    } while (--pEntry >= pObj->mTrail);

    pObj->mpTrail = pObj->mTrail;
}

extern "C" void fn_8022F05C(Unk8022EEB4* pSelf) {
    memcpy(pSelf->p358, pSelf, 0x35C);
}

extern "C" void fn_8022F050(Unk8022EEB4* pSelf) {
    memcpy(pSelf, pSelf->p358, 0x35C);
}

extern "C" void fn_8022F028(Unk803C38F8* pSelf, void* pArg) {
    RPTnsSndMgr* pMgr = lbl_804BF768;

    if (pMgr->mpInfoHolder->mpInfo->mUnk04 != 3) {
        pSelf->mUnk300 = 0;
        fn_80218998(pSelf, pArg);
    }
}

extern "C" void fn_8022EFF0(Unk803C38F8* pSelf) {
    if (pSelf->mUnk2F8 <= 0) {
        pSelf->mUnk2E8 = lbl_804C29E8;
    } else {
        pSelf->mUnk2E8 = lbl_804C29E0;
    }
    pSelf->mUnk2E8 *= pSelf->mpSound->mUnk88;
}

/**
 * @brief Fills the trail with the marker and scales the object's vector
 *
 * @param pObj Object
 */
extern "C" void fn_8022EF28(Unk803C38F8* pObj) {
    pObj->mUnk300 = 1;

    const Vec* pPos = lbl_804BDDF8;
    Vec pos = *pPos;

    // The marker is mirrored when the view is
    if ((s32)pObj->mpSound->mpUnk38->mUnk14 != 0) {
        pos.x = -pos.x;
    }

    TrailEntry* pEntry = &pObj->mTrail[31];
    do {
        pEntry->x = pos.x;
        pEntry->y = pos.y;
        pEntry->z = pos.z;
        pEntry->w = lbl_804C29E0;
        pEntry->state = 3;
    } while (--pEntry >= pObj->mTrail);

    const Vec* pNext = &lbl_804BDDF8[1];

    pObj->mTrail[31].x = pNext->x;
    pObj->mTrail[31].y = pNext->y;
    pObj->mTrail[31].z = pNext->z;

    pObj->mpTrail = pObj->mTrail;

    nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pObj->mUnk2DC,
                          (nw4r::math::VEC3*)&pObj->mUnk2DC, lbl_804C29E4);
}

extern "C" void fn_8022EF18(UnkVt8022EF18* pObj) {
    pObj->v17();
}

extern "C" void fn_8022EEB4(void) {
    f32 f0 = lbl_804C29D8;
    f32 f1 = lbl_804C29D4;
    f32 f2 = lbl_804C29A0;
    f32 f3 = lbl_804C29D0;

    lbl_804A6078[0] = f3;
    lbl_804A6078[1] = f2;
    lbl_804A6078[2] = f1;
    lbl_804A6078[3] = f0;
    lbl_804A6078[4] = f2;
    lbl_804A6078[5] = f1;
    lbl_804A6078[6] = f3;
    lbl_804A6078[7] = f2;
    lbl_804A6078[8] = f3;
    lbl_804A6078[9] = f0;
    lbl_804A6078[10] = f2;
    lbl_804A6078[11] = f3;
    lbl_804A6078[12] = f2;
    lbl_804A6078[13] = f2;
    lbl_804A6078[14] = f1;
    lbl_804A6078[15] = f2;
    lbl_804A6078[16] = f2;
    lbl_804A6078[17] = f3;
}
