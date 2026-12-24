#include <Pack/types_pack.h>

#include <nw4r/math/math_arithmetic.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A484.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

// Declarations of functions defined in other units
extern "C" void fn_802178E0(Unk803C38F8* pObj, f32 t, Vec* pOffset);

// Declarations of data defined in other units
extern const f32 lbl_804C2BA8;
extern const f32 lbl_804C2BAC;

/**
 * @brief Converts a position in the scene to a screen cell
 *
 * @param x Scene position on the X axis
 * @param y Scene position on the Y axis
 * @param pCellX Cell on the X axis
 * @param pCellY Cell on the Y axis
 */
extern "C" void fn_8023964C(void*, f32 x, f32 y, s32* pCellX, s32* pCellY) {
    f32 sum = x + lbl_804C2BA8;
    s32 cellX = (s32)(sum * lbl_804C2BAC);

    if (cellX < 0) {
        cellX = 0;
    } else if (cellX >= 0x50) {
        cellX = 0x4F;
    }

    s32 cellY = (s32)(y * lbl_804C2BAC);

    if (cellY < 0) {
        cellY = 0;
    } else if (cellY >= 0x10) {
        cellY = 0xF;
    }

    *pCellX = cellX;
    *pCellY = cellY;
}

/**
 * @brief Fades the marker of the object out once it is close enough
 *
 * @param pObj Object
 * @param pArg Argument passed on to the marker update
 * @param pParam Position of the marker
 * @param mode Mode of the scene object
 * @param enable Whether the marker is drawn
 * @param distance Distance of the marker
 */
extern "C" void fn_802396C8(Unk803C494C* pObj, Unk803C38F8* pArg, Vec* pPos,
                            s32 mode, BOOL enable, f32 distance) {
    if (!enable) {
        return;
    }

    if (mode != 1) {
        return;
    }

    if (pObj->mUnk18 == 0) {
        return;
    }

    f32 z = pPos->z;

    if (z < 40.0f + distance) {
        Vec vec;
        vec.x = 0.0f;
        vec.y = 0.0f;
        vec.z = 20.0f - z;

        fn_802178E0(pArg, 0.0f, &vec);

        pObj->mUnk18 = 0;
    }
}

// Extern Data for fn_8023974C
extern Vec lbl_804A4794;
extern "C" Unk80244BF768* lbl_804BF768;

// Extern Functions for fn_8023974C
extern "C" s32 fn_80223F7C(void* pObj, f32* pVec, f32 a, f32 b, f32 c);
extern "C" void fn_80223114(void* pObj, s32 arg1, s32 arg2);
extern "C" s32 fn_8023B52C(Unk803C4990* pObj, void* pArg, s32 arg2);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg2);

/**
 * @brief Object at 0x1C of the context at lbl_804BF768, as far as its depth goes
 */
struct Unk8023974CDepth {
    u8 unk00[0xC]; // at 0x0
    f32 mUnk0C;    // at 0xC
};

/**
 * @brief Sound object at 0x1B4 of the target object
 */
class Unk8023974CSound {
public:
    char unk00[0x78];     // at 0x0
    virtual void slot08(); // at 0x8
    virtual void slot0C(); // at 0xC
    virtual void slot10(); // at 0x10
    virtual void slot14(); // at 0x14
    virtual void slot18(); // at 0x18
    virtual void slot1C(); // at 0x1C
    virtual void slot20(); // at 0x20
    virtual void slot24(); // at 0x24
    virtual void slot28(); // at 0x28
    virtual void slot2C(); // at 0x2C
    virtual void slot30(); // at 0x30
    virtual void slot34(); // at 0x34
    virtual void slot38(); // at 0x38
    virtual void slot3C(); // at 0x3C
    virtual void slot40(); // at 0x40
    virtual void slot44(); // at 0x44
    virtual void slot48(); // at 0x48
    virtual void slot4C(); // at 0x4C
    virtual void slot50(); // at 0x50
    virtual void slot54(); // at 0x54
    virtual void slot58(); // at 0x58
    virtual void slot5C(); // at 0x5C
    virtual void handleSound(s32 arg0, s32 arg1); // at 0x60
};

/**
 * @brief Target object fn_8023974C tests against the grid
 */
struct Unk8023974CTarget {
    u8 unk00[0x8];       // at 0x0
    f32 mX;              // at 0x8
    f32 mY;              // at 0xC
    f32 mZ;              // at 0x10
    u8 unk14[0x1B4 - 0x14]; // at 0x14
    Unk8023974CSound* mpSound; // at 0x1B4
    u8 unk1B8[0x1DC - 0x1B8]; // at 0x1B8
    s32 mUnk1DC;         // at 0x1DC
    u8 unk1E0[0x4];      // at 0x1E0
    u32 mUnk1E4;         // at 0x1E4
    u32 mUnk1E8;         // at 0x1E8
};

/**
 * @brief Tests the target against the cells of the position grid
 *
 * @param pObj Grid manager
 * @param pTarget Target object
 * @param flag Whether the follow-up test runs
 */
extern "C" void fn_8023974C(Unk803C494C* pObj, Unk8023974CTarget* pTarget, s32 flag) {
    if ((pTarget->mUnk1E4 & 0x10) != 0) {
        return;
    }

    f32 depth = ((Unk8023974CDepth*)lbl_804BF768->mpUnk1C)->mUnk0C;
    if (pTarget->mZ >= depth) {
        return;
    }
    if (pTarget->mZ <= -8.0f) {
        return;
    }
    if (pTarget->mX >= lbl_804C2BA8 + depth) {
        return;
    }
    if (pTarget->mX <= -(lbl_804C2BA8 + depth)) {
        return;
    }
    if (pTarget->mY >= 64.0f + depth) {
        return;
    }

    f32 radius = 0.5f * depth;
    s32 cellX1, cellY1, cellX2, cellY2;
    s32 found;
    fn_8023964C(pObj, pTarget->mX - radius, pTarget->mY + radius, &cellX1, &cellY1);
    fn_8023964C(pObj, pTarget->mX + radius, pTarget->mY - radius, &cellX2, &cellY2);

    s32 cx, cy;
    for (cy = cellY2; cy <= cellY1; cy++) {
        for (cx = cellX1; cx <= cellX2; cx++) {
            Unk803C4990* pNode = pObj->mpMgr->mpObject[cy * 0x50 + cx];
            bool same = 0.0f == pNode->mUnk0C;
            if (!same) {
                goto hit;
            }
        }
    }

    if (flag == 0) {
        return;
    }
    if (pTarget->mZ >= 0.0f) {
        return;
    }

    found = 0;
    fn_8023964C(pObj, pTarget->mX - depth, pTarget->mY + depth, &cellX1, &cellY1);
    fn_8023964C(pObj, pTarget->mX + depth, pTarget->mY - depth, &cellX2, &cellY2);
    depth = 0.0f;
    for (cy = cellY2; cy <= cellY1; cy++) {
        for (cx = cellX1; cx <= cellX2; cx++) {
            Unk803C4990* pNode = pObj->mpMgr->mpObject[cy * 0x50 + cx];
            bool same = depth == pNode->mUnk0C;
            if (!same) {
                found |= fn_8023B52C(pNode, pTarget, 1);
            }
        }
    }
    if (found != 0) {
        fn_80223114(pTarget, 1, 0);
    }
    return;

hit:
    if (fn_80223F7C(pTarget, (f32*)&lbl_804A4794, depth - pTarget->mZ,
                    0.0f, 0.8f) == 0) {
        return;
    }
    pTarget->mUnk1DC = 0;
    pTarget->mUnk1E4 |= 1;
    pTarget->mUnk1E8 |= 1;
    if (flag == 0) {
        return;
    }

    fn_8023964C(pObj, pTarget->mX - 40.0f,
                40.0f + pTarget->mY, &cellX1, &cellY1);
    fn_8023964C(pObj, 40.0f + pTarget->mX,
                pTarget->mY - 40.0f, &cellX2, &cellY2);

    found = 0;
    for (cy = cellY2; cy <= cellY1; cy++) {
        for (cx = cellX1; cx <= cellX2; cx++) {
            Unk803C4990* pOther = pObj->mpMgr->mpObject[cy * 0x50 + cx];
            found |= fn_8023B52C(pOther, pTarget, 0);
        }
    }
    if (found != 0) {
        pTarget->mpSound->handleSound(1, 0);
    } else {
        pTarget->mpSound->handleSound(0x1A, 0);
    }
    fn_80216C9C(lbl_804BF768->mpMgr->mpUnk188, pTarget, 0xC);
}

/**
 * @brief Cursor list reached through the object at 0x8
 */
struct Unk80239B24List {
    u8 pad_00[0xC];  // at 0x0
    void* pHead;     // at 0xC
    u8 pad_10[0x10]; // at 0x10
    void* pCurrent;  // at 0x20
    void* pNext;     // at 0x24
};

/**
 * @brief Node pool behind the field at 0x8 of the scene object
 */
struct Unk80239BB0Set {
    u8 pad_00[0x4];        // at 0x0
    Unk803C4990** nodes;   // at 0x4
    s32 count;             // at 0x8
    Unk80239B24List* pList; // at 0xC
};

/**
 * @brief The scene object fn_80239B24 and fn_80239BB0 walk
 */
struct Unk80239BB0Obj {
    u8 unk00[0x8];         // at 0x0
    Unk80239BB0Set* mpSet; // at 0x8
};

/**
 * @brief Hit fn_801CBE74 reports: the normal of the face and how far it lies
 */
struct Unk80239BB0Hit {
    nw4r::math::VEC3 mNormal; // at 0x0
    f32 mDistance;            // at 0xC
};

/**
 * @brief Box fn_801CBB98 writes: eight corners, then six face points
 */
struct Unk80239BB0Box {
    nw4r::math::VEC3 mCorners[8]; // at 0x0
    nw4r::math::VEC3 mFaces[6];   // at 0x60
};

extern u8 lbl_80383990[];
extern Vec lbl_804A4788;

extern "C" void fn_8023B894(Unk803C4990* pNode);
extern "C" void fn_8023B7F0(Unk803C4990* pNode);
extern "C" void fn_801CBE70(void* pBox);
extern "C" void fn_801CBB98(void* pBox, void* pPos, void* pDir, void* pScale);
extern "C" bool fn_801CBE74(void* pPoint, void* pPos, void* pDir,
                            void* pScale, void* pOut);
extern "C" int fn_8023A7D4(Unk803C4990* pSelf, f32 scale, f32 radius,
                           f32 spread, const nw4r::math::VEC3* pPos,
                           const nw4r::math::VEC3* pDir);
static inline Unk803C4990* nextNode(Unk80239B24List* pList) {
    void* pLink = pList->pNext;

    if (pLink == NULL) {
        return NULL;
    }

    pList->pCurrent = pLink;
    pList->pNext = *(void**)((u8*)pLink + 0x4);

    return *(Unk803C4990**)*(void**)pLink;
}

/**
 * @brief Advances the marker timer of the list nodes that are waiting
 *
 * @param pObj Object
 */
extern "C" void fn_80239B24(Unk80239BB0Obj* pObj) {
    Unk803C4990* pNode;
    Unk80239B24List* pList = pObj->mpSet->pList;

    pList->pCurrent = NULL;
    pList->pNext = pList->pHead;

    while ((pNode = nextNode(pObj->mpSet->pList)) != NULL) {
        if (pNode->mState == 1) {
            pNode->mUnk10 -= 0.01f;

            if (pNode->mUnk10 < 0.0f) {
                pNode->mUnk10 = 0.0f;
                pNode->mState = 2;
            }
        }
    }
}

/**
 * @brief Loads the layout of the scene
 *
 * @param pObj Object
 */
extern "C" void fn_8023A444(Unk803C494C* pObj) {
    pObj->mpTex = (EGG::ResTIMG*)RPUtlGameResourceMgr::instance()->getFile(
        "bti/block.bti", 0);
}

/**
 * @brief Advances the marker of the object and finds the nearest free cell
 *
 * @param pObj Object to update
 */
// TODO(fork): 99.58% registers: the frame, the box at 0x68, the edge table, the three list
// walks and the x-loop increments at the body head match. What is left is the callee-saved
// permutation of the grid scan (retail pSelf r25, pOther r24, x r21, pEdge r22, x * 4 r23; ours
// r23, r24, r22, r21, r25) and one `fmuls` operand order.
extern "C" void fn_80239BB0(Unk80239BB0Obj* pObj) {
    Unk803C4990* pNode;
    Unk803C4990* pOther;
    Unk80239BB0Box box;
    nw4r::math::VEC3 vec58;
    Unk80239BB0Hit hit;
    f32 scale;

    {
        Unk80239B24List* pList = pObj->mpSet->pList;

        pList->pCurrent = NULL;
        pList->pNext = pList->pHead;
    }

    while ((pNode = nextNode(pObj->mpSet->pList)) != NULL) {
        fn_8023B894(pNode);
    }

    vec58.x = 2.0f;
    vec58.y = 2.0f;
    vec58.z = 2.0f;
    scale = 48.0f * nw4r::math::FrSqrt(48.0f);

    s32 i = pObj->mpSet->count - 1;
    do {
        Unk803C4990* pSelf = pObj->mpSet->nodes[i];

        if (pSelf->mState != 1) {
            continue;
        }

        s32 cellX1;
        s32 cellY1;
        s32 cellX2;
        s32 cellY2;

        fn_801CBE70(&box);
        fn_801CBB98(&box, &pSelf->mPos, pSelf->mUnk2C.a, &vec58);

        f32 radius = 0.5f * scale;
        fn_8023964C(pObj, pSelf->mPos.x - radius, radius + pSelf->mPos.y,
                    &cellX1, &cellY1);
        fn_8023964C(pObj, radius + pSelf->mPos.x, pSelf->mPos.y - radius,
                    &cellX2, &cellY2);

        for (s32 y = cellY2; y <= cellY1; y++) {
            for (s32 x = cellX1; x <= cellX2; ) {
                const u8* pEdge;
                pOther = pObj->mpSet->nodes[y * 0x50 + x];
                x++;
                s32 k;
                s32 m;
                bool found;

                if (pOther->mState != 0) {
                    continue;
                }

                found = false;
                pEdge = lbl_80383990 + 0x16;

                for (k = 11; k >= 0; k--) {
                    const nw4r::math::VEC3* pCorner = &box.mCorners[pEdge[0]];
                    const nw4r::math::VEC3* pFace = &box.mFaces[pEdge[1]];

                    for (m = 3; m >= 0; m--) {
                        f32 t = (f32)m * 0.25f;
                        nw4r::math::VEC3 point = *pCorner;

                        point.x += pFace->x * t;
                        point.y += pFace->y * t;
                        point.z += pFace->z * t;

                        if (fn_801CBE74(&point, &pOther->mPos,
                                        pOther->mUnk2C.a, &vec58, &hit)) {
                            fn_8023A7D4(pSelf, hit.mDistance, 0.3f, 0.1f,
                                        &point, &hit.mNormal);
                            found = true;
                        }
                    }

                    pEdge -= 2;
                }

                if (!found) {
                    nw4r::math::VEC3 delta;
                    nw4r::math::VEC3 dir;
                    nw4r::math::VEC3 pos;
                    f32 mag;

                    nw4r::math::VEC3Sub(
                        &delta, (const nw4r::math::VEC3*)&pSelf->mPos,
                        (const nw4r::math::VEC3*)&pOther->mPos);
                    mag = PSVECMag((const Vec*)&delta);

                    if (mag < 2.0f) {
                        f32 d = 2.0f - mag;

                        if (mag == 0.0f) {
                            dir.x = lbl_804A4788.x;
                            dir.y = lbl_804A4788.y;
                            dir.z = lbl_804A4788.z;
                        } else {
                            f32 inv = 1.0f / mag;

                            dir.x = delta.x * inv;
                            dir.y = delta.y * inv;
                            dir.z = delta.z * inv;
                        }

                        pos.x = pSelf->mPos.x - 2.0f * dir.x;
                        pos.y = pSelf->mPos.y - 2.0f * dir.y;
                        pos.z = pSelf->mPos.z - 2.0f * dir.z;
                        fn_8023A7D4(pSelf, d, 0.3f, 0.1f, &pos, &dir);
                    }
                }
            }
        }
    } while (--i >= 0);

    {
        Unk80239B24List* pList = pObj->mpSet->pList;

        pList->pCurrent = NULL;
        pList->pNext = pList->pHead;
    }

    while ((pNode = nextNode(pObj->mpSet->pList)) != NULL) {
        fn_8023B7F0(pNode);
    }

    {
        Unk80239B24List* pList = pObj->mpSet->pList;

        pList->pCurrent = NULL;
        pList->pNext = pList->pHead;
    }

    while ((pNode = nextNode(pObj->mpSet->pList)) != NULL) {
        if (pNode->mState != 1) {
            continue;
        }

        pNode->mPos.x += pNode->mUnk5C[0] + pNode->mUnk5C[3];
        pNode->mPos.y += pNode->mUnk5C[1] + pNode->mUnk5C[4];
        pNode->mPos.z += pNode->mUnk5C[2] + pNode->mUnk5C[5];
        pNode->mVel.x += pNode->mUnk5C[6] + pNode->mUnk5C[9];
        pNode->mVel.y += pNode->mUnk5C[7] + pNode->mUnk5C[10];
        pNode->mVel.z += pNode->mUnk5C[8] + pNode->mUnk5C[11];
        pNode->mUnk50.x += pNode->mUnk5C[12] + pNode->mUnk5C[15];
        pNode->mUnk50.y += pNode->mUnk5C[13] + pNode->mUnk5C[16];
        pNode->mUnk50.z += pNode->mUnk5C[14] + pNode->mUnk5C[17];
    }
}

extern "C" void fn_8023AE4C(Unk803C4990* pEntry, Vec* pVec);

/**
 * @brief Resets the node lists and initializes the pool grid
 *
 * @param pObj Object to update
 */
extern "C" void fn_8023A174(Unk803C494C* pObj) {
    pObj->mpMgr->Reset();

    Vec vec;
    vec.z = -2.0f;

    for (s32 row = 15; row >= 0; row--) {
        vec.y = 4.0f * (0.5f + (f32)row);

        for (s32 col = 79; col >= 0; col--) {
            pObj->mpMgr->Acquire();
            Unk803C4990* pTarget = pObj->mpMgr->mpObject[row * 0x50 + col];
            vec.x = 4.0f * (-39.5f + (f32)col);
            fn_8023AE4C(pTarget, &vec);
        }
    }

    pObj->mUnk18 = 0;
}
