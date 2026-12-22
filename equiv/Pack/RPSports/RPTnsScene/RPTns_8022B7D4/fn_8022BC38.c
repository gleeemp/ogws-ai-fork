#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>

struct Vec3B {
    f32 x, y, z;
};

// Extern Functions
extern "C" s32 fn_8022870C(void* pObj, Vec3B* pVec, f32 arg);
extern "C" void fn_801BE348(void* pObj);
extern "C" void fn_8022B7D4(void* pObj);

// Extern Data
extern "C" void* lbl_804BF768;
extern "C" f32 lbl_804C28D8;

//! Animation at 0xC of Unk8022BC38Obj, as fn_8022BC38 sees it
//!
//! fabricated: name and body; the fields are the ones the function reads.
struct Unk8022BC38Anm {
    u8 pad00[0x8];      // at 0x0
    Vec3B mPos;         // at 0x8
};

//! Scene object this function is given, as fn_8022BC38 sees it
//!
//! fabricated: name and body; the fields are the ones the function reads.
struct Unk8022BC38Obj {
    u8 pad00[0x8];   // at 0x0
    void* mpUnk08;   // at 0x8
    Unk8022BC38Anm* mpAnm; // at 0xC (the animation whose position is tested)
    u8 pad10[0x8];   // at 0x10
    u32 mFlag18;     // at 0x18
};

//! Sub-object at +0x14 of lbl_804BF768, as fn_8022BC38 sees it
//!
//! fabricated: name and body; the fields are the ones the function reads.
struct Unk8022BC38Mgr {
    u8 pad00[0x18];     // at 0x0
    void* mpUnk18;      // at 0x18
    void* mpUnk1C;      // at 0x1C
};

//! Global lbl_804BF768 as fn_8022BC38 sees it: the pointer at +0x14 is the manager
struct Unk804BF768Ctx {
    u8 pad00[0x14];           // at 0x0
    Unk8022BC38Mgr* mpMgr;    // at 0x14
};

/**
 * @brief Tests the animation's position against two objects of the scene, sets the object's flag from
 * whether either one reports it, and releases the two pointers it holds.
 *
 * The animation's position is copied, lifted by lbl_804C28D8 on its y axis, and used as the test point
 * of both tests.
 */
extern "C" void fn_8022BC38(Unk8022BC38Obj* pObj) {
    f32 offset = lbl_804C28D8;

    Vec3B pos = pObj->mpAnm->mPos;
    pos.y += offset;

    Unk804BF768Ctx* pCtx = (Unk804BF768Ctx*)lbl_804BF768;
    Unk8022BC38Mgr* pMgr = pCtx->mpMgr;
    void* pA = pMgr->mpUnk1C;
    void* pB = pMgr->mpUnk18;

    s32 hitA = fn_8022870C(pA, &pos, lbl_804C28D8);
    s32 hitB = fn_8022870C(pB, &pos, lbl_804C28D8);

    if ((hitB | hitA) != 0) {
        pObj->mFlag18 = 1;
    } else {
        pObj->mFlag18 = 0;
    }

    fn_801BE348(pObj->mpAnm);
    fn_8022B7D4(pObj);
    fn_801BE348(pObj->mpUnk08);
}
