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
extern "C" const u8 lbl_8038B9F0[];
extern const f32 lbl_804C2BA8;
extern const f32 lbl_804C2BAC;
extern const f32 lbl_804C2BB0;
extern const f32 lbl_804C2BB4;
extern const f32 lbl_804C2BB8;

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

    if (z < lbl_804C2BB0 + distance) {
        Vec vec;
        vec.x = lbl_804C2BB8;
        vec.y = lbl_804C2BB8;
        vec.z = lbl_804C2BB4 - z;

        fn_802178E0(pArg, lbl_804C2BB8, &vec);

        pObj->mUnk18 = 0;
    }
}


// Extern Data for fn_8023974C
extern const f32 lbl_804C2BBC;
extern const f32 lbl_804C2BC4;
extern const f32 lbl_804C2BC0;
extern const f32 lbl_804C2BC8;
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
    if (pTarget->mZ <= lbl_804C2BBC) {
        return;
    }
    if (pTarget->mX >= lbl_804C2BA8 + depth) {
        return;
    }
    if (pTarget->mX <= -(lbl_804C2BA8 + depth)) {
        return;
    }
    if (pTarget->mY >= lbl_804C2BC0 + depth) {
        return;
    }

    f32 radius = lbl_804C2BC4 * depth;
    s32 cellX1, cellY1, cellX2, cellY2;
    s32 found;
    fn_8023964C(pObj, pTarget->mX - radius, pTarget->mY + radius, &cellX1, &cellY1);
    fn_8023964C(pObj, pTarget->mX + radius, pTarget->mY - radius, &cellX2, &cellY2);

    s32 cx, cy;
    for (cy = cellY2; cy <= cellY1; cy++) {
        for (cx = cellX1; cx <= cellX2; cx++) {
            Unk803C4990* pNode = pObj->mpMgr->mpObject[cy * 0x50 + cx];
            bool same = lbl_804C2BB8 == pNode->mUnk0C;
            if (!same) {
                goto hit;
            }
        }
    }

    if (flag == 0) {
        return;
    }
    if (pTarget->mZ >= lbl_804C2BB8) {
        return;
    }

    found = 0;
    fn_8023964C(pObj, pTarget->mX - depth, pTarget->mY + depth, &cellX1, &cellY1);
    fn_8023964C(pObj, pTarget->mX + depth, pTarget->mY - depth, &cellX2, &cellY2);
    depth = lbl_804C2BB8;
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
                    lbl_804C2BB8, lbl_804C2BC8) == 0) {
        return;
    }
    pTarget->mUnk1DC = 0;
    pTarget->mUnk1E4 |= 1;
    pTarget->mUnk1E8 |= 1;
    if (flag == 0) {
        return;
    }

    fn_8023964C(pObj, pTarget->mX - lbl_804C2BB0,
                lbl_804C2BB0 + pTarget->mY, &cellX1, &cellY1);
    fn_8023964C(pObj, lbl_804C2BB0 + pTarget->mX,
                pTarget->mY - lbl_804C2BB0, &cellX2, &cellY2);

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
 * @brief List node, as seen by fn_80239B24
 */
struct Unk80239B24Node {
    u8 pad_00[0x8];  // at 0x0
    s32 state;       // at 0x8
    u8 pad_0C[0x4];  // at 0xC
    f32 time;        // at 0x10
    Vec pos;         // at 0x14
    Vec field_20;    // at 0x20
    u8 pad_2C[0x24]; // at 0x2C
    Vec field_50;    // at 0x50
    Vec field_5C;    // at 0x5C
    Vec field_68;    // at 0x68
    Vec field_74;    // at 0x74
    Vec field_80;    // at 0x80
    Vec field_8C;    // at 0x8C
    Vec field_98;    // at 0x98
};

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

extern const f32 lbl_804C2BD8;

struct Unk80239BB0Set {
    u8 pad_00[0x4];          // at 0x0
    Unk80239B24Node** nodes; // at 0x4
    s32 count;               // at 0x8
    Unk80239B24List* pList;  // at 0xC
};

extern u8 lbl_80383990[];
extern Vec lbl_804A4788;
extern const f32 lbl_804C2BC4;
extern const f32 lbl_804C2BDC;
extern const f32 lbl_804C2BE0;
extern const f32 lbl_804C2BE4;
extern const f32 lbl_804C2BE8;
extern const f32 lbl_804C2BEC;

extern "C" void fn_8023B894(Unk80239B24Node* pNode);
extern "C" void fn_8023B7F0(Unk80239B24Node* pNode);
extern "C" void fn_801CBE70(void* pMtx);
extern "C" void fn_801CBB98(void* pMtx, void* pA, void* pB, void* pVec);
extern "C" bool fn_801CBE74(void* pMtx, void* pA, void* pB, void* pVec,
                            void* pOut);
extern "C" f32 PSVECMag(const Vec* pVec);
extern "C" void fn_8023A7D4(Unk80239B24Node* pNode, f32 a, f32 b, f32 c,
                            Vec* pPos, Vec* pDir);

static inline Unk80239B24Node* nextNode(Unk80239B24List* pList) {
    void* pLink = pList->pNext;

    if (pLink == NULL) {
        return NULL;
    }

    pList->pCurrent = pLink;
    pList->pNext = *(void**)((u8*)pLink + 0x4);

    return *(Unk80239B24Node**)*(void**)pLink;
}

/**
 * @brief Advances the marker timer of the list nodes that are waiting
 *
 * @param pObj Object
 */
extern "C" void fn_80239B24(u8* pObj) {
    Unk80239B24Node* pNode;
    Unk80239B24List* pList =
        *(Unk80239B24List**)(*(u8**)(pObj + 0x8) + 0xC);

    pList->pCurrent = NULL;
    pList->pNext = pList->pHead;

    while ((pNode = nextNode(*(Unk80239B24List**)(*(u8**)(pObj + 0x8) + 0xC))) != NULL) {
        if (pNode->state == 1) {
            pNode->time -= lbl_804C2BD8;

            if (pNode->time < lbl_804C2BB8) {
                pNode->time = lbl_804C2BB8;
                pNode->state = 2;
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
        (const char*)lbl_8038B9F0, 0);
}

/**
 * @brief Advances the marker of the object and finds the nearest free cell
 *
 * @param pObj Object to update
 */
// TODO(fork): 73.00% layout/types: the body follows the target code (grid scan, 12-entry
// offset table, 3 list walks) but the frame is 0x1E0 against retail's 0x1F0 and the stack
// Vec arrays differ.
extern "C" void fn_80239BB0(u8* pObj) {
    Unk80239BB0Set* pSet = *(Unk80239BB0Set**)(pObj + 0x8);
    Unk80239B24List* pList = pSet->pList;
    Unk80239B24Node* pNode;
    Vec vec58;
    Vec vec48;
    Vec mtx68[8];
    Vec mtxC8[8];
    f32 scale;

    pList->pCurrent = NULL;
    pList->pNext = pList->pHead;

    while ((pNode = nextNode(pList)) != NULL) {
        fn_8023B894(pNode);
    }

    vec58.x = lbl_804C2BDC;
    vec58.y = lbl_804C2BDC;
    vec58.z = lbl_804C2BDC;
    scale = lbl_804C2BE0 * nw4r::math::FrSqrt(lbl_804C2BE0);

    for (s32 i = pSet->count - 1; i >= 0; i--) {
        Unk80239B24Node* pSelf = pSet->nodes[i];

        if (pSelf->state != 1) {
            continue;
        }

        f32 radius = lbl_804C2BC4 * scale;
        s32 cellX1, cellY1, cellX2, cellY2;

        fn_801CBE70(mtx68);
        fn_801CBB98(mtx68, &pSelf->pos, (u8*)pSelf + 0x2C, &vec58);

        fn_8023964C(pObj, pSelf->pos.x - radius, pSelf->pos.y + radius, &cellX1,
                    &cellY1);
        fn_8023964C(pObj, pSelf->pos.x + radius, pSelf->pos.y - radius, &cellX2,
                    &cellY2);

        for (s32 y = cellY2; y <= cellY1; y++) {
            for (s32 x = cellX1; x <= cellX2; x++) {
                Unk80239B24Node* pOther = pSet->nodes[y * 0x50 + x];
                u8* pEntry;
                bool found;
                s32 k, m;

                if (pOther->state != 0) {
                    continue;
                }

                pEntry = lbl_80383990 + 0x16;
                found = false;

                for (k = 0; k < 12; k++) {
                    Vec* pA = (Vec*)((u8*)mtx68 + pEntry[0] * 0xC);
                    Vec* pB = (Vec*)((u8*)mtxC8 + pEntry[1] * 0xC);

                    for (m = 3; m >= 0; m--) {
                        f32 t = (f32)m * lbl_804C2BAC;
                        Vec pt;

                        pt.x = pA->x + pB->x * t;
                        pt.y = pA->y + pB->y * t;
                        pt.z = pA->z + pB->z * t;

                        if (fn_801CBE74(&pt, &pOther->pos,
                                        (u8*)pOther + 0x2C, &vec58, &vec48)) {
                            fn_8023A7D4(pSelf, vec48.z, lbl_804C2BE4,
                                        lbl_804C2BE8, &pt, &vec48);
                            found = true;
                        }
                    }

                    pEntry -= 2;
                }

                if (!found) {
                    Vec delta;
                    Vec dir;
                    Vec pos;
                    f32 mag;

                    delta.x = pSelf->pos.x - pOther->pos.x;
                    delta.y = pSelf->pos.y - pOther->pos.y;
                    delta.z = pSelf->pos.z - pOther->pos.z;
                    mag = PSVECMag(&delta);

                    if (mag < lbl_804C2BDC) {
                        f32 d = lbl_804C2BDC - mag;

                        if (mag == lbl_804C2BB8) {
                            dir = lbl_804A4788;
                        } else {
                            f32 inv = lbl_804C2BEC / mag;

                            dir.x = delta.x * inv;
                            dir.y = delta.y * inv;
                            dir.z = delta.z * inv;
                        }

                        pos.x = pSelf->pos.x - lbl_804C2BDC * dir.x;
                        pos.y = pSelf->pos.y - lbl_804C2BDC * dir.y;
                        pos.z = pSelf->pos.z - lbl_804C2BDC * dir.z;
                        fn_8023A7D4(pSelf, d, lbl_804C2BE4, lbl_804C2BE8, &pos,
                                    &dir);
                    }
                }
            }
        }
    }

    pList->pCurrent = NULL;
    pList->pNext = pList->pHead;

    while ((pNode = nextNode(pList)) != NULL) {
        fn_8023B7F0(pNode);
    }

    pList->pCurrent = NULL;
    pList->pNext = pList->pHead;

    while ((pNode = nextNode(pList)) != NULL) {
        if (pNode->state != 1) {
            continue;
        }

        pNode->pos.x += pNode->field_5C.x + pNode->field_68.x;
        pNode->pos.y += pNode->field_5C.y + pNode->field_68.y;
        pNode->pos.z += pNode->field_5C.z + pNode->field_68.z;
        pNode->field_20.x += pNode->field_74.x + pNode->field_80.x;
        pNode->field_20.y += pNode->field_74.y + pNode->field_80.y;
        pNode->field_20.z += pNode->field_74.z + pNode->field_80.z;
        pNode->field_50.x += pNode->field_8C.x + pNode->field_98.x;
        pNode->field_50.y += pNode->field_8C.y + pNode->field_98.y;
        pNode->field_50.z += pNode->field_8C.z + pNode->field_98.z;
    }
}

extern "C" void fn_8023AE4C(Unk803C4990* pEntry, Vec* pVec);
extern const f32 lbl_804C2BF8;
extern const f32 lbl_804C2BFC;
extern const f32 lbl_804C2C00;

/**
 * @brief Resets the node lists and initializes the pool grid
 *
 * @param pObj Object to update
 */
// TODO(fork): 99.83% registers: the body matches; in the inner grid loop retail keeps pMgr in r4
// and the pNode->mpNext temporary in r8, while MWCC puts pMgr in r8 and that temporary in r4.
extern "C" void fn_8023A174(Unk803C494C* pObj) {
    Unk8023A484List* pList;
    Unk803C4990* pEntry;
    Unk8023A484Node* pFreeNode;
    Unk8023A484Node* pNode;
    s32 offset;
    s32 i;

    {
        Unk803C4940* pMgr = pObj->mpMgr;

        pMgr->mpNodeList[0]->Reset();
        pMgr->mpNodeList[1]->Reset();

        i = pMgr->mNumObject - 1;
        offset = i * 4;
        do {
            pList = pMgr->mpNodeList[1];
            pFreeNode = pList->mpFreeNode;
            pEntry = *(Unk803C4990**)((u8*)pMgr->mpObject + offset);

            if (pFreeNode != NULL) {
                pList->mpFreeNode = pFreeNode->mpNext;
            }

            if (pFreeNode != NULL) {
                *pFreeNode->mpValue = pEntry;
                pFreeNode->mpNext = pList->mHead.mpNext;
                pFreeNode->mpPrev = &pList->mHead;

                if (pList->mHead.mpNext != NULL) {
                    pList->mHead.mpNext->mpPrev = pFreeNode;
                }

                pList->mHead.mpNext = pFreeNode;
            }

            i--;
            offset -= 4;
        } while (i >= 0);
    }

    Vec vec;
    vec.z = lbl_804C2BF8;

    for (s32 row = 15; row >= 0; row--) {
        vec.y = lbl_804C2BFC * (lbl_804C2BC4 + (f32)row);

        for (s32 col = 79; col >= 0; col--) {
            Unk803C4990* pEntry;
            Unk803C4940* pMgr = pObj->mpMgr;
            pList = pMgr->mpNodeList[1];
            pNode = pList->mHead.mpNext;

            if (pNode == NULL) {
                pEntry = NULL;
            } else {
                pEntry = *pNode->mpValue;

                if (pNode->mpNext != NULL) {
                    pNode->mpNext->mpPrev = pNode->mpPrev;
                }
                if (pNode->mpPrev != NULL) {
                    pNode->mpPrev->mpNext = pNode->mpNext;
                }
                if (pNode == pList->field_0x24) {
                    pList->field_0x24 = pList->field_0x24->mpNext;
                }

                pNode->mpNext = pList->mpFreeNode;
                pList->mpFreeNode = pNode;
            }

            if (pEntry != NULL) {
                pList = pMgr->mpNodeList[0];
                pFreeNode = pList->mpFreeNode;

                if (pFreeNode != NULL) {
                    pList->mpFreeNode = pFreeNode->mpNext;
                }

                if (pFreeNode != NULL) {
                    *pFreeNode->mpValue = pEntry;
                    pFreeNode->mpNext = pList->mHead.mpNext;
                    pFreeNode->mpPrev = &pList->mHead;

                    if (pList->mHead.mpNext != NULL) {
                        pList->mHead.mpNext->mpPrev = pFreeNode;
                    }

                    pList->mHead.mpNext = pFreeNode;
                }
            }

            Unk803C4990* pTarget = pObj->mpMgr->mpObject[row * 0x50 + col];
            vec.x = lbl_804C2BFC * (lbl_804C2C00 + (f32)col);
            fn_8023AE4C(pTarget, &vec);
        }
    }

    pObj->mUnk18 = 0;
}
