// Behaviour-equivalent tier: stores one position record into the node table of the golf map object's model,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// The map object, as RPGolMapObjBase.h lays out its model pointer
struct Unk8028FCFObj {
    u8 mPad0[0x4];
    struct Unk8028FCFModel* mpModel; // at 0x4
};

// A record of the node table: four signed halfwords, one per index, eight bytes apart
struct Unk8028FCFRec {
    s16 mX; // at 0x0
    s16 mY; // at 0x2
    s16 mZ; // at 0x4
    s16 mW; // at 0x6
};

// A node: its flags word at 0x0 and the record table from 0x30 on
struct Unk8028FCFNode {
    u32 mFlags; // at 0x0
    u8 mPad4[0x2C];
};

// The model object: its node table at 0x30, and a vtable pointer at 0x44 whose slot 0x64 returns the node count
struct Unk8028FCFModel {
    u8 mPad0[0x30];
    Unk8028FCFNode** mppNodes; // at 0x30
    u8 mPad34[0x10];
    void** mpVtbl; // at 0x44
};

typedef s32 (*Unk8028FCFCountFn)(Unk8028FCFModel* pModel);

/**
 * @brief Stores a position into one entry of the model's node array
 *
 * @param pObj Map object
 * @param unused Unused
 * @param index Entry index
 * @param pPos Position record: four signed halfwords
 */
extern "C" void fn_8028FCF0(void* pObj, void* unused, s32 index, void* pPos) {
    (void)unused;

    Unk8028FCFObj* pThis = (Unk8028FCFObj*)pObj;
    Unk8028FCFModel* pModel = pThis->mpModel;
    Unk8028FCFCountFn getCount = (Unk8028FCFCountFn)pModel->mpVtbl[0x64 / 4];
    u16 count = (u16)getCount(pModel);

    Unk8028FCFNode* pNode = pModel->mppNodes[count];
    Unk8028FCFRec* pRec = &((Unk8028FCFRec*)((u8*)pNode + 0x30))[index];
    const Unk8028FCFRec* pSrc = (const Unk8028FCFRec*)pPos;

    pRec->mX = pSrc->mX;
    pRec->mY = pSrc->mY;
    pRec->mZ = pSrc->mZ;
    pRec->mW = pSrc->mW;

    pNode->mFlags |= 0x10;
}
