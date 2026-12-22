#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D650.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D998.h>

#include <nw4r/g3d/g3d_scnobj.h>
#include <nw4r/math.h>

#include <revolution/MTX.h>

// Declarations of functions defined in other units
extern "C" void fn_8023DFD4(Unk8023D650Item* pObj);
extern "C" void fn_8023E738(Unk8023D998Entry* pEntry);

extern "C" void fn_801BE098(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::MTX33* pRot);
extern "C" void fn_801BDF7C(nw4r::math::MTX34* pDst,
                            const nw4r::math::MTX34* pSrc);

extern "C" char lbl_8038BA80[];
extern "C" nw4r::math::VEC3 lbl_804A4770;
extern "C" nw4r::math::MTX33 lbl_804A47AC;
extern "C" char lbl_804A610C[];

/**
 * @brief Entry initialised by fn_8023D020 (0x4C bytes)
 */
struct Unk8023D020Entry {
    nw4r::math::VEC3 mPos1;     // at 0x0
    nw4r::math::VEC3 mPos2;     // at 0xC
    nw4r::math::MTX33 mRot;     // at 0x18
    u8 pad_3C[0x4C - 0x3C];     // at 0x3C
};

/**
 * @brief Sub-object of the objects fn_8023D020 initialises (0x54 bytes)
 */
struct Unk8023D020Sub {
    u8 pad_00[0x4];             // at 0x0
    RPGrpModel* mpModel;        // at 0x4
    nw4r::math::VEC3 mPos;      // at 0x8
    nw4r::math::MTX33 mRot;     // at 0x14
    u8 pad_38[0x48 - 0x38];     // at 0x38
    Unk8023D020Entry* mpEntries; // at 0x48
    s32 mCount;                 // at 0x4C
    s32 field_0x50;             // at 0x50
};

/**
 * @brief Object fn_8023D020 initialises from the core's object array
 */
struct Unk8023D020Obj {
    u8 pad_00[0x4];             // at 0x0
    f32 field_0x04;             // at 0x4
    s32 field_0x08;             // at 0x8
    nw4r::math::VEC3 mPos;      // at 0xC
    u8 pad_18[0x1C - 0x18];     // at 0x18
    Unk8023D020Sub* mpSubs;     // at 0x1C
    Unk8023D020Sub* mpSubs20;   // at 0x20
};

/**
 * @brief Core object at offset 0x8 of fn_8023D020's argument
 */
struct Unk8023D020Core {
    u8 pad_00[0x4];                   // at 0x0
    Unk8023D020Obj** mpObjects;       // at 0x4
    s32 mNumObject;                   // at 0x8
    Unk8023D650List* mpListA;         // at 0xC
    Unk8023D650List* mpListB;         // at 0x10
};

/**
 * @brief Argument of fn_8023D020
 */
struct Unk8023D020 {
    u8 pad_00[0x8];             // at 0x0
    Unk8023D020Core* mpCore;    // at 0x8
    f32 field_0x0C;             // at 0xC
    f32 field_0x10;             // at 0x10
    f32 field_0x14;             // at 0x14
    f32 field_0x18;             // at 0x18
};

typedef s32 (*Unk8023D020FindFn)(void*, const char*);
typedef void (*Unk8023D020Fn40)(void*, s32, s32, f32);

/**
 * @brief Advances the cursor of the list and returns the next item
 *
 * @param pList List
 */
static inline Unk8023D650Item* cursorNext(Unk8023D650List* pList) {
    Unk8023D650Node* pNode = (Unk8023D650Node*)pList->field_0x24;

    if (pNode == NULL) {
        return NULL;
    }

    pList->field_0x20 = (u32)pNode;
    pList->field_0x24 = (u32)pNode->mpNext;

    return *pNode->mpValue;
}

/**
 * @brief Restarts the ten animations of the object, last one first
 *
 * @param pObj Object
 */
extern "C" void fn_8023D5F4(Unk803C4A4C* pObj) {
    for (s32 i = 9; i >= 0; i--) {
        fn_8023DFD4(pObj->mpManager->mpObject[i]);
    }
}

// TODO(fork): 79.06% scheduling: retail CSEs the three float constants
// into frame slots and counts the object loop down with subic.; the two
// indirect calls through fields at model+0x44/+0x68 keep the raw vtable
// form because the classes behind those fields are not identified.
/**
 * @brief Clears both node lists, refills the second with the core's
 * objects, initialises them and sets up the model of the first object
 *
 * @param pArg Argument
 */
extern "C" void fn_8023D020(Unk8023D020* pArg) {
    Unk8023D020Core* pCore = pArg->mpCore;
    Unk8023D650List* pList;
    Unk8023D650Node* pNode;

    {
        Unk8023D650List* pListA = pCore->mpListA;
        pListA->mHead.mpNext = NULL;
        pListA->mHead.mpPrev = NULL;
        pListA->field_0x1C = 0;
        pListA->mpFreeNode = pListA->mpNodeArray;

        pNode = pListA->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pListA->mpLastNode);

        pNode->mpNext = NULL;
        pListA->field_0x20 = 0;
        pListA->field_0x24 = 0;
    }

    {
        Unk8023D650List* pListB = pCore->mpListB;
        pListB->mHead.mpNext = NULL;
        pListB->mHead.mpPrev = NULL;
        pListB->field_0x1C = 0;
        pListB->mpFreeNode = pListB->mpNodeArray;

        pNode = pListB->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pListB->mpLastNode);

        pNode->mpNext = NULL;
        pListB->field_0x20 = 0;
        pListB->field_0x24 = 0;
    }

    {
        s32 i = pCore->mNumObject - 1;
        s32 offset = i * 4;
        do {
            Unk8023D650Node* pFreeNode;
            void* pObject;

            pList = pCore->mpListB;
            pFreeNode = pList->mpFreeNode;
            pObject = *(void**)((u8*)pCore->mpObjects + offset);

            if (pFreeNode != NULL) {
                pList->mpFreeNode = pFreeNode->mpNext;
            }

            if (pFreeNode != NULL) {
                *pFreeNode->mpValue = (Unk8023D650Item*)pObject;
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

    for (s32 i = 9; i >= 0; i--) {
        Unk8023D020Obj* pObj = pCore->mpObjects[i];
        Unk8023D020Sub* pSub;
        Unk8023D020Entry* pEntry;

        pObj->mPos = lbl_804A4770;
        pObj->field_0x08 = 0;
        pObj->field_0x04 = 1.0f;

        pSub = (Unk8023D020Sub*)((u8*)pObj->mpSubs + 0xA8);
        do {
            pEntry = pSub->mpEntries + (pSub->mCount - 1);
            do {
                pEntry->mPos1 = lbl_804A4770;
                pEntry->mPos2 = lbl_804A4770;
                pEntry->mRot = lbl_804A47AC;
                pEntry--;
            } while (pEntry >= pSub->mpEntries);
            pSub->field_0x50 = 0;
            pSub--;
        } while (pSub >= pObj->mpSubs);

        pObj->mpSubs20 = pObj->mpSubs;
    }

    Unk8023D020Obj* pObjSel = NULL;
    {
        Unk8023D650Node* pSel = pCore->mpListB->mHead.mpNext;

        if (pSel != NULL) {
            pObjSel = (Unk8023D020Obj*)*pSel->mpValue;
            if (pSel->mpNext != NULL) {
                pSel->mpNext->mpPrev = pSel->mpPrev;
            }
            if (pSel->mpPrev != NULL) {
                pSel->mpPrev->mpNext = pSel->mpNext;
            }
            if (pSel == (Unk8023D650Node*)pCore->mpListB->field_0x24) {
                pCore->mpListB->field_0x24 = (u32)pSel->mpNext;
            }
            pSel->mpNext = pCore->mpListB->mpFreeNode;
            pCore->mpListB->mpFreeNode = pSel;
        }
    }

    if (pObjSel != NULL) {
        Unk8023D650Node* pFreeNode;
        Unk8023D020Sub* pSub;
        Unk8023D020Entry* pEntry;

        pFreeNode = pCore->mpListA->mpFreeNode;
        if (pFreeNode != NULL) {
            pCore->mpListA->mpFreeNode = pFreeNode->mpNext;
        }
        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (Unk8023D650Item*)pObjSel;
            pFreeNode->mpNext = pCore->mpListA->mHead.mpNext;
            pFreeNode->mpPrev = &pCore->mpListA->mHead;
            if (pCore->mpListA->mHead.mpNext != NULL) {
                pCore->mpListA->mHead.mpNext->mpPrev = pFreeNode;
            }
            pCore->mpListA->mHead.mpNext = pFreeNode;
        }

        pObjSel->mPos = lbl_804A4770;
        pObjSel->field_0x08 = 0;
        pObjSel->field_0x04 = 1.0f;

        pSub = (Unk8023D020Sub*)((u8*)pObjSel->mpSubs + 0xA8);
        do {
            pEntry = pSub->mpEntries + (pSub->mCount - 1);
            do {
                pEntry->mPos1 = lbl_804A4770;
                pEntry->mPos2 = lbl_804A4770;
                pEntry->mRot = lbl_804A47AC;
                pEntry--;
            } while (pEntry >= pSub->mpEntries);
            pSub->field_0x50 = 0;
            pSub--;
        } while (pSub >= pObjSel->mpSubs);

        pObjSel->mpSubs20 = pObjSel->mpSubs;

        pObjSel->mPos.x = 0.0f;
        pObjSel->mPos.y = 17.0f;
        pObjSel->mPos.z = 1.0f;

        {
            Unk8023D020Sub* pSub0 = pObjSel->mpSubs;
            RPGrpModel* pModel = pSub0->mpModel;
            nw4r::math::MTX34 mtx;
            nw4r::math::MTX34 lightMtx;
            nw4r::math::MTX34 mtx2;
            nw4r::math::MTX34 mtx3;
            void** ppVtable44;
            void** ppMats;
            u8* pMat;
            void* pMtxDest;
            s32 idx;

            pSub0->mPos.x = 0.0f;
            pSub0->mPos.y = pObjSel->mPos.y;
            pSub0->mPos.z = pObjSel->mPos.z;
            pSub0->mRot = lbl_804A47AC;
            pSub0->field_0x50 = 0;

            fn_801BE098(&mtx, &pSub0->mPos, &pSub0->mRot);

            {
                void* pRoot = *(void**)((u8*)pModel + 0x40);
                void* pScnObj = *(void**)((u8*)pRoot + 0x8);
                if (pScnObj != NULL) {
                    ((nw4r::g3d::ScnObj*)pScnObj)
                        ->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
                }
            }

            pModel->Calc();
            pSub0->field_0x50 = 1;

            ppVtable44 = *(void***)((u8*)pModel + 0x44);
            idx = ((Unk8023D020FindFn)(ppVtable44[25]))(pModel, lbl_8038BA80);
            ppMats = *(void***)((u8*)pModel + 0x30);
            pMat = (u8*)*(void**)((u8*)ppMats + (((idx & 0xFFFF) << 2)));
            pMtxDest = *(void**)(pMat + 0x5C);

            C_MTXLightOrtho(((f32 (*)[4])&lightMtx), 0.9f, -0.9f,
                            (-0.9f), 0.9f, 1.0f,
                            1.0f, 0.5f, 0.5f);
            fn_801BE098(&mtx2, (nw4r::math::VEC3*)lbl_804A610C, &pSub0->mRot);
            fn_801BDF7C(&mtx3, &mtx2);
            PSMTXConcat(((f32 (*)[4])&lightMtx), ((f32 (*)[4])&mtx3), ((f32 (*)[4])pMtxDest));
            *(u32*)pMat |= 0x200;

            if (pSub0->mCount == 1) {
                void* pSubModel = *(void**)((u8*)pModel + 0x2C);
                void** ppVtable68 = *(void***)((u8*)pSubModel + 0x68);
                ((Unk8023D020Fn40)(ppVtable68[16]))(pSubModel, 1, 0,
                                                     0.0f);
            }

            *(u8*)((u8*)pModel + 0x4) = 8;
        }

        pArg->field_0x0C = 0.0f;
        pArg->field_0x10 = 17.0f;
        pArg->field_0x14 = 1.0f;
        pArg->field_0x18 = 0.0f;
    }
}

/**
 * @brief Updates the animations of every active entry of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023CF58(Unk803C4A4C* pObj) {
    Unk8023D650Item* pItem;
    Unk8023D650List* pList = pObj->mpManager->mpNodeList[0];

    pList->field_0x20 = 0;
    pList->field_0x24 = (u32)pList->mHead.mpNext;

    while ((pItem = cursorNext(pObj->mpManager->mpNodeList[0])) != NULL) {
        if (pItem->mState == 2) {
            Unk803C4A90* pAnim = pItem->mpAnim;
            Unk8023D998Entry* pEntry = pAnim->mpEntries + (pAnim->mCount - 1);

            do {
                fn_8023E738(pEntry);
                pEntry--;
            } while (pEntry >= pAnim->mpEntries);
        }
    }
}
