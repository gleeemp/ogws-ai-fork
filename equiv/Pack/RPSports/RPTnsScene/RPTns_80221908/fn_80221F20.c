// Behaviour-equivalent tier: the trail's state change, then a frame-stepped blend
// towards the entry it finds, returned as that entry or NULL.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80221908.h>

extern "C" {
extern const f32 lbl_804C1A24;
RPTnsSndEntry* fn_8021BD48(void* pObj);
void fn_8021BE0C(void* pObj);
void fn_8021BDB4(void* pObj, s32 arg);
void fn_8021BDC8(void* pObj);
void fn_802232D0(void* pObj, s32 arg);
void fn_802232BC(void* pObj, s32 arg);
void fn_8022359C(void* pObj, s32 arg);
void fn_802224DC(Unk803C40B8* pObj, s32 arg);
BOOL fn_8022256C(void* pObj);
BOOL fn_802220B0(Unk803C40B8* pObj, void* pData);
void fn_8021D26C(void* pUnk, void* pOut, void* pIn);
void fn_80221B94(Unk803C40B8* pObj, nw4r::math::VEC3* pIn, f32* pAngle, f32* pLength);
}

class UnkTnsSndPosVirt {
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
};

extern "C" RPTnsSndEntry* fn_80221F20(Unk803C40B8* pObj, s32 state, f32* pValue, nw4r::math::VEC3* pVec,
                           f32* pAngle, s32 count) {
    RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpSound);
    if (pEntry == NULL) {
        return NULL;
    }

    fn_8021BE0C(pObj->mpSound);
    fn_802232D0(pEntry, 0);

    while (--count >= 0) {
        fn_8022359C(pEntry, 0);
        fn_8021BDB4(pObj->mpSound, 0);
    }

    fn_802224DC(pObj, state);
    ((UnkTnsSndPosVirt*)pObj->mpSound->mpUnk0C)->v11();

    RPTnsSndEntry* pResult = NULL;
    for (;;) {
        fn_8022359C(pEntry, 0);
        fn_8021BDB4(pObj->mpSound, 0);

        if (fn_8022256C(pObj)) {
            pResult = NULL;
            break;
        }

        if (fn_802220B0(pObj, &pEntry->mVec08)) {
            if (pValue != NULL) {
                *pValue = pObj->mUnk0C * lbl_804C1A24;
            }
            if (pVec != NULL) {
                fn_8021D26C(pObj->mpSound, pVec, &pEntry->mVec08);
                if (pAngle != NULL) {
                    f32 length;
                    fn_80221B94(pObj, pVec, pAngle, &length);
                }
            }
            pResult = pEntry;
            break;
        }
    }

    fn_8021BDC8(pObj->mpSound);
    fn_802232BC(pEntry, 0);
    return pResult;
}
