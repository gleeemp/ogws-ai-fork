#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D998.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <cstring>

/**
 * @brief Sports Pack context, as seen by this unit
 *
 * TODO(fork): placeholder name and layout; every unit of the directory reaches
 * a different part of the context. This unit only walks its scene at 0x28 and
 * the record at 0x34 of that scene, which holds the model at 0xC.
 */
struct Unk8023A7D4Scene;
struct Unk8023A7D4Context {
    char unk00[0x28 - 0x0];       // at 0x0
    Unk8023A7D4Scene* mpScene;    // at 0x28
};

struct Unk8023A7D4Record;
struct Unk8023A7D4Scene {
    char unk00[0x34 - 0x0];        // at 0x0
    Unk8023A7D4Record* mpRecord;   // at 0x34
};

struct Unk8023A7D4Record {
    char unk00[0xC - 0x0]; // at 0x0
    void* mpModel;         // at 0xC
};

/**
 * @brief One entry the model walk of fn_8023B7F0 hands back
 */
struct AnimEntry {
    char unk00[0xC - 0x0];   // at 0x0
    f32 mUnk0C;              // at 0xC
    char unk10[0x14 - 0x10]; // at 0x10
};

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
extern const f32 lbl_804C2BB8;  // 0.0
extern const f32 lbl_804C2C30;
extern const f32 lbl_804C2C34;
extern const f32 lbl_804C2C38;
extern const f32 lbl_804C2C3C;
extern const f32 lbl_804C2C80;
extern const f32 lbl_804C2BFC;
extern const f32 lbl_804C2BC4;
extern const f32 lbl_804C2BE8;
extern Unk8023A7D4Context* lbl_804BF768;

// Extern Functions
void fn_801BC564(void* p1, void* p2, void* p3, f32* p4);
int fn_801BC418(void* p1, void* p2);
int fn_8023A7D4(Unk803C4990* pSelf, f32 a, f32 b, f32 c,
                const nw4r::math::VEC3* pPos, const nw4r::math::VEC3* pDir);
}

/**
 * @brief Constructs the entry and clears its state block
 */
Unk803C4990::Unk803C4990() {
    f32 zero = lbl_804C2BB8;
    mUnk5C[0] = zero;
    mUnk5C[1] = zero;
    mUnk5C[2] = zero;
    mUnk5C[3] = zero;
    mUnk5C[4] = zero;
    mUnk5C[5] = zero;
    mUnk5C[6] = zero;
    mUnk5C[7] = zero;
    mUnk5C[8] = zero;
    mUnk5C[9] = zero;
    mUnk5C[10] = zero;
    mUnk5C[11] = zero;
    mUnk5C[12] = zero;
    mUnk5C[13] = zero;
    mUnk5C[14] = zero;
    mUnk5C[15] = zero;
    mUnk5C[16] = zero;
    mUnk5C[17] = zero;
    mpOwner = NULL;
}

/**
 * @brief Destructor
 */
Unk803C4940::~Unk803C4940() {}

/**
 * @brief Destructor
 */
Unk803C494C::~Unk803C494C() {}

/**
 * @brief Destructor
 */
Unk803C4990::~Unk803C4990() {}

/**
 * @brief Tests the trail value against a limit
 */
extern "C" int fn_8023BB84(Unk803C49A0* pObj, f32* pValue) {
    return pObj->mUnk4C.x > *pValue;
}

/**
 * @brief Refreshes the trail value of the object from its sound object
 */
extern "C" void fn_8023BB9C(Unk803C49A0* pObj) {
    if (pObj->mUnk2F8 <= 0) {
        pObj->mUnk2E8 = lbl_804C2C30;
    } else {
        pObj->mUnk2E8 = lbl_804C2C34;
    }
    pObj->mUnk2E8 *= pObj->mpSound->mUnk88;
}

extern "C" void fn_8023BBD4(void* pArg) {
    fn_80218998(pArg);
}

extern "C" void fn_8023BBD8(void* pArg) {
    fn_80218998(pArg);
}

/**
 * @brief Reads the saved copy of the object back over itself
 */
extern "C" void fn_8023BBDC(Unk803C49A0* pObj) {
    memcpy(pObj, pObj->mpBuffer, 0x35C);
}

/**
 * @brief Saves a copy of the object in its buffer
 */
extern "C" void fn_8023BBE8(Unk803C49A0* pObj) {
    memcpy(pObj->mpBuffer, pObj, 0x35C);
}

class UnkVt8023BBF8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int arg);
};

extern "C" void fn_8023BBF8(UnkVt8023BBF8* pObj) {
    pObj->v7(1);
}

/**
 * @brief Resets the trail of the object from its sound object and the shared
 * trail position
 */
extern "C" void fn_8023BC0C(Unk803C49A0* pObj) {
    fn_80218AE4(pObj);
    f32 x = lbl_804A60F0[0];
    pObj->mPos.x = x;
    pObj->mPos.y = lbl_804A60F0[1];
    pObj->mPos.z = lbl_804A60F0[2];

    if (pObj->mpSound->mpUnk38->mUnk14 != 0) {
        pObj->mPos.x = -x;
    }

    pObj->mUnk4C = pObj->mPos;
    TrailEntry* pEntry = &pObj->mTrail[31];
    do {
        pEntry->x = pObj->mPos.x;
        pEntry->y = pObj->mPos.y;
        pEntry->z = pObj->mPos.z;
        pEntry->w = lbl_804C2C34;
        pEntry->state = 3;
    } while (--pEntry >= pObj->mTrail);

    pObj->mpTrail = pObj->mTrail;
}

extern "C" void fn_8023BCCC(void* pArg) {
    fn_80218C28(pArg);
}

/**
 * @brief Destructor
 *
 * TODO(fork): R13 kept; retail's body inlines the destructors of Unk803C38F8
 * and Unk803C3950 into this one, which leaves three null guards and one call to
 * the RP_DEBUG_STUB_2 destructor. A written-out `~Unk803C49A0()` calls
 * Unk803C38F8's own out-of-line destructor instead (one guard), because
 * RPTns_802178E0 cannot declare that destructor inline without losing the two
 * copies the class emits there: the unit's key function fn_80218C28 has no
 * source yet, so an inline destructor would leave the vtables unemitted.
 */
extern "C" void* fn_8023BD18(Unk803C49A0* pObj, int flags) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
            }
        }
        if (flags > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_8023BD78(void) {
    lbl_804A60F0[0] = lbl_804C2C38;
    lbl_804A60F0[1] = lbl_804C2C34;
    lbl_804A60F0[2] = lbl_804C2C3C;
}

/**
 * @brief Drops the model of the object
 */
extern "C" void fn_8023C4B8(Unk803C49F8* pObj) {
    fn_801BE340(pObj->mpModel);
}

/**
 * @brief Frees the model of the object
 */
extern "C" void fn_8023C4C0(Unk803C49F8* pObj) {
    fn_801BE348(pObj->mpModel);
}

/**
 * @brief Object the unit reaches through the context at 0x28 and its record at
 *        0x44
 *
 * TODO(fork): placeholder name and layout; nothing proves what the object is
 * or who owns it. RPTns_802385EC only hands fn_8023C74C the float at 0x18.
 */
struct Unk8023C74C {
    char unk00[0x18 - 0x0]; // at 0x0
    f32 mUnk18;             // at 0x18
};

/**
 * @brief Scales the value of the object
 */
extern "C" void fn_8023C74C(Unk8023C74C* pObj) {
    pObj->mUnk18 = lbl_804C2C80 * pObj->mUnk18;
}

/**
 * @brief Destructor
 */
Unk803C49F8::~Unk803C49F8() {}

/**
 * @brief Object with a vtable and a type-dependent value, as seen by this unit
 */
struct Unk8023C65C {
    void** vtable; // at 0x0
    u8 pad_04[0x4]; // at 0x4
    s32 unk08;     // at 0x8
    f32 unk0C;     // at 0xC
};

extern "C" void fn_80232A34(void* pArg);
extern u8 lbl_803C49F8[];
extern const f32 lbl_804C2C44;
extern const f32 lbl_804C2C74;
extern const f32 lbl_804C2C78;

extern "C" Unk8023C65C* fn_8023C65C(Unk8023C65C* pSelf, int type) {
    fn_80232A34(pSelf);
    pSelf->vtable = (void**)lbl_803C49F8;
    pSelf->unk08 = 0;
    switch (type) {
    case 0:
        pSelf->unk0C = lbl_804C2C44;
        break;
    case 1:
        pSelf->unk0C = lbl_804C2C74;
        break;
    case 2:
        pSelf->unk0C = lbl_804C2C78;
        break;
    }
    return pSelf;
}

extern "C" void fn_80218D2C(void* pArg);
extern u8 lbl_803C49A0[];

/**
 * @brief Constructor
 */
extern "C" void* fn_8023BCD0(Unk803C49A0* pObj) {
    fn_80218D2C(pObj);
    *(void**)pObj = lbl_803C49A0;
    pObj->mpBuffer = (u8*)::operator new[](0xD70);
    return pObj;
}

// Released functions: stubs kept so the unit builds; see the attempts directory.

struct Unk8023A7D4Node;

/**
 * @brief One link of the lists this unit walks
 */
struct Unk8023A7D4Link {
    void* pEntry;           // at 0x0
    Unk8023A7D4Link* pNext; // at 0x4
    Unk8023A7D4Link* pPrev; // at 0x8
};

/**
 * @brief List walked by this unit, including its cursor
 */
struct Unk8023A7D4List {
    u8 pad_00[0xC];              // at 0x0
    Unk8023A7D4Link* pHead;      // at 0xC
    u8 pad_10[0x8];              // at 0x10
    Unk8023A7D4Link* pFree;      // at 0x18
    u8 pad_1C[0x4];              // at 0x1C
    Unk8023A7D4Link* pCursor_0x20; // at 0x20
    Unk8023A7D4Link* pCursor_0x24; // at 0x24
};

/**
 * @brief Node of the list walked by this unit
 */
struct Unk8023A7D4Node {
    void* pEntry;           // at 0x0
    f32 unk04;              // at 0x4
    s32 unk08;              // at 0x8
    u8 pad_0C[0x18 - 0xC];   // at 0xC
    s32 unk18;              // at 0x18
    u8 pad_1C[0x20 - 0x1C];  // at 0x1C
    void* pObj_0x20;        // at 0x20
};

/**
 * @brief Object holding the list
 */
struct Unk8023A7D4Holder {
    u8 pad_00[0xC];           // at 0x0
    Unk8023A7D4List* pList;   // at 0xC
};

/**
 * @brief Object operated on by the list walkers below
 */
struct Unk8023A7D4Walker {
    u8 pad_00[0x8];               // at 0x0
    Unk8023A7D4Holder* pHolder;   // at 0x8
};

/**
 * @brief Advances the cursor of the list and returns the next node
 *
 * @param pList List
 */
static inline Unk8023A7D4Node* cursorNext(Unk8023A7D4List* pList) {
    Unk8023A7D4Link* pLink = pList->pCursor_0x24;

    if (pLink == NULL) {
        return NULL;
    }

    pList->pCursor_0x20 = pLink;
    pList->pCursor_0x24 = pLink->pNext;

    return *(Unk8023A7D4Node**)pLink->pEntry;
}

/**
 * @brief Takes the current cursor node of the list off it and returns it
 *
 * @param pList List
 */
static inline Unk8023A7D4Node* cursorPop(Unk8023A7D4List* pList) {
    Unk8023A7D4Link* pLink = pList->pCursor_0x20;
    Unk8023A7D4Node* pNode;

    if (pLink == NULL) {
        return NULL;
    }

    pNode = *(Unk8023A7D4Node**)pLink->pEntry;
    if (pLink->pNext != NULL) {
        pLink->pNext->pPrev = pLink->pPrev;
    }
    if (pLink->pPrev != NULL) {
        pLink->pPrev->pNext = pLink->pNext;
    }
    if (pList->pCursor_0x20 == pList->pCursor_0x24) {
        pList->pCursor_0x24 = pList->pCursor_0x24->pNext;
    }
    pLink->pNext = pList->pFree;
    pList->pFree = pLink;

    return pNode;
}

extern "C" void fn_8023CCDC(Unk8023A7D4Walker* pObj) {
    Unk8023A7D4List* pList = pObj->pHolder->pList;
    Unk8023A7D4Node* pNode;

    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        fn_801BE340(pNode->pObj_0x20);
    }
}

extern "C" void fn_8023DE04(void* pNode, void* p4, void* p5);

extern "C" void fn_8023CC3C(Unk8023A7D4Walker* pObj, void* p4, void* p5) {
    Unk8023A7D4List* pList = pObj->pHolder->pList;
    Unk8023A7D4Node* pNode;

    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        fn_8023DE04(pNode, p4, p5);
    }
}

extern "C" nw4r::math::VEC3 lbl_804A4770;

/**
 * @brief Accumulates the three trail bounds of the entry from the markers
 *
 * @param pSelf Entry
 * @param scale Scale of the marker direction
 * @param radius Radius of the trail
 * @param spread Spread of the second pass
 * @param pPos Marker position
 * @param pDir Marker direction
 * @return Whether the marker was accepted
 */
// TODO(fork): 95.58% registers: the body and frame match; the zero comparisons use literals where retail loaded the shared zero, and the zero-vector copy uses lfs/stfs where retail word-copied.
extern "C" int fn_8023A7D4(Unk803C4990* pSelf, f32 scale, f32 radius,
                           f32 spread, const nw4r::math::VEC3* pPos,
                           const nw4r::math::VEC3* pDir) {
    nw4r::math::VEC3 dirScaled;
    nw4r::math::VEC3 trailAxis;
    nw4r::math::VEC3 delta;
    nw4r::math::VEC3 side;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 q;
    nw4r::math::VEC3 work;
    nw4r::math::VEC3 axis;
    nw4r::math::VEC3 deltaDir;
    nw4r::math::VEC3 cross;

    dirScaled.x = pDir->x * scale;
    dirScaled.y = pDir->y * scale;
    dirScaled.z = pDir->z * scale;

    if (dirScaled.x < pSelf->mUnk5C[0]) {
        pSelf->mUnk5C[0] = dirScaled.x;
    } else if (dirScaled.x > pSelf->mUnk5C[3]) {
        pSelf->mUnk5C[3] = dirScaled.x;
    }
    if (dirScaled.y < pSelf->mUnk5C[1]) {
        pSelf->mUnk5C[1] = dirScaled.y;
    } else if (dirScaled.y > pSelf->mUnk5C[4]) {
        pSelf->mUnk5C[4] = dirScaled.y;
    }
    if (dirScaled.z < pSelf->mUnk5C[2]) {
        pSelf->mUnk5C[2] = dirScaled.z;
    } else if (dirScaled.z > pSelf->mUnk5C[5]) {
        pSelf->mUnk5C[5] = dirScaled.z;
    }

    f32 trailMag = PSVECMag((const Vec*)&pSelf->mUnk50);
    if (trailMag > 0.0f) {
        f32 inv = 1.0f / trailMag;
        trailAxis.x = pSelf->mUnk50.x * inv;
        trailAxis.y = pSelf->mUnk50.y * inv;
        trailAxis.z = pSelf->mUnk50.z * inv;
    } else {
        trailAxis.x = lbl_804A4770.x;
        trailAxis.y = lbl_804A4770.y;
        trailAxis.z = lbl_804A4770.z;
    }

    nw4r::math::VEC3Sub(&delta, pPos,
                        (const nw4r::math::VEC3*)&pSelf->mPos);
    f32 lenSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    f32 dot = delta.x * trailAxis.x + delta.y * trailAxis.y +
              delta.z * trailAxis.z;
    f32 perpSq = lenSq - dot * dot;
    f32 perp = 0.0f;
    if (perpSq > 0.0f) {
        perp = perpSq * nw4r::math::FrSqrt(perpSq);
    }
    f32 extent = trailMag * perp;

    side = lbl_804A4770;
    PSVECCrossProduct((const Vec*)&trailAxis, (const Vec*)&delta,
                      (Vec*)&side);
    f32 sideMag = PSVECMag((const Vec*)&side);
    if (sideMag == 0.0f) {
        side.x = lbl_804A4770.x;
        side.y = lbl_804A4770.y;
        side.z = lbl_804A4770.z;
    } else {
        f32 inv = extent / sideMag;
        side.x *= inv;
        side.y *= inv;
        side.z *= inv;
    }

    pos.x = pSelf->mVel.x + side.x;
    pos.y = pSelf->mVel.y + side.y;
    pos.z = pSelf->mVel.z + side.z;
    f32 along = -pDir->x * pos.x - pDir->y * pos.y - pDir->z * pos.z;
    if (along <= 0.0f) {
        return 0;
    }

    q.x = pos.x + pDir->x * along;
    q.y = pos.y + pDir->y * along;
    q.z = pos.z + pDir->z * along;
    f32 qMag = PSVECMag((const Vec*)&q);
    f32 qLimit = along * radius;
    if (qMag > qLimit) {
        f32 inv = qLimit / qMag;
        q.x *= inv;
        q.y *= inv;
        q.z *= inv;
    }

    f32 offset = along * (1.0f + spread);
    work.x = pDir->x * offset - q.x;
    work.y = pDir->y * offset - q.y;
    work.z = pDir->z * offset - q.z;
    f32 workMag = PSVECMag((const Vec*)&work);
    if (workMag == 0.0f) {
        return 0;
    }
    f32 invWork = 1.0f / workMag;
    axis.x = work.x * invWork;
    axis.y = work.y * invWork;
    axis.z = work.z * invWork;

    f32 dotAxis = axis.x * delta.x + axis.y * delta.y + axis.z * delta.z;
    f32 axisPerpSq = lenSq - dotAxis * dotAxis;
    f32 axisPerp = 0.0f;
    if (axisPerpSq > 0.0f) {
        axisPerp = axisPerpSq * nw4r::math::FrSqrt(axisPerpSq);
    }
    f32 factor = (50.0f - axisPerp) / 50.0f;
    if (factor < 0.0f) {
        factor = 0.0f;
    }
    dirScaled.x = work.x * factor;
    dirScaled.y = work.y * factor;
    dirScaled.z = work.z * factor;

    if (dirScaled.x < pSelf->mUnk5C[6]) {
        pSelf->mUnk5C[6] = dirScaled.x;
    } else if (dirScaled.x > pSelf->mUnk5C[9]) {
        pSelf->mUnk5C[9] = dirScaled.x;
    }
    if (dirScaled.y < pSelf->mUnk5C[7]) {
        pSelf->mUnk5C[7] = dirScaled.y;
    } else if (dirScaled.y > pSelf->mUnk5C[10]) {
        pSelf->mUnk5C[10] = dirScaled.y;
    }
    if (dirScaled.z < pSelf->mUnk5C[8]) {
        pSelf->mUnk5C[8] = dirScaled.z;
    } else if (dirScaled.z > pSelf->mUnk5C[11]) {
        pSelf->mUnk5C[11] = dirScaled.z;
    }

    work.x -= dirScaled.x;
    work.y -= dirScaled.y;
    work.z -= dirScaled.z;

    f32 deltaMag = 0.0f;
    if (lenSq > 0.0f) {
        deltaMag = lenSq * nw4r::math::FrSqrt(lenSq);
    }
    if (deltaMag == 0.0f) {
        return 1;
    }
    f32 invDelta = 1.0f / deltaMag;
    deltaDir.x = delta.x * invDelta;
    deltaDir.y = delta.y * invDelta;
    deltaDir.z = delta.z * invDelta;

    f32 dotRest = deltaDir.x * work.x + deltaDir.y * work.y +
                  deltaDir.z * work.z;
    work.x = (work.x - deltaDir.x * dotRest) * 2.5f;
    work.y = (work.y - deltaDir.y * dotRest) * 2.5f;
    work.z = (work.z - deltaDir.z * dotRest) * 2.5f;
    f32 workMag2 = PSVECMag((const Vec*)&work);

    PSVECCrossProduct((const Vec*)&delta, (const Vec*)&work, (Vec*)&cross);
    f32 crossMag = PSVECMag((const Vec*)&cross);
    if (crossMag == 0.0f) {
        return 1;
    }
    f32 invCross = workMag2 / crossMag;
    cross.x *= invCross;
    cross.y *= invCross;
    cross.z *= invCross;

    if (cross.x < pSelf->mUnk5C[12]) {
        pSelf->mUnk5C[12] = cross.x;
    } else if (cross.x > pSelf->mUnk5C[15]) {
        pSelf->mUnk5C[15] = cross.x;
    }
    if (cross.y < pSelf->mUnk5C[13]) {
        pSelf->mUnk5C[13] = cross.y;
    } else if (cross.y > pSelf->mUnk5C[16]) {
        pSelf->mUnk5C[16] = cross.y;
    }
    if (cross.z < pSelf->mUnk5C[14]) {
        pSelf->mUnk5C[14] = cross.z;
    } else if (cross.z > pSelf->mUnk5C[17]) {
        pSelf->mUnk5C[17] = cross.z;
    }
    return 1;
}
/**
 * @brief 12-byte row copied verbatim
 */
struct Unk8023AE4CRow {
    u32 words[3];
};

// Extern Data for fn_8023AE4C
extern "C" nw4r::math::VEC3 lbl_804A4770;
extern "C" f32 lbl_804A477C[3];
extern "C" f32 lbl_804A4788[3];
extern "C" nw4r::math::VEC3 lbl_804A4794;
extern "C" nw4r::math::MTX33 lbl_804A47AC;
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;

/**
 * @brief Resets the trail entry and picks a direction from the shared table
 *
 * @param pSelf Entry
 * @param pPos Position of the entry
 */
// TODO(fork): 95.28% registers: the table switch and row copies match; the setup block's float registers differ.
extern "C" void fn_8023AE4C(Unk803C4990* pSelf, f32* pPos) {
    f32 one = 1.0f;
    f32 x = pPos[0];
    f32 y = pPos[1];
    f32 z = pPos[2];

    pSelf->mPos.x = lbl_804A4770.x;
    pSelf->mPos.y = lbl_804A4770.y;
    pSelf->mPos.z = lbl_804A4770.z;
    pSelf->mVel.x = lbl_804A4770.x;
    pSelf->mVel.y = lbl_804A4770.y;
    pSelf->mVel.z = lbl_804A4770.z;
    *(Unk8023AE4CRow*)&pSelf->mUnk2C._00 =
        *(Unk8023AE4CRow*)&lbl_804A47AC._00;
    *(Unk8023AE4CRow*)&pSelf->mUnk2C._10 =
        *(Unk8023AE4CRow*)&lbl_804A47AC._10;
    *(Unk8023AE4CRow*)&pSelf->mUnk2C._20 =
        *(Unk8023AE4CRow*)&lbl_804A47AC._20;
    pSelf->mUnk50.x = lbl_804A4770.x;
    pSelf->mUnk50.y = lbl_804A4770.y;
    pSelf->mUnk50.z = lbl_804A4770.z;
    pSelf->mUnk0C = one;
    pSelf->mUnk10 = one;
    pSelf->mState = 0;
    pSelf->mPos.x = x;
    pSelf->mPos.y = y;
    pSelf->mPos.z = z;

    u32 seed = lbl_804BF678 * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;

    u32 state = lbl_804BF67C;
    if (state & 1) {
        state ^= 0x11020;
    }
    state >>= 1;
    lbl_804BF67C = state;

    s32 idx = (s32)((seed ^ state) >> 1) % 6;
    switch (idx) {
    case 0:
        pSelf->mUnk2C._00 = lbl_804A4788[0];
        pSelf->mUnk2C._01 = lbl_804A4788[1];
        pSelf->mUnk2C._02 = lbl_804A4788[2];
        pSelf->mUnk2C._10 = lbl_804A4794.x;
        pSelf->mUnk2C._11 = lbl_804A4794.y;
        pSelf->mUnk2C._12 = lbl_804A4794.z;
        pSelf->mUnk2C._20 = lbl_804A477C[0];
        pSelf->mUnk2C._21 = lbl_804A477C[1];
        pSelf->mUnk2C._22 = lbl_804A477C[2];
        break;
    case 1:
        *(Unk8023AE4CRow*)&pSelf->mUnk2C._00 =
            *(Unk8023AE4CRow*)&lbl_804A47AC._00;
        *(Unk8023AE4CRow*)&pSelf->mUnk2C._10 =
            *(Unk8023AE4CRow*)&lbl_804A47AC._10;
        *(Unk8023AE4CRow*)&pSelf->mUnk2C._20 =
            *(Unk8023AE4CRow*)&lbl_804A47AC._20;
        break;
    case 2:
        pSelf->mUnk2C._00 = lbl_804A4794.x;
        pSelf->mUnk2C._01 = lbl_804A4794.y;
        pSelf->mUnk2C._02 = lbl_804A4794.z;
        pSelf->mUnk2C._10 = lbl_804A477C[0];
        pSelf->mUnk2C._11 = lbl_804A477C[1];
        pSelf->mUnk2C._12 = lbl_804A477C[2];
        pSelf->mUnk2C._20 = lbl_804A4788[0];
        pSelf->mUnk2C._21 = lbl_804A4788[1];
        pSelf->mUnk2C._22 = lbl_804A4788[2];
        break;
    case 3:
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pSelf->mUnk2C._00,
                              &lbl_804A4794, -1.0f);
        pSelf->mUnk2C._10 = lbl_804A4788[0];
        pSelf->mUnk2C._11 = lbl_804A4788[1];
        pSelf->mUnk2C._12 = lbl_804A4788[2];
        pSelf->mUnk2C._20 = lbl_804A477C[0];
        pSelf->mUnk2C._21 = lbl_804A477C[1];
        pSelf->mUnk2C._22 = lbl_804A477C[2];
        break;
    case 4:
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pSelf->mUnk2C._00,
                              (const nw4r::math::VEC3*)lbl_804A477C, -1.0f);
        pSelf->mUnk2C._10 = lbl_804A4788[0];
        pSelf->mUnk2C._11 = lbl_804A4788[1];
        pSelf->mUnk2C._12 = lbl_804A4788[2];
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pSelf->mUnk2C._20,
                              &lbl_804A4794, -1.0f);
        break;
    case 5:
        pSelf->mUnk2C._00 = lbl_804A477C[0];
        pSelf->mUnk2C._01 = lbl_804A477C[1];
        pSelf->mUnk2C._02 = lbl_804A477C[2];
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pSelf->mUnk2C._10,
                              &lbl_804A4794, -1.0f);
        pSelf->mUnk2C._20 = lbl_804A4788[0];
        pSelf->mUnk2C._21 = lbl_804A4788[1];
        pSelf->mUnk2C._22 = lbl_804A4788[2];
        break;
    }
}

// Extern Functions
extern "C" void fn_801BE004(void* pMtx, void* pPos, void* pBasis, void* pScale);

// Extern Data
extern u8 lbl_804C2BA0[4];
extern u8 lbl_804C2BA4[4];
extern const f32 lbl_804C2BEC;
extern const f64 lbl_804C2BD0;

/**
 * @brief Draws the blended display list of this unit
 */
extern "C" void fn_8023B1F0(Unk803C4990* pObj, void* pList, u32 size) {
    GXColor color;
    f32 vec[3];
    f32 mtx[12];
    f32 scale;
    f32 inv;
    f32 alpha;

    if (pObj->mState != 1) {
        return;
    }

    scale = pObj->mUnk0C;
    inv = 1.0f - scale;

    color.r = lbl_804C2BA0[0] * scale + lbl_804C2BA4[0] * inv;
    color.g = lbl_804C2BA0[1] * scale + lbl_804C2BA4[1] * inv;
    color.b = lbl_804C2BA0[2] * scale + lbl_804C2BA4[2] * inv;
    alpha = lbl_804C2BA0[3] * scale + lbl_804C2BA4[3] * inv;
    color.a = alpha * pObj->mUnk10;

    vec[0] = lbl_804C2BFC;
    vec[1] = lbl_804C2BFC;
    vec[2] = lbl_804C2BFC;

    fn_801BE004(mtx, &pObj->mPos, pObj->mUnk2C.a, vec);
    PSMTXConcat((const f32 (*)[4])fn_801BD5DC(), (f32 (*)[4])mtx,
                (f32 (*)[4])mtx);
    GXLoadPosMtxImm((const f32 (*)[4])mtx, 0);
    GXLoadNrmMtxImm((const f32 (*)[4])mtx, 0);
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXCallDisplayList(pList, size);
}

/**
 * @brief Draws the blended display list of this unit
 */
extern "C" void fn_8023B3A8(Unk803C4990* pObj, void* pList, u32 size) {
    GXColor color;
    f32 vec[3];
    f32 mtx[12];
    f32 scale;
    f32 inv;

    if (pObj->mState != 0) {
        return;
    }

    scale = pObj->mUnk0C;
    inv = 1.0f - scale;

    color.r = lbl_804C2BA0[0] * scale + lbl_804C2BA4[0] * inv;
    color.g = lbl_804C2BA0[1] * scale + lbl_804C2BA4[1] * inv;
    color.b = lbl_804C2BA0[2] * scale + lbl_804C2BA4[2] * inv;
    color.a = 0;

    vec[0] = lbl_804C2BFC;
    vec[1] = lbl_804C2BFC;
    vec[2] = lbl_804C2BFC;

    fn_801BE004(mtx, &pObj->mPos, pObj->mUnk2C.a, vec);
    PSMTXConcat((const f32 (*)[4])fn_801BD5DC(), (f32 (*)[4])mtx,
                (f32 (*)[4])mtx);
    GXLoadPosMtxImm((const f32 (*)[4])mtx, 0);
    GXLoadNrmMtxImm((const f32 (*)[4])mtx, 0);
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXCallDisplayList(pList, size);
}

// Extern Functions
extern "C" f32 FrSqrt__Q24nw4r4mathFf(f32 x);
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);

/**
 * @brief Object whose position the trail test reads
 *
 * TODO(fork): placeholder name and layout; nothing names the class.
 */
struct Unk8023B52CArg {
    u8 pad_00[0x8];          // at 0x0
    nw4r::math::VEC3 mPos;   // at 0x8
    u8 pad_14[0x1D8 - 0x14]; // at 0x14
    f32 mUnk1D8;            // at 0x1D8
};

extern u8 lbl_8038B9F0[];
extern "C" nw4r::math::VEC3 lbl_804A4770;
extern "C" nw4r::math::VEC3 lbl_804A4794;

// Extern Data
extern const f32 lbl_804C2BB4;
extern const f32 lbl_804C2C10;
extern const f32 lbl_804C2BF8;
extern const f32 lbl_804C2C14;
extern const f32 lbl_804C2C0C;
extern const f32 lbl_804C2C18;
extern const f32 lbl_804C2C1C;
extern const f32 lbl_804C2BD8;

// TODO(fork): 89.99% registers: the capsule and trail math match; the FPR allocation of the t/trail block and the store interleaving differ.
extern "C" s32 fn_8023B52C(Unk803C4990* pSelf, Unk8023B52CArg* pA,
                           s32 arg2) {
    if (pSelf->mState != 0) {
        return 0;
    }

    f32 dx = pSelf->mPos.x - pA->mPos.x;
    f32 dy = pSelf->mPos.y - pA->mPos.y;
    f32 f29 = lbl_804C2BB4 * pA->mUnk1D8 + lbl_804C2BB4;
    f32 vec[4];

    f32 len = nw4r::math::FSqrt(dx * dx + dy * dy);
    f32 ratio = len / f29;
    if (ratio >= lbl_804C2BEC) {
        ratio = lbl_804C2BEC;
    }

    f32 unk0C = pSelf->mUnk0C;
    f32 t = lbl_804C2BEC - ratio;
    t = t * t;
    t = t * t;
    f32 a = lbl_804C2C10 * pA->mUnk1D8;
    t = t * a;
    pSelf->mPos.z = lbl_804C2BF8 - lbl_804C2BFC * (lbl_804C2BEC - unk0C);
    pSelf->mUnk0C = unk0C - t;

    if (arg2 == 0 && pSelf->mUnk0C >= lbl_804C2BB8) {
        return 0;
    }

    vec[0] = dx;
    vec[1] = dy;
    vec[2] = lbl_804C2C14;

    pSelf->mState = 1;
    pSelf->mUnk0C = lbl_804C2BB8;

    if (!fn_801BE1A8((nw4r::math::VEC3*)vec, (nw4r::math::VEC3*)vec)) {
        vec[0] = lbl_804C2BB8;
        vec[1] = lbl_804C2BB8;
        vec[2] = lbl_804C2C0C;
    }

    f32 lenXY = vec[1] * vec[1] + vec[0] * vec[0];
    f32 scale;
    if (lbl_804C2BB8 == lenXY) {
        scale = lbl_804C2BC4;
        f29 = lbl_804C2C18;
    } else {
        f32 p = pA->mUnk1D8;
        f32 t2 = p * p / lenXY;
        scale = lbl_804C2C1C * t2;
        if (scale > lbl_804C2BC4) {
            scale = lbl_804C2BC4;
        }
        f29 = lbl_804C2BD8 * t2;
        if (f29 > lbl_804C2C18) {
            f29 = lbl_804C2C18;
        }
    }

    pSelf->mVel.x = vec[0] * scale;
    pSelf->mVel.y = vec[1] * scale;
    pSelf->mVel.z = vec[2] * scale;

    PSVECCrossProduct((const Vec*)&pSelf->mVel, (const Vec*)&lbl_804A4794,
                      (Vec*)&pSelf->mUnk50);

    if (!fn_801BE1A8(&pSelf->mUnk50, &pSelf->mUnk50)) {
        pSelf->mUnk50.x = lbl_804A4770.x;
        pSelf->mUnk50.y = lbl_804A4770.y;
        pSelf->mUnk50.z = lbl_804A4770.z;
    } else {
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pSelf->mUnk50,
                              (const nw4r::math::VEC3*)&pSelf->mUnk50, f29);
    }

    RPSysEffect effect((const char*)(lbl_8038B9F0 + 0xE), 0, 0);
    effect.create();
    effect.setPos(*(nw4r::math::VEC3*)&pSelf->mPos);
    effect.update();

    return 1;
}

extern "C" void fn_8023B7F0(Unk803C4990* pObj) {
    if (pObj->mState != 1) {
        return;
    }

    struct {
        f32 vec[3];      // at 0x0
        f32 pad;         // at 0xC
        AnimEntry entry; // at 0x10
        f32 out;         // at 0x24
    } local;
    Unk8023A7D4Context* pCtx = lbl_804BF768;
    void* pModel = pCtx->mpScene->mpRecord->mpModel;

    local.vec[0] = lbl_804C2BFC;
    local.vec[1] = lbl_804C2BFC;
    local.vec[2] = lbl_804C2BFC;

    fn_801BC564(pModel, &pObj->mPos, pObj->mUnk2C.a, local.vec);

    // The call goes through a function pointer because fn_8023A7D4 is still a
    // stub in this unit and MWCC would otherwise inline it away.
    while (fn_801BC418(pModel, &local.entry)) {
        ((void (*)(Unk803C4990*, f32, f32, f32, f32*, void*))fn_8023A7D4)(
            pObj, local.entry.mUnk0C, lbl_804C2BC4, lbl_804C2BE8, &local.out,
            &local.entry);
    }
}

// Extern Functions
extern "C" void fn_801BD990(nw4r::math::VEC3* pOut, f32* pA,
                            nw4r::math::_VEC3* pB);
extern "C" void fn_801BDDE0(f32* pOut, f32* pA, nw4r::math::MTX34* pB);

// Extern Data
extern const f32 lbl_804C2C20;
extern const f32 lbl_804C2C24;
extern const f32 lbl_804C2C28;

extern "C" void fn_8023B894(Unk803C4990* pObj) {
    if (pObj->mState != 1) {
        return;
    }

    f32 scale = lbl_804C2C20;
    pObj->mVel.x *= scale;
    pObj->mVel.y *= scale;
    pObj->mVel.z *= scale;
    pObj->mUnk50.x *= scale;
    pObj->mUnk50.y *= scale;
    pObj->mUnk50.z *= scale;
    pObj->mVel.y += lbl_804C2C24;
    pObj->mPos.x += pObj->mVel.x;
    pObj->mPos.y += pObj->mVel.y;
    pObj->mPos.z += pObj->mVel.z;

    f32 mag = PSVECMag((Vec*)&pObj->mUnk50);
    if (mag > lbl_804C2BB8) {
        nw4r::math::VEC3 axis;
        nw4r::math::MTX34 mtx;
        fn_801BD990(&axis, pObj->mUnk2C.a, &pObj->mUnk50);
        MTX34RotAxisFIdx(&mtx, &axis, lbl_804C2C28 * mag);
        fn_801BDDE0(pObj->mUnk2C.a, pObj->mUnk2C.a, &mtx);
    }

    f32 zero = lbl_804C2BB8;
    pObj->mUnk5C[2] = zero;
    pObj->mUnk5C[1] = zero;
    pObj->mUnk5C[0] = zero;
    pObj->mUnk5C[5] = zero;
    pObj->mUnk5C[4] = zero;
    pObj->mUnk5C[3] = zero;
    pObj->mUnk5C[8] = zero;
    pObj->mUnk5C[7] = zero;
    pObj->mUnk5C[6] = zero;
    pObj->mUnk5C[11] = zero;
    pObj->mUnk5C[10] = zero;
    pObj->mUnk5C[9] = zero;
    pObj->mUnk5C[14] = zero;
    pObj->mUnk5C[13] = zero;
    pObj->mUnk5C[12] = zero;
    pObj->mUnk5C[17] = zero;
    pObj->mUnk5C[16] = zero;
    pObj->mUnk5C[15] = zero;
}

// Extern Functions
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);

// Extern Data
extern const f32 lbl_804C2C40;
extern const f32 lbl_804C2C48;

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

// Extern Data
extern const f32 lbl_804C2C4C;
extern const f32 lbl_804C2C50;
extern const f32 lbl_804C2C54;
extern const f32 lbl_804C2C58;
extern const f32 lbl_804C2C5C;
extern f32 lbl_804A4788[3];

/**
 * @brief Tests a position against a capsule and builds the contact vector
 */
// TODO(fork): 92.90% registers: body and constants match; halfWidth lands in f6 instead of f7, and the pOut block is scheduled differently.
extern "C" int fn_8023BEF4(void* pUnused, nw4r::math::_VEC3* pA,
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

    dy = pA->y - (9.15f + 1.5500002f * __fabsf(pA->x) / halfWidth);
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

extern "C" void fn_8023C0F8(Unk803C49F8* pObj, s32 arg, f32 frame) {
    RPGrpModelAnm* pAnm = pObj->mpModel->mpModel->GetModelAnm();

    if (arg == 0) {
        pAnm->Start(RPGrpModelAnm::Anm_Chr, 1, lbl_804C2C44);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 1, frame);
    } else {
        pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, lbl_804C2C44);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 0, frame);
    }
}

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

    range = *(f32*)(*(u8**)((u8*)lbl_804BF768 + 0x1C) + 0xC);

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
                fn_801C7E80(*(void**)((u8*)lbl_804BF768 + 0x2C), 5, mtx, pSelf);
            }
        }
    }
}

//! Animation manager with the virtual interface used below
struct Unk8023C4C8Anm {
    u8 pad_00[0x68]; // at 0x0

    virtual void v08();
    virtual void v0C();
    virtual void v10(s32 arg0, s32 arg1, u16 id, const char* pName, s32 arg4);
};

// Extern Functions
extern "C" void* fn_801BE444(void* pObj);
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);
extern "C" void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(
    void* pAnm, s32 arg1, u16 arg2);
extern "C" void* getFile__20RPUtlGameResourceMgrFPCcUl(void* pMgr,
                                                       const char* pName,
                                                       u32 size);
extern "C" void* CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
    void* pMgr, s32 type, void* pData, u32 arg3);

// Extern Data
extern void* lbl_804BF770;
extern u8 lbl_8038BA10[];
extern void* spInstance__20RPUtlGameResourceMgr;
extern void* spCurrent__20RPGrpModelResManager;

/**
 * @brief Creates the resources of this unit's animated object
 */
extern "C" void fn_8023C4C8(void* pSelf) {
    u8* p = (u8*)pSelf;
    u8* pName;
    u8* pObj;
    Unk8023C4C8Anm* pAnm;
    s32 handle;
    void* pMgr;
    void* pRes;

    switch (*(s32*)((u8*)lbl_804BF770 + 0x20)) {
    case 1:
        *(s32*)(p + 0x10) = 1;
        pName = lbl_8038BA10;
        break;
    case 0:
        *(s32*)(p + 0x10) = 0;
        pName = lbl_8038BA10 + 0x16;
        break;
    }

    pMgr = spCurrent__20RPGrpModelResManager;
    pRes = spInstance__20RPUtlGameResourceMgr;

    void* pFile = getFile__20RPUtlGameResourceMgrFPCcUl(pRes, (const char*)pName, 2);
    CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(pMgr, 0xC,
                                                                        pFile, 0);

    handle = (s32)CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
        pMgr, 0xC,
        getFile__20RPUtlGameResourceMgrFPCcUl(pRes, (const char*)(lbl_8038BA10 + 0x2C),
                                              2),
        0);
    pObj = (u8*)::operator new(0x44);
    if (pObj != NULL) {
        pObj = (u8*)fn_801BE444(pObj);
    }
    *(u8**)(p + 8) = pObj;

    fn_801BE3CC(pObj, (u16)handle, (const char*)(lbl_8038BA10 + 0x40), 2, -1, 0,
                0);

    *(f32*)(*(u8**)(p + 8) + 8) = *(f32*)(p + 0xC);
    pAnm = (Unk8023C4C8Anm*)*(u8**)(*(u8**)(*(u8**)(p + 8) + 4) + 0x2C);

    CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnm, 0, 2);
    pAnm->v10(0, 0, (u16)handle, (const char*)(lbl_8038BA10 + 0x4A), 0);
    pAnm->v10(0, 1, (u16)handle, (const char*)(lbl_8038BA10 + 0x59), 0);
}

// Extern Functions for fn_8023C760
extern "C" void fn_801BE098(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::MTX33* pRot);
extern "C" void fn_801BDF7C(nw4r::math::MTX34* pDst,
                            const nw4r::math::MTX34* pSrc);

// Extern Data for fn_8023C760
extern "C" char lbl_8038BA80[];
extern "C" char lbl_804A610C[];

/**
 * @brief One node of the lists the object at lbl_804BF768 walks
 */
struct Unk8023C760Node;

/**
 * @brief Object selected from the list and placed at the random position
 */
struct Unk8023C760Obj;

/**
 * @brief Node of the two lists the object owns
 */
struct Unk8023C760Node {
    Unk8023C760Obj** mpValue;     // at 0x0
    Unk8023C760Node* mpNext;      // at 0x4
    Unk8023C760Node* mpPrev;      // at 0x8
};

/**
 * @brief List of the objects the owner moves between
 */
struct Unk8023C760List {
    Unk8023C760Node* mpNodeArray;  // at 0x0
    Unk8023C760Node* mpLastNode;   // at 0x4
    Unk8023C760Node mHead;         // at 0x8
    Unk8023C760Obj** mpValue;      // at 0x14
    Unk8023C760Node* mpFreeNode;   // at 0x18
    u32 field_0x1C;                // at 0x1C
    u32 field_0x20;                // at 0x20
    Unk8023C760Node* field_0x24;   // at 0x24
};

/**
 * @brief Core object holding the two lists
 */
struct Unk8023C760Core {
    u8 pad_00[0xC];            // at 0x0
    Unk8023C760List* mpListA;  // at 0xC
    Unk8023C760List* mpListB;  // at 0x10
};

/**
 * @brief Object fn_8023C760 updates, as this unit sees it
 */
struct Unk8023C760Context {
    u8 pad_00[0x8];                 // at 0x0
    Unk8023C760Core* mpCore;        // at 0x8
    nw4r::math::VEC3 mPos;          // at 0xC
    f32 mUnk18;                     // at 0x18
};

/**
 * @brief Object the list hands back, as this unit sees it
 */
struct Unk8023C760Obj {
    u8 pad_00[0x4];                 // at 0x0
    f32 mUnk04;                     // at 0x4
    s32 mState;                     // at 0x8
    nw4r::math::VEC3 mPos;          // at 0xC
    u8 pad_18[0x4];                 // at 0x18
    Unk803C4A90* mpSubs;            // at 0x1C
    Unk803C4A90* mpSubs20;          // at 0x20
};

/**
 * @brief Takes an object off the source list and places it at a random spot
 *
 * @param pSelf Context object
 */
// TODO(fork): 92.38% registers: the body and calls match; the list setup and random loop registers differ.
extern "C" void fn_8023C760(Unk8023C760Context* pSelf) {
    Unk8023C760Core* pCore = pSelf->mpCore;
    Unk8023C760Obj* pObj = NULL;

    {
        Unk8023C760List* pListB = pCore->mpListB;
        Unk8023C760Node* pNode = pListB->mHead.mpNext;

        if (pNode != NULL) {
            pObj = *pNode->mpValue;

            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if (pNode == pListB->field_0x24) {
                pListB->field_0x24 = pNode->mpNext;
            }

            pNode->mpNext = pListB->mpFreeNode;
            pListB->mpFreeNode = pNode;
        }
    }

    if (pObj != NULL) {
        Unk8023C760List* pListA = pCore->mpListA;
        Unk8023C760Node* pFreeNode = pListA->mpFreeNode;

        if (pFreeNode != NULL) {
            pListA->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = pObj;
            pFreeNode->mpNext = pListA->mHead.mpNext;
            pFreeNode->mpPrev = &pListA->mHead;

            if (pListA->mHead.mpNext != NULL) {
                pListA->mHead.mpNext->mpPrev = pFreeNode;
            }

            pListA->mHead.mpNext = pFreeNode;
        }
    }

    if (pObj == NULL) {
        return;
    }

    pSelf->mUnk18 += 3.0f;
    if (pSelf->mUnk18 > 143.0f) {
        pSelf->mUnk18 = 143.0f;
    }

    f32 limit = 34.0f;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 delta;
    s32 count = 100;
    u32 seed = lbl_804BF678;
    u32 state = lbl_804BF67C;

    do {
        seed = seed * 0x41C64E6D + 0x3039;
        lbl_804BF678 = seed;
        if ((state & 1) != 0) {
            state ^= 0x11020;
        }
        u32 y1 = state >> 1;
        u32 r1 = seed ^ y1;
        lbl_804BF67C = y1;
        s32 value1 = (r1 >> 16) & 0x7FFF;
        pos.x = pSelf->mUnk18 * ((f32)(value1 - 0x4000) / 16383.0f);

        seed = seed * 0x41C64E6D + 0x3039;
        lbl_804BF678 = seed;
        if ((y1 & 1) != 0) {
            y1 ^= 0x11020;
        }
        u32 y2 = y1 >> 1;
        u32 r2 = seed ^ y2;
        lbl_804BF67C = y2;
        state = y2;
        s32 value2 = (r2 >> 16) & 0x7FFF;
        pos.y = 11.0f * ((f32)value2 / 32767.0f) + 17.0f;
        pos.z = 1.0f;

        delta.x = pos.x - pSelf->mPos.x;
        delta.y = pos.y - pSelf->mPos.y;
        if (delta.x * delta.x + delta.y * delta.y >= limit * limit) {
            break;
        }
    } while (--count >= 0);

    pObj->mPos.x = lbl_804A4770.x;
    pObj->mPos.y = lbl_804A4770.y;
    pObj->mPos.z = lbl_804A4770.z;
    pObj->mState = 0;
    pObj->mUnk04 = 1.0f;

    {
        Unk803C4A90* pSub =
            (Unk803C4A90*)((u8*)pObj->mpSubs + 0xA8);
        do {
            Unk8023D998Entry* pEntry =
                pSub->mpEntries + (pSub->mCount - 1);
            do {
                pEntry->pos.x = lbl_804A4770.x;
                pEntry->pos.y = lbl_804A4770.y;
                pEntry->pos.z = lbl_804A4770.z;
                pEntry->dir.x = lbl_804A4770.x;
                pEntry->dir.y = lbl_804A4770.y;
                pEntry->dir.z = lbl_804A4770.z;
                *(Unk8023AE4CRow*)&pEntry->rot._00 =
                    *(Unk8023AE4CRow*)&lbl_804A47AC._00;
                *(Unk8023AE4CRow*)&pEntry->rot._10 =
                    *(Unk8023AE4CRow*)&lbl_804A47AC._10;
                *(Unk8023AE4CRow*)&pEntry->rot._20 =
                    *(Unk8023AE4CRow*)&lbl_804A47AC._20;
                pEntry--;
            } while (pEntry >= pSub->mpEntries);
            pSub->mUnk50 = 0;
            pSub--;
        } while (pSub >= pObj->mpSubs);
    }

    pObj->mpSubs20 = pObj->mpSubs;

    {
        Unk803C4A90* pSub0 = pObj->mpSubs;
        nw4r::math::MTX34 mtx;
        nw4r::math::MTX34 lightMtx;
        nw4r::math::MTX34 mtx2;
        nw4r::math::MTX34 mtx3;

        pObj->mPos.x = pos.x;
        pObj->mPos.y = pos.y;
        pObj->mPos.z = pos.z;
        pSub0->mPos.x = pObj->mPos.x;
        pSub0->mPos.y = pObj->mPos.y;
        pSub0->mPos.z = pObj->mPos.z;
        *(Unk8023AE4CRow*)&pSub0->mRot._00 =
            *(Unk8023AE4CRow*)&lbl_804A47AC._00;
        *(Unk8023AE4CRow*)&pSub0->mRot._10 =
            *(Unk8023AE4CRow*)&lbl_804A47AC._10;
        *(Unk8023AE4CRow*)&pSub0->mRot._20 =
            *(Unk8023AE4CRow*)&lbl_804A47AC._20;
        pSub0->mUnk50 = 0;

        fn_801BE098(&mtx, &pSub0->mPos, &pSub0->mRot);

        if (pSub0->mpModel->GetScnObj() != NULL) {
            pSub0->mpModel->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                                               &mtx);
        }

        pSub0->mpModel->Calc();
        pSub0->mUnk50 = 1;

        RPGrpModelMaterial* pMat =
            pSub0->mpModel->GetMaterial((const char*)lbl_8038BA80);
        nw4r::math::MTX34* pEffectMtx = pMat->mpEffectMtx[1];

        C_MTXLightOrtho((f32(*)[4])&lightMtx, 0.9f, -0.9f, -0.9f, 0.9f,
                        1.0f, 1.0f, 0.5f, 0.5f);
        fn_801BE098(&mtx2, (const nw4r::math::VEC3*)lbl_804A610C,
                    &pSub0->mRot);
        fn_801BDF7C(&mtx3, &mtx2);
        PSMTXConcat((const f32(*)[4])&lightMtx, (const f32(*)[4])&mtx3,
                    (f32(*)[4])pEffectMtx);
        pMat->mSyncFlags |= RPGrpModelMaterial::ESyncFlag_EffectMtx;

        if (pSub0->mCount == 1) {
            pSub0->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0,
                                                 0.0f);
        }

        pSub0->mpModel->unk4 = 8;
        pSelf->mPos.x = pos.x;
        pSelf->mPos.y = pos.y;
        pSelf->mPos.z = pos.z;
    }
}

/**
 * @brief Owner of the two lists a node moves between
 *
 * TODO(fork): placeholder name and layout; nothing names the class.
 */
struct Unk8023CD60Owner {
    u8 pad_00[0xC];            // at 0x0
    Unk8023A7D4List* pList;    // at 0xC
    struct Unk8023CD60List2* pList2; // at 0x10
};

/**
 * @brief Free list a node is moved onto
 *
 * TODO(fork): placeholder name and layout; nothing names the class.
 */
struct Unk8023CD60List2 {
    u8 pad_00[0x8];          // at 0x0
    Unk8023A7D4Link mAnchor; // at 0x8
    u8 pad_14[0x4];          // at 0x14
    Unk8023A7D4Link* pFree;  // at 0x18
};

/**
 * @brief Entry a list node holds
 *
 * TODO(fork): placeholder name and layout; nothing names the class.
 */
struct Unk8023CD60Entry {
    u8 pad_00[0x8];             // at 0x0
    Unk8023CD60Owner* pOwner;   // at 0x8
};

// TODO(fork): 94.75% registers: the pop helper matches; pObj and pNode swap r31/r30 and the owner block's temporaries differ.
extern "C" void fn_8023CD60(Unk8023A7D4Walker* pObj) {
    Unk8023A7D4List* pList = pObj->pHolder->pList;
    Unk8023A7D4Node* pNode;

    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        switch (pNode->unk08) {
        case 0:
        case 1:
            break;
        case 2: {
            if (--pNode->unk18 <= 0) {
                pNode->unk04 -= 0.08f;
                if (pNode->unk04 < 0.0f) {
                    pNode->unk04 = 0.0f;

                    Unk8023CD60Owner* pOwner =
                        ((Unk8023CD60Entry*)pNode->pEntry)->pOwner;
                    Unk8023A7D4Node* pN = cursorPop(pOwner->pList);
                    if (pN != NULL) {
                        Unk8023CD60List2* pList2 = pOwner->pList2;
                        Unk8023A7D4Link* pFree = pList2->pFree;
                        if (pFree != NULL) {
                            pList2->pFree = pFree->pNext;
                        }
                        if (pFree != NULL) {
                            *(Unk8023A7D4Node**)pFree->pEntry = pN;
                            pFree->pNext = pList2->mAnchor.pNext;
                            pFree->pPrev = &pList2->mAnchor;
                            if (pList2->mAnchor.pNext != NULL) {
                                pList2->mAnchor.pNext->pPrev = pFree;
                            }
                            pList2->mAnchor.pNext = pFree;
                        }
                    }
                }

                RPGrpModelAnm* pAnm = (RPGrpModelAnm*)*(void**)(
                    *(u8**)((u8*)pNode->pObj_0x20 + 4) + 0x2C);
                pAnm->SetFrame(RPGrpModelAnm::Anm_Clr, 0,
                               1.0f - pNode->unk04);
            }
            break;
        }
        }
        fn_801BE348(pNode->pObj_0x20);
    }
}
