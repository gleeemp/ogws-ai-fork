#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C1820[10];
extern "C" const f32 lbl_804C1AA0;
extern "C" const f32 lbl_804C1AA4;

// Declarations of functions defined in this unit
extern "C" void fn_801C13D8();

// Declarations of functions defined in other units
extern "C" void* __nwa__FUl(u32 size);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);
extern "C" int fn_801C01C8(void* pObj, void* pArg, f32 value);
extern "C" void fn_801BAE70(void* pObj);

/**
 * @brief Object tracked by the entries of this unit
 */
struct Unk801C0D90_Obj {
    u8 mFlags;               // at 0x00
    u8 pad_0x01[0x3];        // at 0x01
    u32 unk04;               // at 0x04
    nw4r::math::VEC3 mVec08; // at 0x08
    f32 unk14;               // at 0x14
    f32 unk18;               // at 0x18
    f32 unk1C;               // at 0x1C
    int unk20;               // at 0x20
    nw4r::math::VEC3 mVec24; // at 0x24
    nw4r::math::VEC3 mVec30; // at 0x30
    u8 pad_0x3C[0x8];        // at 0x3C
    f32 unk44;               // at 0x44
    u8 pad_0x48[0x14];       // at 0x48
    u32 mUnk5C;              // at 0x5C
};

/**
 * @brief Interface of the object embedded in Unk801C0D90_Obj
 */
class Unk801C1084_Obj {
public:
    virtual void vfn_0x08(); // at 0x08
    virtual void vfn_0x0C(); // at 0x0C
    virtual void vfn_0x10(); // at 0x10
};

/**
 * @brief Entry of the table of this unit
 */
struct Unk801C0D90_Entry {
    Unk801C0D90_Obj* mpObj;  // at 0x00
    nw4r::math::VEC3 mVec04; // at 0x04
    nw4r::math::VEC3 mVec10; // at 0x10
    nw4r::math::VEC3 mVec1C; // at 0x1C
    nw4r::math::VEC3 mVec28; // at 0x28
    f32 unk34;               // at 0x34
    f32 unk38;               // at 0x38
};

/**
 * @brief Manager of the tracked objects of this unit
 */
struct Unk801C0D90 {
    u8 pad_0x00[0xE4];            // at 0x00
    void** mpVtbl;                // at 0xE4
    u8 mCount;                    // at 0xE8
    u8 pad_0xE9[0x3];             // at 0xE9
    Unk801C0D90_Entry* mpEntries; // at 0xEC
    f32 unkF0;                    // at 0xF0
    f32 unkF4;                    // at 0xF4
    f32 unkF8;                    // at 0xF8
    f32 unkFC;                    // at 0xFC
    f32 unk100;                   // at 0x100
    f32 unk104;                   // at 0x104
    u8 unk108;                    // at 0x108
};

/**
 * @brief Initializes the tracked object of this unit
 *
 * @param pObj Object
 */
extern "C" void fn_801C1310(Unk801C0D90_Obj* pObj) {
    fn_801BAE70(pObj);
}

/**
 * @brief Resets the tracked object of this unit
 *
 * @param pObj Object
 */
extern "C" void fn_801C1144(Unk801C0D90_Obj* pObj) {
    pObj->unk20 = 0;
    pObj->mVec30.z = 0.0f;
    pObj->mVec30.y = 0.0f;
    pObj->mVec30.x = 0.0f;
    pObj->mVec24.z = 0.0f;
    pObj->mVec24.y = 0.0f;
    pObj->mVec24.x = 0.0f;
}

/**
 * @brief Destroys and optionally frees the specified block
 *
 * @param pBlock Memory block
 * @param size Size of the allocation
 * @return The memory block
 */
extern "C" void* fn_801C13DC(void* pBlock, int size) {
    if (pBlock != NULL) {
        if (size > 0) {
            ::operator delete(pBlock);
        }
    }

    return pBlock;
}

/**
 * @brief Unused
 */
extern "C" void fn_801C13D8() {}

/**
 * @brief Creates the table of the specified manager
 *
 * @param pMgr Manager
 * @param count Number of entries
 * @return The manager
 */
extern "C" Unk801C0D90* fn_801C1314(Unk801C0D90* pMgr, int count) {
    pMgr->mpVtbl = (void**)lbl_803C1820;
    pMgr->mCount = count;
    pMgr->mpEntries = NULL;
    pMgr->unk104 = 0.0f;
    pMgr->unk100 = 0.0f;
    pMgr->unkFC = 0.0f;
    pMgr->unkF8 = 0.0f;
    pMgr->unkF4 = 0.0f;
    pMgr->unkF0 = 0.0f;

    pMgr->mpEntries = (Unk801C0D90_Entry*)__construct_new_array(
        __nwa__FUl(count * sizeof(Unk801C0D90_Entry) + 0x10),
        (void*)fn_801C13D8, NULL, sizeof(Unk801C0D90_Entry), count);

    for (int i = 0; i < pMgr->mCount; i++) {
        pMgr->mpEntries[i].mpObj = NULL;
    }

    return pMgr;
}

/**
 * @brief Sets up one entry of the specified manager
 *
 * @param pMgr Manager
 * @param idx Index of the entry
 * @param pPos Position
 * @param scale Scale
 */
extern "C" void fn_801C1220(Unk801C0D90* pMgr, int idx, const Vec* pPos,
                            f32 scale) {
    Unk801C0D90_Entry* pEntry = &pMgr->mpEntries[idx];

    pEntry->mVec10.x = pPos->x;
    pEntry->mVec10.y = pPos->y;
    pEntry->mVec10.z = pPos->z;

    Unk801C0D90_Obj* pObj = pEntry->mpObj;
    pObj->mVec08.x = pPos->x;
    pObj->mVec08.y = pPos->y;
    pObj->mVec08.z = pPos->z;
    pObj->unk04 = 1;
    pObj->unk44 = scale;

    if ((pObj->mFlags & 1) == 0) {
        pObj->unk1C = scale;
        pObj->unk18 = scale;
        pObj->unk14 = scale;
    }

    pEntry->mVec28.x = RPUtlDohMath::VEC3_ZERO.x;
    pEntry->mVec28.y = RPUtlDohMath::VEC3_ZERO.y;
    pEntry->mVec28.z = RPUtlDohMath::VEC3_ZERO.z;
    pEntry->unk34 = 0.0f;
    pEntry->unk38 = 1.0f;

    pEntry->mVec1C.x = RPUtlDohMath::VEC3_ZERO.x;
    pEntry->mVec1C.y = RPUtlDohMath::VEC3_ZERO.y;
    pEntry->mVec1C.z = RPUtlDohMath::VEC3_ZERO.z;

    pEntry->mVec04.x = pPos->x;
    pEntry->mVec04.y = pPos->y;
    pEntry->mVec04.z = pPos->z;
}

/**
 * @brief Tests every tracked object against the specified argument
 *
 * @param pMgr Manager
 * @param pArg Argument forwarded to the test
 * @param value Value forwarded to the test
 * @return Whether any object was accepted
 */
extern "C" bool fn_801C0FF4(Unk801C0D90* pMgr, void* pArg, f32 value) {
    bool ret = false;

    for (int i = 0; i < pMgr->mCount; i++) {
        bool accepted = fn_801C01C8(pMgr->mpEntries[i].mpObj, pArg, value) == 1;
        ret = ret | accepted;
    }

    return ret;
}

/**
 * @brief Tests every tracked object against every object of another manager
 *
 * @param pMgr Manager
 * @param pOther Other manager
 * @param value Value forwarded to the test
 * @return Whether any pair was accepted
 */
extern "C" bool fn_801C0F28(Unk801C0D90* pMgr, Unk801C0D90* pOther,
                            f32 value) {
    bool ret = false;
    int i;
    int j;

    for (i = 0; i < pOther->mCount; i++) {
        Unk801C0D90_Obj* pOtherObj = pOther->mpEntries[i].mpObj;
        bool found = false;

        for (j = 0; j < pMgr->mCount; j++) {
            bool accepted =
                fn_801C01C8(pMgr->mpEntries[j].mpObj, pOtherObj, value) == 1;
            found = found | accepted;
        }

        ret = ret | found;
    }

    return ret;
}

/**
 * @brief Resets the tracked state of every object
 *
 * @param pMgr Manager
 */
extern "C" void fn_801C1084(Unk801C0D90* pMgr) {
    for (int i = 0; i < pMgr->mCount; i++) {
        Unk801C0D90_Entry* pEntry = &pMgr->mpEntries[i];
        Unk801C1084_Obj* pDisp = (Unk801C1084_Obj*)&pEntry->mpObj->mUnk5C;

        pDisp->vfn_0x10();
        pEntry->mVec28.z = 0.0f;
        pEntry->mVec28.y = 0.0f;
        pEntry->mVec28.x = 0.0f;
    }

    pMgr->unk108 = 0;
    pMgr->unk104 = 0.0f;
    pMgr->unk100 = 0.0f;
    pMgr->unkFC = 0.0f;
    pMgr->unkF8 = 0.0f;
    pMgr->unkF4 = 0.0f;
    pMgr->unkF0 = 0.0f;
}

/**
 * @brief Moves every tracked object by the specified matrix
 *
 * @param pMgr Manager
 * @param pMtx Matrix
 */
extern "C" void fn_801C116C(Unk801C0D90* pMgr, Mtx pMtx) {
    for (int i = 0; i < pMgr->mCount; i++) {
        Unk801C0D90_Entry* pEntry = &pMgr->mpEntries[i];
        nw4r::math::VEC3 pos;

        PSMTXMultVec(pMtx, (const Vec*)&pEntry->mVec10, (Vec*)&pos);

        Unk801C0D90_Obj* pObj = pEntry->mpObj;

        pEntry->mVec1C = pos - pObj->mVec08;
        pObj->mVec08 = pos;
    }
}

/**
 * @brief Integrates the tracked objects and updates their extent
 *
 * @param pMgr Manager
 * @param[out] pOut Center of the extent
 * @return Whether any object was integrated
 */
extern "C" u8 fn_801C0D90(Unk801C0D90* pMgr, nw4r::math::VEC3* pOut) {
    for (int i = 0; i < pMgr->mCount; i++) {
        Unk801C0D90_Entry* pEntry = &pMgr->mpEntries[i];
        Unk801C0D90_Obj* pObj = pEntry->mpObj;

        if (pObj->unk20 != 1) {
            continue;
        }

        nw4r::math::VEC3* pVec = &pEntry->mVec28;
        pVec->x = pObj->mVec24.x + pObj->mVec30.x;
        pVec->y = pObj->mVec24.y + pObj->mVec30.y;
        pVec->z = pObj->mVec24.z + pObj->mVec30.z;
        pEntry->unk34 = PSVECMag((const Vec*)pVec);
        pMgr->unk108 = 1;

        if (pEntry->unk34 > 0.0f && pEntry->unk38 > 0.0f) {
            f32 x = pEntry->unk38 * pVec->x;
            f32 z = pEntry->unk38 * pVec->z;
            f32 y = pEntry->unk38 * pVec->y;

            if (x < pMgr->unkF0) {
                pMgr->unkF0 = x;
            } else if (x > pMgr->unkFC) {
                pMgr->unkFC = x;
            }

            if (y < pMgr->unkF4) {
                pMgr->unkF4 = y;
            } else if (y > pMgr->unk100) {
                pMgr->unk100 = y;
            }

            if (z < pMgr->unkF8) {
                pMgr->unkF8 = z;
            } else if (z > pMgr->unk104) {
                pMgr->unk104 = z;
            }
        }
    }

    pOut->x = pMgr->unkF0 + pMgr->unkFC;
    pOut->y = pMgr->unkF4 + pMgr->unk100;
    pOut->z = pMgr->unkF8 + pMgr->unk104;

    return pMgr->unk108;
}
