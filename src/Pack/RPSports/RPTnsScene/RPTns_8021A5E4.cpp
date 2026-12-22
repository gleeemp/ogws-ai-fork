#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Extern Functions
// TODO(fork): R13 kept, base destructor: this compiler rejects `p->~RP_DEBUG_STUB_2()` and
// `((RP_DEBUG_STUB_2*)p)->~RP_DEBUG_STUB_2()` passes freeFlag -1 where retail passes 0
// (84.30%), so the call stays by its mangled name until Unk803C3CA8's own destructor can be
// written, which makes MWCC emit the class vtable and needs the seven slot functions of
// RPTns_8021A804/RPTns_80219F5C declared as its members first.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj, s32 freeFlag);

extern "C" void* fn_80219CD8(Unk803C3C78* pObj);
extern "C" void* fn_8022E81C(void* pMem);
extern "C" Unk8024C010* fn_8024C010(Unk8024C010* pMem, void* pOwner);

// Extern Functions
extern "C" s32 fn_80221F20(RPTnsSndSub* pObj, s32 idx, f32* pA, void* pVec, f32* pB, s32 count);
extern "C" void fn_80219968(Unk803C3D08* pObj, void* pOut, s32 arg, void* pVec, f32 a, f32 b);

// Extern Data
extern "C" f32 lbl_804A4770[];
extern "C" f32 lbl_804C1A20;

/**
 * @brief Updates the aim point of the player from the stick input
 *
 * @param pObj Object
 */
extern "C" void fn_8021A6B0(Unk803C3D08* pObj) {
    f32 fA;
    f32 fB;
    s32 state;

    if (fn_80221F20(pObj->mpUnk04->mpUnk14, 0, &fA, &pObj->mUnk54, &fB, 4)) {
        fn_80219968(pObj, &pObj->mUnk48, 0, &pObj->mUnk54, fA * lbl_804C1A20, fB);
        state = 0;
    } else if (fn_80221F20(pObj->mpUnk04->mpUnk14, 1, &fA, &pObj->mUnk54, &fB, 4)) {
        fn_80219968(pObj, &pObj->mUnk48, 1, &pObj->mUnk54, fA * lbl_804C1A20, fB);
        state = 1;
    } else {
        pObj->mUnk48.x = lbl_804A4770[0];
        pObj->mUnk48.y = lbl_804A4770[1];
        pObj->mUnk48.z = lbl_804A4770[2];
        pObj->mUnk54.x = lbl_804A4770[0];
        pObj->mUnk54.y = lbl_804A4770[1];
        pObj->mUnk54.z = lbl_804A4770[2];
        state = -1;
    }

    if (pObj->mUnk6C != state) {
        pObj->mUnk6C = state;
        pObj->mUnk30.x = lbl_804A4770[0];
        pObj->mUnk30.y = lbl_804A4770[1];
        pObj->mUnk30.z = lbl_804A4770[2];
        pObj->mUnk3C.x = lbl_804A4770[0];
        pObj->mUnk3C.y = lbl_804A4770[1];
        pObj->mUnk3C.z = lbl_804A4770[2];
    }
}
/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" Unk803C3CA8* fn_8021A654(Unk803C3CA8* pObj, s32 freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
extern void* lbl_803C3CA8[];

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" Unk803C3CA8* fn_8021A5E4(Unk803C3CA8* pObj) {
    fn_80219CD8(pObj);

    *(void**)pObj = lbl_803C3CA8;

    Unk8024C010* pFirst = (Unk8024C010*)::operator new(0x4474);
    if (pFirst != NULL) {
        pFirst = fn_8024C010(pFirst, pObj);
    }
    pObj->mpUnk0C = pFirst;

    void* pSecond = ::operator new(0x44C);
    if (pSecond != NULL) {
        pSecond = fn_8022E81C(pSecond);
    }
    pObj->mpUnk10 = pSecond;

    return pObj;
}
