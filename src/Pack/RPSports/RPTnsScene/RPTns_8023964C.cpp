#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

// Declarations of functions defined in other units
extern "C" void fn_802178E0(void* pObj, Vec* pVec);

// Declarations of data defined in other units
extern "C" RPUtlGameResourceMgr* spInstance__20RPUtlGameResourceMgr;
extern "C" u8 lbl_8038B9F0[];
extern f32 lbl_804C2BA8;
extern f32 lbl_804C2BAC;
extern f32 lbl_804C2BB0;
extern f32 lbl_804C2BB4;
extern f32 lbl_804C2BB8;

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
extern "C" void fn_802396C8(u8* pObj, void* pArg, u8* pParam, s32 mode, BOOL enable,
                            f32 distance) {
    if (!enable) {
        return;
    }

    if (mode != 1) {
        return;
    }

    if (*(u32*)(pObj + 0x18) == 0) {
        return;
    }

    f32 y = *(f32*)(pParam + 0x8);

    if (y < lbl_804C2BB0 + distance) {
        Vec vec;
        vec.x = lbl_804C2BB8;
        vec.y = lbl_804C2BB8;
        vec.z = lbl_804C2BB4 - y;

        fn_802178E0(pArg, &vec);

        *(u32*)(pObj + 0x18) = 0;
    }
}

/**
 * @brief List node, as seen by fn_80239B24
 */
struct Unk80239B24Node {
    u8 pad_00[0x8]; // at 0x0
    s32 state;      // at 0x8
    u8 pad_0C[0x4]; // at 0xC
    f32 time;       // at 0x10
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

extern f32 lbl_804C2BD8;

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
// TODO(fork): 93.43% scheduling: retail hoists step into f2 before the loop (f0=limit, f1=temp);
// here the step global is loaded inside the loop.
extern "C" void fn_80239B24(u8* pObj) {
    f32 limit = lbl_804C2BB8;
    Unk80239B24Node* pNode;
    Unk80239B24List* pList =
        *(Unk80239B24List**)(*(u8**)(pObj + 0x8) + 0xC);

    pList->pCurrent = NULL;
    pList->pNext = pList->pHead;

    while ((pNode = nextNode(*(Unk80239B24List**)(*(u8**)(pObj + 0x8) + 0xC))) != NULL) {
        if (pNode->state == 1) {
            pNode->time -= lbl_804C2BD8;

            if (pNode->time < limit) {
                pNode->time = limit;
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
extern "C" void fn_8023A444(u8* pObj) {
    *(void**)(pObj + 0x14) =
        spInstance__20RPUtlGameResourceMgr->getFile((const char*)lbl_8038B9F0, 0);
}
