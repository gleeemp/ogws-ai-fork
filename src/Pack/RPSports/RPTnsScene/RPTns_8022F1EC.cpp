#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPUtility/RPUtlModel.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022F1EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
#include <nw4r/math.h>
#include <nw4r/snd/snd_SoundArchive.h>
#include <Pack/types_pack.h>
#include <revolution/GX.h>
#include <revolution/MTX/mtx.h>
#include <types.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80230904.h>

struct Unk803C4564Entry {
    RPSysEffect* mpEffect;     // at 0x0
    nw4r::math::VEC3 mPos;     // at 0x4
    f32 mLife;                 // at 0x10
};

// Extern Functions
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);
extern "C" const f32 lbl_804C29E0;
extern "C" const f32 lbl_804C29EC;
extern "C" const f32 lbl_804C29F0;
extern "C" const f32 lbl_804C29F4;
extern "C" const f32 lbl_804C29F8;
extern "C" const f32 lbl_804C29FC;
extern "C" const f32 lbl_804C2A00;
extern "C" void* lbl_804BF768;
extern "C" void fn_8022FAE8(void* pObj, int arg);
extern "C" u32 lbl_804A60C0[];
extern nw4r::math::MTX33 lbl_804A47AC;
extern "C" nw4r::math::VEC3 lbl_804A4794;
extern "C" f32 s_cameraMtx__Q23EGG6DrawGX[3][4];
extern "C" u8 lbl_804C2A08;
extern "C" u8 lbl_804C2A0C;
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);
extern "C" void fn_801BE004(nw4r::math::MTX34* pMtx, const nw4r::math::VEC3& rPos,
                           const nw4r::math::MTX33& rRot, const nw4r::math::VEC3& rScale);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);
extern "C" u8 lbl_8038B630[];
extern "C" f32 lbl_804A4770[];
extern "C" s32 fn_80223F7C(void* pObj, nw4r::math::VEC3* pVec, f32 a, f32 b,
                          f32 c);
extern "C" void fn_801BE348(void* pObj);
extern "C" void (Unk803C4570::*lbl_803C4528[])();
extern "C" int fn_8022F7C8(Unk8022F1EC* pObj, const Vec* pValue, f32 arg);

/**
 * @brief Tests whether a value is below a threshold
 */
extern "C" bool fn_8022F7A4(void*, const nw4r::math::VEC3* pValue)
    DECOMP_DONT_INLINE {
    f32 value = pValue->z;

    return !(value >= -117.0f);
}

/**
 * @brief Counts down and resets the object when it reaches zero
 */
extern "C" void fn_8022FAC8(Unk8022F1EC* pObj) {
    if (--pObj->field_24 <= 0) {
        fn_8022FAE8(pObj, 2);
    }
}

/**
 * @brief Switches the object to another state
 *
 * @param pObjArg Object
 * @param state New state
 */
extern "C" void fn_8022FAE8(void* pObjArg, int state) {
    Unk8022F1EC* pObj = (Unk8022F1EC*)pObjArg;

    pObj->field_0C = state;

    u8* pChain;

    switch (state) {
    case 1:
        pObj->field_24 = 300;
        break;
    case 2:
        pObj->field_24 = 60;

        pChain = (u8*)pObj + 0x4;

        for (int i = 1; i >= 0; i--) {
            u8* p = *(u8**)(pChain + 0x34);
            p = *(u8**)(p + 0x4);
            p = *(u8**)(p + 0x2C);
            ((RPGrpModelAnm*)p)->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);
            pChain -= 4;
        }
        break;
    case 3:
        pChain = (u8*)pObj + 0x4;

        for (int i = 1; i >= 0; i--) {
            u8* p = *(u8**)(pChain + 0x34);
            p = *(u8**)(p + 0x4);
            p = *(u8**)(p + 0x2C);
            ((RPGrpModelAnm*)p)->Cancel(RPGrpModelAnm::Anm_Chr, 0);
            pChain -= 4;
        }
        break;
    }
}

/**
 * @brief Empty function
 */
extern "C" void fn_8022FAE4(void) {}

/**
 * @brief Interpolates a field towards a target and updates the object
 */
extern "C" void fn_802300E8(Unk8022F1EC* pObj) DECOMP_DONT_INLINE {
    f32 target = 100.0f;
    f32 value = pObj->field_14;

    pObj->field_18 = 0.5f * (target - value) + value;
    fn_8022FAE8(pObj, 4);
}

/**
 * @brief Empty function
 */
extern "C" void* fn_80230698(void* pEntry) DECOMP_DONT_INLINE {
    return pEntry;
}
extern "C" void fn_801BE340(void* pObj);

// Node of the two lists Unk803C4564 owns, and the lists
typedef RPTnsNodeList<Unk803C4564Entry> TListNodeList80230574;
typedef TListNodeList80230574::Node TListNode80230654;

/**
 * @brief Constructs one node
 */
extern "C" TListNode80230654* fn_80230654(TListNode80230654* pNode) {
    pNode->mpValue = new Unk803C4564Entry*;
    pNode->mpNext = NULL;
    pNode->mpPrev = NULL;

    return pNode;
}

/**
 * @brief Destructor
 */
Unk803C4564::~Unk803C4564() {}

/**
 * @brief Destructor
 */
Unk803C4570::~Unk803C4570() {}

//! Depth object at 0x1C of the sports context, as the ball code reads it
struct Unk8022F318Depth {
    u8 unk00[0xC]; // at 0x0
    f32 mUnk0C;    // at 0xC
};

/**
 * @brief Constructs a list of nodes
 *
 * @param pList List
 * @param numNodes Number of nodes to allocate
 */
extern "C" TListNodeList80230574* fn_80230574(TListNodeList80230574* pList, s32 numNodes) {
    pList->mHead.mpValue = new Unk803C4564Entry*;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpValue = new Unk803C4564Entry*;
    pList->mpFreeNode = NULL;
    pList->field_0x1C = 0;

    TListNode80230654* pNodeArray = (TListNode80230654*)__construct_new_array(
        ::operator new[](numNodes * sizeof(TListNode80230654) + 0x10),
        (void*)fn_80230654, NULL, sizeof(TListNode80230654), numNodes);

    pList->mpNodeArray = pNodeArray;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpLastNode = pNodeArray + numNodes - 1;
    pList->field_0x1C = 0;
    pList->mpFreeNode = pNodeArray;

    TListNode80230654* pNode = pNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pList->mpLastNode);

    pNode->mpNext = NULL;
    pList->mpIterNode = NULL;
    pList->mpIterNext = NULL;

    return pList;
}

/**
 * @brief Releases the two models of the object
 */
extern "C" void fn_8022FBC8(Unk8022F1EC* pObj) {
    fn_801BE340(pObj->field_34);
    fn_801BE340(pObj->field_38);
}

/**
 * @brief Clamps a moving field between two limits
 */
extern "C" void fn_8022F9E4(Unk8022F1EC* pObj) {
    f32 value = pObj->field_10 + pObj->field_20;
    f32 delta = 0.5f * pObj->field_14;
    f32 limit = 60.0f - delta;

    pObj->field_10 = value;

    if (value > limit) {
        pObj->field_10 = limit;
        fn_8022FAE8(pObj, 1);
    } else {
        limit = (-60.0f) + delta;

        if (value < limit) {
            pObj->field_10 = limit;
            fn_8022FAE8(pObj, 1);
        }
    }
}

/**
 * @brief Sets a field from the first player's record flag
 */
extern "C" void fn_8022F2B8(Unk8022F1EC* pObj) {
    fn_8022FAE8(pObj, 3);

    Unk80244BF768* pContext = (Unk80244BF768*)lbl_804BF768;
    Unk803C4E38* pRecord = (Unk803C4E38*)pContext->mppPlayer[1]->mpRecord;

    if (pRecord->mUnk14 != 0) {
        pObj->field_20 = -0.2f;
    } else {
        pObj->field_20 = 0.2f;
    }
}

/**
 * @brief Finds the point where a segment enters a sphere
 *
 * @param pA Segment start
 * @param pB Segment end
 * @param radius Sphere radius
 * @param pOut Closest point
 * @param pOutDist Distance to the sphere
 *
 * @return Whether the segment touches the sphere
 */
extern "C" int fn_8022F64C(void*, const nw4r::math::VEC3* pA,
                          const nw4r::math::VEC3* pB, f32 radius,
                          nw4r::math::VEC3* pOut, f32* pOutDist) {
    nw4r::math::VEC3 delta;

    delta.x = pB->x - pA->x;
    delta.y = pB->y - pA->y;
    delta.z = pB->z - pA->z;

    if (delta.y >= 12.5f + radius) {
        return 0;
    }

    f32 distSq = delta.x * delta.x + delta.z * delta.z;
    f32 dist;

    if (distSq <= 0.0f) {
        dist = 0.0f;
    } else {
        dist = distSq * nw4r::math::FrSqrt(distSq);
    }

    if (dist >= 1.0f + radius) {
        return 0;
    }

    pOut->x = delta.x;
    pOut->y = 0.0f;
    pOut->z = delta.z;

    if (fn_801BE1A8(pOut, pOut) == 0) {
        pOut->x = lbl_804A4794.x;
        pOut->y = lbl_804A4794.y;
        pOut->z = lbl_804A4794.z;
    }

    *pOutDist = (1.0f + radius) - dist;

    return 1;
}

/**
 * @brief Advances a field and clamps it between two limits
 */
extern "C" void fn_8022F958(Unk8022F1EC* pObj) {
    pObj->field_14 += 0.5f;

    if (pObj->field_14 > pObj->field_18) {
        pObj->field_14 = pObj->field_18;
        fn_8022FAE8(pObj, 3);
    }

    f32 delta = 0.5f * pObj->field_14;
    f32 limit = 60.0f - delta;

    if (pObj->field_10 > limit) {
        pObj->field_10 = limit;
    } else {
        limit = (-60.0f) + delta;

        if (pObj->field_10 < limit) {
            pObj->field_10 = limit;
        }
    }
}

/**
 * @brief Updates a field and the object state each step
 */
extern "C" void fn_8022FA3C(Unk8022F1EC* pObj) {
    pObj->field_14 -= 0.1f;

    if (pObj->field_14 < 10.0f) {
        pObj->field_14 = 10.0f;
    }

    if (pObj->field_20 >= 0.0f) {
        pObj->field_10 = 60.0f - 0.5f * pObj->field_14;
    } else {
        pObj->field_10 = (-60.0f) + 0.5f * pObj->field_14;
    }

    if (--pObj->field_24 <= 0) {
        pObj->field_20 *= -1.0f;
        fn_8022FAE8(pObj, 3);
    }
}

/**
 * @brief Builds the four Vec entries of the table at lbl_804A60C0
 */
extern "C" void fn_8022F1EC(void) {
    Vec v0 = {lbl_804C29E0, lbl_804C29E0, lbl_804C29EC};
    Vec v1 = {lbl_804C29E0, lbl_804C29E0, lbl_804C29F0};
    Vec v2 = {lbl_804C29F4, lbl_804C29E0, lbl_804C29F8};
    Vec v3 = {lbl_804C29FC, lbl_804C29E0, lbl_804C2A00};

    u32* pTable = lbl_804A60C0;
    *pTable++ = *(u32*)&v0.x;
    *pTable++ = *(u32*)&v0.y;
    *pTable++ = *(u32*)&v0.z;
    *pTable++ = *(u32*)&v1.x;
    *pTable++ = *(u32*)&v1.y;
    *pTable++ = *(u32*)&v1.z;
    *pTable++ = *(u32*)&v2.x;
    *pTable++ = *(u32*)&v2.y;
    *pTable++ = *(u32*)&v2.z;
    *pTable++ = *(u32*)&v3.x;
    *pTable++ = *(u32*)&v3.y;
    *pTable++ = *(u32*)&v3.z;
}

/**
 * @brief Color of four bytes
 */
struct Color4 {
    u8 r; // at 0x0
    u8 g; // at 0x1
    u8 b; // at 0x2
    u8 a; // at 0x3
};

/**
 * @brief Tests a position against the object bounds
 */
extern "C" int fn_8022F7C8(Unk8022F1EC* pObj, const Vec* pValue, f32 arg) {
    Vec v;
    v.x = pValue->x - pObj->field_10;
    v.y = pValue->y;
    v.z = pValue->z - (-117.0f);

    int result;

    if (v.z >= 0.0f) {
        result = 0;
    } else if (v.z <= (-1.0f) - arg - 1.0f) {
        result = 2;
    } else {
        f32 limit = 0.5f * pObj->field_14 - 1.0f;

        if (v.x >= limit) {
            result = 0;
        } else if (v.x <= -limit) {
            result = 0;
        } else {
            result = !(v.y >= 25.0f + arg);
        }
    }

    return result;
}

extern "C" void fn_80230F74(Unk8022F1EC* pObj);

/**
 * @brief Handles a ball contact with the racket markers and spawns the hit effect
 *
 * @param pObj Marker object
 * @param pArg Ball object
 * @param count Hit test count; the function does nothing when zero
 */
// TODO(fork): 97.55% registers: the inlined list pop and push use different
// scratch registers than retail and keep one redundant null test; every
// operation and referent matches.
extern "C" void fn_8022F318(Unk8022F1EC* pObj, Unk80230904Arg* pArg,
                            s32 count) {
    if (count == 0) {
        return;
    }

    Unk80244BF768* pCtx = (Unk80244BF768*)lbl_804BF768;
    u8* pChild = *(u8**)((u8*)pCtx->mpMgr + 0x184);
    f32 radius = ((Unk8022F318Depth*)pCtx->mpUnk1C)->mUnk0C;

    nw4r::math::VEC3 vec;
    nw4r::math::VEC3 pos;
    f32 dist;

    nw4r::math::VEC3* pBallPos = &pArg->mVec08;

    pos.y = 12.5f;
    pos.z = -117.0f;
    pos.x = pObj->field_10 + 0.5f * pObj->field_14;
    int hit = fn_8022F64C(pObj, &pos, pBallPos, radius, &vec, &dist);
    pos.x = pObj->field_10 - 0.5f * pObj->field_14;
    hit |= fn_8022F64C(pObj, &pos, pBallPos, radius, &vec, &dist);

    if (hit == 0) {
        goto check;
    }

    if (fn_80223F7C(pArg, &vec, dist, 0.0f, 1.0f) != 0) {
        if (pArg->field_1C4 != 4) {
            pArg->mpSound->startSound(0x20u, 0);
            fn_80230F74((Unk8022F1EC*)pChild);
        }
        pArg->field_1E4 |= 0x20;
        pArg->field_1E8 |= 0x20;
    }

check:
    if (pArg->field_1C4 == 4) {
        return;
    }
    if ((pArg->field_1E8 & 0x80) != 0) {
        return;
    }

    s32 result = fn_8022F7C8(pObj, (const Vec*)pBallPos, radius);
    if (result == 1) {
        pArg->field_1E4 |= 0x80;
        pArg->field_1E8 |= 0x80;
        pObj->field_28 = 1.0f;
        fn_80216C9C(pChild, pArg, 0xB);

        nw4r::math::VEC3 effectPos = pArg->mVec08;
        effectPos.z = -116.0f;

        RPSysEffect effect((const char*)lbl_8038B630, 0, 0);
        effect.create();
        effect.setPos(effectPos);
        effect.update();

        effectPos.x -= pObj->field_10;

        Unk803C4564Entry* pEntry =
            ((Unk803C4564*)pObj->field_30)->Acquire();
        if (pEntry != NULL) {
            pEntry->mpEffect->create();
            pEntry->mPos.x = effectPos.x;
            pEntry->mPos.y = effectPos.y;
            pEntry->mPos.z = effectPos.z;
            pEntry->mLife = 1.0f;
        }
    } else if (result == 2) {
        fn_80216C9C(pChild, pArg, 0xC);
    }
}

/**
 * @brief Updates the marker geometry, its sound position and the active marks
 */
// TODO(fork): scheduling: the colour lerp computes and stores green before red
// in retail; the rest matches.
extern "C" void fn_8022FC00(Unk8022F1EC* pObj) {
    pObj->field_28 -= 0.05f;
    if (pObj->field_28 < 0.0f) {
        pObj->field_28 = 0.0f;
    }

    f32 inv = 1.0f - pObj->field_28;
    f32 t = pObj->field_28;
    *(Color4*)((u8*)pObj + 0x1C) =
        (Color4){(u8)(inv * ((const Color4*)&lbl_804C2A08)->r + t * ((const Color4*)&lbl_804C2A0C)->r),
                 (u8)(inv * ((const Color4*)&lbl_804C2A08)->g + t * ((const Color4*)&lbl_804C2A0C)->g),
                 (u8)(inv * ((const Color4*)&lbl_804C2A08)->b + t * ((const Color4*)&lbl_804C2A0C)->b),
                 (u8)(inv * ((const Color4*)&lbl_804C2A08)->a + t * ((const Color4*)&lbl_804C2A0C)->a)};

    Unk803C4570* pThis = (Unk803C4570*)pObj;
    (pThis->*lbl_803C4528[pObj->field_0C])();

    const UnkRow* pIdentity = (const UnkRow*)&lbl_804A47AC;
    UnkRow* pRow;
    Unk803C17E8* pModel = (Unk803C17E8*)pObj->field_34;
    pModel->mPos.x = pObj->field_10 + 0.5f * pObj->field_14;
    pModel->mPos.y = 0.0f;
    pModel->mPos.z = -117.0f;
    pModel = (Unk803C17E8*)pObj->field_34;
    pRow = (UnkRow*)&pModel->mRot;
    pRow[0] = pIdentity[0];
    pRow[1] = pIdentity[1];
    pRow[2] = pIdentity[2];
    pModel->mRot.m[2][2] = -1.0f;
    pModel->mRot.m[0][0] = -1.0f;

    pModel = (Unk803C17E8*)pObj->field_38;
    pModel->mPos.x = pObj->field_10 - 0.5f * pObj->field_14;
    pModel->mPos.y = 0.0f;
    pModel->mPos.z = -117.0f;
    pModel = (Unk803C17E8*)pObj->field_38;
    pRow = (UnkRow*)&pModel->mRot;
    pRow[0] = pIdentity[0];
    pRow[1] = pIdentity[1];
    pRow[2] = pIdentity[2];

    fn_801BE348(pObj->field_34);
    fn_801BE348(pObj->field_38);

    nw4r::math::VEC3 soundPos;
    soundPos.x = pObj->field_10;
    soundPos.y = 12.5f;
    soundPos.z = -117.0f;
    pObj->field_2C->set3DPosition(soundPos);

    ((Unk803C4564*)pObj->field_30)->mpActiveList->Rewind();
    Unk803C4564Entry* pEntry;
    while ((pEntry = ((Unk803C4564*)pObj->field_30)->mpActiveList->Next()) != NULL) {

        nw4r::math::VEC3 pos = pEntry->mPos;

        pEntry->mLife += -0.01f;

        if (pEntry->mLife <= 0.0f ||
            pos.x > 0.5f * pObj->field_14 ||
            pos.x < -pObj->field_14 * 0.5f) {
            pEntry->mLife = 0.0f;
            pEntry->mpEffect->forceKill();

            ((Unk803C4564*)pObj->field_30)->ReleaseCurrent();
        } else {
            pos.x += pObj->field_10;
            pEntry->mpEffect->setPos(pos);
            pEntry->mpEffect->setColor(0xFF, 0xFF, 0xFF,
                                       (u8)(255.0f * pEntry->mLife));
            pEntry->mpEffect->update();
        }
    }
}

/**
 * @brief Draws the object marker
 */
extern "C" void fn_8022F890(Unk8022F1EC* pObj) {
    nw4r::math::MTX34 mtx1;
    nw4r::math::MTX34 mtx0;
    nw4r::math::VEC3 v0;
    nw4r::math::VEC3 v1;
    GXColor color;

    v0.x = pObj->field_10;
    v0.y = 12.5f;
    v0.z = -117.0f;
    v1.x = pObj->field_14;
    v1.y = 25.0f;
    v1.z = 2.0f;

    fn_801BE004(&mtx1, v0, lbl_804A47AC, v1);
    EGG::DrawGX::BeginDrawCube();
    EGG::DrawGX::SetZMode(EGG::DrawGX::ZMODE_XLU);

    u8* pColor = (u8*)pObj + 0x1C;
    color.r = pColor[0];
    color.g = pColor[1];
    color.b = pColor[2];
    color.a = pColor[3];

    PSMTXConcat(s_cameraMtx__Q23EGG6DrawGX, mtx1, mtx0);
    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_CUBE, mtx0, color);
}

// TODO(fork): 96.31% scheduling: f0 is loaded before the colour bytes and the call zero before them (retail after)
/**
 * @brief Initializes the object and refills its queue
 */
extern "C" void fn_80230108(Unk8022F1EC* pObj) {
    u8 r = ((u8*)&lbl_804C2A08)[0];
    u8 g = ((u8*)&lbl_804C2A08)[1];
    u8 b = ((u8*)&lbl_804C2A08)[2];
    u8 a = ((u8*)&lbl_804C2A08)[3];
    pObj->field_10 = 0.0f;
    pObj->field_14 = 100.0f;
    *(Color4*)((u8*)pObj + 0x1C) = (Color4){r, g, b, a};
    pObj->field_20 = 0.2f;
    pObj->field_24 = 0;
    pObj->field_28 = 0.0f;
    fn_8022FAE8(pObj, 0);

    ((Unk803C4564*)pObj->field_30)->Reset();
}

/**
 * @brief Initializes the queues of the object
 */
extern "C" void fn_80230478(Unk803C4564* pObject) DECOMP_DONT_INLINE {
    pObject->Reset();
}

/**
 * @brief Constructor
 */
inline Unk803C4564::Unk803C4564() {
    s32 i;
    mNumObject = 0x32;
    mpObject = new Unk803C4564Entry*[mNumObject];
    i = mNumObject - 1;
    do {
        Unk803C4564Entry* pEntry = (Unk803C4564Entry*)::operator new(0x14);
        if (pEntry != NULL) {
            pEntry = (Unk803C4564Entry*)fn_80230698(pEntry);
        }
        mpObject[i] = pEntry;
    } while (--i >= 0);

    TListNodeList80230574* pList =
        (TListNodeList80230574*)::operator new(0x28);
    if (pList != NULL) {
        pList = fn_80230574(pList, mNumObject);
    }
    mpActiveList = pList;

    pList = (TListNodeList80230574*)::operator new(0x28);
    if (pList != NULL) {
        pList = fn_80230574(pList, mNumObject);
    }
    mpFreeList = pList;

    fn_80230478(this);
}

//! View of the object that owns the effect table and the two models
struct Unk80230280Obj {
    char unk00[0x30];              // at 0x0
    Unk803C4564* mpTable;          // at 0x30
    Unk803C17E8* mpModels[2];      // at 0x34
};

//! Vtable view of RPGrpModelAnm at its vptr (0x68)
class Unk80230280Anm {
public:
    u8 pad[0x68];

    virtual ~Unk80230280Anm();
    virtual void VF8();
    virtual void Regist(u32 anm, u16 idx, u16 handle, const char* pName,
                        u32 flags);
};

/**
 * @brief Builds the effect table and loads the two models of the tennis scene
 *
 * @param pObjArg Object
 */
extern "C" void fn_80230280(Unk8022F1EC* pObjArg) {
    Unk80230280Obj* pObj = (Unk80230280Obj*)pObjArg;
    s32 i;

    pObj->mpTable = new Unk803C4564();

    i = pObj->mpTable->mNumObject - 1;
    do {
        Unk803C4564Entry* pEntry = pObj->mpTable->GetObject(i);
        pEntry->mpEffect =
            new RPSysEffect((const char*)(lbl_8038B630 + 0xF), 0, 0);
        pEntry->mPos.x = lbl_804A4770[0];
        pEntry->mPos.y = lbl_804A4770[1];
        pEntry->mPos.z = lbl_804A4770[2];
    } while (--i >= 0);

    void* pFile = RPUtlGameResourceMgr::instance()->getFile(
        (const char*)(lbl_8038B630 + 0x1D), 0);
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);

    i = 1;
    do {
        Unk803C17E8* pModel = pObj->mpModels[i];
        fn_801BE3CC(pModel, handle, (const char*)(lbl_8038B630 + 0x30), 2, -1,
                    0, 0);
        RPGrpModelAnm* pAnm = pModel->mpModel->GetModelAnm();
        pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
        ((Unk80230280Anm*)pAnm)->Regist(0, 0, handle,
                                        (const char*)(lbl_8038B630 + 0x30), 0);
    } while (--i >= 0);
}

class Unk803C3D38 : public TRPSndObject<4, 4> {
public:
    Unk803C3D38(nw4r::snd::SoundArchivePlayer& rPlayer,
                nw4r::snd::Sound3DManager& rManager)
        : TRPSndObject<4, 4>(rPlayer, rManager), unk84(0), unk88(0), unk8C(0) {}

    virtual u32 addOffset(u32 a, u32 b) { return a + b; } // at 0xD0
    virtual const char* findLabel(const char*, u32) { return NULL; } // at 0xD4
    virtual void updateSlot() {} // at 0xD8

public:
    u32 unk84; // at 0x84
    u32 unk88; // at 0x88
    u32 unk8C; // at 0x8C
};

/**
 * @brief Constructor, builds the sound object and the two models
 */
Unk803C4570::Unk803C4570() {
    mpSound = new Unk803C3D38(
        RPSndAudioMgr::instance()->getPlayer(),
        RPSndAudioMgr::instance()->getSound3DManager(0));
    mpModels[0] = new Unk803C17E8();
    mpModels[1] = new Unk803C17E8();
}
