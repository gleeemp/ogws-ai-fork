#include <Pack/types_pack.h>

// Behaviour-equivalent tier: the training scene's reset, which restores the
// view defaults and refills the object's node lists from its value array.
// Types and externs as the unit RPTns_8022F1EC declares them.

struct TListNode80230654 {
    u32* mpValue;                  // at 0x0
    TListNode80230654* mpNext;     // at 0x4
    TListNode80230654* mpPrev;     // at 0x8
};

struct TListNodeList80230574 {
    TListNode80230654* mpNodeArray; // at 0x0
    TListNode80230654* mpLastNode;  // at 0x4
    TListNode80230654 mHead;        // at 0x8
    u32* mpValue;                   // at 0x14
    TListNode80230654* mpFreeNode;  // at 0x18
    u32 field_0x1C;                 // at 0x1C
    u32 field_0x20;                 // at 0x20
    u32 field_0x24;                 // at 0x24
};

struct Unk80230478 {
    u8 pad_00[0x4];
    void** mpObject;                       // at 0x4
    s32 mNumValues;                        // at 0x8
    TListNodeList80230574* mpNodeList[2];  // at 0xC
};

struct Color4 {
    u8 r; // at 0x0
    u8 g; // at 0x1
    u8 b; // at 0x2
    u8 a; // at 0x3
};

struct Unk8022F1EC {
    u8 pad_00[0x10];
    f32 field_10;          // at 0x10
    f32 field_14;          // at 0x14
    u8 pad_18[0x4];
    Color4 mColor;         // at 0x1C
    f32 field_20;          // at 0x20
    s32 field_24;          // at 0x24
    f32 field_28;          // at 0x28
    u8 pad_2C[0x4];
    Unk80230478* field_30; // at 0x30
};

extern "C" const u8 lbl_804C2A08[4];
extern "C" const f32 lbl_804C2A14;
extern "C" const f32 lbl_804C2A28;
extern "C" const f32 lbl_804C2A60;

extern "C" void fn_8022FAE8(Unk8022F1EC* pObj, s32 arg);

extern "C" void fn_80230108(Unk8022F1EC* pObj) {
    pObj->field_10 = lbl_804C2A28;
    pObj->field_14 = lbl_804C2A60;
    pObj->mColor.r = lbl_804C2A08[0];
    pObj->mColor.g = lbl_804C2A08[1];
    pObj->mColor.b = lbl_804C2A08[2];
    pObj->mColor.a = lbl_804C2A08[3];
    pObj->field_20 = lbl_804C2A14;
    pObj->field_24 = 0;
    pObj->field_28 = lbl_804C2A28;
    fn_8022FAE8(pObj, 0);

    Unk80230478* pObject = pObj->field_30;

    for (u32 i = 0; i < 2; i++) {
        TListNodeList80230574* pList = pObject->mpNodeList[i];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode80230654* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    s32 i = pObject->mNumValues - 1;
    do {
        TListNodeList80230574* pList = pObject->mpNodeList[1];
        TListNode80230654* pFreeNode = pList->mpFreeNode;
        void* pValue = pObject->mpObject[i];

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pValue;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
    } while (i >= 0);
}
