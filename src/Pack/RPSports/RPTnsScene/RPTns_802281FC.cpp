#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj, s32 freeFlag);

void __ct__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj);
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
f64 acos(f64 x);
f64 asin(f64 x);
void* fn_801BE9BC(void* pMem);
void fn_801BE098(nw4r::math::MTX34* pMtx, const nw4r::math::VEC3* pPos,
                 const nw4r::math::MTX33* pRot);
void fn_801BDF7C(nw4r::math::MTX34* pDst, const nw4r::math::MTX34* pSrc);
void fn_801BE7C0(UnkViewClipper* pClipper, const nw4r::math::MTX34* pMtx,
                 const nw4r::math::VEC3* pVec, f32 radius);
u32 fn_801BE574(UnkViewClipper* pClipper, nw4r::math::VEC3* pVec, f32* pDist);
void fn_80229564(void* pObj, f32* pVec, f32* pRot);

// Extern Data
extern s32 sTVMode__Q23EGG6Screen;
extern u16 sTVModeWidths__Q23EGG6Screen[4];

extern const f32 lbl_804C2780;
extern const f32 lbl_804C2784;
extern const f32 lbl_804C2794;
extern const f32 lbl_804C27A0;
extern const f32 lbl_804C27A4;
extern const f32 lbl_804C2788;
extern const f32 lbl_804C2798;
extern const f32 lbl_804C279C;
extern const f32 lbl_804C27D8;
extern const f32 lbl_804C27DC;
extern const f32 lbl_804C27F8;
extern u8 lbl_803C42A8[];
extern u8 lbl_803C42E0[];
extern nw4r::math::VEC3 lbl_804A4770;
extern UnkRow lbl_804A47AC[3];
}

/**
 * @brief Vtable slot of an object of an unidentified class
 *
 * TODO(fork): placeholder; fn_8022A740 forwards its argument to the slot at
 * 0x48 of the object it is given, which is a member of the Sports context, and
 * nothing in this unit says which class that object belongs to.
 */
class Unk8022A740Vt {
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
};

/**
 * @brief Forwards to the virtual function at 0x1C
 *
 * @param pObj Object
 */
extern "C" void fn_80228518(Unk803C42A8* pObj) {
    pObj->unk1C();
}

/**
 * @brief Forwards to the virtual function at 0xC
 *
 * @param pObj Object
 */
// mwcc inlines this thunk into fn_80228B30 without the attribute, which retail
// does not do.
extern "C" void fn_8022852C(Unk803C42A8* pObj) __attribute__((never_inline));
extern "C" void fn_8022852C(Unk803C42A8* pObj) {
    pObj->unk0C();
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
// TODO(fork): R13 kept, the base constructor is called by its mangled name and
// the vtable is stored by hand: seven sibling units call this function as
// fn_80228540, so giving it the class's own body would rename the symbol.
extern "C" Unk803C42A8* fn_80228540(Unk803C42A8* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);

    *(void**)pObj = lbl_803C42A8;

    pObj->mPos.x = lbl_804A4770.x;
    pObj->mPos.y = lbl_804A4770.y;
    pObj->mPos.z = lbl_804A4770.z;

    *(UnkRow*)&pObj->mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&pObj->mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&pObj->mRot.m[2][0] = lbl_804A47AC[2];

    pObj->mpUnk40 = &lbl_804A4770;
    pObj->mpOwner = NULL;

    pObj->mUnk38 = lbl_804C2798;
    pObj->mUnk3C = lbl_804C279C;
    pObj->mUnk44 = lbl_804A4770;
    pObj->mUnk50 = lbl_804A4770;
    pObj->mUnk5C = lbl_804C2788;

    return pObj;
}

/**
 * @brief Constructor of the actor with a clip test
 *
 * @param pObj Object
 * @return Object
 */
// TODO(fork): R13 kept with the base constructor's mangled name and the stored
// vtable, for the reason fn_80228540 gives.
extern "C" void* fn_8022A0C4(Unk803C42E0* pObj) {
    fn_80228540(pObj);

    pObj->mUnk74 = 0;
    *(void**)pObj = lbl_803C42E0;

    UnkViewClipper* pClipper = (UnkViewClipper*)::operator new(0x4C);
    if (pClipper != NULL) {
        pClipper = (UnkViewClipper*)fn_801BE9BC(pClipper);
    }

    pObj->mpClipper = pClipper;

    return pObj;
}

/**
 * @brief Virtual function thunk
 *
 * @param pObj Object
 * @param arg Argument
 */
extern "C" void fn_8022A740(Unk8022A740Vt* pObj, u32 arg) {
    (void)arg;
    pObj->v16();
}

/**
 * @brief Destroys the object and frees it when asked to
 */
Unk803C42D0::~Unk803C42D0() {}

/**
 * @brief Queues the given index as the next actor to switch to
 *
 * @param index New index
 * @param force Whether to queue it even when unchanged
 * @return Whether the index was queued
 */
extern "C" s32 fn_802287E4(Unk803C42D0* pObj, s32 index, s32 force) {
    if (force != 0 && index == pObj->mCurrentIndex) {
        return 0;
    }

    pObj->mPendingIndex = index;
    return 1;
}

/**
 * @brief Fills the given position, rotation matrix and angle of this actor
 *
 * @param pPos Output position
 * @param pMtx Output rotation matrix
 * @param pAngle Output angle
 */
void Unk803C42A8::unk20(nw4r::math::VEC3* pPos, nw4r::math::MTX33* pMtx,
                        f32* pAngle) {
    pPos->x = mPos.x;
    pPos->y = mPos.y;
    pPos->z = mPos.z;

    *(UnkRow*)&pMtx->m[0][0] = *(UnkRow*)&mRot.m[0][0];
    *(UnkRow*)&pMtx->m[1][0] = *(UnkRow*)&mRot.m[1][0];
    *(UnkRow*)&pMtx->m[2][0] = *(UnkRow*)&mRot.m[2][0];

    *pAngle = mUnk38;
}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk18() {}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk14() {}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk10() {}

/**
 * @brief Destroys the object and frees it when asked to
 */
Unk803C42A8::~Unk803C42A8() {}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk0C() {}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk1C() {}

/**
 * @brief Destroys the object and frees it when asked to
 */
Unk803C42E0::~Unk803C42E0() {}

/**
 * @brief Unused stub
 */
void Unk803C42E0::unk10() {}

/**
 * @brief Resets the state of this actor to the default pose
 */
void Unk803C42E0::unk14() {
    mPos = lbl_804A4770;
    *(UnkRow*)&mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&mRot.m[2][0] = lbl_804A47AC[2];

    if (mpOwner->mMode == 1) {
        mRot.m[0][0] = lbl_804C27D8;
        mRot.m[2][2] = lbl_804C27D8;
    }

    mUnk64 = lbl_804C27DC;
    mUnk68 = lbl_804C27DC;
    mUnk6C = lbl_804C27DC;
    mUnk7C = lbl_804A4770;
    mUnk88 = lbl_804C27DC;
    mUnk8C = lbl_804C27DC;

    fn_80229564(this, &mPos.x, &mRot.m[0][0]);

    f32 ratio = lbl_804C27F8;
    f32 len = __fabsf(mRot.m[2][1]);
    if (len > lbl_804C27DC) {
        ratio = mPos.y / len;
    }

    mUnk50.x = mPos.x - mRot.m[2][0] * ratio;
    mUnk50.y = mPos.y - mRot.m[2][1] * ratio;
    mUnk50.z = mPos.z - mRot.m[2][2] * ratio;
}

/**
 * @brief Unused stub
 */
void Unk803C42E0::unk0C() {
    mUnk74 = 5;

    mPos = lbl_804A4770;
    *(UnkRow*)&mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&mRot.m[2][0] = lbl_804A47AC[2];

    mUnk70 = 2;

    if (mpOwner->mMode == 1) {
        mRot.m[0][0] = lbl_804C27D8;
        mRot.m[2][2] = lbl_804C27D8;
    }

    mUnk78 = lbl_804C27DC;
    mUnk7C = lbl_804A4770;
    mUnk88 = lbl_804C27DC;
    mUnk8C = lbl_804C27DC;
}

/**
 * @brief Switches the actor waiting in the queue to the current one
 */
extern "C" void fn_80228A9C(Unk803C42D0* pObj) {
    s32 index = pObj->mPendingIndex;
    if (index >= 0) {
        Unk803C42A8* pPrevious = pObj->mpCurrent;
        pObj->mCurrentIndex = index;
        pObj->mpPrevious = pPrevious;
        pObj->mpCurrent = pObj->mpActors[index];

        pPrevious->unk18();
        pObj->mpCurrent->unk14();

        pObj->mPendingIndex = -1;
    }

    pObj->mpCurrent->unk10();
}

/**
 * @brief Resets the actor list and the extents of this scene
 */
// TODO(fork): 90.93% scheduling: the store order and the loop match retail, but
// mwcc hoists the load of lbl_804C27A4 above the `li 0` that retail emits
// first. Writing the current-index store between them costs 0.2%.
extern "C" void fn_80228B30(Unk803C42D0* pObj) {
    Unk803C42A8** ppActor = (Unk803C42A8**)((u8*)pObj + 0x28);
    do {
        fn_8022852C(*ppActor);
        ppActor--;
    } while (ppActor >= (Unk803C42A8**)((u8*)pObj + 0xC));

    pObj->mCurrentIndex = 0;
    pObj->mpCurrent = pObj->mpActors[0];
    pObj->mPendingIndex = 0;
    pObj->mUnk40 = lbl_804C27A4;
    pObj->mUnk48 = lbl_804C27A4;
    pObj->mUnk44 = lbl_804C27A4;
}

/**
 * @brief Sizes the two soft extents of this scene from the current TV mode
 */
extern "C" void fn_80228798(Unk803C42D0* pObj) {
    f32 width = sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen];

    pObj->mUnk44 = lbl_804C27A0 * width;
    pObj->mUnk40 = pObj->mUnk44;
    pObj->mUnk48 = lbl_804C27A4;
}

/**
 * @brief Hands the current actor's transform to the clip test
 *
 * @param pObj Scene
 * @param pVec Reference point of the test
 * @param value Radius of the test
 * @return Whether the test passed
 */
extern "C" bool fn_8022870C(Unk803C42D0* pObj, const nw4r::math::VEC3* pVec,
                            f32 value) {
    Unk803C42A8* pActor = pObj->mpCurrent;

    nw4r::math::MTX34 mtx1;
    nw4r::math::MTX34 mtx2;
    fn_801BE098(&mtx1, &pActor->mPos, &pActor->mRot);
    fn_801BDF7C(&mtx2, &mtx1);

    fn_801BE7C0(pObj->mpClipper, &mtx2, pVec, value);
    return fn_801BE574(pObj->mpClipper, NULL, NULL) == 0;
}

/**
 * @brief Takes the next payload from the list of the given object
 *
 * @param pObj Object
 * @return Next payload, or NULL at the end
 */
static Unk8022A750Data* NextNode(Unk8022A750Obj* pObj) {
    Unk8022A750Node* pNext;
    Unk8022A750List* pList = pObj->mpUnk8->mpList;
    pNext = pList->mpNext;
    if (pNext == NULL) {
        return NULL;
    }

    pList->mpPrev = pNext;
    pList->mpNext = pNext->mpNext;
    return *pNext->ppUnk0;
}

/**
 * @brief Stores a position in every payload of the given object's list
 *
 * @param pObj Object
 * @param pPos Position
 */
extern "C" void fn_8022A750(Unk8022A750Obj* pObj,
                            const nw4r::math::VEC3* pPos) {
    Unk8022A750List* pList = pObj->mpUnk8->mpList;
    pList->mpPrev = NULL;
    pList->mpNext = pList->mpFirst;

    Unk8022A750Data* pData;
    while ((pData = NextNode(pObj)) != NULL) {
        pData->mPos.x = pPos->x;
        pData->mPos.y = pPos->y;
        pData->mPos.z = pPos->z;
    }
}
